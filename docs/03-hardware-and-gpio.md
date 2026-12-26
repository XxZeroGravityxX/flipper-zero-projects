# 03 Hardware and GPIO

Docs index: [README.md](./README.md) | Ethics and legal: [ethics-and-legal.md](./ethics-and-legal.md) | Lab setup: [lab-setup.md](./lab-setup.md)

Hardware add-ons and GPIO experiments: Wi-Fi/ESP32 beacon study, sensors, motion-controlled HID and IR optics. Previous: [02-firmware-and-ui.md](./02-firmware-and-ui.md). Next: [defensive-takeaways.md](./defensive-takeaways.md).

Hands-on files: [apps/gpio/gpio_sensor_demo/](../apps/gpio/gpio_sensor_demo/).

## 1. Wi-Fi / ESP32 beacon research

### What it teaches

- How 802.11 management frames work, especially beacon frames that announce a network.
- How a client chooses an access point from beacons.
- How defenders detect rogue access points.

### How it works

An ESP32 Wi-Fi dev board attaches to the Flipper's GPIO. Firmware such as [ESP32 Marauder](https://github.com/justcallmekoko/ESP32Marauder) can scan and send management frames. Marauder on ESP-IDF cannot transmit deauthentication frames. Alternatives such as GhostESP exist (see [section 5](#5-esp32-c3--ghostesp-wi-fible-testing)); the original [Ghost_ESP](https://github.com/Spooks4576/Ghost_ESP) is reportedly paused, so verify maintenance status.

### Do it safely (lab)

1. Use an isolated router or SSID that you own, with no internet and no other clients.
2. Scan and list networks to learn the frame fields (SSID, BSSID, channel, security).
3. Study beacon frames only on the isolated network and observe how a test client lists them.
4. Capture on your own network and inspect the frames in a packet analyzer.

### Reach & possibilities

Wi-Fi reaches across rooms and walls, and anything on the same channel is affected. Keep tests inside an isolated space.

### Enhancements

- Write a script that parses scan output into a table.
- Create a detector that flags an SSID appearing with an unexpected BSSID.

### Defensive takeaways

- Rogue access point detection and Wireless IDS/IPS (WIDS).
- Use WPA3 and protected management frames (802.11w) where supported.
- Verify networks by certificate or known BSSID in enterprise setups.

### Boundaries

