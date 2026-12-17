# Animations: custom asset pack scaffold

A skeleton for a custom Flipper dolphin animation pack. It is purely cosmetic and affects only your own device.

Docs: [02 Firmware and UI](../docs/02-firmware-and-ui.md) | [Ethics and legal](../docs/ethics-and-legal.md) | [Project README](../README.md)

## Files

- `sample_pack/meta.txt`: animation metadata (`Filetype: Flipper Animation`, 128x64, frame counts, order, frame rate, duration).
- `sample_pack/manifest.txt`: manifest entry that references the pack by name, with the level and mood range in which it plays.

## What you must supply

The frame images are NOT included. Each animation needs 1-bit, 128x64 bitmap files named `frame_0.bm`, `frame_1.bm`, and so on, matching the `Passive frames` count and `Frames order` in `meta.txt`. Create them from black-and-white 128x64 PNGs with the conversion tooling documented in the [official firmware repository](https://github.com/flipperdevices/flipperzero-firmware) (its `assets` scripts) or the tooling of the community firmware you use. Check the current docs, since the format details and tools can change.

## Install

1. Back up your SD card with qFlipper.
2. Place the finished folder (`meta.txt` plus all `frame_*.bm`) under `dolphin/<pack_name>/` on the SD card, using the same name you put in the manifest.
3. Add the manifest entry to `dolphin/manifest.txt` (Momentum and other custom firmware also offer an asset-pack system under `asset_packs/`; follow that firmware's documentation). Official firmware may not load external animation packs, so test with a fork you have reviewed and keep an official-firmware recovery path.

## Boundaries

Cosmetic only. Do not impersonate devices or people, and do not use firmware options to bypass regional transmit limits.
