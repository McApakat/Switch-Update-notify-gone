<p align="center"><img src="docs/icon.jpg" width="128" alt="Bell with a red strike between two controllers"></p>
<h1 align="center">Update nag remover</h1>
<p align="center">Start your Switch games offline without being asked to update every time.</p>
<p align="center"><b>English</b> · <a href="README.de.md">Deutsch</a></p>

![Game list with covers, one game shows an update prompt](docs/main_en.png)

The file is called `UpdateHinweisWeg.nro`, which is German for "update prompt, gone". The app itself speaks German and English and follows your console's language.

## What problem does it solve?

You play without Wi-Fi, but every launch still tells you that a new update is available, and you have to pick "Start Software" each time. The console remembers that a newer version exists, even when it is no longer online.

This app changes that remembered entry. After that, the game starts right away.

## Requirements

- Nintendo Switch with [Atmosphère](https://github.com/Atmosphere-NX/Atmosphere) and **emuMMC enabled**
- The homebrew menu (included with Atmosphère)
- You play offline, ideally in airplane mode

On the original system (sysMMC) the app deliberately changes nothing.

## Installation

1. Download `UpdateHinweisWeg.nro` from **Releases**.
2. Copy it to the `switch/` folder on your SD card.
3. Open the **Album** on the console and start **Update-Hinweis weg**.

## How to use it

1. Back up your save data, for example with JKSV.
2. Turn on airplane mode and close all games.
3. Pick a game with the D-pad and press **A**, or press **Y** for all games.
4. Restart the console.

| Button | Action |
|---|---|
| Left / Right | Choose a game |
| A | Hide the prompt for the chosen game |
| Y | Hide the prompt for all games |
| X | Undo: restore the saved version list |
| − | Change the controller colours |
| + | Quit |

The touch screen works too.

| Symbol | Meaning |
|---|---|
| Red exclamation mark | An update prompt appears at launch |
| Red arrow | An update download is stuck as well |
| Green check mark | Starts without a prompt |

## What it does, exactly

The Switch keeps a version list with the latest known version of every game. If that is higher than the installed one, you get the prompt.

When you hide a prompt, the app:

1. saves the complete version list to `switch/UpdateHinweisWeg/versionsliste.bak`. The first backup is never overwritten.
2. turns automatic software updates off.
3. cancels stuck update downloads of the chosen games.
4. sets the entry of the chosen games to the **installed** version. All other entries stay the same.
5. reads the list again and checks the result.

**Never touched:** game files, installed updates, save data, licences and the firmware.

## Limits

- **Going online brings the prompt back.** Once the console reaches Nintendo, it can load the list again. Just run the app once more.
- It does not help when a game requires a newer **firmware**.
- **Undo** restores the version list, but not cancelled downloads. Turn automatic updates back on in System Settings yourself.
- It does not bypass copy protection and does not make unlicensed games start.

## Tested on

| Version | Console | Firmware | Atmosphère | Result |
|---|---|---|---|---|
| 1.1 | Switch OLED | 22.5.0 (emuMMC) | 1.12.3 | Prompt is gone |
| 2.0 | simulator only | – | – | New interface, not yet confirmed on a console |

Does it work for you? Please open an issue with your console, firmware and Atmosphère version.

## FAQ

**Can this damage my save data?**
The app does not access save data. A backup beforehand is still a good idea.

**Can I get banned for this?**
Custom firmware is always a risk once the console goes online. Keep your emuMMC offline.

**It says "You are on the original system".**
Turn the console off and start the emuMMC entry in hekate.

**The prompt is back after a restart.**
The console was probably online. Turn on airplane mode and run the app again.

## Building

You need [devkitPro](https://devkitpro.org/wiki/Getting_Started) with the `switch-dev` package.

```sh
make          # builds UpdateHinweisWeg.nro
make test     # checks the list logic on your PC
make -C tests preview   # draws the interface on your PC (images in tests/out)
```

| Path | Content |
|---|---|
| `source/core.h` | Version list changes, no console functions |
| `source/sys.c` | System services, backup, undo |
| `source/ui.c`, `source/gfx.c` | Interface and drawing |
| `source/lang.h` | German and English text |
| `tests/` | Tests and preview |

Want another language? Copy a block in `source/lang.h`, translate it and select it in `main.c`.

## Licence and credits

The code is available under the [MIT licence](LICENSE). Libraries and fonts are listed in [THIRD_PARTY.md](THIRD_PARTY.md).

Code, interface and documentation were made with the help of Claude (AI). The games and covers in the screenshots are made up.

This project is not affiliated with or endorsed by Nintendo. "Nintendo Switch" is a trademark of Nintendo. Use at your own risk.
