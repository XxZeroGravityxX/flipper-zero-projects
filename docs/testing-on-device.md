# Testing on a real Flipper Zero

Docs index: [README.md](./README.md) | Ethics and legal: [ethics-and-legal.md](./ethics-and-legal.md) | Lab setup: [lab-setup.md](./lab-setup.md) | Project overview: [../README.md](../README.md)

A step-by-step guide to try every project in this repository on a real Flipper Zero, safely. Follow the steps in order. Each project section ends with an expected result and a way to stop or undo.

You need: a Flipper Zero with a microSD card, a USB cable, a PC, and your own test devices (a phone, a spare PC or VM, your own remotes).

> **Not yet proven on hardware.** The apps compile, but the files in this repository have not all been run on a real device. Section [Step 4](#step-4-device-verify-checklist) lists what is still unverified. If something does not work, note what you saw and compare it with the troubleshooting table in [Step 3](#step-3-troubleshooting).

## Step 0: Before you start

1. Use only your own equipment. Read [ethics-and-legal.md](./ethics-and-legal.md) first.
2. Check your firmware version. In qFlipper open the Device information panel, or on the Flipper open Settings > About. Write the version down. You need it to build apps.
3. Back up the SD card.
   - In qFlipper open Advanced controls and choose Backup. Or:
   - Power off the Flipper, take out the microSD card and copy the whole card to your PC with a card reader.
4. Have your own test devices ready: a phone (NFC on), a spare PC or VM, your own remotes and receivers.
5. Keep the battery charged and your notes open. Write down what you do and what you see.

> **Safety check.** Do I own every device I will point the Flipper at? Is the SD card backed up? If either answer is no, stop.

## Step 1: Getting files onto the Flipper

On the Flipper the SD card is called `SD Card` in menus and docs. Its path on the device is `/ext/`. So `SD Card/badusb/` and `/ext/badusb/` are the same folder.

### 1a. qFlipper (USB)

1. Connect the Flipper to your PC with the USB cable. The SD card must be inserted.
2. Open qFlipper and wait until it shows your Flipper.
3. Open the File manager tab and go into the folder you need (for example `badusb`).
4. Drag the file into the window, or right-click and choose Upload here.
5. A file with the same name is overwritten without warning. Rename or back up first if unsure.

### 1b. microSD card reader

1. Power off the Flipper.
2. Take out the microSD card and put it in your card reader.
3. Copy the files into the folder (create it if it is missing).
4. Put the card back and power on.

### 1c. Flipper mobile app or Flipper Lab (catalog apps)

Catalog apps (for example a Doom port, if it is listed) are installed with the Flipper mobile app or at [Flipper Lab](https://lab.flipper.net). qFlipper has no app catalog.

### Where each file goes

| Repo file | SD card folder | Flipper menu |
|---|---|---|
| `apps/payloads/badusb/benign-awareness-demo.txt` | `SD Card/badusb/` | Bad USB |
| `apps/nfc/*.nfc` | `SD Card/nfc/` | NFC > Saved |
| `apps/subghz/templates/*.sub` | Reference only. Your own captures live in `SD Card/subghz/` | Sub-GHz > Saved |
| `apps/infrared/templates/*.ir` | `SD Card/infrared/` | Infrared > Saved Remotes |
| `apps/animations/sample_pack/` | `SD Card/dolphin/` (plus one manifest entry) | Shown on the desktop (main screen) |
| built `gpio_sensor_demo.fap` | `SD Card/apps/GPIO/` | Apps > GPIO |
| built `hello_world.fap` | `SD Card/apps/Examples/` | Apps > Examples |
| `apps/development/scripts/device/*.js` | `SD Card/apps/Scripts/` | Apps > Scripts |
| built `reef_runner.fap` | `SD Card/apps/Games/` | Apps > Games |
| `apps/gpio/esp32c3-ghostesp/commands/*` | Not copied: reference notes to read while typing commands | Apps > GPIO > Ghost ESP (catalog app) |

### Build the apps with ufbt

Only needed for the apps (`hello_world`, `gpio_sensor_demo`, `reef_runner`, Doom). The built `.fap` files are not stored in the repository (`dist/` is ignored), so you build them yourself.

1. Install Python 3 on your PC.
2. Install ufbt: `python -m pip install --user ufbt`. Use `python -m ufbt` (not just `ufbt`) because a `--user` install is often not on your PATH on Windows. `py -m ufbt` also works on Windows. On macOS and Linux use `python3`.
3. Pick the SDK that matches your firmware (the version you wrote down in Step 0).
   - Official release firmware: `python -m ufbt update --channel=release`
   - Momentum or Unleashed: use that fork's SDK. See the fork's own documentation.
4. Go into the app folder and run `python -m ufbt`. The result is `dist/<app>.fap`.
5. Install it in one of two ways:
   - With the Flipper connected and qFlipper closed: `python -m ufbt launch`. It uploads and runs the app.
   - Or copy `dist/<app>.fap` to the folder in the table above (see 1a or 1b).

If the app will not start and you see an "API mismatch" style message, the app was built for a different firmware. Rebuild it against the matching SDK (step 3 above).

## Step 2: Test each project

### BadUSB demo

Files: [apps/payloads/badusb/](../apps/payloads/badusb/)

**Prerequisites**
- A computer you own, ideally a VM or spare PC with nothing important open.
- A USB cable that carries data (not charge-only).

**Steps**
1. Copy `benign-awareness-demo.txt` to `SD Card/badusb/` (see Step 1).
2. Close qFlipper. It can keep the USB connection busy.
3. Set the keyboard layout. On the Flipper open Bad USB, pick the file and press the Left button (Layout). The default is US English. Choose the layout that matches the test computer's keyboard, or switch the test computer to a US layout for now. With the wrong layout the typed text comes out garbled.
4. Connect the Flipper to the test computer with the USB cable.
5. On the Flipper: Main Menu > Bad USB > `benign-awareness-demo.txt`.
6. Make sure it is in USB mode. The Right button toggles USB and BLE.
7. Press OK to run.

**Firmware note.** Button labels and menus differ between firmware versions. On newer firmware, Layout and the USB/BLE connection setting may sit under a Config menu; follow what your screen shows.

**Platform notes**
- Windows: the script uses `GUI r` to open Run, then opens Notepad.
- macOS: a Keyboard Setup Assistant window may appear the first time. Close it.
- Linux: `GUI r` may not open a run dialog on your desktop. Adapt the launcher key in the script (the comments in the file explain how).

**Expected result.** Notepad opens and the awareness message is typed.

**Safety check.** Test machine is yours. Nothing important is open or unsaved on it.

**Stop / undo.** Unplug the USB cable. Close Notepad without saving.

**Bluetooth (BLE) mode, optional.** Turn Bluetooth on in Settings > Bluetooth. Pair the device named "BadUSB" from the PC. When you are done, on the Flipper use Config > Remove Pairing and also unpair it on the PC.

**Troubleshooting.** Garbled characters: wrong layout (step 3). Nothing happens: qFlipper is open, the cable is charge-only, or the Flipper is in BLE mode.

### NFC: own page and Rickroll

Files: [apps/nfc/](../apps/nfc/)

**Prerequisites**
- Your own phone with NFC turned on and the screen unlocked.
- Optional: a reader app such as NXP TagInfo to inspect the tag first.

**Steps**
1. Copy `own-page-ndef.nfc` (placeholder page `https://example.com/my-own-page`) or `rickroll.nfc` to `SD Card/nfc/`.
2. To make a file for your own page, run the generator from the repository root. On macOS and Linux use `python3`, on Windows `python` or `py`:
   ```
   python -I apps/nfc/make_ndef_url.py "https://your-own-page.example/test"
   ```
   The default output is `apps/nfc/own-page-ndef.nfc`. To pick the file name add it as a second argument.
3. On the Flipper open NFC > Saved > your file > Emulate.
4. Hold the phone's NFC area flat against the back of the Flipper. Keep it still for a few seconds.
5. Press Back on the Flipper to stop emulating.

**Landing-page variant (`rickroll-landing.nfc`).**
1. Enable GitHub Pages first (see [apps/nfc/README.md](../apps/nfc/README.md#rickroll-landing-page-github-pages)): Settings > Pages > Deploy from a branch > `main` > `/ (root)`.
2. Open `https://xxzerogravityxx.github.io/flipper-zero-projects/apps/nfc/landing/` in a browser to confirm it loads.
3. Generate `rickroll-landing.nfc` locally with `apps/nfc/make_ndef_url.py`, then copy the generated file to `SD Card/nfc/`.
4. On the Flipper open NFC > Saved > rickroll-landing > Emulate, and tap your phone.

Expected: the phone offers or opens the github.io page, which shows an animated dolphin and the message. The page tries to play the cover automatically. Most phones block sound until you touch the page, so the first tap or scroll starts it; the Stop button turns it off. The mp3 (about 2.7 MB) now loads when the page opens. It plays the included 8-bit cover (Chips 'N Cellos, CC BY-NC-SA 3.0, credited under the button) and falls back to the original tune, with the status "Playing the original tune (no cover added yet)", only if `tune.mp3` fails to load (sound needs a tap and the phone not on silent; the iPhone ring/silent switch mutes Web Audio). The real video is further down and may show an ad first.

To replace the tune, see [apps/nfc/README.md](../apps/nfc/README.md#add-your-own-rickroll-cover-optional); the credit line is already visible, so edit it.

**Expected result.** Android may open the link directly. iOS shows a notification banner you tap to open the link. The link is the URL you put in the file.

**Safety check.** Rickroll: emulate only toward your own phone, or a friend's who has agreed to the joke. Do not leave tags in public.

**Stop / undo.** Press Back on the Flipper. Delete the saved file from NFC > Saved if you no longer want it.

**Troubleshooting.** If the Flipper says it cannot load the file, the `.nfc` format may differ on your firmware. Create a tag with NFC > Add Manually > Mifare Classic and save it. Compare its text header with the generated file (open both in a text editor) and report the difference so the generator can be fixed. If the phone does nothing, check that NFC is on and the screen is unlocked, and move the phone slowly over the back of the Flipper.

Landing page: a 404 means Pages is not enabled or deployed yet, or the URL is wrong. If the video shows "unavailable" or an error, use the "Watch it on YouTube" link on the page. A local `file://` preview may not play the embed; test through the Pages URL. No sound: phone on silent, volume down, or tap the button again.

### Sub-GHz

Files: [apps/subghz/](../apps/subghz/)

**Prerequisites**
- Your own remote and your own receiver.
- Your region allows the frequency you will use (see [ethics-and-legal.md](./ethics-and-legal.md)).

**Steps**
1. First practice receive only: Sub-GHz > Read, or Read RAW, and press your own remote near the Flipper. Do not transmit yet.
2. Save the capture and look at the decoded protocol or the waveform.
3. If you want to transmit, send your own capture only to your own receiver. Ideally put both inside a Faraday bag.
4. The template `templates/example-fixed-code.sub` is reference only. Never Send it.

**Expected result.** Your remote's signal is recorded and shown. A fixed-code remote can be replayed to your own receiver. A rolling-code remote usually cannot.

**Safety check.** Is the frequency allowed where you are? Is the receiver yours? Is nobody else's device in range?

**Stop / undo.** Press Back to stop. Delete the capture from SD Card/subghz/ when you no longer need it.

**Troubleshooting.** No signal: check the frequency and the modulation, and press the remote closer. Receiver does not react: it is probably rolling code.

### Infrared

Files: [apps/infrared/](../apps/infrared/)

**Prerequisites.** A device and remote that you own.

**Steps**
1. Preferred: Infrared > Learn New Remote and point your own remote at the front of the Flipper. Press each button, name it and save.
2. Optional: copy `templates/example-remote.ir` to `SD Card/infrared/`, then Infrared > Saved Remotes. The template codes are placeholders (NEC, address 00). They can still trigger some real devices, so aim only at your own device.
3. Aim the Flipper at your own device and press a button.

**Expected result.** Your device reacts to the learned button.

**Safety check.** Only your own device is in line of sight. Prefer Learn New Remote over the template.

**Stop / undo.** Press Back. Delete the remote from Saved Remotes if you do not need it.

**Troubleshooting.** Nothing happens: aim closer, check the remote's batteries and try learning again.

### Animations

Files: [apps/animations/](../apps/animations/)

**Prerequisites**
- Frames made by you. The sample pack ships without frames, so it cannot be tested until you add them.
- Backed up `SD Card/dolphin/`.

**Steps**
1. Back up `SD Card/dolphin/` (download it in qFlipper's File manager, or use Advanced controls > Backup).
2. Make frames `frame_0.bm` to `frame_{N-1}.bm`, where N = Passive frames + Active frames. See [apps/animations/README.md](../apps/animations/README.md).
3. Copy the folder `sample_pack/` into `SD Card/dolphin/`.
4. Open the existing `SD Card/dolphin/manifest.txt` and append only the entry block (the `Name` to `Weight` lines) from `sample_pack/manifest.txt`. Never add a second `Filetype` or `Version` header.
5. Restart the Flipper. The animation may show on the desktop after some time, depending on level and mood.

Per firmware source, official firmware reads external animations from `SD Card/dolphin/` through `dolphin/manifest.txt`. Verify this on your firmware. Momentum asset packs use `SD Card/asset_packs/<Pack>/Anims` (fork specific, verify).

**Expected result.** Your animation plays on the desktop.

**Safety check.** The backup exists. The manifest has one header only.

**Stop / undo.** Remove the appended entry from `manifest.txt` and delete `SD Card/dolphin/sample_pack/`. If the desktop still misbehaves, restore your backup of `dolphin/`.

**Troubleshooting.** Desktop crash or no animation: a frame file is missing or the manifest has a duplicate header. A firmware update may overwrite `dolphin/` (unverified), so keep your copy in the repository.

### Hello World app and scripts

Files: [app development guides and scripts](../apps/development/) and [Hello World app](../apps/development/apps/hello_world/)

**Prerequisites.** For the app, the `.fap` built as described in [Step 1](#build-the-apps-with-ufbt). The scripts need no build.

**Steps**
1. Script: copy `hello_world.js` and `hello_gui.js` to `SD Card/apps/Scripts/`, then start them from Apps > Scripts.
2. Script from the PC: close qFlipper and follow [Run a script from the PC](../apps/development/running-scripts.md#run-a-script-from-the-pc).
3. App: run `python -m ufbt launch` in `apps/development/apps/hello_world/`, or copy the `.fap` to `SD Card/apps/Examples/`.

**Expected result.** The script prints a greeting and blinks the LED green. The app shows "Hello, World!" and counts OK presses.

**Safety check.** None beyond the normal: nothing here uses radio or GPIO.

**Stop / undo.** Press Back. Delete the files from the SD card to remove them.

**Troubleshooting.** See the tables in [Create an app](../apps/development/create-an-app.md#if-something-goes-wrong) and [Run your own scripts](../apps/development/running-scripts.md#if-something-goes-wrong).

### GPIO Sensor Demo

Files: [apps/gpio/gpio_sensor_demo/](../apps/gpio/gpio_sensor_demo/)

**Prerequisites.** The `.fap` built as described in [Step 1](#build-the-apps-with-ufbt) and installed to `SD Card/apps/GPIO/`. A jumper wire and a 1 kΩ resistor, or a sensor you own.

**Wiring**

| Signal | Flipper header pin |
|---|---|
| Sensor signal (input) | pin 7 (PC3) |
| Ground | a GND pin (8, 11 or 18). Confirm against the labels printed on your Flipper |
| 3.3 V | pin 9 |

Never connect a signal to pin 1 (+5 V). Pins use 3.3 V logic, carry at most 20 mA each, and are 5 V tolerant only as inputs. Power off or exit the app while you change wiring.

**Steps**
1. Safe smoke test without a sensor: connect a 1 kΩ resistor or a jumper from pin 9 (3.3 V) to pin 7. Nothing else.
2. Start the app: Apps > GPIO > GPIO Sensor Demo.
3. The screen shows `Pin C3: HIGH` while pin 7 is tied to 3.3 V.
4. Remove the resistor or jumper. The screen shows `Pin C3: LOW`.
5. Press OK to reset the pulse counter. Press Back to exit.

**Expected result.** HIGH when connected, LOW when removed. Each touch of the wire may add several counts (contact bounce). That is normal.

**Safety check.** Only pin 9 goes to pin 7. No 5 V anywhere near pin 7.

**Stop / undo.** Press Back (the pin returns to analog on exit) and unplug the wires.

**Troubleshooting.** App missing from the menu: wrong folder (must be `apps/GPIO/`). App will not start: API mismatch, rebuild against your firmware's SDK.

### Reef Runner

Files: [apps/games/reef_runner/](../apps/games/reef_runner/)

**Prerequisites.** The `.fap` built as described in [Step 1](#build-the-apps-with-ufbt).

**Steps**
1. Build: `python -m ufbt` in `apps/games/reef_runner/`.
2. Install: `python -m ufbt launch` (Flipper connected, qFlipper closed), or copy `dist/reef_runner.fap` to `SD Card/apps/Games/`.
3. Start it: Apps > Games > Reef Runner.
4. Controls: Up and Down move, Left and Right turn, OK shoots, Back exits.

**Expected result.** A first-person coral maze. The top bar shows `Pearls x/y  Score n` and your health boxes. Collect every pearl to see `Reef cleared!`. Three jellyfish stings show `Stung out!`. On the end screen OK starts again.

**Safety check.** None beyond the normal: it is a game and does not touch GPIO or radio.

**Stop / undo.** Press Back. Delete the `.fap` from `SD Card/apps/Games/` to remove it.

**Troubleshooting.** API mismatch: rebuild against the SDK that matches your firmware. Slow or choppy: please report it (see Step 4).

### Doom (community port)

Files: [apps/games/doom/](../apps/games/doom/) (a guide only, no code)

**Prerequisites.** You build a third-party app, so review its source and license first.

**Steps**
1. Check whether the port is listed in the Flipper mobile app or [Flipper Lab](https://lab.flipper.net). Verify, it may not be.
2. Otherwise clone the repository named in [apps/games/doom/README.md](../apps/games/doom/README.md), read the source, then build it with `python -m ufbt` (see Step 1).
3. Copy the `.fap` to `SD Card/apps/Games/` or use `python -m ufbt launch`.
4. Start it from Apps > Games.

**Expected result.** A first-person shooter-style demo on the monochrome screen.

**Safety check.** You read the source and the license. Old ports may use outdated APIs.

**Stop / undo.** Press Back. Delete the `.fap` to remove it.

**Troubleshooting.** App will not start: API mismatch. Rebuild against your firmware's SDK, or the port may need code changes for newer APIs.

### ESP32-C3 + GhostESP

Files: [apps/gpio/esp32c3-ghostesp/](../apps/gpio/esp32c3-ghostesp/)

Educational purposes only. Own equipment and an isolated network only. This section has not been verified on hardware.

**Prerequisites**
- Your own ESP32-C3 board flashed with GhostESP (see [the project README](../apps/gpio/esp32c3-ghostesp/README.md)) and three jumper wires.
- The "Ghost ESP" app installed from the Flipper catalog, or a sideloaded `.fap`.
- An isolated router or hotspot you own, and your own BLE devices.

**Steps**
1. Wire TX, RX and GND as in the project README. Power the ESP32-C3 from its own USB cable. Verify the pins on your board.
2. Start the app: Applications > GPIO > Ghost ESP.
3. Send `help` and check which commands your firmware lists.
4. Run a passive scan from [commands/wifi-scan-safe.txt](../apps/gpio/esp32c3-ghostesp/commands/wifi-scan-safe.txt), for example `scanap` then `list`.
5. Run a passive BLE scan from [commands/ble-scan-safe.txt](../apps/gpio/esp32c3-ghostesp/commands/ble-scan-safe.txt), for example `blescan`.
6. Send `stop` when done.

**Expected result.** Your own SSID shows up in the Wi-Fi list, and your own BLE devices in the BLE list. Not yet verified on hardware.

**Safety check.** Only the passive commands from the command files. Nothing is wired to 5 V. Nobody else's network or device is the target.

**Stop / undo.** Send `stop`, press Back, and unplug the wires and the USB cable.

**Troubleshooting.** No reply: TX and RX swapped, wrong ESP pins for your board, different baud rate, or the app is not connected. Unknown command: names vary by version, so use `help`.

## Step 3: Troubleshooting

| Symptom | Likely cause | Fix |
|---|---|---|
| File not shown in the menu | Wrong folder or extension | Check the table in Step 1. Use `.txt` for Bad USB, `.nfc`, `.sub`, `.ir`, `.fap` |
| App will not start, or an API mismatch message | The `.fap` was built for a different firmware | Rebuild with `python -m ufbt update --channel=release` (or your fork's SDK), then `python -m ufbt` |
| Bad USB text is garbled | Keyboard layout mismatch | Set the layout on the Flipper (Left button) or switch the PC to US |
| NFC "can't load" | `.nfc` format differs on your firmware | Compare with a tag from NFC > Add Manually > Mifare Classic and report the difference |
| qFlipper says the device is busy, or `ufbt launch` fails | Two programs share the USB connection | Close qFlipper before Bad USB or `ufbt launch` |
| `ufbt` not found | `--user` install not on PATH | Use `python -m ufbt` or `py -m ufbt` |
| Desktop misbehaves after an animation install | Bad manifest or missing frames | Remove the entry and folder, or restore the backup |

## Step 4: Device-verify checklist

These items are not yet proven on hardware. If you test them, please note the result.

- [ ] The generated `.nfc` files load on your firmware and the phone opens the right URL.
- [ ] The block 0 bytes (UID, BCC, SAK, ATQA order) in the generated `.nfc` file match what a saved Mifare Classic 1K shows.
- [ ] Hello World: the app text fits the screen, OK counts and blinks, Back exits; both scripts run from Apps > Scripts and `run_js.py` runs one over USB.
- [ ] Reef Runner: the HUD fits the screen and the game speed feels right.
- [ ] An animation pack with real frames plays on the desktop.
- [ ] The GPIO Sensor Demo smoke test shows HIGH and LOW as described.
- [ ] Bad USB button/menu names on your firmware (Layout, USB/BLE toggle, Config menu) match the BadUSB steps.

Back to the [docs index](./README.md) or the [main README](../README.md).
