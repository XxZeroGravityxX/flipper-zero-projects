# App development: your first Flipper Zero app and scripts

How to write your own software for the Flipper Zero: a native app in C, or a script that needs no build step. The C example is in [apps/hello_world/](apps/hello_world/), and the JavaScript examples and PC helper are in [scripts/](scripts/). Everything here is a harmless "Hello, World!" you can build or run.

Docs: [Create an app](create-an-app.md) | [Run your own scripts](running-scripts.md) | [Ethics and legal](../../docs/ethics-and-legal.md) | [Project README](../../README.md)

## Which one do I need?

| I want to | Use | Files | Build step | Guide |
|---|---|---|---|---|
| Full hardware, UI and API access | C app (`.fap`) | [apps/hello_world/](apps/hello_world/) | Yes, on a PC with ufbt | [Create an app](create-an-app.md) |
| Try an idea quickly, on the Flipper itself | JavaScript (`.js`, mJS) | [scripts/device/](scripts/device/) | No | [Run your own scripts](running-scripts.md) |
| Upload and start a script from my PC | Python helper | [scripts/pc/run_js.py](scripts/pc/run_js.py) | No | [From the PC](running-scripts.md#run-a-script-from-the-pc) |
| Type text or shortcuts on a computer I own | Bad USB (`.txt`) | [payloads/badusb/](../../payloads/badusb/) | No | [Bad USB guide](../../payloads/badusb/README.md) |

**C apps** compile on a PC into `.fap` packages with ufbt and have full access to the Flipper hardware, UI and firmware APIs.

**Scripts** are JavaScript run by the Flipper's constrained mJS engine, with no build step, from Apps > Scripts. They are not Node.js or browser JavaScript. The serial module can read from and write to the host connection; other hardware and API access is limited by the exposed script modules.

New to all of this? Start with the JavaScript example, then build the C app.

## Quick start

**Script, no build tools.** Copy [scripts/device/hello_world.js](scripts/device/hello_world.js) to `SD Card/apps/Scripts/` with qFlipper. On the Flipper open Apps > Scripts and pick it.

**C app.** Connect the Flipper by USB, close qFlipper, then:

```
python -m pip install --user ufbt
python -m ufbt update --channel=release
cd apps/development/apps/hello_world
python -m ufbt launch
```

Use `py` instead of `python` on Windows if needed, and `python3` on macOS and Linux.

## Files and guides

| File | What it is |
|---|---|
| [create-an-app.md](create-an-app.md) | Requirements, required files, step-by-step build and install, code walkthrough, fixes for common errors. |
| [running-scripts.md](running-scripts.md) | Running scripts on the device, from the PC, and automating both. |
| [`apps/hello_world/application.fam`](apps/hello_world/application.fam) | App manifest: name, entry point, category, icon. |
| [`apps/hello_world/hello_world.c`](apps/hello_world/hello_world.c) | The app: draws text, counts OK presses, exits with Back. |
| [`apps/hello_world/hello_world.png`](apps/hello_world/hello_world.png) | Menu icon, 10x10 pixels, 1-bit. |
| `scripts/device/hello_world.js` | Script with text output and LED blinks. |
| `scripts/device/hello_gui.js` | Script with a real screen and a button. |
| `scripts/pc/run_js.py` | Uploads a `.js` file over USB, runs it and shows its output. |

## What has been tested

- `hello_world`: compiled with ufbt against release SDK 1.5.1 (API 88.2), without warnings, and passes the ufbt format check.
- JavaScript files: run on a PC with the JavaScript engine from the official firmware and stand-ins for the Flipper modules.
- `run_js.py`: run against a simulated Flipper command line, including error and Ctrl+C cases.
- Nothing here has been run on a real Flipper yet. See the [device-verify checklist](../../docs/testing-on-device.md#step-4-device-verify-checklist).

## Boundaries

Write software for your own devices. Apps and scripts that transmit, emulate or type into a computer follow the same rules as the rest of this repository: own equipment, controlled environment. See [Ethics and legal](../../docs/ethics-and-legal.md).
