# BadUSB: benign awareness demo

A harmless DuckyScript that shows how quickly a USB "keyboard" can type on a computer. It only opens Notepad and types a message.

Docs: [01 Software and payloads](../../docs/01-software-and-payloads.md) | [Ethics and legal](../../docs/ethics-and-legal.md) | [Project README](../../README.md)

## Concepts

- **DuckyScript** is a simple text format of keystrokes and delays (`DELAY`, `GUI r`, `STRING`, `ENTER`). The Flipper's BadUSB app reads such files from the SD card.
- **HID** (Human Interface Device) is the USB class for keyboards and mice. Operating systems trust a device that says it is a keyboard, so the host cannot tell a script from a person typing.

## Run it on your own machine

1. Copy `benign-awareness-demo.txt` to `badusb/` on the Flipper SD card (qFlipper or a card reader).
2. Plug the Flipper into a computer you own, ideally a spare or a VM host with nothing important open.
3. On the Flipper open Bad USB, choose the file and run it.
4. Watch Notepad open and the message appear. The script is Windows-oriented; the comments in the file explain how to adapt the launcher key for macOS or Linux.

## Boundaries

- Never run it on a machine you do not own or control. No shared, work, school or public computers without written permission.
- Do not turn it into a payload that downloads, runs, steals or hides anything.
- Unauthorized access may be a crime (CFAA, UK Computer Misuse Act 1990 and equivalents).

## Defensive takeaways

- USB/HID device control: allow-list known devices.
- Group Policy or equivalent to restrict new input devices.
- EDR behavioral detection of unusual command launches right after a new device appears.
- Lock the screen whenever you leave a machine.
