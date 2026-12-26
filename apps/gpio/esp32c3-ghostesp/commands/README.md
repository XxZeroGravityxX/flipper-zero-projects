# GhostESP command reference (safe subset)

Docs: [Project README](../README.md) | [Ethics and legal](../../../../docs/ethics-and-legal.md)

> **Educational purposes only. Personal equipment only.** These files are reference notes. Nothing here is executed automatically.

## Files

- `wifi-scan-safe.txt`: passive Wi-Fi scan and list commands, plus own-network commands, with a short note each.
- `ble-scan-safe.txt`: passive BLE discovery commands with a short note each.

## How to use

Type commands by hand into the Ghost ESP app console on the Flipper, or into a serial terminal at 115200 baud connected to your own ESP32-C3. Send `help` first: command names and syntax vary by firmware version, so confirm each one on your build and check the [GhostESP docs](https://docs.ghostesp.net/latest/getting-started/command-line-reference/).

## Boundaries

- Only your own devices and an isolated network you own.
- Only the commands listed in these files. The files also name the disruptive command families so you can recognise and avoid them; they give no usage.
- Deauthentication, jamming, rogue portals, credential capture, BLE spam and similar are illegal against anything you do not own (for example US Communications Act Sec. 333, CFAA). See [ethics-and-legal.md](../../../../docs/ethics-and-legal.md#jamming-and-interference).
