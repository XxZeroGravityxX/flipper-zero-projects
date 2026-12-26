# Run your own scripts

[Back to App development](README.md) | [Create an app](create-an-app.md)

A script is a text file that the Flipper runs directly. You edit it, copy it and start it. Nothing is compiled.

## What the Flipper can and cannot run

| Script type | Runs on the Flipper? | Folder on the SD card | Start it from |
|---|---|---|---|
| JavaScript (`.js`) | Yes, built in | `apps/Scripts/` | Apps > Scripts |
| Bad USB, DuckyScript (`.txt`) | Yes. It types on the connected computer | `badusb/` | Bad USB |
| Python, Bash, PowerShell | No. They run on your PC and control the Flipper over USB | None | Your PC |

## What you need

- A microSD card in the Flipper and current firmware. JavaScript modules are stored on the SD card, so update with qFlipper if they are missing.
- To copy files: [qFlipper](https://flipper.net/) or a card reader.
- To run from the PC: a USB data cable, and Python 3 with `pyserial` for the helper in this folder.

## Run a script on the device

1. Copy [scripts/device/hello_world.js](scripts/device/hello_world.js) to `SD Card/apps/Scripts/`.
2. On the Flipper open Apps > Scripts.
3. Pick `hello_world.js` and press OK.

**Expected result.** The screen shows the greeting, your Flipper's name and the battery level. The LED blinks green three times, then the success signal plays. Press Back to leave.

Then try [scripts/device/hello_gui.js](scripts/device/hello_gui.js). It shows a dialog; OK blinks the LED and Back exits.

## Run a script from the PC

Close qFlipper first. Only one program can use the USB connection. Leave any app that is open on the Flipper.

### Option A: the helper in this folder

```
cd apps/development/scripts/pc
python -m pip install --user pyserial
python run_js.py ../device/hello_world.js
```

It finds the Flipper, uploads the file to `/ext/apps/Scripts/`, runs it and shows its output. Press Ctrl+C to stop the script.

- A file with the same name on the Flipper is overwritten.
- `--no-run` only uploads.
- `--port COM5` or `--port /dev/ttyACM0` chooses the port yourself.
- It exits with 0 on success and 1 on an error, so you can use it in your own automation.

### Option B: the Flipper command line

Open it with any of these:

- `python -m ufbt cli`, if you have ufbt. Leave with Ctrl+].
- [Flipper Lab](https://lab.flipper.net) in a browser that supports Web Serial, such as Chrome or Edge.
- A serial terminal such as PuTTY, on the Flipper's port.

| Command | What it does |
|---|---|
| `help` | Lists the commands |
| `js /ext/apps/Scripts/hello_world.js` | Runs a script. Ctrl+C stops it |
| `storage list /ext/apps/Scripts` | Lists your scripts |
| `loader open /ext/apps/Examples/hello_world.fap` | Starts an installed app |
| `loader info` | Shows which app is running |
| `log info` | Shows log messages. Ctrl+C stops it |

`/ext` is the SD card. Do not put quotes around the path in the `js` command. With this method `print()` writes to the PC, not to the Flipper's screen.

### Option C: the official JavaScript SDK

Best for longer scripts. You write TypeScript with code completion. It needs [Node.js](https://nodejs.org/).

```
npx @flipperdevices/create-fz-app@latest
cd my-flip-app
npm start
```

`npm start` builds, uploads and runs the script. Run it again after each change.

## Writing JavaScript for the Flipper

The Flipper uses mJS, a small subset of JavaScript.

| Works | Does not work |
|---|---|
| `let`, functions, `if`, `for`, `while`, objects, arrays | Arrow functions, classes, template strings, `for...of` |
| `===` and `!==` | `==` and `!=` |
| Global variables inside functions | Closures: a function cannot see the variables of a function around it |
| `print()`, `delay(ms)`, `require("module")` | `try`/`catch`, npm packages, browser or Node.js functions |

Common modules, loaded with `require()`:

| Module | Use |
|---|---|
| `notification` | LED, sound and vibration signals |
| `gui`, `gui/dialog`, `gui/submenu`, `gui/text_input` | Screens. Load `event_loop` first, then `gui`, then the view |
| `event_loop` | Timers, and reactions to buttons and pins |
| `storage` | Read and write files on the SD card |
| `gpio`, `serial` | Header pins and UART. Use 3.3 V logic only |
| `flipper` | Device name, model and battery level |

Module reference: [JavaScript documentation](https://developer.flipper.net/flipperzero/doxygen/js.html) and [official example scripts](https://github.com/flipperdevices/flipperzero-firmware/tree/dev/applications/system/js_app/examples/apps/Scripts).

## If something goes wrong

| What you see | Cause | Fix |
|---|---|---|
| The script is not in the list | Wrong folder or extension | Use `SD Card/apps/Scripts/` and `.js` |
| "Found 0 Flippers" | Not connected, or the cable only charges | Check the cable, or pass `--port` |
| Access denied, or the port is busy | qFlipper or a terminal has the port | Close it |
| "cannot be run while an application is open" | An app is open on the Flipper | Press Back until you see the desktop |
| "parse error" | JavaScript that mJS does not support | Compare with the table above |
| A module cannot be loaded | Files missing on the SD card, or old firmware | Update the firmware with qFlipper |

## Boundaries

Read a script before you run it, above all one from the internet. Run Bad USB scripts only on computers you own. See [Ethics and legal](../../docs/ethics-and-legal.md).
