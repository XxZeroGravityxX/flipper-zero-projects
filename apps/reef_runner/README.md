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

Install [ufbt](https://github.com/flipperdevices/flipperzero-ufbt) (`python -m pip install --user ufbt`), then in this folder:

```
ufbt
```

The result is `dist/reef_runner.fap`. With a Flipper connected by USB you can run `ufbt launch` yourself. It was compile-checked only, not run on a device.

## Ideas for enhancements

- More levels, or random maze generation.
- Textured-looking walls using different dither patterns per wall type.
- Sound and vibration through the notification service.
- Timer and best-score saving to the SD card.
- Sprites that are partially occluded per column instead of per center.

See also the community [Doom port guide](../../games/doom/) and [Firmware and UI](../../docs/02-firmware-and-ui.md). Back to the [main README](../../README.md).
