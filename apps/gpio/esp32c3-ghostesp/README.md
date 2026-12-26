# ESP32-C3 + GhostESP: Wi-Fi and BLE testing

Run GhostESP firmware on your own ESP32-C3 board and drive it from the Flipper over GPIO, to learn how Wi-Fi and BLE discovery works.

Docs: [03 Hardware and GPIO](../../../docs/03-hardware-and-gpio.md#5-esp32-c3--ghostesp-wi-fible-testing) | [Ethics and legal](../../../docs/ethics-and-legal.md) | [Project README](../../../README.md)

> **Educational purposes only. Personal equipment only.**
> - Use this only on devices and networks you own, ideally an isolated router with no internet and no other clients.
> - This project documents passive, listen-only commands. It does not teach attacks.
> - Deauthentication, jamming, rogue portals, credential capture and BLE spam are illegal against anything you do not own. Read [ethics-and-legal.md](../../../docs/ethics-and-legal.md) first.
> - You are responsible for what you do with this knowledge. Do not use it against other people.

## Concepts

The ESP32-C3 is a small Wi-Fi and Bluetooth LE microcontroller. GhostESP is open-source firmware (GPL-3.0) that turns it into a wireless testing tool. The Flipper Zero has no Wi-Fi of its own, so it acts as the controller: it sends text commands to the ESP over a GPIO serial (UART) link and shows the replies on its screen.

Project status: the original [Spooks4576/Ghost_ESP](https://github.com/Spooks4576/Ghost_ESP) is reportedly archived. The maintained fork is [jaylikesbunda/Ghost_ESP](https://github.com/jaylikesbunda/Ghost_ESP). Verify current maintenance status yourself before you rely on it. Docs: [docs.ghostesp.net](https://docs.ghostesp.net).

## Files

- `commands/README.md`: explains the command reference files and repeats the boundaries.
- `commands/wifi-scan-safe.txt`: annotated, reference-only list of passive Wi-Fi commands, plus a do-not-use warning.
- `commands/ble-scan-safe.txt`: annotated, reference-only list of passive BLE commands, plus a do-not-use warning.

These are notes you read, not scripts. Nothing runs automatically.

## Hardware

- A Flipper Zero.
- An ESP32-C3 development board that GhostESP lists as a supported target (for example a C3 DevKitC, with BLE). Check the [GhostESP docs](https://docs.ghostesp.net) for the current list.
- A USB cable for the ESP32-C3 board (used for flashing and power).
- Three jumper wires (TX, RX, GND).
- Your own isolated router or phone hotspot and your own BLE devices to look at.

## Flash the firmware

Use one of these, and follow the GhostESP docs for the exact steps:

1. Web flasher: [ghostesp.net/flasher](https://ghostesp.net/flasher), from a supported browser with the board plugged in by USB.
2. Prebuilt binaries from the [GitHub Releases](https://github.com/jaylikesbunda/Ghost_ESP/releases) page.
3. The docs also have Manual USB Flashing and a "Flash with Flipper Zero" page.

Pick the build for the ESP32-C3. Esptool offsets and the boot-button procedure for your board are not repeated here: check the GhostESP flashing page and verify on your own device. Only flash firmware you obtained from the project's own pages.

## Wiring (UART)

Cross the lines: the ESP transmit pin goes to the Flipper receive pin and the other way round. Logic is 3.3 V, 115200 baud, 8N1.

| ESP32-C3 | Flipper Zero header |
|---|---|
| TX | pin 14 (USART1 RX) |
| RX | pin 13 (USART1 TX) |
| GND | a GND pin (8, 11 or 18) |
| 3.3 V | pin 9, only if needed |

Caution: the GhostESP wiring page lists ESP TX to Flipper pin 13 and ESP RX to pin 14, while Flipper pin 13 is its USART1 TX and pin 14 its RX (per the Zephyr board docs). The two sources name the lines from different sides, so the table above follows the strict crossover. Check the labels printed on your Flipper and the GhostESP "Wiring Modules" page, and if nothing responds, try swapping the two signal wires (this is safe at 3.3 V). Which pins on the ESP32-C3 board carry its UART is board-specific and not verified here: check the GhostESP C3 hardware page and your board's pinout, then verify on the device.

Prefer powering the ESP32-C3 from its own USB cable and tying the grounds together. Never put 5 V on a Flipper GPIO pin. Power off or exit the app while changing wiring.

## Drive it

- Flipper app: install "Ghost ESP" from the catalog at [lab.flipper.net/apps/ghost_esp](https://lab.flipper.net/apps/ghost_esp). It starts from Applications > GPIO. You can also sideload a `.fap` from the [GhostESP-FlipperCompanion releases](https://github.com/GhostESP-Revival/GhostESP-FlipperCompanion/releases) with qFlipper or the SD card.
- Serial console: plug the ESP32-C3 into your PC by USB and open a terminal at 115200 baud. Send `help` to list the commands your firmware supports.

Command names and syntax change between versions, so always confirm with `help`.

## Commands

See [commands/](commands/README.md) for the safe, annotated lists.

## Test it on your Flipper

- Menu path: Applications > GPIO > Ghost ESP.
- Safety: own equipment only, isolated network, USB power on the ESP, no 5 V on GPIO.
- Full steps: [Testing on a real Flipper: ESP32-C3 + GhostESP](../../../docs/testing-on-device.md#esp32-c3--ghostesp).

## Boundaries

- Only your own ESP32-C3, your own network and your own devices.
- Passive scanning and listing only. Do not run deauthentication, beacon spam, karma/PineAP-style, flood, evil-portal, credential-capture, BLE spam/spoof, HID injection, Sub-GHz replay or IR jamming commands against anything you do not own.
- Capturing traffic on networks you do not own is illegal in many places.
- Jamming and interference are illegal (for example US Communications Act Sec. 333, and computer-misuse laws such as the US CFAA). See [ethics-and-legal.md](../../../docs/ethics-and-legal.md#jamming-and-interference).

## Defensive takeaways

- Wi-Fi and BLE announcements are public: anyone nearby can list your SSID, BSSID and device names. Do not put secrets in names.
- Use WPA3 and protected management frames (802.11w) so forged management frames are ignored.
- Monitor for rogue access points and unexpected BSSIDs (WIDS).
- Keep BLE devices from advertising a stable, identifying name where you can, and remove pairings you do not use.