> **Boundaries**
> - Only an isolated lab or your own network.
> - Never probe, flood or impersonate networks you do not own.
> - Jamming and interference are illegal (for example US Communications Act Sec. 333). See [ethics-and-legal.md](./ethics-and-legal.md#jamming-and-interference).
> - Do not transmit deauthentication or disruptive frames against anyone's network.

## 2. GPIO sensors: bat detector and Geiger counter

### What it teaches

- Reading analog and digital signals on GPIO pins.
- Basic signal processing: sampling, thresholds, frequency estimation and charting.
- Using sensor data in a small embedded UI.

### How it works

- **Ultrasonic "bat detector":** an ultrasonic microphone feeds the Flipper (directly or through an amplifier or heterodyne stage), and the app estimates the dominant frequency and shows it.
- **Geiger counter:** a Geiger tube module gives a pulse output. The Flipper counts pulses per interval and charts counts per minute.

### Do it safely (lab)

1. Check the Flipper's GPIO voltage limits (3.3 V logic) before connecting any module.
2. Prototype on a breadboard with your own parts and use level shifting where needed.
3. Test with a known source: a quiet room baseline, then a safe ultrasonic or low-activity reference source.
4. For radiation, use only a certified, low-activity check source or natural background.

### Reach & possibilities

Both are passive sensing projects with no transmission. They are good first embedded-systems builds.

### Enhancements

- Log readings to the SD card and plot them on a computer.
- Add alarm thresholds and a rolling average.
- Calibrate against a known reference.

### Defensive takeaways

- Sensor input is untrusted data: validate ranges and handle noise.
- Provide proper power and input protection.

### Boundaries

> **Boundaries**
> - Handle radioactive sources only if licensed and safe; natural background is enough for learning.
> - Never connect more than 3.3 V to GPIO pins.
> - Do not record people or private conversations with the microphone.

## 3. Motion-controlled HID

### What it teaches

- Reading a gyroscope and accelerometer.
- Mapping motion to input events (cursor movement or MIDI notes).
- How Bluetooth or USB HID devices are recognized by a host.

### How it works

The Video Game Module includes motion sensors (see the [module docs](https://docs.flipper.net/video-game-module)). An app turns tilt or movement into cursor movement over USB or Bluetooth HID, or into MIDI notes for a drum or music app.

### Do it safely (lab)

1. Connect to your own computer or phone only.
2. Start with cursor movement in an empty window, then try MIDI in a music app.
3. Add dead zones and smoothing to tame sensor noise.

### Reach & possibilities

This is a benign controller. Latency, filtering and calibration are the real challenges.

### Enhancements

- Gesture detection for triggers.
- Calibration screen and saved profiles.

### Defensive takeaways

- Pair HID devices only deliberately and remove old pairings.
- This reinforces the HID trust model described in [01-software-and-payloads.md](./01-software-and-payloads.md#1-badusb--hid-injection-lab).

### Boundaries

> **Boundaries**
> - Only pair with devices you own.
> - Do not control anyone else's machine, screen or presentation.

## 4. IR emitter and optics characterization

### What it teaches

- IR LED output, angle and range.
- How distance, angle and ambient light change reliability.

### How it works

An IR LED emits modulated light that a receiver decodes. Range depends on LED current, lens, angle and sensor sensitivity. The goal is to measure, using your own emitter and your own receiving device.

### Do it safely (lab)

1. Set up your own device (for example a TV or an IR receiver module) in your own room.
2. Measure the maximum reliable distance at fixed angles and note ambient light.
3. Compare the built-in emitter with an external, higher-power emitter module you own.
4. Record the results in a table and chart them.

### Reach & possibilities

Optics can extend range, but line of sight remains required. Treat results as engineering data about your own gear.

### Enhancements

- Plot range versus angle and versus LED current.
- Compare a lens-focused emitter with a bare LED.

### Defensive takeaways

- IR is unauthenticated; for sensitive equipment, shield or disable IR receivers.

### Boundaries

> **Boundaries**
> - Use only your own emitter and your own device in your own space.
> - Do not aim IR at devices in shops, malls, stadiums, offices or other public places.
> - Do not exceed safe LED current or look directly into high-power IR emitters.

## 5. ESP32-C3 + GhostESP (Wi-Fi/BLE testing)

Hands-on files: [apps/gpio/esp32c3-ghostesp/](../apps/gpio/esp32c3-ghostesp/). Educational purposes only, on your own equipment; read [ethics-and-legal.md](./ethics-and-legal.md) first.

### What it teaches

- How Wi-Fi access points and BLE devices announce themselves, and what a passive scan reveals.
- How a microcontroller is controlled over a serial (UART) link from the Flipper.
- How to read a command-line tool's help and tell passive commands from disruptive ones.

### How it works

An ESP32-C3 board runs GhostESP firmware (GPL-3.0). The Flipper's GPIO header connects to the ESP's UART at 3.3 V logic and 115200 baud, and the "Ghost ESP" Flipper app (or a serial console) sends text commands and shows the replies. The maintained fork is [jaylikesbunda/Ghost_ESP](https://github.com/jaylikesbunda/Ghost_ESP) with docs at [docs.ghostesp.net](https://docs.ghostesp.net); the original is reportedly archived, so verify current maintenance status. Command names vary by version: confirm with `help`.

### Do it safely (lab)

1. Use your own ESP32-C3 and an isolated router or hotspot you own, with no internet and no other clients.
2. Flash the firmware from the project's own pages and wire it as described in [apps/gpio/esp32c3-ghostesp/](../apps/gpio/esp32c3-ghostesp/README.md). Verify the pins on your board; never put 5 V on a GPIO pin.
3. Use only the passive commands in [commands/](../apps/gpio/esp32c3-ghostesp/commands/README.md): scan and list networks and BLE advertisements, then compare with your own devices.
4. Treat anything that connects to or records traffic as borderline: only on your own devices.

### Reach & possibilities

Radio scans reach beyond your room and show devices you do not own, so keep the work passive and the lab isolated. Scan results are observation only.

### Enhancements

- Parse the scan output into a table and track your own devices over time.
- Compare the list of nearby BLE devices before and after you power your own gadgets on and off.

### Defensive takeaways

- Wi-Fi and BLE announcements are public; do not put secrets in network or device names.
- Use WPA3 and protected management frames (802.11w), and monitor for rogue access points (WIDS).
- Limit BLE advertising and remove unused pairings.

### Boundaries

> **Boundaries**
> - Only your own ESP32-C3, devices and isolated network. Educational use only.
> - Passive scanning and listing only. Never run deauthentication, beacon spam, rogue-portal, credential-capture, BLE spam/spoof, HID injection or jamming functions against anything you do not own.
> - Jamming and deauthentication are illegal against others (for example US Communications Act Sec. 333, CFAA). See [ethics-and-legal.md](./ethics-and-legal.md#jamming-and-interference).
> - Do not capture traffic on networks you do not own.
