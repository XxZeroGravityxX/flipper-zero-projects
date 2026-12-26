# Animations: custom asset pack scaffold

A skeleton for a custom Flipper dolphin animation pack. It is purely cosmetic and affects only your own device.

Docs: [02 Firmware and UI](../../docs/02-firmware-and-ui.md) | [Ethics and legal](../../docs/ethics-and-legal.md) | [Project README](../../README.md)

## Files

- `sample_pack/meta.txt`: animation metadata (`Filetype: Flipper Animation`, 128x64, frame counts, order, frame rate, duration).
- `sample_pack/manifest.txt`: manifest entry that references the pack by name, with the level and mood range in which it plays.

## What you must supply

The frame images are NOT included, so the sample pack cannot be tested until you add frames. You need the files `frame_0.bm` to `frame_{N-1}.bm`, where N = Passive frames + Active frames from `meta.txt` (every index used in `Frames order` must exist).

How frames are made: draw 1-bit (black and white) 128x64 PNGs, then the firmware asset tooling compiles them into `.bm` files. Tooling details: check the current firmware docs (the `assets` scripts in the [official firmware repository](https://github.com/flipperdevices/flipperzero-firmware), or the tooling of the community firmware you use), since formats and tools can change.

## Install

Per the firmware source, official firmware reads external animations from `SD Card/dolphin/` through `dolphin/manifest.txt` (verify on your firmware).

1. Back up `SD Card/dolphin/` first: download it in the qFlipper File manager, or use Advanced controls > Backup.
2. Copy the folder `sample_pack/` (with `meta.txt` and all `frame_*.bm`) into `SD Card/dolphin/`.
3. Append only the entry block (the `Name` to `Weight` lines) of `sample_pack/manifest.txt` to the existing `SD Card/dolphin/manifest.txt`. Never add a second `Filetype` / `Version` header.
4. Restart the Flipper and wait on the desktop; the animation plays depending on level and mood.

Undo: if the desktop misbehaves, remove the appended entry and delete `SD Card/dolphin/sample_pack/` (or restore your backup). Firmware updates may overwrite `dolphin/` (unverified), so keep your copy in this repository.

Momentum asset packs use `SD Card/asset_packs/<Pack>/Anims` instead (fork-specific, verify in that firmware's documentation). Keep an official-firmware recovery path.

## Test it on your Flipper

- SD folder: `SD Card/dolphin/` (plus one manifest entry). The card is `/ext/` on the device.
- Where to look: the Flipper desktop (main screen), after a restart.
- Safety: back up `dolphin/` first; one manifest header only; frames are required.
- Full steps: [Testing on a real Flipper: Animations](../../docs/testing-on-device.md#animations).

## Boundaries

Cosmetic only. Do not impersonate devices or people, and do not use firmware options to bypass regional transmit limits.
