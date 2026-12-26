# Infrared: your own remotes

A template and notes for capturing and organizing IR signals from devices you own.

Docs: [01 Software and payloads](../../docs/01-software-and-payloads.md#4-infrared-decoding-and-universal-remote) | [Ethics and legal](../../docs/ethics-and-legal.md) | [Project README](../../README.md)

## Concepts

IR remotes modulate a carrier (typically about 38 kHz) with pulse timings. Common protocol families are NEC, RC-5 and Sony SIRC (12, 15 or 20 bit). A "parsed" signal stores protocol, address and command; a "raw" one stores timings. A universal remote is just a library of such codes.

## Files

- `templates/example-remote.ir`: a well-formed `.ir` file with two placeholder NEC buttons (`Power`, `Vol_up`). Values are placeholders (NEC, address 00), but they may still trigger some real devices, so aim only at your own device. Prefer Learn New Remote and capture your own to replace them.

## Capture and build a remote

1. On the Flipper open Infrared > Learn New Remote and point your own remote at the front.
2. Press each button, name it, and save the remote.
3. Build a universal remote for your own devices from your captures, or from the official [IRDB](https://github.com/flipperdevices/IRDB).

## Test it on your Flipper

- SD folder: `SD Card/infrared/` (the card is `/ext/` on the device).
- Menu path: Infrared > Saved Remotes, or Infrared > Learn New Remote.
- Safety: own remote and own device only; prefer Learn New Remote over the template.
- Full steps: [Testing on a real Flipper: Infrared](../../docs/testing-on-device.md#infrared).

## Etiquette and legality

Operate only your own devices or devices in your own space. Do not switch off or change other people's displays in shops, bars, classrooms or offices, even though it is technically easy. Follow local rules in shared spaces.

## Defensive takeaways

- IR has no authentication; it relies on physical access and line of sight.
- In shared spaces, use devices with IR lockout or covered sensors where it matters.
