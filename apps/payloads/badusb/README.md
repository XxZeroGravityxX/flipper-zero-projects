# BadUSB: benign awareness demo

A harmless DuckyScript that shows how quickly a USB "keyboard" can type on a computer. It only opens Notepad and types a message.

Docs: [01 Software and payloads](../../../docs/01-software-and-payloads.md) | [Ethics and legal](../../../docs/ethics-and-legal.md) | [Project README](../../../README.md)

## Concepts

- **DuckyScript** is a simple text format of keystrokes and delays (`DELAY`, `GUI r`, `STRING`, `ENTER`). The Flipper's BadUSB app reads such files from the SD card.
- **HID** (Human Interface Device) is the USB class for keyboards and mice. Operating systems trust a device that says it is a keyboard, so the host cannot tell a script from a person typing.

## Run it on your own machine

1. Copy `benign-awareness-demo.txt` to `SD Card/badusb/` on the Flipper (qFlipper File manager or a card reader), then close qFlipper.
2. Set the keyboard layout before running. In Bad USB, select the file and press the left button (Layout). The default is US English. Match the layout to the keyboard layout of the computer you test on, or switch that computer to US temporarily. With a mismatch the typed characters come out garbled.
3. Connect the USB cable to a computer you own, ideally a spare PC or a VM with nothing important open.
4. On the Flipper: Main Menu > Bad USB > `benign-awareness-demo.txt`. Make sure it is in USB mode (the right button toggles USB and BLE), then press OK to run.
5. Watch Notepad open and the message appear. The script is Windows-oriented; the comments in the file explain how to adapt the launcher key for macOS or Linux.

Button labels and menus differ between firmware versions. On newer firmware, Layout and the USB/BLE connection setting may sit under a Config menu; follow what your screen shows.

To abort, unplug the cable.

Platform notes:

- macOS may show the Keyboard Setup Assistant the first time the Flipper connects. Close it.
- Linux: `GUI r` may not open a run dialog on your desktop. Adapt the launcher keys.
- BLE mode: turn on Settings > Bluetooth, pair the device named "BadUSB", and afterwards use Config > Remove Pairing on the Flipper and unpair it on the computer.

## Test it on your Flipper

- SD folder: `SD Card/badusb/` (the card is `/ext/` on the device).
- Menu path: Main Menu > Bad USB > `benign-awareness-demo.txt`.
- Safety: own test PC or VM only; unplug the cable to stop.
- Full steps: [Testing on a real Flipper: BadUSB](../../../docs/testing-on-device.md#badusb-demo).

## Boundaries

- Never run it on a machine you do not own or control. No shared, work, school or public computers without written permission.
- Do not turn it into a payload that downloads, runs, steals or hides anything.
- Unauthorized access may be a crime (CFAA, UK Computer Misuse Act 1990 and equivalents).

## Defensive takeaways

- USB/HID device control: allow-list known devices.
- Group Policy or equivalent to restrict new input devices.
- EDR behavioral detection of unusual command launches right after a new device appears.
- Lock the screen whenever you leave a machine.
