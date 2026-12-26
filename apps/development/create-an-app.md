# Create a Flipper Zero app from scratch

[Back to App development](README.md) | [Run your own scripts](running-scripts.md)

A Flipper app is a small C program that you compile on a PC into one `.fap` file (Flipper App Package). The Flipper loads that file from the SD card into memory and runs it. This guide uses [hello_world/](apps/hello_world/) as the example.

## What you need

| On the PC | On the Flipper |
|---|---|
| Windows, macOS or Linux | A microSD card in the slot (apps are loaded from it) |
| Python 3.8 or newer | Firmware whose version you know (Settings > About) |
| [ufbt](https://github.com/flipperdevices/flipperzero-ufbt), the small Flipper build tool | A USB cable that carries data |
| Internet for the first build: ufbt downloads the SDK and compiler | |
| Optional: [VS Code](https://code.visualstudio.com/) | |

You do not need to download the firmware source or install a compiler yourself.

## What an app must contain

```
hello_world/
├── application.fam     required: the manifest
├── hello_world.c       required: at least one source file
└── hello_world.png     optional: the menu icon
```

### The manifest, `application.fam`

| Field | Needed? | Meaning |
|---|---|---|
| `appid` | Yes | Unique ID and `.fap` file name. Only `a-z`, `0-9` and `_`. |
| `apptype` | Yes | `FlipperAppType.EXTERNAL` for an app that runs from the SD card. |
| `entry_point` | Yes, in practice | Name of the C function that starts the app. It must match the code exactly. |
| `name` | Recommended | Name shown in the menu. |
| `fap_category` | Recommended | Folder under `SD Card/apps/`, and the submenu. Here: `Examples`. |
| `stack_size` | Recommended | Stack in bytes. 2 KB suits small apps. Too small crashes the Flipper, too large wastes memory. |
| `requires` | Optional | Firmware parts the app depends on, such as `gui`. |
| `fap_icon` | Optional | PNG file, exactly 10x10 pixels, 1-bit colour. |
| `fap_version`, `fap_description`, `fap_author`, `fap_weburl` | Optional | Information about the app. |
| `fap_icon_assets` | Optional | Folder with images to use inside the app. |

All fields: [official manifest documentation](https://github.com/flipperdevices/flipperzero-firmware/blob/dev/documentation/AppManifests.md).

### The entry point

```c
int32_t hello_world_app(void* p) {
    UNUSED(p);
    // your app
    return 0;
}
```

The app runs until this function returns. There is no `main()`.

### Rules for running on the device

- **Matching API version.** The `.fap` must be built with the SDK for your firmware. If the major API version differs, the Flipper refuses to start it.
- **Little memory.** The Flipper has 256 KB of RAM, shared between the firmware, your app's code and its data. Allocate only what you need.
- **Small screen.** 128x64 pixels, each on or off.
- **A way out.** Handle the Back button, or the user has to reboot.
- **Clean up.** Free every allocation and close every record you opened. The system does not do it for you.

## Steps

### 1. Install ufbt

```
python -m pip install --user ufbt
```

These guides use `python -m ufbt`, because a `--user` install is often not on PATH. If plain `ufbt` works for you, use that.

### 2. Get the SDK that matches your firmware

| Your firmware | Command |
|---|---|
| Official, release | `python -m ufbt update --channel=release` |
| Official, release candidate or dev | `python -m ufbt update --channel=rc` or `--channel=dev` |
| Momentum, Unleashed or another fork | Use that fork's SDK address: `python -m ufbt update --index-url=<url>`. See the fork's documentation. |

Repeat this after every firmware update.

### 3. Create the app, or use this one

To start your own app from the official template, use a new empty folder:

```
mkdir my_app
cd my_app
python -m ufbt create APPID=my_app
```

Or copy [hello_world/](apps/hello_world/), then rename the files, the `appid`, the `entry_point`, the `fap_icon` and the C function.

For code completion and build shortcuts in VS Code, also run `python -m ufbt vscode_dist`.

### 4. Build

```
cd apps/development/apps/hello_world
python -m ufbt
```

The result is `dist/hello_world.fap`. `dist/` is ignored by Git, so everyone builds their own.

### 5. Install and run

**Over USB, in one command.** Connect the Flipper, close qFlipper, leave any running app, then:

```
python -m ufbt launch
```

It builds, uploads and starts the app.

**By hand.** Copy `dist/hello_world.fap` to `SD Card/apps/Examples/` with the qFlipper file manager or a card reader. On the Flipper open Apps > Examples > Hello World.

**Expected result.** The screen shows "Hello, World!" and a counter. OK adds one and blinks the LED green. Back exits.

### 6. Change something

Edit the text in `draw_callback()`, leave the app with Back, and run `python -m ufbt launch` again.

## How the example works

| Part of `hello_world.c` | Job |
|---|---|
| `HelloState` | The app's data. A mutex protects it, because two threads use it. |
| `draw_callback()` | Called by the system when the screen needs drawing. It only draws. |
| `input_callback()` | Called on every button event. It only puts the event in a queue. |
| `hello_world_app()` | Allocates, shows the screen, waits for events, cleans up. |

The main loop sleeps until a button event arrives, so the app uses almost no power while it waits. After a change it calls `view_port_update()` to ask for a new drawing.

`furi_record_open(RECORD_GUI)` borrows a system service. Other useful ones are `RECORD_NOTIFICATION` (LED, sound, vibration) and `RECORD_STORAGE` (files). Close each one with `furi_record_close()`.

For apps with menus, text input or several screens, use the `ViewDispatcher` and the ready-made GUI modules instead of a bare `ViewPort`. See the [official examples](https://github.com/flipperdevices/flipperzero-firmware/tree/dev/applications/examples).

## See the log

1. Run `python -m ufbt cli` to open the Flipper's command line.
2. Type `log info` and start the app from the Flipper's menu.
3. Look for `Hello from the log`. That line comes from `FURI_LOG_I` in the code.
4. Press Ctrl+C to stop the log. Press Ctrl+] to leave the command line.

## If something goes wrong

| What you see | Cause | Fix |
|---|---|---|
| "Outdated App" or an API mismatch | The app was built for an older firmware API | Run `python -m ufbt update` for your channel, then build again |
| "Outdated Firmware" | The app was built for a newer firmware API | Update the Flipper, or use the SDK for your version |
| `ufbt launch` cannot find the Flipper | qFlipper has the port, or the cable only charges | Close qFlipper, try another cable |
| `ufbt launch` says the app "has to be closed manually" | An app is still open on the Flipper | Press Back on the Flipper, then launch again |
| Permission denied on the serial port (Linux) | Your user may not use serial ports | Add your user to the port's group (often `dialout`), then log in again |
| Build error `requires a defined symbol root specified by -e or -u` | `entry_point` and the C function name differ | Make them identical |
| Build error `Flipper app icon must be 10x10 pixels` | The icon has the wrong size | Export it again as a 10x10, 1-bit PNG |
| The Flipper crashes or restarts | Often a too small stack, or use of freed memory | Raise `stack_size`, check the order of your clean-up code |

## Next steps

- Read the larger examples in this repository: [GPIO Sensor Demo](../gpio/gpio_sensor_demo/) (pins) and [Reef Runner](../games/reef_runner/) (a game).
- Follow the [official C tutorial](https://github.com/flipperdevices/flipperzero-firmware/blob/dev/documentation/app_dev/app_dev_your_first_app_in_c.md).
- To publish an app, read the [Flipper application catalog](https://github.com/flipperdevices/flipper-application-catalog) instructions.
