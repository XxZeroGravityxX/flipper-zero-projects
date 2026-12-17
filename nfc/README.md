# NFC: NDEF URL tag

Generate and emulate an NFC tag that points to your own benign page.

Docs: [01 Software and payloads](../docs/01-software-and-payloads.md#2-nfc--ndef-tag-emulation) | [Ethics and legal](../docs/ethics-and-legal.md) | [Project README](../README.md)

## Concepts

NFC tags store data as NDEF records. A URL record holds a URI prefix code (for example `0x04` for `https://`) plus the rest of the address. A phone that reads the tag offers to open the link, so the trust a user gives to a tag is the learning point.

## Files

- `make_ndef_url.py`: dependency-free generator of a Flipper `.nfc` file (NTAG213 layout) for a URL you give it.
- `own-page-ndef.nfc`: sample output for the placeholder `https://example.com/my-own-page`. Replace it with your own page.
- `rickroll.nfc`: generated example tag that points to a well-known meme video (see below).

## Regenerate for your own URL

Run from the repository root. Use `python3` on macOS and Linux; on Windows `python` or `py` also works. Always put the URL in quotes.

```
python -I nfc/make_ndef_url.py "https://your-own-page.example/test" [outfile]
```

The default output file is `nfc/own-page-ndef.nfc` (next to the script). Pass a second argument to choose another file name. The URL must be printable ASCII without spaces; percent-encode anything else (for example `%20` for a space), otherwise the script exits with an error and writes nothing.

Copy the file to `SD Card/nfc/` on the Flipper, then use NFC > Saved > your file > Emulate, and tap your own phone. The `.nfc` text format varies between firmware versions, so verify the result: read or emulate the tag and check the phone shows the right URL. If your firmware rejects the file, create an NTAG213 on the device (Add Manually), save it and compare headers.

## Example: Rickroll tag

`nfc/rickroll.nfc` is a generated example tag that points to a harmless meme URL (a classic rickroll video).

```bash
python -I nfc/make_ndef_url.py "https://www.youtube.com/watch?v=dQw4w9WgXcQ" nfc/rickroll.nfc
```

Emulate only toward your own phone, or a friend's who has agreed to the joke.

## Test it on your Flipper

- SD folder: `SD Card/nfc/` (the card is `/ext/` on the device).
- Menu path: NFC > Saved > your file > Emulate. Back stops emulation.
- Safety: phone NFC on and unlocked; own phone or a consenting friend's only.
- Full steps: [Testing on a real Flipper: NFC](../docs/testing-on-device.md#nfc-own-page-and-rickroll).

## Boundaries

- Only your own tag emulation, your own benign page and your own phone.
- No deceptive pages or fake "your phone is hacked" screens aimed at others.
- Do not leave tags in public or on other people's property.

## Defensive takeaways

- Do not tap unknown NFC tags or stickers.
- Inspect a tag with a reader app that shows the record before opening it.
- Check the URL in the prompt and keep your OS updated.
