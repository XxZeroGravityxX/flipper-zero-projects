# Roadmap

Docs index: [README.md](./README.md) | Ethics and legal: [ethics-and-legal.md](./ethics-and-legal.md) | Project overview: [../README.md](../README.md)

A phased plan from setup to defense projects. Each phase only moves to transmitting or emulating once the earlier, lower-risk phases are comfortable. Everything stays on your own equipment and in a controlled environment.

## Phase 0: Ethics and lab setup

- [ ] Read [ethics-and-legal.md](./ethics-and-legal.md)
- [ ] Complete the safety checklist in [lab-setup.md](./lab-setup.md#safety-checklist)
- [ ] Install official firmware and back up the SD card ([lab-setup.md](./lab-setup.md#qflipper))
- [ ] Build the isolated test bench ([lab-setup.md](./lab-setup.md#building-an-isolated-test-bench))

## Phase 1: Benign and cosmetic

On-device steps for every item (file locations, builds, safety checks): [testing-on-device.md](./testing-on-device.md).

- [ ] Customize the display name and an asset pack ([02-firmware-and-ui.md](./02-firmware-and-ui.md#1-custom-firmware-and-ui-customization))
- [ ] Run a Hello World script, then build the Hello World app ([App development](../apps/development/README.md))
- [ ] Install and play a retro game ([02-firmware-and-ui.md](./02-firmware-and-ui.md#3-retro-games-and-the-video-game-module))
- [ ] Build the ultrasonic bat detector ([03-hardware-and-gpio.md](./03-hardware-and-gpio.md#2-gpio-sensors-bat-detector-and-geiger-counter))
- [ ] Build the Geiger counter chart ([03-hardware-and-gpio.md](./03-hardware-and-gpio.md#2-gpio-sensors-bat-detector-and-geiger-counter))

## Phase 2: Receive and decode

- [ ] Decode your own IR remotes ([01-software-and-payloads.md](./01-software-and-payloads.md#4-infrared-decoding-and-universal-remote))
- [ ] Capture and inspect a Sub-GHz signal from your own remote, without replaying it ([01-software-and-payloads.md](./01-software-and-payloads.md#3-sub-ghz-capture-and-replay))
- [ ] Read and inspect an NFC tag you own ([01-software-and-payloads.md](./01-software-and-payloads.md#2-nfc--ndef-tag-emulation))
- [ ] Characterize your IR emitter against your own device ([03-hardware-and-gpio.md](./03-hardware-and-gpio.md#4-ir-emitter-and-optics-characterization))

## Phase 3: Controlled transmit and emulate, in isolation

- [ ] HID demo with a benign payload on your own test machine ([01-software-and-payloads.md](./01-software-and-payloads.md#1-badusb--hid-injection-lab))
- [ ] NDEF tag emulation to your own page with your own phone ([01-software-and-payloads.md](./01-software-and-payloads.md#2-nfc--ndef-tag-emulation))
- [ ] Sub-GHz replay to your own receiver ([01-software-and-payloads.md](./01-software-and-payloads.md#3-sub-ghz-capture-and-replay))
- [ ] BLE advertising study with your own phones, RF-isolated ([02-firmware-and-ui.md](./02-firmware-and-ui.md#2-ble-advertising-research))
- [ ] Wi-Fi beacon study on an isolated network ([03-hardware-and-gpio.md](./03-hardware-and-gpio.md#1-wi-fi--esp32-beacon-research))
- [ ] Motion-controlled HID on your own devices ([03-hardware-and-gpio.md](./03-hardware-and-gpio.md#3-motion-controlled-hid))

## Phase 4: Defense projects

- [ ] Write a detection rule for unexpected USB HID devices ([defensive-takeaways.md](./defensive-takeaways.md))
- [ ] Build a BLE advertisement-rate monitor ([defensive-takeaways.md](./defensive-takeaways.md#blue-team-toolkit))
- [ ] Set up rogue-AP detection on your own network ([defensive-takeaways.md](./defensive-takeaways.md#experiment-to-defense-matrix))
- [ ] Write up what you learned for each experiment and which defenses apply ([defensive-takeaways.md](./defensive-takeaways.md))
