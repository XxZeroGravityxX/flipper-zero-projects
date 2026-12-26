# 01 Software and Payloads

Docs index: [README.md](./README.md) | Ethics and legal: [ethics-and-legal.md](./ethics-and-legal.md) | Lab setup: [lab-setup.md](./lab-setup.md)

Four protocol labs: USB-HID (BadUSB), NFC/NDEF, Sub-GHz and infrared. Each is own-equipment-only, run in a controlled environment, and aimed at understanding the protocol and learning to defend against its abuse. Matching defenses are summarized in [defensive-takeaways.md](./defensive-takeaways.md).

Hands-on files: [apps/payloads/badusb/](../apps/payloads/badusb/), [apps/nfc/](../apps/nfc/), [apps/subghz/](../apps/subghz/), [apps/infrared/](../apps/infrared/).

## 1. BadUSB / HID injection lab

### What it teaches

- That a USB keyboard is trusted by default: the operating system accepts keystrokes from any device that identifies as a keyboard.
- How a script of keystrokes and delays becomes behavior on a computer.
- Why device-control policy and behavioral detection matter.

### How it works

The Flipper presents itself to a host as a USB Human Interface Device (a keyboard). A payload file in the `badusb` folder lists keystrokes and delays in a Ducky-script style format. The host cannot tell the difference between this and a person typing.

### Do it safely (lab)

