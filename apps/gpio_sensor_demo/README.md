# GPIO Sensor Demo

A minimal Flipper app that reads one GPIO header pin as a digital input and shows its level and a rising-edge pulse count. It is a benign starting point for sensor projects such as a Geiger-module pulse counter or a bat detector with a digital output. See [03 Hardware and GPIO](../../docs/03-hardware-and-gpio.md#2-gpio-sensors-bat-detector-and-geiger-counter) for the concepts.

Docs: [Hardware and GPIO guide](../../docs/03-hardware-and-gpio.md) | [Ethics and legal](../../docs/ethics-and-legal.md) | [Project README](../../README.md)

## What it does

- Configures pin C3 (header pin 7) as an input with a pull-down.
- Polls it about every millisecond, shows HIGH or LOW and counts rising edges.
- OK resets the counter, Back exits.

Polling is fine for a demo and slow pulses. For fast or precise counting, switch to a GPIO interrupt (`furi_hal_gpio_add_int_callback`).

## Wiring notes

- The GPIO is 3.3 V logic. Never connect more than 3.3 V to a pin; use a level shifter or divider for 5 V modules.
- Connect the sensor ground to a Flipper GND pin and the sensor output to pin C3. Power the module from a suitable supply (check its voltage and current needs).
- Prototype on a breadboard with your own parts. For radiation, natural background is enough for learning.

## Build

This code is compile-checked with ufbt against release SDK 1.5.1 (API 88.2); not yet tested on hardware. SDK APIs may differ between versions. You need [ufbt](https://github.com/flipperdevices/flipperzero-ufbt), the micro Flipper build tool, matching your firmware.

```
python3 -m pip install --upgrade ufbt
cd apps/gpio_sensor_demo
ufbt            # builds the .fap into dist/
ufbt launch     # builds, uploads and runs it on a connected Flipper
```

Copy the resulting `.fap` to `apps/GPIO/` on the SD card if you install it by hand. Official docs: [docs.flipper.net/zero](https://docs.flipper.net/zero) and the [firmware repository](https://github.com/flipperdevices/flipperzero-firmware).

## Boundaries

- Use your own parts on your own bench.
- Do not record people or private conversations with a microphone.
- Handle radioactive sources only if licensed and safe.
