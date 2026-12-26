#!/usr/bin/env python3
"""Upload a JavaScript file to a USB-connected Flipper Zero and run it.

    python -m pip install pyserial
    python run_js.py ../device/hello_world.js

It talks to the Flipper's text CLI over the USB serial port, so close qFlipper
first: only one program can hold the port. print() output is shown here.
Press Ctrl+C to stop the script. A file with the same name in
/ext/apps/Scripts/ is overwritten.
"""

import argparse
import re
import sys
import time
from pathlib import Path

import serial
from serial.tools import list_ports

DEST_DIR = "/ext/apps/Scripts"
PROMPT = b">: "
FAILURES = (
    b"---- ERROR ----",
    b"Can not open file",
    b"cannot be run while an application is open",
)


def find_port():
    ports = [p for p in list_ports.comports() if "flip_" in (p.serial_number or "").lower()]
    if not ports:  # some Windows setups hide the serial number: match the USB ID
        ports = [p for p in list_ports.comports() if (p.vid, p.pid) == (0x0483, 0x5740)]
    if len(ports) != 1:
        sys.exit(f"Found {len(ports)} Flippers. Connect exactly one, or pass --port.")
    return ports[0].device


def read_until(port, pattern, timeout=5.0, echo=False):
    """Read until the regex pattern matches. timeout=None waits forever."""
    data = bytearray()
    deadline = None if timeout is None else time.monotonic() + timeout
    while not re.search(pattern, data):
        chunk = port.read(max(1, port.in_waiting))
        data += chunk
        if echo and chunk:
            sys.stdout.write(chunk.decode("utf-8", "replace"))
            sys.stdout.flush()
        if deadline and time.monotonic() > deadline:
            raise TimeoutError("the Flipper did not answer. Is qFlipper closed?")
    return bytes(data)


def upload(port, content, target):
    # write_chunk appends, so remove an old copy first (no old copy: harmless error)
    port.write(f"storage remove {target}\r".encode("ascii"))
    read_until(port, PROMPT)
    port.write(f"storage write_chunk {target} {len(content)}\r".encode("ascii"))
    reply = read_until(port, rb"Ready\r\n|Storage error[^\n]*\n")
    if b"Storage error" in reply:
        sys.exit(f"Upload failed: {reply.decode('utf-8', 'replace').strip()}")
    port.write(content)
    read_until(port, PROMPT, timeout=30)


def run(port, target):
    port.write(f"js {target}\r".encode("ascii"))
    try:
        output = read_until(port, b"\r\n" + PROMPT, timeout=None, echo=True)
    except KeyboardInterrupt:
        port.write(b"\x03")
        read_until(port, PROMPT)
        print("\nStopped.")
        return 130
    print()
    return 1 if any(text in output for text in FAILURES) else 0


def main():
    parser = argparse.ArgumentParser(description="Upload a .js file to a Flipper Zero and run it.")
    parser.add_argument("script", type=Path, help="local .js file")
    parser.add_argument("--port", help="serial port, for example COM5 or /dev/ttyACM0 (default: find it)")
    parser.add_argument("--no-run", action="store_true", help="only upload")
    args = parser.parse_args()

    # The name goes into a CLI command, so keep it to safe characters.
    if not re.fullmatch(r"[A-Za-z0-9_-]+\.js", args.script.name):
        parser.error("use a file name like my_script.js (letters, digits, _ and - only)")
    content = args.script.read_bytes()
    if not content:
        parser.error("the script is empty")

    target = f"{DEST_DIR}/{args.script.name}"
    with serial.Serial(args.port or find_port(), 230400, timeout=0.2) as port:
        read_until(port, PROMPT)
        upload(port, content, target)
        print(f"Uploaded to {target}")
        return 0 if args.no_run else run(port, target)


if __name__ == "__main__":
    try:
        sys.exit(main())
    except (serial.SerialException, TimeoutError) as error:
        sys.exit(f"Error: {error}")
