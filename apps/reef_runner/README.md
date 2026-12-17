# Reef Runner

An original first-person maze game for the Flipper Zero. Swim through a coral maze, collect every pearl and zap drifting jellyfish with a bubble shot. All graphics are drawn with canvas primitives; nothing is borrowed from other games.

## Controls

| Key | Action |
|---|---|
| Up / Down | Move forward / backward |
| Left / Right | Turn |
| OK | Bubble shot (restart on the end screen) |
| Back | Exit |

Goal: collect all pearls. Jellyfish drift toward you; three stings end the run. Pearl = 10 points, jellyfish zap = 5.

## How the raycaster works

1. The level is a small grid (`level_map` in `reef_runner.c`).
2. For each 2-pixel screen column (64 rays) a ray leaves the player. A DDA (digital differential analyzer) steps from grid line to grid line until it enters a wall cell.
3. The perpendicular distance to that wall (not the straight-line distance, which would bend walls) gives the wall height: `height = screen_height / distance`.
4. The display is 1-bit, so distance shading uses dithering: solid near, checkerboard, sparse dots, then outline only.
5. Wall distances are stored per column (a depth buffer). Pearls and jellyfish are projected into screen space, sorted far to near and hidden when a wall is closer.

## Build and run

1. Check your firmware version (qFlipper Device information, or Flipper Settings > About) and pick the matching SDK. Official release firmware: `python -m ufbt update --channel=release`. Momentum or Unleashed: use that fork's SDK (see its docs).
2. Install [ufbt](https://github.com/flipperdevices/flipperzero-ufbt) and build in this folder. Use `python -m ufbt`, because a `--user` install is often not on PATH on Windows (`py -m ufbt` also works):

```
python -m pip install --user ufbt
python -m ufbt update --channel=release
python -m ufbt
```

The result is `dist/reef_runner.fap`. `dist/` is gitignored, so you build it yourself. Install it either way:

- With the Flipper connected by USB and qFlipper closed: `python -m ufbt launch`.
- Or copy `dist/reef_runner.fap` to `SD Card/apps/Games/`. Start it from Apps > Games > Reef Runner.

If the app will not start or reports an "API mismatch", rebuild against the SDK that matches your firmware. It was compile-checked only, not run on a device.

## Test it on your Flipper

- SD folder: `SD Card/apps/Games/` (the card is `/ext/` on the device).
- Menu path: Apps > Games > Reef Runner.
- Expect a HUD with pearls, score and health; `Reef cleared!` on a win, `Stung out!` on a loss.
- Full steps: [Testing on a real Flipper: Reef Runner](../../docs/testing-on-device.md#reef-runner).

## Ideas for enhancements

- More levels, or random maze generation.
- Textured-looking walls using different dither patterns per wall type.
- Sound and vibration through the notification service.
- Timer and best-score saving to the SD card.
- Sprites that are partially occluded per column instead of per center.

See also the community [Doom port guide](../../games/doom/) and [Firmware and UI](../../docs/02-firmware-and-ui.md). Back to the [main README](../../README.md).
