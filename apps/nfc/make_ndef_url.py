#!/usr/bin/env python3
"""Generate a Flipper Zero .nfc file holding one NDEF URL record (Mifare Classic 1K layout).

Usage:
    python -I apps/nfc/make_ndef_url.py "<url>" [outfile]

The default outfile is own-page-ndef.nfc next to this script.
Use it only for a tag you emulate on your own Flipper toward your own phone.
No third-party dependencies.

Layout notes (verify on your device):
- The tag image is a Mifare Classic 1K: 16 sectors of 4 blocks (64 blocks of 16
  bytes). Sector 0 holds the UID block and the MAD1 (Mifare Application
  Directory) that marks sectors 1-15 as NDEF; the NDEF message lives in the
  data blocks of sectors 1-15.
- The UID below is a made-up placeholder (NXP manufacturer byte 0x04).
- The Flipper .nfc text format changes between firmware versions. This script
  writes "Version: 4". If your firmware rejects the file, create a tag on the
  device (NFC > Add Manually > Mifare Classic), save it, compare its header with
  this output and adjust. After loading, always confirm by reading/emulating the
  tag and tapping your own phone. The device is the authority, not this script.
"""

# Import modules
import sys
from pathlib import Path

# URI identifier codes from the NFC Forum URI Record Type Definition.
# Longest/most specific prefixes first so they match before shorter ones.
URI_PREFIXES = [
    ("https://www.", 0x02),
    ("http://www.", 0x01),
    ("https://", 0x04),
    ("http://", 0x03),
    ("tel:", 0x05),
    ("mailto:", 0x06),
]

# Mifare Classic 1K: 16 sectors x 4 blocks = 64 blocks of 16 bytes.
BLOCKS_TOTAL = 64
BLOCK_SIZE = 16
SECTORS = 16
# Data blocks are every block except the sector trailer (block 4s+3).
# Sectors 1-15 are NDEF; capacity = 15 sectors * 3 data blocks * 16 = 720 bytes.
NDEF_CAPACITY = 15 * 3 * BLOCK_SIZE
# Placeholder UID with NXP manufacturer byte 0x04 (made up, not a real tag).
PLACEHOLDER_UID = bytes([0x04, 0x11, 0x22, 0x33])
# Per-NDEF-sector MAD application id: application 0x03, function cluster 0xE1.
MAD_NDEF_AID = bytes([0x03, 0xE1])


def build_ndef_message(url: str) -> bytes:
    """Return a single short NDEF URI record (MB=ME=SR=1, TNF=well-known)."""
    if not url or any(not 0x21 <= ord(ch) <= 0x7E for ch in url):
        raise ValueError(
            "URL must be printable ASCII without spaces; percent-encode other characters"
        )
    code, rest = 0x00, url
    for prefix, prefix_code in URI_PREFIXES:
        if url.startswith(prefix):
            code, rest = prefix_code, url[len(prefix):]
            break
    payload = bytes([code]) + rest.encode("utf-8")
    if len(payload) > 255:
        raise ValueError("URL too long for a short NDEF record")
    # 0xD1 = MB|ME|SR|TNF=1, type length 1, payload length, type 'U' (0x55)
    return bytes([0xD1, 0x01, len(payload), 0x55]) + payload


def nxp_crc(data: bytes) -> int:
    """MAD1 CRC-8 (libfreefare mad.c nxp_crc): poly 0x1D, preset 0xC7, MSB-first."""
    crc = 0xC7
    for byte in data:
        crc ^= byte
        for _ in range(8):
            msb = crc & 0x80
            crc = (crc << 1) & 0xFF
            if msb:
                crc ^= 0x1D
    return crc


def build_tlv(message: bytes) -> bytes:
    """Wrap the NDEF message in a TLV (0x03) and add the terminator TLV (0xFE)."""
    if len(message) < 0xFF:
        tlv = bytes([0x03, len(message)]) + message
    else:
        tlv = bytes([0x03, 0xFF, len(message) >> 8, len(message) & 0xFF]) + message
    return tlv + b"\xfe"


