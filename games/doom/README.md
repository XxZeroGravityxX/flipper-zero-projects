# Doom on the Flipper Zero (community port guide)

This is a guide only. No code from the port is included in this repository.

## What it is

The community app usually listed as "Doom" or "Doom Flipper Zero edition" is a first-person shooter-style demo for the Flipper's 128x64 monochrome screen.

- Repository: <https://github.com/ahumeniy/doom-flipper-zero> (a fork of `p4nic4ttack/doom-flipper-zero`).
- Upstream engine: `doom-nano` by daveruiz, <https://github.com/daveruiz/doom-nano/>.
- Per the port's README, it is "not the actual Doom game but a port made from yet another Doom port to the Arduino Nano".

License: not verified here. Check the `LICENSE` file in the repository before you redistribute or modify it.

## Install options

1. App catalog: look for a listing in the Flipper app catalog or [Flipper Lab](https://lab.flipper.net). Whether it is listed there is not verified.
2. Build from source as an external app (`.fap`):
   - Install [ufbt](https://github.com/flipperdevices/flipperzero-ufbt) (`python -m pip install --user ufbt`).
   - Clone the repository, open the folder that contains `application.fam` and run `ufbt`. The `.fap` appears in `dist/`.
   - With the Flipper connected by USB, `ufbt launch` builds, uploads and starts it.
   - Alternative inside a firmware source tree: `./fbt fap_<appid>`. See [AppsOnSDCard.md](https://github.com/flipperdevices/flipperzero-firmware/blob/dev/documentation/AppsOnSDCard.md).
3. Custom firmware (for example Momentum or Unleashed) may ship it preinstalled. Not verified.

Use an SDK version that matches your firmware; the port may need adjustments for newer APIs.

## Controls

Controls are described in the port's own README (not verified here). Expect the D-pad for moving and turning and OK to shoot.

## Related in this repository

- [Reef Runner](../../apps/reef_runner/): an original raycaster written for this repository, with a different theme, assets and level.
- [Firmware and UI](../../docs/02-firmware-and-ui.md), section on retro games.
- [Ethics and legal](../../docs/ethics-and-legal.md).

Back to the [main README](../../README.md).