1. Use a test computer you own, ideally a VM or spare laptop with nothing important on it.
2. Use the benign payload [`apps/payloads/badusb/benign-awareness-demo.txt`](../apps/payloads/badusb/benign-awareness-demo.txt): it waits a moment, opens a text editor and types a short message.
3. Before running, set the Bad USB layout on the Flipper (left button = Layout, default US English) to match the test computer's keyboard layout, or switch the computer to US temporarily. A mismatch garbles the typed characters. Then run it from the Flipper's BadUSB app, watch the result and note how quickly it happened. Step-by-step: [testing-on-device.md](./testing-on-device.md#badusb-demo).
4. Repeat with your OS device-control or Group Policy rule enabled and observe the difference.

### Reach & possibilities

Any machine that accepts a USB keyboard receives the same input. That is exactly why the demonstration is limited to one test computer you control.

### Enhancements

- Per-OS payload variants for your own test machines (Windows, macOS, Linux).
- Logging when the keyboard device appeared, to practice detection.
- Layout handling for different keyboard languages.

### Defensive takeaways

- USB/HID device-control policy (allow-list known devices).
- OS Group Policy or equivalent that restricts new input devices.
- EDR behavioral detection of unusual command launches right after a device appears.
- Lock the screen when leaving a machine unattended.

### Boundaries

> **Boundaries**
> - Never run a payload on a machine you do not own or control.
> - No shared, work, school or public computers without written permission.
> - Do not craft payloads that steal data, install software or hide from the owner.
> - Unauthorized access may be a crime (CFAA, UK Computer Misuse Act 1990 and equivalents).

## 2. NFC / NDEF tag emulation

### What it teaches

- How NFC tags store NDEF records (URLs, text, contact data).
- How a phone reacts to a tag with no confirmation from the tag owner.
- Why tapping unknown tags is a risk.

### How it works

Phones read NDEF records from NFC tags. A Flipper can emulate a tag whose record points to a URL. When a phone taps it, the phone offers to open the link.

### Do it safely (lab)

1. Create an NDEF URL tag that points to your own benign page (for example a page that says "this was a test tag"). Stock firmware has no on-device NDEF editor, so use [`apps/nfc/make_ndef_url.py`](../apps/nfc/make_ndef_url.py) to generate the `.nfc` file, then copy it to `SD Card/nfc/`. Example: `python -I apps/nfc/make_ndef_url.py "https://your-own-page.example/test"`.
2. Open NFC > Saved > your file > Emulate and tap it with your own test phone. Step-by-step: [testing-on-device.md](./testing-on-device.md#nfc-own-page-and-rickroll).
3. Observe what the phone asks you before opening the link and where the link goes.
4. Try reading an unknown tag you own, inspecting its record without opening the link.

### Reach & possibilities

NFC range is a few centimeters, so the exposure is limited to deliberate taps. The learning point is the trust a user gives to a tag's content.

### Enhancements

- Compare how Android and iOS present the confirmation prompt.
- Add multiple record types (text, phone number) and observe differences.
- Write a short note describing how to inspect a tag safely.

### Defensive takeaways

- Do not tap unknown NFC tags or stickers.
- Inspect a tag with an NFC reader app that shows the record before opening it.
- Review the URL in the prompt, and keep the OS updated.

### Boundaries

> **Boundaries**
> - Only your own tag emulation, your own page and your own phone. The Rickroll example tag goes only to your own phone, or a friend's who agreed to the joke.
> - No deceptive pages, fake "your phone is hacked" screens or anything meant to alarm or phish others.
> - Do not place or leave tags in public or on other people's property.

## 3. Sub-GHz capture and replay

### What it teaches

- OOK/ASK modulation: how a remote encodes bits by switching a carrier on and off.
- The difference between fixed-code and rolling-code remotes (for example KeeLoq).
- Why fixed-code systems are weak and why "more resistant" is not "secure".

### How it works

A remote transmits a short burst on a frequency such as 315, 433 or 868 MHz. The Flipper's Sub-GHz app can record the burst as raw samples or as a decoded protocol and replay it. A fixed-code remote sends the same code every press, so a recording works again. A rolling-code remote changes the code each press, so naive replay fails. Documented weaknesses, such as RollJam-style capture-and-replay, show rolling codes are more resistant but not unbreakable. See [Rolling code](https://en.wikipedia.org/wiki/Rolling_code).

### Do it safely (lab)

1. Confirm local law and your firmware's region settings allow transmission on your remote's frequency.
2. Use only a remote and receiver you own, such as a garage remote or doorbell you bought.
3. Place the Flipper and the receiver in a controlled space and capture a button press.
4. View the waveform and the decoded protocol, then replay it to your own receiver.
5. Compare a fixed-code remote with a rolling-code remote to see replay succeed and fail.

### Reach & possibilities

Range depends on power, antenna and environment, which is why transmission is kept short, low power and isolated. Automotive RF security is studied here at a conceptual and reading level only. Test your own hardware, never vehicles you do not own.

### Enhancements

- Analyze a captured signal in a spectrum or signal-analysis tool.
- Document pulse timings and bit patterns of your own remote.
- Read published research on rolling-code weaknesses and summarize it.

### Defensive takeaways

- Prefer modern rolling-code or cryptographic challenge-response systems.
- Keep receivers updated and use multi-factor entry (for example a secondary button or key presence).
- Treat fixed-code remotes as legacy and replace them when feasible.

### Boundaries

> **Boundaries**
> - Capture and replay only signals from gear you own.
> - Do not target vehicles, gates, garages, doorbells or alarms of others.
> - Transmit only where permitted by local law, on permitted frequencies and power.
> - Never cause interference or jam communications.

## 4. Infrared decoding and universal remote

### What it teaches

- How IR remotes modulate a carrier (commonly around 38 kHz) to send commands.
- Protocol families: NEC, RC-5 (and RC-5x), Sony SIRC (12, 15 or 20-bit), JVC, RC6, Samsung and others. See the [kernel RC protocols list](https://kernel.org/doc/html/latest/userspace-api/media/rc/rc-protos.html).
- How a universal remote is just a library of known codes.

### How it works

The Flipper's IR receiver measures pulse timings and the Infrared app decodes known protocols or stores raw timings. The official [IRDB](https://github.com/flipperdevices/IRDB) provides device catalogs, and a community fork such as [Flipper-IRDB](https://github.com/Lucaslhm/Flipper-IRDB) exists (verify currency).

### Do it safely (lab)

1. Point one of your own remotes at the Flipper and record each button.
2. Note which protocol and address/command values it reports.
3. Build a universal remote for your own devices from your recordings or from IRDB entries.
4. A "power-off sweep" that tries many codes is only for devices you own or your own space.

### Reach & possibilities

IR is line of sight and short range. Characterizing your own emitter against your own device is covered in [03-hardware-and-gpio.md](./03-hardware-and-gpio.md#4-ir-emitter-and-optics-characterization).

### Enhancements

- Compare timings across protocol families in a table.
- Build a custom remote layout for your home equipment.
- Contribute a verified, own-device remote file to a community database.

### Defensive takeaways

- IR control has no authentication, so it relies on physical access and line of sight.
- In shared spaces, use devices with IR lockout or covered sensors where it matters.

### Boundaries

> **Boundaries**
> - Operate only your own devices, or devices in your own space.
> - Do not turn off or change other people's displays in public places such as shops, bars, classrooms or offices.
> - Respect etiquette and local rules in shared spaces.

Next: [02-firmware-and-ui.md](./02-firmware-and-ui.md).
