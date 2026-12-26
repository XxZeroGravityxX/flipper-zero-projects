# Sub-GHz: capture from your own remote

An annotated template and notes for studying signals from remotes you own.

Docs: [01 Software and payloads](../../docs/01-software-and-payloads.md#3-sub-ghz-capture-and-replay) | [Ethics and legal](../../docs/ethics-and-legal.md) | [Project README](../../README.md)

## Concepts

- **OOK/ASK**: the remote encodes bits by switching a carrier (commonly 315, 433 or 868 MHz) on and off.
- **Fixed code**: the same code on every press, so a recording works again. Legacy and weak.
- **Rolling code** (for example KeeLoq): the code changes every press, so naive replay fails. More resistant, not unbreakable.

## Files

- `templates/example-fixed-code.sub`: a well-formed `.sub` file with placeholder RAW timings. It is a template only. It contains placeholder data, not a real captured code; still, never transmit templates. Real files must come from YOUR OWN devices.

## Capture from your own remote

1. Check local law and your firmware's region settings before any transmission.
2. Open Sub-GHz > Read (decoded) or Read RAW, set the remote's frequency, and press your own remote's button near the Flipper.
3. Save the capture, inspect the waveform and decoded protocol.
4. Replay only to your own receiver, in a controlled space, only where transmitting is permitted.

When you edit a capture by hand, keep the comment lines (starting with `#`) above `RAW_Data`; they document where the data came from and what it is.

## Test it on your Flipper

- SD folder: your captures are saved in `SD Card/subghz/`; the template is reference only.
- Menu path: Sub-GHz > Read / Read RAW, then Sub-GHz > Saved.
- Safety: practice receive-only first; transmit only your own capture to your own receiver; never Send the template.
- Full steps: [Testing on a real Flipper: Sub-GHz](../../docs/testing-on-device.md#sub-ghz).

## Legality

Sub-GHz transmit rules vary by region (allowed frequencies, power, duty cycle). Intentional interference or jamming is illegal. Leave region restrictions in place unless you understand local law.

## Boundaries

- Own gear only. No vehicles, gates, garages, doorbells or alarms belonging to others.
- Transmit only where permitted, short and low power.
- Never share captures of other people's devices.

## Defensive takeaways

- Prefer rolling-code or cryptographic challenge-response systems.
- Replace legacy fixed-code remotes and keep receivers updated.
- Use multi-factor entry where possible.
