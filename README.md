# Flipper Zero Projects: an RF and Embedded-Security Lab

A personal lab repository documenting Flipper Zero projects for learning how RF, NFC, infrared, USB-HID, Bluetooth LE and Wi-Fi protocols work, and how to detect and defend against their abuse. Every experiment is written to be done responsibly: on your own equipment, in a controlled environment, with the goal of understanding and defending.

It is aimed at hobbyists and students who are new to the Flipper Zero and to RF and embedded security.

> **Responsible & authorized use only.**
> Everything in this repository is for your own equipment, in a controlled or RF-isolated environment, for education and defense. Never use these techniques against devices, vehicles, networks or people you do not own or have written permission to test. Read [Ethics and legal](docs/ethics-and-legal.md) before anything else.

## What's inside

| Guide | What it covers |
|---|---|
| [Docs index](docs/README.md) | Hub for all guides, with the recommended reading order. |
| [Ethics and legal](docs/ethics-and-legal.md) | Authorized-use principles, the own-equipment rule, legal facts (jamming, computer misuse, Sub-GHz regions) and what this repo will not help with. |
| [Lab setup](docs/lab-setup.md) | Firmware options, qFlipper, SD-card layout, installing apps, building an isolated test bench and a safety checklist. |
| [Testing on a real Flipper](docs/testing-on-device.md) | Beginner step-by-step guide: where to put each file on the SD card, how to build the apps, and how to test every project safely. |
| [01 Software and payloads](docs/01-software-and-payloads.md) | BadUSB/HID lab demo, NFC/NDEF tag emulation, Sub-GHz capture and replay of your own remotes, infrared decoding. |
| [02 Firmware and UI](docs/02-firmware-and-ui.md) | Custom firmware trade-offs, cosmetic customization, BLE advertising research, retro games and the Video Game Module. |
| [03 Hardware and GPIO](docs/03-hardware-and-gpio.md) | Wi-Fi/ESP32 beacon study, GPIO sensors (bat detector, Geiger counter), motion-controlled HID, IR emitter characterization. |
| [Defensive takeaways](docs/defensive-takeaways.md) | Matrix of each experiment, what an attacker could do, how to detect it and how to mitigate it, plus a blue-team toolkit. |
| [Roadmap](docs/roadmap.md) | Phased learning plan with checkboxes, linked to the relevant guides. |

## Project files

| Folder | What it contains |
|---|---|
| [apps/animations/](apps/animations/) | Scaffold for a custom animation asset pack (cosmetic; frames supplied by you). |
| [apps/development/](apps/development/) | C and JavaScript development guides, examples and tools. |
| [apps/development/apps/hello_world/](apps/development/apps/hello_world/) | Hello World app in C, built with ufbt. |
| [apps/games/doom/](apps/games/doom/) | Guide to the community Doom port for the Flipper (no code included). |
| [apps/games/reef_runner/](apps/games/reef_runner/) | Original first-person raycaster game (Reef Runner), built with ufbt. |
| [apps/gpio/esp32c3-ghostesp/](apps/gpio/esp32c3-ghostesp/) | Educational, own-equipment-only ESP32-C3 + GhostESP Wi-Fi/BLE guide with safe, passive command reference files. |
| [apps/gpio/gpio_sensor_demo/](apps/gpio/gpio_sensor_demo/) | Minimal GPIO pulse-counter app skeleton, built with ufbt. |
| [apps/infrared/](apps/infrared/) | `.ir` template and notes for your own remotes and IRDB. |
| [apps/nfc/](apps/nfc/) | Script, a sample `.nfc` file for your own page, `rickroll.nfc`, a joke tag, and instructions to generate `rickroll-landing.nfc` locally for the GitHub Pages landing page `apps/nfc/landing/` (emulate it only toward your own phone, or a friend's who agreed to the joke). |
| [apps/payloads/badusb/](apps/payloads/badusb/) | A harmless, labeled DuckyScript awareness demo for your own computer. |
| [apps/subghz/](apps/subghz/) | Annotated `.sub` template and notes for capturing your own remotes. |

## Getting started

1. Read [Ethics and legal](docs/ethics-and-legal.md).
2. Follow [Lab setup](docs/lab-setup.md) to prepare your device and an isolated test bench.
3. Try the projects on your device with [Testing on a real Flipper](docs/testing-on-device.md): it shows where each file goes and how to test safely.
4. Work through the [Roadmap](docs/roadmap.md) in order.

## Hardware and firmware

- Flipper Zero: [flipper.net](https://flipper.net/), documentation at [docs.flipper.net/zero](https://docs.flipper.net/zero)
- Official firmware (GPL-3.0): [flipperdevices/flipperzero-firmware](https://github.com/flipperdevices/flipperzero-firmware)
- Desktop app: [qFlipper](https://github.com/flipperdevices/qFlipper)
- Apps: [docs.flipper.net/apps](https://docs.flipper.net/apps) and [Flipper Lab](https://lab.flipper.net)
- Optional add-ons: Video Game Module ([docs](https://docs.flipper.net/video-game-module)) and a Wi-Fi dev board (ESP32)

Community firmware and apps are not affiliated with Flipper Devices. Verify their current maintenance status before relying on them.

Nothing in this repository targets other people's devices.