def build_blocks(url: str) -> list:
    """Return the 64 Mifare Classic 1K blocks (16 bytes each) for an NDEF URL tag."""
    uid = PLACEHOLDER_UID
    bcc = uid[0] ^ uid[1] ^ uid[2] ^ uid[3]
    # Block 0: UID[4] BCC SAK ATQA(byte-swapped vs header) manufacturer[8] placeholder.
    block0 = bytes(uid) + bytes([bcc, 0x08, 0x04, 0x00]) + bytes(8)

    # MAD1 (sector 0 blocks 1-2): all data sectors 1-15 are NDEF (AID 03 E1).
    info = 0x00
    aids = MAD_NDEF_AID * (SECTORS - 1)  # sectors 1..15, 2 bytes each = 30 bytes
    crc = nxp_crc(bytes([info]) + aids)
    block1 = bytes([crc, info]) + aids[:14]  # CRC, info, AIDs for sectors 1..7
    block2 = aids[14:]                        # AIDs for sectors 8..15

    # Sector 0 trailer: MAD key A, MAD v1 access bits, GPB 0xC1, default key B.
    sector0_trailer = bytes(
        [0xA0, 0xA1, 0xA2, 0xA3, 0xA4, 0xA5, 0x78, 0x77, 0x88, 0xC1]
    ) + b"\xff" * 6
    # NDEF sector trailer: NFC Forum public key A, NDEF access bits, GPB 0x40.
    ndef_trailer = bytes(
        [0xD3, 0xF7, 0xD3, 0xF7, 0xD3, 0xF7, 0x7F, 0x07, 0x88, 0x40]
    ) + b"\xff" * 6

    blocks = [b"\x00" * BLOCK_SIZE] * BLOCKS_TOTAL
    blocks[0], blocks[1], blocks[2], blocks[3] = block0, block1, block2, sector0_trailer

    # Data blocks of sectors 1..15, in order, skipping each sector trailer.
    data_indices = []
    for sector in range(1, SECTORS):
        blocks[4 * sector + 3] = ndef_trailer
        data_indices += [4 * sector, 4 * sector + 1, 4 * sector + 2]

    tlv = build_tlv(build_ndef_message(url))
    if len(tlv) > NDEF_CAPACITY:
        raise ValueError(
            "URL does not fit in a Mifare Classic 1K NDEF tag (%d bytes max)" % NDEF_CAPACITY
        )
    stream = tlv.ljust(NDEF_CAPACITY, b"\x00")
    for i, block_index in enumerate(data_indices):
        blocks[block_index] = stream[i * BLOCK_SIZE:(i + 1) * BLOCK_SIZE]

    assert len(blocks) == BLOCKS_TOTAL
    return blocks


def render(url: str) -> str:
    blocks = build_blocks(url)
    hexs = lambda b: " ".join("%02X" % x for x in b)
    lines = [
        "Filetype: Flipper NFC device",
        "Version: 4",
        "# Generated by apps/nfc/make_ndef_url.py for: " + url,
        "# Emulate only toward your own phone (or a consenting friend's).",
        "Device type: Mifare Classic",
        "UID: " + hexs(PLACEHOLDER_UID),
        "ATQA: 00 04",
        "SAK: 08",
        "Mifare Classic type: 1K",
        "Data format version: 2",
    ]
    lines += ["Block %d: %s" % (i, hexs(b)) for i, b in enumerate(blocks)]
    return "\n".join(lines) + "\n"


def main(argv: list) -> int:
    if len(argv) < 2 or len(argv) > 3:
        print('Usage: python -I apps/nfc/make_ndef_url.py "<url>" [outfile]', file=sys.stderr)
        return 2
    url = argv[1]
    out = argv[2] if len(argv) == 3 else str(Path(__file__).resolve().parent / "own-page-ndef.nfc")
    try:
        text = render(url)
    except ValueError as err:
        print("Error: %s" % err, file=sys.stderr)
        return 1
    with open(out, "w", encoding="ascii", newline="\n") as fh:
        fh.write(text)
    print("Wrote %s for %s" % (out, url))
    print("Verify on your own Flipper: load it, emulate it and read it with your own phone.")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
