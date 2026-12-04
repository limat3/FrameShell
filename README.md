# Hyprland_windows

A **Hyprland / Caelestia-style bar and thin screen frame for Windows 11** — rounded inner corners, apps, quick settings, flyout panels, hot corners and an animated activity glow. Made with Claude, inspired by the Windhawk mod *Mac Island & Dock* and the Hyprland setups of Arch Linux.

Native and tiny (no Electron, no runtime): `sidebar.exe` draws the bar, `settings.exe` configures it. Works on **ARM64, x64 and x86**.

> Developer: **Tamilselvan** — Instagram [@itamilselvan7](https://instagram.com/itamilselvan7)

---

## Screenshots

**The bar** — apps with the active window's name (left), quick settings, tray chevron and clock (right):

![Bar, apps side](screenshots/bar-left.png)
![Bar, quick settings side](screenshots/bar-right.png)

| Right-click an app or its title | Sound panel with device picker | Tray apps |
|---|---|---|
| ![App menu](screenshots/app-menu.png) | ![Sound devices](screenshots/sound-devices.png) | ![Tray apps](screenshots/tray-apps.png) |

**Activity glow, progress style** — the fill length follows the real percentage (a simulated copy from 0 to 100%):

![Activity glow progress](screenshots/activity-glow-progress.png)

---

## Quick start

1. Download this repo (**Code → Download ZIP**) or the zip from [Releases](../../releases).
2. Open the folder for your PC:

   | Folder | For |
   |---|---|
   | `x64` | 64-bit Intel / AMD (almost every PC) |
   | `x86` | 32-bit Windows |
   | `next` | Windows on ARM (Snapdragon) — the ARM64 build |

3. Run **`sidebar.exe`**.
4. In Windows Settings turn on **Personalization → Taskbar → Automatically hide the taskbar** — the bar takes its place.
5. **Right-click an empty part of the bar** to open `settings.exe`. Settings are saved in `sidebar.ini` next to the exe.

To start with Windows, put a shortcut to `sidebar.exe` in `shell:startup`. To quit, end `sidebar.exe` in Task Manager.

---

## Features

### Apps
- Pinned apps first, then running apps, one icon per window.
- A dot marks a running app, a pill the focused one, a dimmed icon a minimized one.
- The active app's name sits beside its icon with a neon glow that slowly changes colour.
- Mouse wheel over the icons cycles through windows.
- Right-click menu with CPU / memory, pin, window controls, always on top and more.
- Drag and drop to pin programs, shortcuts, files and folders.

### Quick settings
Microphone, volume, brightness, Wi-Fi, Bluetooth, battery, caffeine, Do Not Disturb, Pomodoro timer, media controls (previous / play / next), clock with calendar, and a tray-apps list.
- Every button opens a **flyout panel** (sliders, switches, network and device lists).
- **Sound device picker**: output and input lists with a tick on the current device, like macOS.
- **Mouse wheel and drag** both work on every slider.

### Activity glow
A coloured glow behind the quick-settings icons that shows what the PC is busy with:

| Activity | Default colour | Real percentage from |
|---|---|---|
| Charging | green | battery level |
| Download | blue | (sweeping bar, browsers give no %) |
| File copy / heavy disk use | yellow | the Explorer copy dialog, including phone and network copies |
| Busy terminal / editor / server | violet | the `NN%` shown in the terminal |

- Priority: busy > copy > download > charge. Colours never blend.
- Styles: **particles**, **progress** (the fill length is the real percentage, the rest stays dark) and **pulse**.
- Progress motions: simple, liquid wave with bubbles, glow with particles.
- States: running, paused (yellow breathing), failed (red shake), finished (flash and check mark), canceled (drains away).
- Charging stops glowing at 100% or when a charge limit stops charging.

### Hot corners
Hold the pointer in a screen corner for the delay you set. Each corner can run: Activities overview (live window grid), Spotlight search, Task View, Show desktop, Start menu, Lock the PC, Turn the display off, Previous app, Screenshot, or the Pinned apps list. They pause while a screenshot overlay is on screen.

### Look
Bar on the left, right, top or bottom; width, corner radius, font, accent colour, icon style, blur, auto-hide, smart-hide and hide-on-desktop are all in the settings.

---

## How to use (manual)

### The bar
| Do this | To get this |
|---|---|
| Left-click an app icon | launch / focus / minimize it |
| Middle-click an app icon | close its window |
| Right-click an app icon **or the window title** | app menu (see below) |
| Scroll over the app icons | cycle through windows |
| Drag a `.exe` or shortcut onto the bar | pin that app |
| Drag a file or folder onto the bar | pin it after a divider (left-click opens, middle-click shows in Explorer, right-click unpins) |
| Shift + drag a quick-settings button | reorder it |
| Right-click an empty part of the bar | open settings |

### App menu (right-click an icon or the title)
CPU and memory · Pin / Unpin to sidebar · New window · Run as administrator · Open file location · Minimize · Maximize / Restore · Always on top · Close window · End task · Bar settings. It closes by itself 100 ms after the pointer leaves it.

### Quick-settings buttons
| Button | Click | Middle-click | Right-click |
|---|---|---|---|
| Mic / Volume | flyout with slider, mute, **device list** | mute | Windows sound settings (volume) |
| Brightness | flyout with slider | — | display settings |
| Wi-Fi / Bluetooth | flyout with lists | toggle on / off | Windows settings page |
| Battery | power draw, health, cycles, time left | — | battery settings |
| Caffeine | keep awake for 30 min / 1 h / 2 h / until off | — | — |
| Do Not Disturb, Pomodoro, Media | their flyouts | toggle / play-pause | — |
| Clock | calendar and events | — | — |

Inside a flyout, **scroll the mouse wheel** or **click and drag** a slider to change it.

### Tray apps
Click the chevron to list running tray apps. Left-click one to open or focus it. Right-click for **Open / Pin to bar / Open file location / End task**. A pinned tray app shows its icon beside the quick-settings buttons; right-click it to unpin.

### Activity glow
Turn it on in settings → **Active glow**: pick the style and motion, switch each activity on or off, and set a colour per activity (hex, e.g. `#a6e3a1`). The "Busy apps" box is a comma list of programs that count as busy.

### Settings window
`settings.exe` pages: Appearance · Bar · Buttons · Corners and order · Mouse wheel · Search and focus · Pinned apps (drag programs into the box, or one `.exe` path per line) · Active glow. Press **Save and apply** to see changes.

---

## Build from source

Uses the clang that ships with [Windhawk](https://windhawk.net) — no Visual Studio needed. Run from Git Bash. `build.sh` reads the Windhawk mod source `yasbelestia-sidebar.wh.cpp` from this folder, turns it into `mod_body.cpp` and links it with `wh_shim.h`, so one source serves both the Windhawk mod and the standalone exe.

```bash
OUT=next bash build.sh                    # ARM64
OUT=x64  ARCH=x86_64 bash build.sh        # x64
OUT=x86  ARCH=i686   bash build.sh        # x86
```

## Known limits
- Primary monitor only; the bar hides while a full-screen app runs.
- Windows 11 keeps tray icons inside Explorer, so the tray menu is the bar's own, not the app's real one.
- Browser downloads show a sweeping bar, not a real percentage.
- Developed and tested on Windows on ARM64; x64 and x86 builds are less tested.

## Credits
Inspired by the Windhawk mod *Mac Island & Dock*, Caelestia and yasbelestia, and the Hyprland desktop on Arch Linux. Built with Claude.

Made by **Tamilselvan** — Instagram [@itamilselvan7](https://instagram.com/itamilselvan7)
