# 02 Firmware and UI

Docs index: [README.md](./README.md) | Ethics and legal: [ethics-and-legal.md](./ethics-and-legal.md) | Lab setup: [lab-setup.md](./lab-setup.md)

Custom firmware and cosmetic customization, BLE advertising research in isolation, and retro games with the Video Game Module. Previous: [01-software-and-payloads.md](./01-software-and-payloads.md). Next: [03-hardware-and-gpio.md](./03-hardware-and-gpio.md).

Hands-on files: [apps/animations/](../apps/animations/).

## 1. Custom firmware and UI customization

### What it teaches

- How a device's firmware is organized, built and updated.
- The trade-offs of running community firmware.
- How assets such as animations and the device name are changed.

### How it works

Official firmware is [flipperzero-firmware](https://github.com/flipperdevices/flipperzero-firmware) (GPL-3.0). Community forks (Momentum, Unleashed, RogueMaster) add features and cosmetic options. Dolphin animations are asset packs on the SD card; the display name is a setting.

| Aspect | Official | Community forks |
|---|---|---|
| Support | Vendor supported | Community; not affiliated with Flipper Devices |
| Warranty | Normal | May be affected |
| Region transmit limits | Enforced | May be relaxed; legal responsibility is yours |
| Maintenance | Regular | Varies; verify before use |

The full firmware table is in [lab-setup.md](./lab-setup.md#firmware-options).

### Do it safely (lab)

1. Back up your SD card with qFlipper.
2. Start with official firmware and customize only cosmetics: an asset pack, an animation and a display name.
3. If you try a fork, read its release notes and source, and keep an official-firmware recovery path.

### Reach & possibilities

Cosmetic changes are fully benign and affect only your device. Region-related options affect what you may legally transmit, so leave restrictions in place unless you understand local law.

### Enhancements

- Design your own asset pack and animations.
- Build official firmware from source to learn the toolchain.
- Compare what different firmware does when a Sub-GHz region lock is present.

### Defensive takeaways

- Know the provenance of any firmware or app you flash.
- Verify checksums and sources; avoid unmaintained forks.

### Boundaries

> **Boundaries**
> - Do not use firmware options to bypass regional transmit restrictions in a way that breaks local law.
> - You are responsible for the warranty and legal effects of third-party firmware.
> - Cosmetic customization is fine, but do not impersonate devices or people.

## 2. BLE advertising research

### What it teaches

- How Bluetooth LE advertisements announce a device to nearby phones.
- How Apple Continuity proximity pairing, Google Fast Pair and Microsoft Swift Pair use advertisements to trigger pop-ups.
- Why large floods of advertisements are a denial-of-service problem.

### How it works

BLE devices broadcast small advertising packets. Some vendor-defined payloads cause a nearby phone or PC to show a pairing prompt. A Flipper app can send such advertisements, which lets you study what the OS shows and how it reacts.

### Do it safely (lab)

1. Put the Flipper and your own test phones inside a Faraday bag or RF-isolated room.
2. Send a single advertisement type at a time and observe the phone's response.
3. Capture what the phone displays and compare with and without OS updates.
4. Use a BLE scanner on a second device you own to see the raw advertisement.

### Reach & possibilities

BLE range is tens of meters in open air, which is why isolation is required. Understanding this reach helps you appreciate why public use would affect strangers.

### Enhancements

- Build a small scanner that logs advertisement types and rates.
- Write a detection rule that flags an abnormal advertisement rate.
- Test how different OS versions apply mitigations.

### Defensive takeaways

- Keep phone and PC operating systems patched, since vendors have added rate limiting and mitigations.
- Disable proximity-pairing features you do not use.
- Detect floods by monitoring the advertisement rate and number of unique addresses.

### Boundaries

> **Boundaries**
> - Only your own test phones, in an RF-isolated setup.
> - Never in public places or near strangers: a flood is a denial of service and may be illegal.
> - Do not run it to annoy, scare or distract anyone.

## 3. Retro games and the Video Game Module

### What it teaches

- How a constrained device handles graphics, input and timing.
- How an external module extends the Flipper: the official Video Game Module is powered by a Raspberry Pi RP2040. See the [announcement](https://www.raspberrypi.com/news/flippers-new-video-game-module-is-powered-by-raspberry-pi/) and the [module docs](https://docs.flipper.net/video-game-module).

### How it works

Retro games are installed as .fap apps, from the catalog or built yourself. A Doom port may be listed in the app catalog or Flipper Lab (verify; see [apps/games/doom](../apps/games/doom/README.md)). The Video Game Module adds video output, extra buttons or sensors and an RP2040 that you can program.

### Do it safely (lab)

1. Install a game from [Flipper Lab](https://lab.flipper.net) or the [app catalog](https://docs.flipper.net/apps).
2. Read the module documentation before connecting it.
3. Run the examples provided by the official docs.
4. Hands-on in this repository: a [guide to the community Doom port](../apps/games/doom/) and [apps/games/reef_runner/](../apps/games/reef_runner/), an original raycaster you can build with ufbt. Step-by-step on-device testing: [testing-on-device.md](./testing-on-device.md#reef-runner).

### Reach & possibilities

This is fully benign and good first project material. The module's inputs lead into [motion-controlled HID](./03-hardware-and-gpio.md#3-motion-controlled-hid).

### Enhancements

- Port or write a tiny game of your own.
- Use the module's sensors in a custom app.

### Defensive takeaways

- Treat apps as code: review source and permissions before installing.

### Boundaries

> **Boundaries**
> - Install apps only from sources you trust and have reviewed.
> - Do not use games or the module to distract or interfere in public settings.
