# FrameShell

A **tiling-desktop-style bar and thin screen frame for Windows 11** — rounded inner corners, apps, quick settings, flyout panels, hot corners, touchpad gestures, a window switcher with Alt+Tab, Spotlight search, a desktop clock with a music visualizer, and an animated activity glow. Made with Claude, inspired by the Windhawk mod *Mac Island & Dock* and the Hyprland / Caelestia desktops on Linux.

Native and tiny (no Electron, no runtime): `frameshell.exe` draws the bar, `settings.exe` configures it, and `fsindex.exe` is the helper that indexes files for search. Works on **ARM64, x64 and x86**.

> **v2.1.18** · Developer: **[Aurelia Business Solutions](https://limat3.github.io/aurelia-business-systems/)**

**[Website](https://limat3.github.io/FrameShell/)** · every feature explained with screenshots.

**[▶ Watch the demo video](https://github.com/limat3/FrameShell/releases/download/v1.2.3/frameshell-demo.mp4)** — a real screen recording: flyouts, the full settings tour, glass effects, wallpaper colours, and live CPU / RAM use.

---

## Screenshots

Drawn by FrameShell itself, with made-up apps and wallpapers. The [website](https://limat3.github.io/FrameShell/) has more, and moving clips.

### Make it yours

**Themes** — one click changes the bar, frame, icons, font, colours and glass together. The style of the desktop clock stays as you set it:

| AMOLED | macOS | Ubuntu | Hyprland |
|---|---|---|---|
| ![AMOLED](docs/img/theme-amoled.webp) | ![macOS](docs/img/theme-macos.webp) | ![Ubuntu](docs/img/theme-ubuntu.webp) | ![Hyprland](docs/img/theme-hyprland.webp) |

| Arch | Minimal | Pastel | Neon |
|---|---|---|---|
| ![Arch](docs/img/theme-arch.webp) | ![Minimal](docs/img/theme-minimal.webp) | ![Pastel](docs/img/theme-pastel.webp) | ![Neon](docs/img/theme-neon.webp) |

**Icon styles** — macOS, Hyprland, Arch Linux, GNOME, Phosphor, Lucide, Material You, pixel art and Windows, each with its own font:

![Nine icon styles](docs/img/icons.webp)

**Glass** on the bar, frame and flyout panels:

| Frosted | Clear | Liquid | Mica |
|---|---|---|---|
| ![Frosted](docs/img/glass-frosted.webp) | ![Clear](docs/img/glass-clear.webp) | ![Liquid](docs/img/glass-liquid.webp) | ![Mica](docs/img/glass-mica.webp) |

**Desktop widget and music visualizer:**

| Music disc | Date poster | Glass card |
|---|---|---|
| ![Music disc](docs/img/widget-disc.webp) | ![Date poster](docs/img/widget-bigclock.webp) | ![Glass card](docs/img/widget-card.webp) |

### Get things done

| Window switcher (19 styles) | Activities overview | Spotlight |
|---|---|---|
| ![Window switcher (19 styles)](docs/img/switcher.webp) | ![Activities overview](docs/img/overview.webp) | ![Spotlight](docs/img/spotlight.webp) |

| Quick settings in one button | Meetings | Rewrite, on your own PC |
|---|---|---|
| ![Quick settings in one button](docs/img/quick.webp) | ![Meetings](docs/img/meeting-flyout.png) | ![Rewrite, on your own PC](docs/img/rewrite.webp) |

**Live buttons:**

![Live buttons](docs/img/live.webp)

---

## First-run setup wizard

The first time `frameshell.exe` runs with no saved settings, a six-page guide opens: the edge and shape of the bar, a theme and glass effect, the looks, the productivity helpers, and where to find things. A small picture of your screen shows each choice, and your real bar changes too. Skip it (or press Esc) and everything goes back as it was. Run it again from the tray menu (**Setup wizard...**).

| Welcome | Place your bar | Choose a look |
|---|---|---|
| ![Welcome](docs/img/guide-1.webp) | ![Place your bar](docs/img/guide-2.webp) | ![Choose a look](docs/img/guide-3.webp) |

| Make it yours | Get things done | You are all set |
|---|---|---|
| ![Make it yours](docs/img/guide-4.webp) | ![Get things done](docs/img/guide-5.webp) | ![You are all set](docs/img/guide-6.webp) |

---

## Settings window

`settings.exe` (right-click the bar, or the tray icon) — every option, and every change applies at once. The sidebar has eight sections, each with its pages as tabs, and the **search box** (or Ctrl+F) finds any setting by name across every page. The battery icon has seven styles (iOS body, outline with percent, ring, vertical cell, pill, dots, percent only, or random). A search button (an icon or a wide box, or off) sits before the apps and opens Spotlight. The look follows macOS System Settings: a grey sidebar with coloured icons, white cards, and blue for what is switched on. The round **X** closes the window; the menu (three lines) at the top of the sidebar has **Quit FrameShell** and **Uninstall**. (The Pinned apps, Hidden from search and Wallpaper pages hold folders from the author's PC, so they are not shown here.)

| Themes | Live buttons | Window switcher |
|---|---|---|
| ![Themes](docs/img/set-themes.webp) | ![Live buttons](docs/img/set-live.webp) | ![Window switcher](docs/img/set-switcher.webp) |

---

## Quick start

1. Download this repo (**Code → Download ZIP**) or the zip from [Releases](../../releases).
2. Open the folder for your PC:

   | Folder | For |
   |---|---|
   | `x64` | 64-bit Intel / AMD (almost every PC) |
   | `x86` | 32-bit Windows |
   | `next` | Windows on ARM (Snapdragon) — the ARM64 build |

3. Run **`frameshell.exe`**. The first time, a short **setup wizard** opens: pick the bar's edge, a theme and glass effect, and a few switches. The real bar changes as you choose. Run it again from the tray menu (**Setup wizard...**).
4. In Windows Settings turn on **Personalization → Taskbar → Automatically hide the taskbar** — the bar takes its place.
5. **Right-click an empty part of the bar** to open `settings.exe`. Settings are saved in `%APPDATA%\FrameShell\sidebar.ini`, so updating keeps them (an older `sidebar.ini` next to the exe is copied there on first start).

To start with Windows, turn on **General → Start FrameShell with Windows**. The settings window shows the version and a link to the developer's website at the bottom of its page list. To quit, pick **Quit FrameShell** in the menu (the three lines) of the settings window or use the tray menu.

---

## Features

### Bar decoration
- **Music player.** Middle-click the play button on the bar to search your own music and play it, lossless files included; when the list ends, similar songs from your folders follow. Press Enter to search YouTube in your browser instead. The folder button adds your own music folders. Left click plays and pauses; previous and next control the player while it plays.
- **Extras in the welcome guide.** The guide offers LocalSend, fast file search, SpeedCraft (a video speed and zoom extension for Edge, Chrome and Helium, carried inside FrameShell) and browser tabs on the bar. Each is added only when you click it. It also suggests Aurelia Browser (zero bloat, zero tracking, fluid with FrameShell). On a new install LocalSend waits for that page.
- **LocalSend at hand.** If this PC does not have [LocalSend](https://localsend.org), FrameShell installs it once with Windows' package installer (winget); Windows may ask for permission. You can turn that off in Settings. With it installed, FrameShell starts it hidden in the tray, and a send button on the bar brings it up. Once files have been shared, it is closed after 5 minutes without use (your phone cannot send to this PC until it is started again). All of this can be turned off in Settings → Buttons.
- **Dock.** Move your apps into a dock at the left or the bottom (Settings → Bar and Dock → Dock): a full-length strip that windows stop beside, or a floating plank that hides until you touch the edge. Icons magnify under the pointer and hop when an app starts. The bar becomes a top bar with the clock in the middle.
- **One search button.** It opens search with two more tabs, **Shelf** and **Downloads**, in the middle of the screen. Click a tab or press Tab; start typing to search. Alt+Space stays plain search.
- **Quick Look.** Select a file in File Explorer or on the desktop and press **Space** to see it: pictures, PDFs, text and code, video and audio, and whatever Office or another app can preview. The arrow keys move to the next file; Space or Esc closes. (Settings → Search to turn it off.)
- **Shelf.** Drag files onto the search button to hold them: drag them out again, open them, zip them, or send them to your phone with [LocalSend](https://localsend.org) (install it on the phone too). Files your phone sends land in the shelf with a notice.
- **Downloads tab.** Your 20 newest downloads. Double-click to open, drag one out, or send it to your phone, zip it or put it on the shelf.
- **Cursor trail** (off by default) — **neon glow**, **rainbow ribbon**, **lightning** or **comet**, short, medium or long.



### Apps
- Pinned apps first, then running apps, one icon per window.
- A dot marks a running app, a pill the focused one, a dimmed icon a minimized one.
- The active app's name sits beside its icon and morphs into the next one when you switch: slow, medium or fast.
- Mouse wheel over the bar (icons, clock, island, empty space) cycles through windows.
- Right-click menu with CPU / memory, pin, window controls, always on top and more.
- Drag and drop to pin programs, shortcuts, files and folders.
- **Place it where you like**: settings → Bar → *Apps position* puts the apps at the start, centre or end of the bar (like the clock).

### Quick settings
Microphone, volume, brightness, Wi-Fi, Bluetooth, battery, caffeine, Do Not Disturb, Pomodoro timer, media controls (previous / play / next), clock with calendar, and a tray-apps list. On a bar at the left or right, one pill (Wi-Fi, volume, battery) opens them all, so the apps get about twice the room; a setting brings the single buttons back.
- Every button opens a **flyout panel** (sliders, switches, network and device lists). It runs out of a solid bar as one liquid shape and glides from button to button.
- A slim **frame round the active window** in the bar's colour or glass; it glides from window to window and melts into a solid bar or the screen frame where they touch. **Snapped apps** each get a frame, with a 4-pixel gap between them and a thin accent line round the active one.
- **Sound device picker**: output and input lists with a tick on the current device, like macOS.
- **Mouse wheel and drag** both work on every slider.
- **Place it where you like**: settings → Bar → *Quick-settings buttons position* puts the stack at the start, centre or end of the bar. The blocks (apps, quick settings, clock) keep clear of each other.

### The island
A pill beside the clock that fills while something is going on: battery charging, a download, a file copy, the song playing, or a timer or pomodoro. It grows out when a job starts and shrinks away when it ends.

### Hot corners
Hold the pointer in a screen corner for the delay you set. Each corner can run: Activities overview (live window grid), Spotlight search, Task View, Show desktop, Start menu, Lock the PC, Turn the display off, Previous app, Screenshot, or the Pinned apps list. They pause while a screenshot overlay is on screen.

### Snap zones and tiling (removed)
FrameShell briefly had Shift + drag snap zones and a link to the GlazeWM tiling manager. This software could not handle tiling properly, so both were removed. If you want tiling, run a dedicated tiling manager such as GlazeWM or komorebi on its own.

### Wallpaper engine
Point it at a folder of pictures (settings → **Wallpaper**) and the sidebar changes your desktop wallpaper on a timer, with a transition: **fade**, **wipe**, **grow from the pointer**, **slide** or random. Change it by hand with the hot corner action *Next wallpaper* or the tray menu. The transition plays in a click-through overlay for about a second, then the real Windows wallpaper stays — so it works on Windows 11 24H2 and nothing runs while idle. Turning it on replaces your current wallpaper.
- **Wallpaper button** - turn it on under Settings -> Buttons. Clicking it blurs the desktop and shows a filmstrip of your wallpaper folder; click a picture and the wallpaper morphs to it with your chosen transition. Wheel or arrows browse, Esc closes, *Browse for a file* picks any picture.

### Start with Windows, restart and updates
Settings → **General**:
- **Start the sidebar with Windows** — adds or removes the startup entry.
- **Restart the sidebar** — quits and starts it again (also in the tray menu).
- **Check GitHub for updates** — 30 seconds after start FrameShell looks at the latest release of this repo. If a newer version exists it asks, downloads the zip, replaces `frameshell.exe` and `settings.exe` and restarts. **Check now** does it on demand. Turn the automatic check off with the switch. Needs a folder you can write to, and internet access to github.com.

### Glass effects
Settings → **Glass**: choose **Frosted glass** (acrylic with grain), **Clear glass** (light tint, bright edge), **Liquid glass** (Apple style: livelier colours and an inner glow) or **Mica / tinted glass**, then set the blur amount, tint strength and edge highlight. It applies to the bar, the frame, the flyout panels and Spotlight, and shows a blurred, tinted copy of your wallpaper (not the windows behind the bar).

### Colours from the wallpaper
Settings → **Wallpaper → Colours follow the wallpaper** (on by default) picks the background, accent and text colours from the picture. When the wallpaper changes, the three colours blend smoothly over the same time as the transition. It follows FrameShell's own wallpaper engine (and the wallpaper at start); the default transition is **grow from the pointer**.

### Touchpad gestures
On a Precision Touchpad, three-finger and four-finger taps and swipes can each run an action (settings → **Touchpad**). Pick from: Activities overview, Spotlight, Task View, Show desktop, Start menu, Lock, Display off, Previous app, Screenshot, Next wallpaper, Window switcher, Volume up, down (on up and down swipes it follows your fingers) and mute, the next or previous virtual desktop, Middle click, Play / pause, the quick tools below, and (four fingers) brightness. Swipe sensitivity is Low, Medium or High.

### Download sorting
Settings → **Search and files → Downloads**. Turn on *Organise downloads* and each file that finishes in your Downloads folder moves into `Downloads\<date>\<website>` (or website first, your choice). The website comes from the page the browser says the file came from; files from Teams, Outlook, SharePoint, OneDrive and WhatsApp are filed under the app's name, and files called "WhatsApp Image / Video / Audio ..." under `WhatsApp`. More apps are recognised: Telegram, Discord, Slack, Zoom, Dropbox, Google Drive, Docs and Gmail, plus any Store app that Windows records as the file's writer (for example `WhatsApp`). Files with no known website or app go to a folder called `Other`, so nothing is left loose; turn off *Also file downloads with no known source* to leave them where they are. Only files that appear after FrameShell starts are moved. Off by default.

### Window switcher and Alt+Tab
A full-screen overlay of your open windows with live previews. A three-finger swipe **follows your fingers** and lifting picks the card in the middle; the picked card then **morphs into its real window** while the rest fade away.
- **Nineteen styles:** Card carousel, Coverflow, Icon strip, Stacked deck, Flip 3D, Fan, Filmstrip, Time tunnel, Orbit, Vertical wheel, Staircase, Spotlight stage, Side stage, Cinema, Then and now, Grid, Mosaic, Title list and Magnifying dock.
- **Alt+Tab:** switch on *Use this switcher for Alt+Tab* (settings → Touchpad) — hold Alt, tap Tab (Shift+Tab goes back), let go to pick, Esc to cancel. It can use the **same style as the gestures** or **its own**: turn off *Alt+Tab uses the same style as the gestures* to choose a separate style (that row is greyed out while the two are the same). It works only while FrameShell runs, and not over elevated (admin) windows.
- Choose the animation speed, live previews or icons only, and which windows count (every window, one per app, or this virtual desktop only).

### Browser tabs on the bar

See the tabs of [Helium](https://helium.computer), Edge or Chrome beside the browser's icon on the bar, in one capsule with that icon: the current tab shows its title and an X, the others are their site icons. Click opens a tab and brings the browser forward; point at a small icon and an X opens beside it; middle-click closes; + makes a new one. With many tabs they scroll with the wheel; a bar at the side shows only the icons. With two browsers open, the bar shows the tabs of the one you used last.

1. In Settings, open **Mouse and Touch**, **Mouse and corners**, turn on **Your browser's tabs on the bar** and save.
2. Click **Add to Helium** or **Add to Edge** and follow the steps shown. They add a small extension to the browser, once.
3. To hide Helium's own tabs, open Helium's Appearance settings, turn on **Frameless mode** and turn off **Always show the sidebar**.

**Privacy.** The extension, *FrameShell tabs*, reads the titles and icons of the front window's tabs and passes them to FrameShell on the same PC, without a network port. Nothing is sent to the developer or anyone else, and nothing is stored. Web addresses are not passed on, and private windows are left out. Turning the setting off removes the extension's files and its link; remove the extension itself in the browser.

### Activities overview
A live grid of your windows (hot corner or gesture). Pick one and its tile glides back onto the real window.

### Spotlight search
One box for apps, open windows, pinned files and quick maths. Open it from a hot corner, a gesture or **Alt+Space** (switch in settings → Search and files). File search uses `fsindex.exe`, which indexes your files once (it asks for administrator rights the first time; **Set up the index helper** in settings). Windows system folders are left out by default, and **Hidden from search** lists any files or folders you never want to see.

### Quick tools
Each can be put on any gesture:
- **Focus mode** — starts the Pomodoro timer and silences notifications; the next gesture ends it.
- **Quick notes and meetings** — one window with three tabs. *Notes* is a list of notes with search, check boxes, pinning, colours and reminders, one file each in `%APPDATA%\FrameShell\notes`; *Meetings* is where you add meeting links and times. A touchpad gesture or hot corner can open either tab (*Quick notes* and *Meetings* in the action lists).
- **Workspaces** — saved sets of windows. Arrange your windows, open the list (right-click the workspace dots on the bar, Win+Ctrl+W, or a swipe or screen corner set to *Workspaces*) and choose *Save open windows*. Picking a workspace puts its windows back in place, starts the programs that are closed and minimises the rest; nothing is closed. Right-click one to update or delete it. It remembers programs and positions, not the folders or web pages inside them. The dots and the shortcut can be turned off in Settings -> Buttons.
- **Gaming mode** — a game-controller button (Settings → Buttons) or the *Gaming mode* hot-corner action. It **freezes** (suspends, never kills) the programs on a list (browsers, chat, Office, sync apps by default; you can edit it), so they use no CPU and their memory is trimmed for the game. They wake while you have one in front, and resume when the mode ends. It also raises the full-screen game's priority, asks Windows for its best-performance power mode and turns Do Not Disturb on, then puts everything back. Windows' own processes, security software and FrameShell are never frozen. *Start by itself in a full-screen game* is optional. If the bar is killed while the mode is on, the next start resumes everything.

- **Rewrite (offline AI writing help)** — the third tab of that window. Paste text, pick a tone (Professional, Friendly, Concise, Fix grammar only) and press Rewrite or Ctrl+Enter. It runs Qwen2.5 1.5B on your CPU through llama.cpp, so nothing leaves the PC. The tab offers a one-click download of the model (1.1 GB) and the llama.cpp program for your PC (ARM64 on Snapdragon, x64 on Intel and AMD); until then it does a quick rule-based polish. Open it from a hot corner or gesture with the *Rewrite* action (the notes and meetings windows have corner actions too).

  ![The Rewrite tab](docs/img/rewrite.webp)
- **Clipboard history** — the last things you copied, kept in memory only (never written to disk; items that password managers mark private are skipped).
- **Screenshot and read its text** — snip an area; its text is read with Windows OCR and copied.
- **Meetings button and reminders** — a small camera icon, by default beside the clock (or at the start, centre or end of the bar), lists your next meetings; **Add or edit meetings...** takes a title, a link, a date and time (type them, or use the calendar and clock pickers) and how many minutes before to be reminded (5 by default). Its own settings page, *Meetings*, holds the button position, the reminders and your calendar links, which feed the same list; events from a Google, Outlook or other calendar get a Join link when they have a Meet, Teams, Zoom or Webex address. To put one of your meetings into Google Calendar, select it in the editor and press *Google Calendar*: Google opens with the event filled in, ready to save. The reminder toast opens the link when you click it.

  ![The meetings flyout beside the clock](docs/img/meeting-flyout.png)
  ![The Meetings tab](docs/img/meeting-editor.png)
- **Meeting mode** — opens your calendar and the notepad with a dated heading. **Research mode** — opens a page of your choice and the notepad.

### Desktop widget and music visualizer
Settings → **Desktop widget**. All of it is off by default and each part has its own switch.
- **Widget:** a clock, day and date on the desktop, behind your windows and centred on the screen at first. Styles: the **Date poster** (a tall day number with the month across it, and a sound wave while music plays), **Glass card** and the round **Music disc**. Colours follow the wallpaper (gradient, light or dark to suit it), your accent, or plain; text has an outline that contrasts with it. Optional seconds and weather, a font dropdown, and a small **folder button** that opens your pinned apps and pinned files in one menu. Right-click the widget to move it or centre it; it stays visible on Show desktop.
- **Music disc:** a ring of bars that moves with the sound, the song and artist (can be hidden), a progress arc round the rim and previous / play-pause / next buttons. They use the Windows media session, so Spotify, browsers and most players work; the media key is sent if an app has no session.
- **Visualizer:** reacts to system audio. Rounded bars in the widget and in a spot of their own on the bar, in white, rainbow or the wallpaper colour, with a sensitivity setting.

- **LocalSend drop:** drop files on the LocalSend button and the shelf opens with them, ready to send; a click without files opens LocalSend to receive.
- **Screen effects:** click the buddy for snowflakes, rain, autumn leaves, spring petals, matrix, comets, lightning, soap bubbles (the pointer pops them) or fireflies over the main screen for 15 seconds; right-click stops it.
- **Break reminder:** after 20 minutes of steady use (your number, in Settings) the screen dims and a card asks you to drink water and stand up, with **Done** and **Snooze 5 minutes**. Five minutes away or a sleeping laptop restarts the count; it waits while something is full screen.
- **The buddy talks:** a click also types a short hello or kind word into a speech bubble. With the offline AI model (Rewrite tab) the lines are written on your PC, a few ahead; without it, built-in lines are used. Nothing is sent anywhere. A switch under Buddy in Settings turns it off.

### Look
- **Battery and volume on the desktop widget**: click either for its panel.
- **Themes** (settings → Themes): one click changes the bar, frame, icons, colours, glass and widget colours together, with a soft change and no blinking. Nine ready-made ones (LiMaT favorite, which also sets the buttons, gestures, window switcher and widget; macOS, Ubuntu, Hyprland, Arch, Minimal, AMOLED, Pastel, Neon), and up to twelve looks of your own. Pinned apps, buttons and wallpaper stay as they are. A theme uses its own colours, so it switches *colours from the wallpaper* off.
- **Dark mode for Settings** (settings → Colours and font → *Dark mode for this window*): pure black with electric purple.
- **Nine icon styles** (settings → Icons and island → *Icon style*): macOS, Hyprland, Arch Linux, GNOME, Phosphor, Lucide, Material You, Pixel art and Windows.
- **Hyprland look** (settings → Bar and frame → *Look of the bar*): workspace dots on the left, the clock in the middle, and a volume bar, plain icons, ring gauges (processor, memory, battery, disk) and a power button on the right. Point at a gauge to read it, click it for details, and switch each one on or off in settings → Live buttons. App icons are hidden unless you turn on *show the app icons too*.
- **Bar and frame on every screen** (settings → Bar and frame → *Other screens*; new, tested with a simulated second screen only): each extra screen gets the frame and a smaller bar with the workspace dots, the apps open there and the clock, in the look you choose. The wallpaper transition plays on all screens at once.
- **Workspace dots** (every look): one dot per Windows desktop, the current one filled. Click to switch, wheel to step, + for a new desktop, right-click for the saved workspaces.
- **Floating islands** (settings → Bar and frame → *Look of the bar*): instead of one solid bar, each group (apps, quick settings, clock) gets its own capsule, filled with your accent colour (switch in the same page), hanging from the screen edge and flowing into the frame, with the wallpaper showing between them. Or let them float inside a frame that goes all the way round, as in the Pastel theme (*Islands float inside a full frame*, needs a frame).
- **Place each group** (settings → Layout and clock): the apps, the quick-settings buttons and the clock can each sit at the start, centre or end of the bar.
- **Live buttons as on a Mac** (settings → Live buttons): CPU, memory, disk, temperature, power in watts, network speed and weather, each an icon in your icon style with its number beside it. Click for the last minute as a graph (network speed also shows what this Wi-Fi connection has used); right-click to hide.
- **Matching fonts** (settings → Colours and font → *Font* → Match the icons): each icon style brings its own font, Inter for macOS, JetBrains Mono for Hyprland and Pixel art, Fira Code for Arch Linux, Cantarell for GNOME, Nunito for Phosphor, Geist for Lucide, Roboto for Material You, Segoe UI for Windows.
- **Bright or dark text** (settings → Colours and font): on a dark background the text goes nearly white, on a light one nearly black, in the bar, flyouts, Spotlight and both overlays. On by default.
- **Bright by default**: the active app's capsule and the clock use a bright version of your accent colour.

Bar on the left, right, top or bottom; width, corner radius, font, accent colour, icon style, blur, auto-hide, smart-hide and hide-on-desktop are all in the settings.

---

## How to use (manual)

### The bar
| Do this | To get this |
|---|---|
| Left-click an app icon | launch / focus / minimize it |
| Point at an app that is not in front | an X opens beside its icon; only the X closes, and only the front window (Settings → Mouse and corners turns this off) |
| Rest on the front app's icon for half a second | the icon turns into the X |
| Middle-click an app icon | close all its windows |
| Right-click an app icon **or the window title** | app menu (see below) |
| Scroll over the app icons | cycle through windows |
| Drag a `.exe` or shortcut onto the bar | pin that app |
| Drag a file or folder onto the bar | pin it after a divider (left-click opens, middle-click shows in Explorer, right-click unpins) |
| Shift + drag a quick-settings button | reorder it |
| Click the buddy (Settings → Buttons → Quick buttons) | it hops; its eyes follow the mouse |
| Click the mic / camera dot | opens the Windows privacy page for it |
| Settings → Buttons → Positions | place each button, the apps, search, workspaces and clock on the left, middle or right, set their order, and pick which buttons share one combined button |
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
| Caffeine | keep awake for 30 min / 1 h / 2 h / until off, also with the lid closed (only the screen goes off) | — | — |
| Do Not Disturb, Pomodoro, Media | their flyouts | toggle / play-pause | — |
| Clock | calendar and events | — | — |

Inside a flyout, **scroll the mouse wheel** or **click and drag** a slider to change it.

### Tray apps
Click the chevron to list running tray apps, plus an **Eject** row for each pendrive or USB disk and a **Printers** entry. Left-click an app to open or focus it. Right-click for **Open / Pin to bar / Open file location / End task**. A pinned tray app shows its icon beside the quick-settings buttons; right-click it to unpin.

### The island
In settings → **Icons and island**, switch the island and each job on or off.

### Settings window
`settings.exe` sections and their tabs: **Appearance** (Themes · Colours · Icons · Effects), **Bar and Dock** (Bar and frame · Dock · Clock and layout · Pinned apps), **Buttons** (Quick buttons · Live buttons · Meetings), **Desktop** (Wallpaper · Widget), **Mouse and Touch** (Touchpad · Window switcher · Mouse and corners), **Search** (Search · Hidden), **Focus**, **General** (General · What's new). Type in the search box, or press Ctrl+F, to jump to any setting. Pinned apps (drag programs into the box, or one `.exe` path per line).

---

## Build from source

Run `bash build-all.sh` to build all three versions at once (`next` = ARM64, `x64`, `x86`).

Uses the clang that ships with [Windhawk](https://windhawk.net) — no Visual Studio needed. Run from Git Bash. `build.sh` reads the Windhawk mod source `yasbelestia-sidebar.wh.cpp` from this folder, turns it into `mod_body.cpp` and links it with `wh_shim.h`, so one source serves both the Windhawk mod and the standalone exe.

```bash
OUT=next bash build.sh                    # ARM64
OUT=x64  ARCH=x86_64 bash build.sh        # x64
OUT=x86  ARCH=i686   bash build.sh        # x86
```

## Known limits
- Flyouts, Spotlight, the overview and the switcher open on the main screen only; other screens have the frame and a smaller bar. A bar fades out while a full-screen app runs on its screen, and back in afterwards.
- Windows 11 keeps tray icons inside Explorer, so the tray menu is the bar's own, not the app's real one.
- Browser downloads show a sweeping bar, not a real percentage.
- Developed and tested on Windows on ARM64; x64 and x86 builds are less tested.
- The wallpaper transition covers the screen (click-through) for about a second; Windows 11 24H2 gives no way to draw behind the icons.
- Glass shows the wallpaper, not the windows behind the bar. Wallpaper colours react to FrameShell's own wallpaper engine, not to wallpaper changes made in Windows.
- Updates are fetched from this repo's GitHub releases; the update only works if the sidebar folder is writable.

## Credits
Inspired by the Windhawk mod *Mac Island & Dock*, Caelestia and yasbelestia, and the Hyprland desktop on Linux. Built with Claude. The icon styles come from free icon sets, listed with their licences in [THIRD-PARTY.md](THIRD-PARTY.md).

Made by **[Aurelia Business Solutions](https://limat3.github.io/aurelia-business-systems/)**
