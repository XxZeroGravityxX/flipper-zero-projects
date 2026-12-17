# Lab Setup

Docs index: [README.md](./README.md) | Ethics and legal: [ethics-and-legal.md](./ethics-and-legal.md) | Project overview: [../README.md](../README.md)

This guide prepares your Flipper Zero and an isolated test bench so that every later experiment stays on your own equipment. Next: [testing-on-device.md](./testing-on-device.md), [01-software-and-payloads.md](./01-software-and-payloads.md) or the [roadmap](./roadmap.md).

## Firmware options

| Option | Source | Strengths | Trade-offs |
|---|---|---|---|
| Official | [flipperzero-firmware](https://github.com/flipperdevices/flipperzero-firmware) (GPL-3.0) | Supported, regional restrictions enforced, safest baseline | Fewer built-in extras |
| Momentum | [Next-Flip/Momentum-Firmware](https://github.com/Next-Flip/Momentum-Firmware) | Extra apps, UI customization | Community fork; verify current maintenance |
| Unleashed | [DarkFlippers/unleashed-firmware](https://github.com/DarkFlippers/unleashed-firmware) | Extended protocol support | Community fork; may relax regional limits |
| RogueMaster | [RogueMaster/flipperzero-firmware-wPlugins](https://github.com/RogueMaster/flipperzero-firmware-wPlugins) | Many bundled plugins | Community fork; large, mixed-quality bundle |

> **Warning.** Custom firmware options are community forks, not affiliated with Flipper Devices. They can affect your warranty and support, may change region-based transmit restrictions, and move legal responsibility for what you transmit to you. Verify current maintenance status before relying on any of them. Start with official firmware.

## qFlipper

[qFlipper](https://github.com/flipperdevices/qFlipper) is the official desktop app for updating firmware, managing files on the SD card and backing up your data. Downloads are linked from [flipper.net](https://flipper.net/). Use it to install the official firmware first and to restore it if an experiment goes wrong.

## SD card layout basics

| Folder | Typical contents |
|---|---|
| `subghz` | Captured Sub-GHz signals (.sub) |
| `infrared` | Remotes and signal files (.ir) |
| `nfc` | Saved tags and cards (.nfc) |
| `badusb` | Ducky-script style payload files (.txt) |
| `apps` | Installed apps (.fap) by category |
| `dolphin` / `asset_packs` | Animations (`dolphin`, also used by official firmware) and asset packs (`asset_packs`, custom firmware) |

Back up the whole card with qFlipper before changing firmware. Keep captures from your own gear in a clearly named folder and delete them when you are done.

## Installing apps (.fap)

1. Browse the catalog at [docs.flipper.net/apps](https://docs.flipper.net/apps) or [Flipper Lab](https://lab.flipper.net).
2. Install catalog apps through the Flipper mobile app or Flipper Lab ([lab.flipper.net](https://lab.flipper.net)). qFlipper has no app catalog; it uploads files through its File manager (for example a `.fap` you built, to `apps/<Category>/`).
3. Catalog manifests live in the [flipper-application-catalog](https://github.com/flipperdevices/flipper-application-catalog) repository, which you can read to see what an app is and where its source lives.
4. Prefer apps with public source; read what they do before running them. Community lists such as [awesome-flipperzero](https://github.com/djsime1/awesome-flipperzero) and the [UberGuidoZ Flipper Playground](https://github.com/UberGuidoZ/Flipper) are useful starting points, but verify current maintenance before relying on any item.

Ready to try the projects on your device? Follow [Testing on a real Flipper Zero](./testing-on-device.md).

## Building an isolated test bench

| Item | Purpose |
|---|---|
| Spare or dedicated test phone | Receives NFC, BLE and NDEF tests without involving your daily device |
| Test computer you own (ideally a VM or spare laptop) | Target for the HID demo |
| Isolated router or SSID | Own network with no internet and no other clients, for Wi-Fi experiments |
| Faraday bag or box | Contains transmissions for Sub-GHz and BLE tests |
| Own remotes and receivers | Garage remote, doorbell or IR remotes you bought |
| Notebook or log file | Record what you did, when and with which settings |

Remember: a Faraday bag reduces leakage, it is not a guarantee. Keep power low and tests short.

## Safety checklist

- [ ] I read [ethics-and-legal.md](./ethics-and-legal.md).
- [ ] Every device under test belongs to me or I have written permission.
- [ ] My firmware region and local law allow what I plan to transmit.
- [ ] The test is isolated (Faraday bag, screen room or isolated network).
- [ ] No neighbors, public areas or shared networks are in range of the test.
- [ ] I backed up the SD card with qFlipper.
- [ ] I know how to stop the experiment (battery, app exit, power off).
- [ ] I will delete captures I no longer need.
