# Defensive Takeaways

Docs index: [README.md](./README.md) | Ethics and legal: [ethics-and-legal.md](./ethics-and-legal.md) | Project overview: [../README.md](../README.md)

Each experiment in this lab exists to teach a defense. The matrix below maps every experiment to what an attacker could do in the abstract, how to detect it and how to mitigate it. It is written at a conceptual level for defenders.

## Experiment-to-defense matrix

| Experiment | What an attacker could do (conceptual) | How to detect | How to defend / mitigate |
|---|---|---|---|
| [BadUSB / HID](./01-software-and-payloads.md#1-badusb--hid-injection-lab) | Abuse the default trust in USB keyboards to run commands on an unattended machine | New HID device events, rapid keystrokes, unexpected process launches after a device appears | USB device-control allow-lists, OS Group Policy, EDR behavioral rules, screen lock, port blockers |
| [NFC / NDEF](./01-software-and-payloads.md#2-nfc--ndef-tag-emulation) | Lead a user to a malicious link through a tag they tap | Review the record with a reader app; URL reputation filtering | Do not tap unknown tags, read the prompt URL, keep OS updated, disable NFC when unused |
| [Sub-GHz fixed code](./01-software-and-payloads.md#3-sub-ghz-capture-and-replay) | Record and replay a static code | Unexpected activations, receiver logs where available | Replace with rolling-code or cryptographic systems; add a second factor |
| Sub-GHz rolling code | Exploit documented weaknesses (for example RollJam-style capture-and-replay) | Receiver desynchronization, repeated failed activations | Modern challenge-response, vendor firmware updates, physical key checks |
| [Infrared](./01-software-and-payloads.md#4-infrared-decoding-and-universal-remote) | Operate IR-controlled equipment from line of sight | Physical observation | Cover or disable IR receivers on sensitive equipment, use lockouts |
| [BLE advertising](./02-firmware-and-ui.md#2-ble-advertising-research) | Flood advertisements to cause pop-ups and denial of service | Spikes in advertisement rate, many unique random addresses | Patch OS, disable proximity-pairing features, rate limiting |
| [Wi-Fi beacons / ESP32](./03-hardware-and-gpio.md#1-wi-fi--esp32-beacon-research) | Advertise fake or rogue access points | WIDS alerts, unknown BSSID for known SSID, scan comparisons | Rogue-AP detection, WPA3, protected management frames (802.11w), certificate validation |
| [Custom firmware](./02-firmware-and-ui.md#1-custom-firmware-and-ui-customization) | Ship unreviewed or tampered firmware | Checksum mismatch, unknown source | Use official or reviewed sources, verify signatures and checksums |
| [GPIO sensors](./03-hardware-and-gpio.md#2-gpio-sensors-bat-detector-and-geiger-counter) | Feed bad data into a sensor pipeline | Out-of-range or noisy values | Input validation, filtering, protective hardware |
| [Motion HID](./03-hardware-and-gpio.md#3-motion-controlled-hid) | Pair an unwanted HID device | Unknown devices in the paired list | Remove stale pairings, pair only deliberately |
| [IR optics](./03-hardware-and-gpio.md#4-ir-emitter-and-optics-characterization) | Extend IR range to reach equipment | Physical observation | Shield receivers, physical placement, lockouts |

## Principles that cut across experiments

- **Default trust is the weakness.** USB keyboards, NFC tags, BLE advertisements and IR commands are all accepted without authentication in their basic forms.
- **More resistant is not secure.** Rolling codes raise the bar but do not remove risk.
- **Patch and update.** Many mitigations, especially for BLE advertising, ship as OS updates.
- **Detect by rate and novelty.** New device, new address or unusual rate is a useful signal across radios.
- **Isolation limits blast radius.** Segment networks and restrict physical ports.

## Blue-team toolkit

- OS device-control and Group Policy (or MDM) for USB and Bluetooth.
- EDR/endpoint tools with behavioral detection.
- Wireless IDS/IPS and a Wi-Fi analyzer for rogue-AP detection.
- A BLE scanner app or ESP32 sniffer for advertisement monitoring (own network or own devices only).
- A software-defined radio or spectrum viewer, used only to observe your own devices.
- An NFC reader app that shows NDEF records before opening them.
- A packet analyzer for management-frame inspection on your own network.
- The official [Flipper documentation](https://docs.flipper.net/zero) for the device's own behavior.

Return to [ethics-and-legal.md](./ethics-and-legal.md) before applying any of this, or continue with the [roadmap](./roadmap.md).
