// ==WindhawkMod==
// @id              yasbelestia-sidebar
// @name            Sidebar Frame
// @description     Left sidebar with a thin screen frame, rounded inner corners, pinned/running/minimized apps, mic, volume, caffeine, clock and a Task View hot corner
// @version         0.9.0
// @author          Aurelia Business Solutions (https://limat3.github.io/aurelia-business-systems/)
// @include         windhawk.exe
// @compilerOptions -ld2d1 -ldwrite -lwindowscodecs -lole32 -luuid -lgdi32 -luser32 -lshell32 -lshlwapi -ldwmapi -lcomctl32 -lsetupapi -lwlanapi -lbthprops -ldxva2 -lwbemuuid -loleaut32 -lversion -lwinmm -lmsimg32 -lpsapi -lruntimeobject -lwinhttp -lpdh -lwinspool -lhid -lcomdlg32 -ld3d11 -ldcomp -lpowrprof -liphlpapi -luxtheme -lmfplay
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Sidebar Frame (phase 3)
A tool mod that draws a Caelestia/yasbelestia-style frame on the primary monitor: a left sidebar plus thin top, right
and bottom borders with rounded inner corners. All sizes are pixels and live in the settings.

**Turn on "Automatically hide the taskbar"** in Windows settings, as the frame takes its place.

## Sidebar
- **Apps (top)**: pinned apps first, then running ones, one icon per window (windows of one app are not grouped). A dot marks a running app, a pill the focused one, a dimmed
  icon a minimized one. Left click launches / focuses / restores / minimizes, middle click opens a new instance.
- **Scroll wheel over the app icons**: each notch focuses the next or previous window (apps in sidebar order, an app's windows together), like the "Cycle taskbar buttons with mouse wheel" mod. The highlight pill glides to the new app and icons slide when apps open or close. Skip-minimized, wrap-around and reverse are in the settings.
- **Mic, volume, brightness, caffeine, Wi-Fi, Bluetooth, battery, clock**: click opens a flyout beside the sidebar (sliders, switches, network and device lists, caffeine timers). Scroll over mic, volume or brightness changes the level; right click opens the Settings page.
- **Caffeine**: the flyout keeps the PC and display awake, also with the lid closed (then only the screen goes off), for 30 min, 1 h, 2 h or until turned off.
- **Clock**: HH over MM, with the day and date under it (each can be turned off, and the date format chosen, in the settings). Click for the full date and seconds.
- **Active app**: its name runs vertically in the free middle of the sidebar with a neon glow whose colour slowly drifts.
- **Battery** (only with a battery): percentage under the icon. Click for power draw, health, cycle count and time left.
- **Wi-Fi, Bluetooth** (only with an adapter): lit when connected / on. Click opens Windows' quick settings (Win+A),
  right click the matching Settings page.
- **Brightness** (laptop panel, or monitors with DDC/CI): scroll to change.

## Hot corners
Hold the pointer in a corner pixel for the delay set. Each corner can run: Activities overview (animated window grid, type to filter, arrows and Enter or click to pick), Spotlight search (apps, windows, pinned files, maths; also Alt+Space), Task View, Show desktop, Start menu, Lock, Display off, Previous app, Screenshot (Win+Shift+S), or a list of pinned apps or pinned files and folders.

## Limits
- Primary monitor only. Hidden while a full-screen app or game is running.
- Packaged (UWP) apps show one icon per window.
- Bluetooth stays visible once seen, even if Windows removes the radio while it is off.
- Pinned files and folders are kept in the mod's storage, not in the settings page.

## Files and folders
Drop a file or folder on the sidebar to pin it: it appears under the apps, after a divider. Click opens it, middle
click shows it in Explorer, right click unpins. An .exe dropped here is pinned as a file (it launches on click); to
pin it as an app, add its path to "Pinned apps" in the settings.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- barSide: left
  $name: Bar side
  $options:
  - left: Left
  - right: Right
  - top: Top
  - bottom: Bottom
- barWidth: 56
  $name: Sidebar width (px)
- fontName: "match"
  $name: Font (match = the one that goes with the icon style; else the first installed one in this comma separated list)
- showMedia: true
  $name: Show the now-playing button (click for controls, middle click play/pause)
- showPomodoro: true
  $name: Show the focus timer button
- pomodoroWork: 25
  $name: Focus timer - focus minutes
- pomodoroBreak: 5
  $name: Focus timer - break minutes
- pomodoroDnd: false
  $name: Focus timer - turn Do Not Disturb on while focusing
- showDoNotDisturb: true
  $name: Show the Do Not Disturb button
- calendarFeeds: ""
  $name: Calendar links (private ICS / iCal URLs from Google or Outlook, separated by spaces)
- meetingNotify: true
  $name: Notify before a meeting from the calendar links
- meetingLeadMin: 5
  $name: Minutes before a calendar meeting to notify
- showMeeting: true
  $name: Show the meetings button next to the clock (add meetings with a link and time, and get a reminder)
- showTray: true
  $name: Show the tray apps button (running apps that keep a tray icon)
- iconStyle: macos
  $name: Bar icon style
  $options:
  - macos: macOS
  - hyprland: Hyprland
  - arch: Arch Linux
  - gnome: GNOME
  - phosphor: Phosphor (rounded)
  - lucide: Lucide (thin lines)
  - material: Material You
  - pixel: Pixel art
  - glyph: Windows
- accentButtons: true
  $name: Accent buttons behind the bar icons (filled when on)
- activeBarStyle: fill
  $name: Activity bubbles beside the quick-settings icons (one for each job - charging, a download, a copy, a busy program)
  $options:
  - off: Off
  - fill: Filling bubble (fills up like water)
  - ring: Ring bubble (a ring shows how far it is)
- activeCharge: true
  $name: Activity bubble - battery charging (green)
- activeDownload: true
  $name: Activity bubble - downloads (blue)
- activeCopy: true
  $name: Activity bubble - file copy and heavy disk use (amber)
- activeBusy: true
  $name: Activity bubble - a terminal, editor or server is working hard (violet)
- activeChargeColor: "#a6e3a1"
  $name: Bubble colour - charging
- activeDownloadColor: "#89b4fa"
  $name: Bubble colour - downloads
- activeCopyColor: "#f9e2af"
  $name: Bubble colour - file copy
- activeBusyColor: "#cba6f7"
  $name: Bubble colour - busy terminal / editor / server
- activeBusyApps: "WindowsTerminal.exe,cmd.exe,powershell.exe,pwsh.exe,Code.exe,node.exe,python.exe,claude.exe"
  $name: Programs that count for the busy bubble (exe names, commas)
- wallpaperOn: false
  $name: Wallpaper engine - draw your own wallpapers behind the desktop icons, with transitions
- wallpaperFolder: ""
  $name: Wallpaper folder (a folder of images, or one image file)
- wallpaperMinutes: 10
  $name: Change the wallpaper every this many minutes (0 = only from a hot corner or the tray menu)
- wallpaperTransition: grow
  $name: Wallpaper transition
- vividText: true
  $name: Bright text on a dark background, dark text on a light one (picked from the background colour)
- autoColors: true
  $name: Pick the background, accent and text colours from the wallpaper (they blend smoothly as it changes)
  $options:
  - random: Random
  - fade: Fade
  - wipe: Wipe
  - grow: Grow from the pointer
  - slide: Slide
- wallpaperMs: 900
  $name: Transition time in milliseconds
- wallpaperShuffle: true
  $name: Shuffle the pictures
- autoHide: false
  $name: Auto-hide the bar (it slides back in when the pointer touches its screen edge)
- nameSpeed: medium
  $name: How fast the app name beside the active icon morphs into the next one
  $options:
  - slow: Slow
  - medium: Medium
  - fast: Fast
- hideOnDesktop: false
  $name: Hide the bar on the empty desktop (no app windows); it comes back as soon as an app window is open, or when the pointer touches its edge
- smartHide: false
  $name: Smart hide - show the bar only on the empty desktop (all apps minimized); the pointer at its edge still reveals it
- barLayout: ""
  $name: Where every item sits (made in Settings; empty = the places below)
- buttonOrder: "battery,wifi,bluetooth,brightness,volume,mic,caffeine,dnd,pomodoro,media,tray"
  $name: Button order, from the start of the bar to the clock (leave a name out to hide it; Shift+drag a button on the bar to reorder)
- buttonSize: 36
  $name: Button size in pixels (24 for a macOS-style menu bar)
- barOpacity: 100
  $name: Bar opacity in percent (lower = see-through)
- barBlur: false
  $name: Blur what is behind a see-through bar (best effort)
- glassEffect: off
  $name: Glass effect on the bar, frame and panels (off, frosted, clear, liquid, mica)
- glassBlur: 60
  $name: Glass blur amount (0-100)
- glassTint: 50
  $name: Glass tint strength (0-100)
- glassEdge: 50
  $name: Glass edge highlight (0-100)
- showClock: true
  $name: Show the clock
- clockPos: end
  $name: Where the clock sits on the bar
  $options:
  - end: End of the bar (right / bottom)
  - start: Start of the bar (left / top)
  - center: Centre of the bar
- appsPos: start
  $name: Where the apps sit on the bar
  $options:
  - start: Start of the bar (left / top)
  - center: Centre of the bar
  - end: End of the bar (right / bottom)
- qsPos: end
  $name: Where the quick-settings buttons sit on the bar
  $options:
  - start: Start of the bar (left / top)
  - center: Centre of the bar
  - end: End of the bar (right / bottom)
- squeezeBar: true
  $name: Bar at the side - fold the quick-settings buttons into one, so the apps get more room
- meetingPos: stack
  $name: Where the Meetings button sits on the bar
  $options:
  - stack: Beside the clock
  - start: Start of the bar (left / top)
  - center: Centre of the bar
  - end: End of the bar (right / bottom)
- barStyle: solid
  $name: Look of the bar
  $options:
  - solid: One solid bar
  - islands: Floating islands
  - hyprland: Hyprland (workspace dots, clock in the middle, ring gauges)
- hyprCpu: true
  $name: Hyprland look: show the CPU gauge
- hyprRam: true
  $name: Hyprland look: show the memory gauge
- hyprBattery: true
  $name: Hyprland look: show the battery gauge
- hyprDisk: true
  $name: Hyprland look: show the disk gauge
- hyprApps: false
  $name: Hyprland look: show the app icons after the dots
- islandAccent: true
  $name: Fill each floating island with the accent colour (text and icons switch to dark or white to stay readable)
- islandFloat: false
  $name: Islands float inside a frame that goes all the way round (needs a frame and a bar at least 28 px wider than it)
- widgetOn: false
  $name: Desktop clock, date and day widget (behind the windows; right-click it to move it)
- widgetStyle: bigclock
  $name: Widget style
  $options:
  - bigclock: Date poster (a tall day number, the month across it and the day beside it)
  - card: Glass card
  - disc: Music disc (round, with the song, the clock and play, next, previous)
- widgetSeconds: true
  $name: Widget shows seconds
- widgetSong: true
  $name: Music disc shows the song and artist
- widgetPins: true
  $name: Widget has a pinned apps button (small folder icon)
- widgetStatus: true
  $name: Widget shows the battery percentage and a volume button
- widgetWeather: true
  $name: Widget shows the weather
- widgetColors: wallpaper
  $name: Widget colours
  $options:
  - wallpaper: From the wallpaper (a gradient, light or dark to suit it)
  - accent: Your accent colour
  - plain: Plain light or dark
- widgetFont: ""
  $name: Widget font (empty is the bar's font)
- widgetOutline: true
  $name: Outline the widget text (dark or light, whichever contrasts with the text)
- visWidget: false
  $name: Music visualizer in the desktop widget
- visBar: false
  $name: Music visualizer behind the app icons on the bar
- visFrame: false
  $name: Frame edge glows with the bass
- visStyle: bars
  $name: Visualizer look
  $options:
  - bars: Rounded bars
  - mirror: Mirrored bars
  - wave: Waveform line
  - area: Filled wave
  - dots: Dots
- visGain: 100
  $name: Visualizer sensitivity (%)
- showCpu: false
  $name: Show the CPU button (live load; right-click for details)
- showRam: false
  $name: Show the memory button (live use; right-click for details)
- showDisk: false
  $name: Show the disk button (how full the Windows drive is; click for every drive)
- showTemp: false
  $name: Show the temperature button (the hottest sensor Windows reports)
- showWatt: false
  $name: Show the power button (what the PC draws right now, in watts)
- showNet: false
  $name: Show the network speed button (live up and down; right-click for details)
- showWeather: false
  $name: Show the weather button (Open-Meteo; right-click for the forecast)
- notesKeep: false
  $name: Notes open Google Keep in the browser, instead of the simple notes on this PC
- dock: off
  $name: Dock for your apps (the bar moves to the top and keeps everything else)
  $options:
  - off: Off (apps stay on the bar)
  - left: At the left
  - bottom: At the bottom
- dockStyle: full
  $name: Dock shape
  $options:
  - full: Full length (always there, windows stop beside it)
  - plank: Floating plank (hides until you touch the edge)
: true
  $name: LocalSend button on the bar (opens LocalSend; shown when it is installed)
- localSendStart: true
  $name: Start LocalSend with FrameShell, hidden in the tray
- musicPlayer: true
  $name: Music player (middle-click the play button for search, songs and music folders)
- quickLook: true
  $name: Quick Look (press Space on a file in Explorer or on the desktop to preview it)
- showDownloads: true
  $name: Downloads tab in the search button's panel (your newest downloads; open, drag out or send them)
- showShelf: true
  $name: Shelf tab in the search button's panel (drop files on the button; open, drag out, zip or send them)
- showWallpaper: false
  $name: Show the wallpaper button (opens a filmstrip of your wallpapers to pick from)
- showWorkspaces: true
  $name: Show the workspace dots (one per Windows desktop; right-click for the saved sets of windows)
- workspaceHotkey: true
  $name: Win+Ctrl+W opens the workspaces panel
- showGaming: false
  $name: Show the gaming mode button (freezes the apps in the list below so the game gets the PC)
- gameApps: "chrome.exe,msedge.exe,firefox.exe,brave.exe,opera.exe,Spotify.exe,WhatsApp.exe,Telegram.exe,Slack.exe,Teams.exe,ms-teams.exe,OneDrive.exe,Dropbox.exe,EXCEL.EXE,WINWORD.EXE,POWERPNT.EXE,Notion.exe"
  $name: Gaming mode freezes these programs (exe names, commas). They wake while you have one in front and resume when the mode ends
- gameAuto: false
  $name: Start gaming mode by itself when a full-screen game starts, and end it when you leave
- gamePower: true
  $name: Gaming mode asks Windows for its best-performance power mode
- gameDnd: true
  $name: Gaming mode turns Do Not Disturb on
- showLaunch: false
  $name: Show the quick-launch button (opens one app of your choice)
- liveStyle: number
  $name: Look of the live buttons
  $options:
  - number: Icon with the live number beside it (under it on a bar at the side)
  - icon: Icon only, tinted by load
  - ring: Ring gauge with the number inside
- liveRate: "1"
  $name: Live buttons refresh every (seconds)
  $options:
  - "1": 1 second
  - "2": 2 seconds
  - "5": 5 seconds
- netUnit: bytes
  $name: Network speed units
  $options:
  - bytes: Bytes per second (MB/s)
  - bits: Bits per second (Mbps)
- weatherUnit: c
  $name: Temperature unit
  $options:
  - c: Celsius
  - f: Fahrenheit
- weatherCity: ""
  $name: Weather city (empty = find it automatically from your IP address)
- launchPath: calc.exe
  $name: Quick-launch app (a program name or a full path)
- gestOn: false
  $name: Touchpad gestures (three and four finger swipes and taps run the actions below)
- gestWin: true
  $name: Turn off Windows' own three and four finger gestures for the finger counts used here (put back when this is off)
- gestSens: medium
  $name: Swipe distance (low, medium or high sensitivity)
- g3Tap: spotlight
  $name: Three-finger tap action
- g3Left: nextwin
  $name: Three-finger swipe left action
- g3Right: prevwin
  $name: Three-finger swipe right action
- g3Up: activities
  $name: Three-finger swipe up action
- g3Down: desktop
  $name: Three-finger swipe down action
- g4Tap: none
  $name: Four-finger tap action
- g4Left: none
  $name: Four-finger swipe left action
- g4Right: none
  $name: Four-finger swipe right action
- g4Up: none
  $name: Four-finger swipe up action
- g4Down: none
  $name: Four-finger swipe down action
- swStyle: carousel
  $name: Window switcher style
  $options:
  - carousel: Card carousel
  - coverflow: Coverflow
  - strip: Icon strip
  - deck: Stacked deck
  - flip3d: Flip 3D
  - fan: Fan
  - filmstrip: Filmstrip
  - tunnel: Time tunnel
  - orbit: Orbit
  - wheel: Vertical wheel
  - stairs: Staircase
  - spotlight: Spotlight stage
  - sidestage: Side stage
  - cinema: Cinema
  - duo: Then and now
  - grid: Grid
  - mosaic: Mosaic
  - list: Title list
  - dock: Magnifying dock
- swAltSame: true
  $name: Alt+Tab uses the same style as the touchpad gestures
- swAltStyle: flip3d
  $name: Alt+Tab switcher style (when it differs from the gestures)
  $options:
  - carousel: Card carousel
  - coverflow: Coverflow
  - strip: Icon strip
  - deck: Stacked deck
  - flip3d: Flip 3D
  - fan: Fan
  - filmstrip: Filmstrip
  - tunnel: Time tunnel
  - orbit: Orbit
  - wheel: Vertical wheel
  - stairs: Staircase
  - spotlight: Spotlight stage
  - sidestage: Side stage
  - cinema: Cinema
  - duo: Then and now
  - grid: Grid
  - mosaic: Mosaic
  - list: Title list
  - dock: Magnifying dock
- swSpeed: normal
  $name: Window switcher animation speed
  $options:
  - slow: Slow
  - normal: Normal
  - fast: Fast
  - instant: Instant
- organiseDownloads: false
  $name: Put new downloads in Date\\Website or App folders
- downloadsLayout: datesite
  $name: Download folder layout
  $options:
  - datesite: Date, then website (Downloads\\2026-12-07\\github.com)
  - sitedate: Website, then date (Downloads\\github.com\\2026-12-07)
- downloadsOther: true
  $name: Also file downloads with no known website or app (under Other)
- downloadsFolder: ""
  $name: Downloads folder (empty = the Windows Downloads folder)
- searchButton: icon
  $name: Search button at the start of the apps (opens Spotlight search)
  $options:
  - off: Off
  - icon: Search icon
  - box: Search box (a wide button on a horizontal bar)
- batteryStyle: ios
  $name: Battery icon style
  $options:
  - ios: macOS (outline, bar inside, lightning bolt while charging)
  - outline: Outline with the percent beside it
  - ring: Ring gauge
  - vertical: Vertical cell
  - pill: Pill bar
  - dots: Row of five dots
  - number: Percent only, with a status dot
  - random: Random (a new one every time the bar restarts)
- barCharacter: none
  $name: Little traveller on the bar (drives end to end and back, behind the icons; on Random, clicking the clock or the battery swaps it through a portal)
  $options:
  - none: Off
  - f1: F1 car
  - bike: Bike
  - astronaut: Astronaut
  - comet: Comet
  - basketball: Basketball (bounces)
  - cat: Cat (walks)
  - ufo: UFO (hovers, sometimes beams down)
  - train: Train (puffs smoke)
  - rocket: Rocket (flies with a flame)
  - dino: Dinosaur (trots)
  - jet: Jet plane (with a contrail)
  - boat: Sailboat (rocks on the waves)
  - skater: Skateboarder (ollies and kickflips)
  - turtle: Turtle (a slow crawl)
  - helicopter: Helicopter (a spinning rotor)
  - bee: Bee (buzzing)
  - balloon: Hot-air balloon (drifting)
  - ghost: Ghost (floaty)
  - random: Random (a new one every time the bar restarts)
- barCharPace: medium
  $name: Traveller speed
  $options:
  - slow: Slow
  - medium: Medium
  - fast: Fast
- barCharReact: true
  $name: The traveller reacts (naps when you are away, hops when a download or copy finishes or the charger goes in)
- lowResource: false
  $name: Low resource mode (turns off the traveller, cursor trail, sound bars and the charging bubble)
- cursorTrail: false
  $name: Cursor trail (a fading line behind the pointer)
- trailStyle: line
  $name: Cursor trail style
  $options:
  - line: Line (a thinning, fading line)
  - ghost: Ghost cursors (faded copies of the pointer)
  - rocket: Rocket flame (a glowing exhaust)
  - sparkle: Sparkle dust (twinkling stars)
  - bubbles: Bubbles (rising soap bubbles)
  - rainbow: Rainbow ribbon
  - neon: Neon glow (a bright glowing line)
  - fire: Fire and smoke (embers that cool into smoke)
  - lightning: Lightning (a crackling bolt)
  - comet: Comet (a bright head, a tapering tail and stars)
  - hearts: Hearts and confetti (drifting down)
  - snow: Snow (flakes sinking slowly)
  - petals: Blossom petals (tumbling down)
  - matrix: Matrix rain (green streaks falling)
  - notes: Music notes (floating up)
  - pixels: Retro pixels (arcade blocks)
  - random: Random (a new one every time the bar restarts)
- trailGradient: true
  $name: Line trail fades to the text colour at its tail
- trailMs: 350
  $name: Cursor trail length in milliseconds
- trailWidth: 6
  $name: Cursor trail thickness in pixels
- trailAccent: true
  $name: Cursor trail uses the accent colour (follows the wallpaper colours too)
- trailColor: ""
  $name: Cursor trail colour when it does not follow the accent
- swAltTab: false
  $name: Alt+Tab opens the window switcher (hold Alt, tap Tab, let go to pick)
- swThumbs: true
  $name: Window switcher shows live previews (off = app icons only)
- swWins: all
  $name: Windows in the switcher
  $options:
  - all: Every window
  - app: One per app
  - desktop: This virtual desktop only
- showCaffeine: true
  $name: Show the caffeine button
- showMic: true
  $name: Show the microphone button
- showVolume: true
  $name: Show the volume button
- showBrightness: true
  $name: Show the brightness button
- showBluetooth: true
  $name: Show the Bluetooth button
- showWifi: true
  $name: Show the Wi-Fi button
- showBattery: true
  $name: Show the battery button
- theme: custom
  $name: Colour theme
  $description: A preset overrides the three colours below. Custom uses them as typed.
  $options:
  - custom: Custom (use the colours below)
  - catppuccin: Catppuccin Mocha
  - nord: Nord
  - gruvbox: Gruvbox
  - dracula: Dracula
  - tokyonight: Tokyo Night
  - rosepine: Rose Pine
  - light: Light
- otherScreens: true
  $name: A smaller bar and the frame on your other screens too
- otherStyle: same
  $name: Look of the bar on the other screens
  $options:
  - same: Same as the main screen
  - solid: One solid bar
  - islands: Floating islands
  - hyprland: Hyprland (dots, clock in the middle)
- otherDots: true
  $name: Other screens: show the workspace dots
- otherApps: true
  $name: Other screens: show the apps open there
- otherClock: true
  $name: Other screens: show the clock
- frameWidth: 10
  $name: Top, right and bottom border thickness (px)
- cornerRadius: 18
  $name: Inner corner radius (px)
- iconSize: 30
  $name: App icon size (px)
- backgroundColor: "#11111b"
  $name: Frame colour (#RRGGBB)
- accentColor: "#89b4fa"
  $name: Accent colour (#RRGGBB)
- textColor: "#cdd6f4"
  $name: Text and glyph colour (#RRGGBB)
- clock24h: true
  $name: 24-hour clock
- clockAmPm: true
  $name: Show AM or PM in the 12-hour clock
- clockSeconds: false
  $name: Show seconds on the clock
- copilotRightCtrl: false
- soundTheme: off
  $name: Sounds for the switcher, overview and focus timer
  $options:
  - off: Off
  - soft: Soft
  - glass: Glass
  - retro: Retro
- soundVolume: 60
  $name: Sound volume
- typeSound: false
  $name: Typing sounds (a typewriter click for every key)
- snippets: false
  $name: Text snippets (type a key such as ;sig and it becomes your saved text; the list is snippets.txt in the FrameShell folder)
- clipHistory: false
  $name: Remember what you copy (clipboard history, kept in memory only)
- clipKeep: 30
  $name: Clipboard entries to keep
- meetingCalendar: ""
  $name: Calendar page for Meeting mode (empty opens the Windows Calendar app)
- researchUrl: https://www.google.com
  $name: Page Research mode opens in the browser
  $name: The Copilot key acts as Right Ctrl (hold it for shortcuts)
- hideTaskbar: true
  $name: Hide the Windows taskbar while this mod runs
  $description: >-
    Keeps it hidden, so it no longer pops up at the screen edge. It comes back when the mod is disabled.
- wheelCycle: true
  $name: Scroll over the app icons to cycle windows
  $description: >-
    Each notch focuses the next or previous window: the running apps in sidebar order, an app's windows together.
- wheelSkipMinimized: false
  $name: Wheel - skip minimized windows
- wheelWrapAround: true
  $name: Wheel - wrap around at the ends
- wheelBrowserTabs: true
  $name: Wheel - step through browser tabs
  $description: >-
    In a browser listed below the wheel goes through its tabs first, then on to the next window.
- wheelBrowsers: "msedge.exe,firefox.exe,helium.exe"
  $name: Wheel - browser executables (comma separated)
- wheelReverse: false
  $name: Wheel - reverse the scrolling direction
- clockShowDay: true
  $name: Clock - show the day of the week (THU)
- clockShowDate: true
  $name: Clock - show the date
- clockDateFormat: d_mmm
  $name: Clock - date format
  $options:
  - d_mmm: 3 Dec
  - mmm_d: Dec 3
  - dd_mm: 03/12
  - mm_dd: 12/03
- hotCornerDelayMs: 150
  $name: Hot corner dwell time (ms)
- hotCornerTopLeft: activities
  $name: Top-left hot corner
  $options:
  - none: Nothing
  - activities: Activities overview (animated window grid)
  - spotlight: Spotlight search
  - taskview: Task View
  - desktop: Show desktop
  - start: Start menu
  - lock: Lock the PC
  - displayoff: Turn the display off
  - prevapp: Switch to the previous app
  - screenshot: Screenshot / snipping (Win+Shift+S)
  - nextwall: Next wallpaper
  - pinnedapps: Pinned apps list
  - pinnedfiles: Pinned files and folders list
  - notes: Meeting and notes window (Notes tab)
  - meetings: Meeting and notes window (Meetings tab)
  - rewrite: Meeting and notes window (Rewrite tab, offline AI)
  - gaming: Gaming mode (freeze the apps in the list)
  - workspaces: Workspaces (saved sets of windows)
- hotCornerTopRight: spotlight
  $name: Top-right hot corner
  $options:
  - none: Nothing
  - activities: Activities overview (animated window grid)
  - spotlight: Spotlight search
  - taskview: Task View
  - desktop: Show desktop
  - start: Start menu
  - lock: Lock the PC
  - displayoff: Turn the display off
  - prevapp: Switch to the previous app
  - screenshot: Screenshot / snipping (Win+Shift+S)
  - nextwall: Next wallpaper
  - pinnedapps: Pinned apps list
  - pinnedfiles: Pinned files and folders list
  - notes: Meeting and notes window (Notes tab)
  - meetings: Meeting and notes window (Meetings tab)
  - rewrite: Meeting and notes window (Rewrite tab, offline AI)
  - gaming: Gaming mode (freeze the apps in the list)
  - workspaces: Workspaces (saved sets of windows)
- hotCornerBottomLeft: pinnedapps
  $name: Bottom-left hot corner
  $options:
  - none: Nothing
  - activities: Activities overview (animated window grid)
  - spotlight: Spotlight search
  - taskview: Task View
  - desktop: Show desktop
  - start: Start menu
  - lock: Lock the PC
  - displayoff: Turn the display off
  - prevapp: Switch to the previous app
  - screenshot: Screenshot / snipping (Win+Shift+S)
  - nextwall: Next wallpaper
  - pinnedapps: Pinned apps list
  - pinnedfiles: Pinned files and folders list
  - notes: Meeting and notes window (Notes tab)
  - meetings: Meeting and notes window (Meetings tab)
  - rewrite: Meeting and notes window (Rewrite tab, offline AI)
  - gaming: Gaming mode (freeze the apps in the list)
  - workspaces: Workspaces (saved sets of windows)
- hotCornerBottomRight: taskview
  $name: Bottom-right hot corner
  $options:
  - none: Nothing
  - activities: Activities overview (animated window grid)
  - spotlight: Spotlight search
  - taskview: Task View
  - desktop: Show desktop
  - start: Start menu
  - lock: Lock the PC
  - displayoff: Turn the display off
  - prevapp: Switch to the previous app
  - screenshot: Screenshot / snipping (Win+Shift+S)
  - nextwall: Next wallpaper
  - pinnedapps: Pinned apps list
  - pinnedfiles: Pinned files and folders list
  - notes: Meeting and notes window (Notes tab)
  - meetings: Meeting and notes window (Meetings tab)
  - rewrite: Meeting and notes window (Rewrite tab, offline AI)
  - gaming: Gaming mode (freeze the apps in the list)
  - workspaces: Workspaces (saved sets of windows)
- overviewBackground: wallpaper
  $name: Activities overview backdrop
  $options:
  - wallpaper: Blurred wallpaper (sharp to blurred as windows glide)
  - acrylic: Blurred live desktop (experimental, drawn by Windows)
  - solid: Flat frame colour
- spotlightHideSystem: true
  $name: Hide Windows system folders from Spotlight file search (WindowsApps, Windows, ProgramData, Recycle Bin)
- spotlightEverything: true
  $name: Spotlight lists files from anywhere (built-in index)
- searchHidden: ""
  $name: Files and folders hidden from Spotlight file search (| between entries; use the settings window)
- spotlightEngine: builtin
  $name: Spotlight search engine
  $description: >-
    Built-in is this mod's own window. Start-menu search hands off to the "Everything & Power Tools in the Start Menu" mod (Win+S).
  $options:
  - startmenu: Hand off to the Start-menu search mod (Win+S)
  - builtin: Built-in search window
- spotlightHotkey: true
  $name: Alt+Space opens Spotlight search
- pinnedApps: [""]
  $name: Pinned apps (full .exe paths)
*/
// ==/WindhawkModSettings==

#include <winsock2.h>
#include <windows.h>
#include <ws2ipdef.h>
#include <iphlpapi.h>
#include <netlistmgr.h>
#include <setupapi.h>
#include <wlanapi.h>
#include <bluetoothapis.h>
#include <roapi.h>
#include <winstring.h>
#include <windows.devices.radios.h>
#include <exception>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Media.Control.h>
#include <winrt/Windows.Media.Ocr.h>
#include <winrt/Windows.Graphics.Imaging.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.Data.Json.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <tlhelp32.h>
#include <shlobj.h>
#include <commctrl.h>
#include <uxtheme.h>
#include <winrt/Windows.Data.Pdf.h>
#include <winrt/Windows.Storage.h>
#include <shobjidl.h>
#include <exdisp.h>
#include <shlguid.h>
#include <mfplay.h>
#include <set>
#include <deque>
#include <atomic>
#include <winhttp.h>
#include <wbemidl.h>
#include <highlevelmonitorconfigurationapi.h>
#include <physicalmonitorenumerationapi.h>
#include <shlwapi.h>
#include <shellapi.h>
#include <shlobj.h>
#include <sddl.h>
#include <propsys.h>
#include <commoncontrols.h>
#include <dwmapi.h>
#include <d2d1.h>
#include <d3d11.h>
#include <dcomp.h>
#include <dxgi1_2.h>
#include <condition_variable>
#include <memory>
#include <dwrite_3.h>
#include <wincodec.h>
#include <tlhelp32.h>
#include <pdh.h>
#include <pdhmsg.h>
#include <powrprof.h>
#include <psapi.h>
#include <winioctl.h>
#include <winspool.h>
#include <hidsdi.h>
#include <hidpi.h>
#include <uiautomation.h>
#include <mmdeviceapi.h>
#include <endpointvolume.h>
#include <audioclient.h>

#include <algorithm>
#include <commctrl.h>
#include <unordered_set>
#include <string_view>
#include <tuple>
#include <ctime>
#include <random>
#include <exception>
#include <cmath>
#include <utility>
#include <optional>
#include <map>
#include <mutex>
#include <thread>
#include <string>
#include <vector>

// ---------------------------------------------------------------- settings
struct Settings {
    bool otherScreens = true, otherDots = true, otherApps = true, otherClock = true;
    int otherStyle = 0;  // 0 same as the main bar, 1 solid, 2 islands, 3 Hyprland
    int barWidth, frameWidth, cornerRadius, iconSize, hotDelay, buttonSize, barOpacity, nameMorphMs;
    int barSide = 0;  // 0 left 1 top 2 right 3 bottom
    bool barHz = false;
    bool autoHide, smartHide, hideOnDesktop, barBlur, accentButtons, squeeze, macIcons, showMedia, showPomo, showDnd, pomoDnd, showTray;
    int iconSet = 0;  // a row of kIcons, or kWinGlyphs
    bool showWork = true, workKey = true, showGame = false, gameAuto = false, gamePower = true, gameDnd = true;
    std::wstring gameApps;
    bool showCpu = false, showRam = false, showDisk = false, showTemp = false, showWatt = false, showNet = false, showWeather = false, showLaunch = false, showWall = false, netBits = false, wxF = false;
    int liveStyle = 0, liveRate = 1;  // look: 0 icon + number, 1 icon tinted by load, 2 ring; refresh seconds
    std::wstring wxCity, launchPath;
    bool gestOn = false, gestWin = true;
    float gestSwipe = .2f;  // swipe length in pad widths
    std::wstring gestAct[2][5];  // [three, four fingers][tap, left, right, up, down]
    int swStyle = 0, swAltStyle = 4, swSpeed = 1, swWins = 0;  // window switcher: look, spring speed, which windows
    bool swThumbs = true, swAltTab = false, swAltSame = true;
    bool trail = false;  // cursor trail
    int trailMs = 350, trailW = 6;
    int trailStyle = 0;  // 0 line, 1 ghost cursors, 2 rocket flame
    int soundTheme = 0, soundVolume = 60;  // 0 off, 1 soft, 2 glass, 3 retro
    bool typeSound = false, snippets = false;
    bool barCharReact = true, barCharRandom = false;  // Random: clicking the clock or the battery swaps the figure
    int barChar = 0, barCharSpeed = 60;  // the little traveller on the bar: 0 off, 1 F1 car, 2 bike, 3 astronaut, 4 comet, 5 basketball, 6 cat, 7 UFO, 8 train, 9 rocket
    bool dlOrg = false, dlSiteFirst = false, dlOther = true, spotQuiet = true, meetNotify = true, showMeet = true, notesKeep = false, showShelf = true, quickLook = true, showSend = false, dockPlank = false, showDownloads = true;
    int meetLead = 10;
    std::vector<std::wstring> hide;  // lower case; a path hides that file or folder and what is in it, a plain name hides every item with that name
    std::wstring dlRoot;
    bool trailGrad = true;
    D2D1_COLOR_F trailCol{};
    bool trailAccent = true;
    int clockPos = 0;  // 0 end of the bar, 1 start, 2 centre
    bool wgOn = false, wgSec = true, wgWx = true, wgOut = true, visW = false, visB = false, visF = false;
    std::wstring wgFont;
    bool wgSong = true, wgPins = true, wgStat = true;
    int wgStyle = 0, wgCol = 0, visStyle = 0, visGain = 100;
    bool hyprCpu = true, hyprRam = true, hyprBat = true, hyprDisk = true;  // its gauges
    bool hypr = false, hyprApps = false;  // the Hyprland look
    bool islandAccent = true, islandFloat = false;
    bool islands = false;  // floating islands instead of one bar
    int meetPos = 3;  // the Meetings button: 0 start, 1 centre, 2 end of the bar, 3 inside the quick-settings stack
    int appsPos = 0, qsPos = 2;  // the apps and the quick-settings stack: 0 start, 1 centre, 2 end
    std::wstring calFeeds;
    bool wallOn = false, wallShuffle = true;  // wallpaper engine
    std::wstring wallFolder, wallTrans;
    int wallMin = 10, wallMs = 900;
    bool vividText = true;  // text pushed to bright or dark by the background
    bool autoCol = true;  // colours follow the wallpaper
    int glassFx = 0, glassBlur = 60, glassTint = 50, glassEdge = 50;  // glass: 0 off 1 frosted 2 clear 3 liquid 4 mica
    int actStyle = 1;  // the activity bubbles: 0 off 1 filling 2 ring
    D2D1_COLOR_F actCol[5];  // bubble colour per activity: [1] charge [2] download [3] copy [4] busy
    bool actCharge, actDownload, actCopy, actBusy;
    std::wstring actApps;
    int pomoWork = 25, pomoBreak = 5;
    bool showClock, showCaf, showMic, showVol, showBri, showBt, showWifi, showBat;
    bool musicPlayer = true;
    int dock = 0;  // the apps dock: 0 off, 1 left, 2 bottom
    int batStyle = 0, searchBtn = 1;  // 0 off, 1 icon, 2 box
    bool clockAmPm = true, clockSec = false, barRight, clock24h, spotHotkey, showDay, showDate, wheelCycle, wheelSkipMin, wheelWrap, wheelReverse, wheelTabs, hideTaskbar, spotEverything, spotFiles, copilotCtrl = false, clipHistory = false;
    int clipKeep = 30;
    std::wstring meetingCal, researchUrl;
    std::wstring browsers;  // exe names whose tabs the wheel steps through
    int ovMode;  // overview backdrop: 0 blurred wallpaper, 1 acrylic, 2 flat
    std::wstring datePattern;
    D2D1_COLOR_F bg, accent, text;
    std::wstring corner[4];  // TL, TR, BL, BR
    std::vector<std::wstring> pinned;
} g_s;
// Islands that float: the frame runs along the bar's edge too, then a gap, the islands, and the same gap again
static const int kFloatGap = 4;
static int FloatB() { return g_s.barWidth - g_s.frameWidth - 2 * kFloatGap; }  // how thick the islands are
static bool Floats() { return g_s.islandFloat && g_s.islands && g_s.frameWidth > 0 && FloatB() >= 20; }
static D2D1_COLOR_F g_acFrom[3], g_acTo[3];  // wallpaper colours: bg, accent, text; blending from -> to
static bool g_acHave, g_acAnim;
static int g_glassGen;  // bumped when the glass settings or the wallpaper change, so cached glass is rebuilt

static D2D1_COLOR_F ParseColor(PCWSTR s, D2D1_COLOR_F fallback) {
    if (*s == L'#') s++;
    if (wcslen(s) != 6) return fallback;
    wchar_t* end;
    unsigned long v = wcstoul(s, &end, 16);
    if (*end) return fallback;
    return D2D1::ColorF((v >> 16 & 255) / 255.f, (v >> 8 & 255) / 255.f, (v & 255) / 255.f, 1.f);
}

static std::wstring StrSetting(PCWSTR name) {
    PCWSTR v = Wh_GetStringSetting(name);
    std::wstring r = v;
    Wh_FreeStringSetting(v);
    return r;
}

// Pinned files and folders live in the mod's storage (settings can't be written by a mod), one path per line.
// Drop a file or folder on the sidebar to pin it, right-click to unpin.
static std::vector<std::wstring> g_files;
static std::vector<std::wstring> g_shelf;  // the files on the shelf, newest first
static HWND g_shelfWnd;  // its popup, which also shows the newest downloads
static bool g_shelfDl;
static bool g_shelfDragging;  // the panel stays up while a file is dragged out of it
static bool g_spotHub;        // the search box was opened from the bar button, with the Shelf and Downloads tabs
static int g_spotTab;         // 0 Search, 1 Shelf, 2 Downloads
static void DrawSpot(float anim = 1);
static void HideSpot();
static void OpenSpot(bool hub = false);
static void ShelfLoad();
static void LocalSendLoad();
static void LocalSendOpen();
namespace ql { static void Start(); }  // Quick Look

static void LoadFiles() {
    g_files.clear();
    std::vector<WCHAR> buf(32768);
    Wh_GetStringValue(L"pinnedFiles", buf.data(), buf.size());
    std::wstring all = buf.data(), line;
    for (WCHAR c : all + L"\n") {
        if (c != L'\n') { line += c; continue; }
        if (!line.empty()) g_files.push_back(line);
        line.clear();
    }
}

static void SaveFiles() {
    std::wstring all;
    for (auto& f : g_files) all += f + L"\n";
    Wh_SetStringValue(L"pinnedFiles", all.c_str());
}

// Tray apps pinned to the bar (their icon sits beside the quick-settings buttons), one exe path per line.
static std::vector<std::wstring> g_trayPins;

static void LoadTrayPins() {
    g_trayPins.clear();
    std::vector<WCHAR> buf(8192);
    Wh_GetStringValue(L"trayPins", buf.data(), buf.size());
    std::wstring line;
    for (WCHAR c : std::wstring(buf.data()) + L"\n") {
        if (c != L'\n') { line += c; continue; }
        if (!line.empty()) g_trayPins.push_back(line);
        line.clear();
    }
}

static void SaveTrayPins() {
    std::wstring all;
    for (auto& f : g_trayPins) all += f + L"\n";
    Wh_SetStringValue(L"trayPins", all.c_str());
}

// Pins made from the right-click menu live in the mod's storage on top of the "Pinned apps" setting:
// paths added and paths removed, one per line.
static std::vector<std::wstring> g_pinAdd, g_pinDel;

static std::vector<std::wstring> LoadList(PCWSTR key) {
    std::vector<std::wstring> v;
    std::vector<WCHAR> buf(32768);
    Wh_GetStringValue(key, buf.data(), buf.size());
    std::wstring line;
    for (WCHAR c : std::wstring(buf.data()) + L"\n") {
        if (c != L'\n') { line += c; continue; }
        if (!line.empty()) v.push_back(line);
        line.clear();
    }
    return v;
}

static void SaveList(PCWSTR key, const std::vector<std::wstring>& v) {
    std::wstring all;
    for (auto& s : v) all += s + L"\n";
    Wh_SetStringValue(key, all.c_str());
}

static int FindPath(const std::vector<std::wstring>& v, const std::wstring& p) {
    for (size_t i = 0; i < v.size(); i++) if (_wcsicmp(v[i].c_str(), p.c_str()) == 0) return (int)i;
    return -1;
}

static void ApplyPinStore() {
    g_pinAdd = LoadList(L"pinsAdd");
    g_pinDel = LoadList(L"pinsDel");
    for (auto& p : g_pinAdd) if (FindPath(g_s.pinned, p) < 0) g_s.pinned.push_back(p);
    for (auto& p : g_pinDel) if (int i = FindPath(g_s.pinned, p); i >= 0) g_s.pinned.erase(g_s.pinned.begin() + i);
}

static void TogglePin(const std::wstring& exe) {
    int i = FindPath(g_s.pinned, exe), j;
    if (i >= 0) {
        g_s.pinned.erase(g_s.pinned.begin() + i);
        if ((j = FindPath(g_pinAdd, exe)) >= 0) g_pinAdd.erase(g_pinAdd.begin() + j);
        g_pinDel.push_back(exe);
    } else {
        g_s.pinned.push_back(exe);
        g_pinAdd.push_back(exe);
        if ((j = FindPath(g_pinDel, exe)) >= 0) g_pinDel.erase(g_pinDel.begin() + j);
    }
    SaveList(L"pinsAdd", g_pinAdd);
    SaveList(L"pinsDel", g_pinDel);
}

// The program a .lnk shortcut points to ("" if it can't be read, e.g. a Store app).
static std::wstring LnkTarget(PCWSTR lnk) {
    std::wstring r;
    IShellLinkW* sl = nullptr;
    if (SUCCEEDED(CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&sl)))) {
        IPersistFile* pf = nullptr;
        if (SUCCEEDED(sl->QueryInterface(IID_PPV_ARGS(&pf)))) {
            WCHAR t[MAX_PATH * 2];
            if (SUCCEEDED(pf->Load(lnk, STGM_READ)) && SUCCEEDED(sl->Resolve(nullptr, SLR_NO_UI | SLR_NOSEARCH)) &&
                SUCCEEDED(sl->GetPath(t, ARRAYSIZE(t), nullptr, 0)))
                r = t;
            pf->Release();
        }
        sl->Release();
    }
    return r;
}

static const int kWinGlyphs = 8;  // the icon style after the drawn sets: Windows' own glyphs
enum Kind { K_APP, K_MIC, K_VOL, K_CAF, K_CLOCK, K_BAT, K_WIFI, K_BT, K_BRI, K_FILE, K_PINAPPS, K_PINFILES, K_MEDIA, K_POMO, K_DND, K_TRAY, K_MEDPREV, K_MEDNEXT, K_TRAYPIN, K_CPU, K_NET, K_WEATHER, K_LAUNCH, K_MEET, K_SEARCH, K_WALL, K_GAME, K_WORK, K_RAM, K_DISK, K_POWER, K_VBAR, K_TEMP, K_WATT, K_QS, K_LSEND };

// Order of the bar buttons, from the start of the bar to the clock. The "buttonOrder" setting is the base; a
// Shift+drag on the bar saves a personal order in the mod's storage, which wins until the setting itself changes.
static const struct { Kind k; PCWSTR name; } kBtnNames[] = {
    {K_BAT, L"battery"}, {K_WIFI, L"wifi"}, {K_BT, L"bluetooth"}, {K_BRI, L"brightness"}, {K_VOL, L"volume"}, {K_MIC, L"mic"},
    {K_CAF, L"caffeine"}, {K_DND, L"dnd"}, {K_POMO, L"pomodoro"}, {K_MEDIA, L"media"}, {K_TRAY, L"tray"},
    {K_CPU, L"cpu"}, {K_RAM, L"ram"}, {K_DISK, L"disk"}, {K_TEMP, L"temp"}, {K_WATT, L"power"}, {K_NET, L"net"}, {K_WEATHER, L"weather"}, {K_LAUNCH, L"launch"}, {K_MEET, L"meeting"}, {K_WALL, L"wallpaper"}, {K_GAME, L"gaming"}, {K_LSEND, L"localsend"},
};
static std::vector<Kind> g_btnOrder;
static std::wstring g_btnOrderBase;

static std::wstring OrderToString() {
    std::wstring s;
    for (Kind k : g_btnOrder)
        for (auto& n : kBtnNames)
            if (n.k == k) s += (s.empty() ? L"" : L",") + std::wstring(n.name);
    return s;
}

static void LoadMeets();
static bool MeetSoon();
static void LoadLayout();

static void LoadOrder() {
    g_btnOrderBase = StrSetting(L"buttonOrder");
    LoadLayout();
    std::vector<WCHAR> buf(512, 0), base(512, 0);
    Wh_GetStringValue(L"orderOver", buf.data(), buf.size());
    Wh_GetStringValue(L"orderBase", base.data(), base.size());
    std::wstring src = buf[0] && g_btnOrderBase == base.data() ? buf.data() : g_btnOrderBase.c_str(), name;
    g_btnOrder.clear();
    for (WCHAR c : src + L",") {
        if (c != L',' && c != L' ') { name += (WCHAR)towlower(c); continue; }
        for (auto& n : kBtnNames)
            if (name == n.name && std::find(g_btnOrder.begin(), g_btnOrder.end(), n.k) == g_btnOrder.end()) g_btnOrder.push_back(n.k);
        name.clear();
    }
    for (auto& n : kBtnNames)  // buttons added in later versions are not in an older saved order: they go last
        if (std::find(g_btnOrder.begin(), g_btnOrder.end(), n.k) == g_btnOrder.end()) {
            const bool meter = n.k == K_RAM || n.k == K_DISK || n.k == K_TEMP || n.k == K_WATT;  // these go beside the CPU, in the order of the list
            g_btnOrder.insert(meter ? std::find(g_btnOrder.begin(), g_btnOrder.end(), (&n - 1)->k) + 1 : g_btnOrder.end(), n.k);
        }
}

// A choice made in a button's right-click menu lasts until the same setting is changed in the settings window
// (the value the setting had then is kept beside it, as with the button order).
static std::wstring Ovr(PCWSTR key, const std::wstring& cur) {
    WCHAR v[64] = L"", b[64] = L"";
    Wh_GetStringValue((std::wstring(L"ovr_") + key).c_str(), v, 64);
    Wh_GetStringValue((std::wstring(L"ovrb_") + key).c_str(), b, 64);
    return v[0] && cur == b ? std::wstring(v) : cur;
}
static void OvrSave(PCWSTR key, const std::wstring& cur, const std::wstring& val) {
    Wh_SetStringValue((std::wstring(L"ovr_") + key).c_str(), val.c_str());
    Wh_SetStringValue((std::wstring(L"ovrb_") + key).c_str(), cur.c_str());
}


// Your own arrangement, made on the Layout page of Settings: every item with its place (0 start, 1 centre, 2 end), in order.
// Empty: the older separate settings decide, as before.
static std::vector<std::pair<Kind, int>> g_layout;
static std::wstring g_layoutBase;
static const struct { Kind k; PCWSTR name; } kOtherNames[] = {{K_SEARCH, L"search"}, {K_APP, L"apps"}, {K_WORK, L"workspaces"}, {K_CLOCK, L"clock"}};
static PCWSTR LayoutName(Kind k) {
    for (auto& n : kOtherNames) if (n.k == k) return n.name;
    for (auto& n : kBtnNames) if (n.k == k) return n.name;
    return L"";
}
static void LoadLayout() {
    g_layout.clear();
    g_layoutBase = StrSetting(L"barLayout");
    std::vector<WCHAR> over(1024, 0), base(1024, 0);  // a Shift+drag on the bar lasts until the list is changed in Settings
    Wh_GetStringValue(L"layoutOver", over.data(), over.size());
    Wh_GetStringValue(L"layoutBase", base.data(), base.size());
    const std::wstring src = over[0] && g_layoutBase == base.data() ? over.data() : g_layoutBase.c_str();
    if (src.empty()) return;
    std::wstring word;
    auto add = [](const std::wstring& name, int r) {
        auto put = [&](Kind k) { if (std::none_of(g_layout.begin(), g_layout.end(), [&](auto& x) { return x.first == k; })) g_layout.push_back({k, r}); };
        for (auto& n : kOtherNames) if (name == n.name) put(n.k);
        for (auto& n : kBtnNames) if (name == n.name) put(n.k);
    };
    for (WCHAR c : src + L",")
        if (c != L',' && c != L' ') word += (WCHAR)towlower(c);
        else if (!word.empty()) {
            const size_t q = word.find(L':');
            const wchar_t at = q == std::wstring::npos || q + 1 >= word.size() ? L'e' : word[q + 1];
            add(word.substr(0, q), at == L's' ? 0 : at == L'c' ? 1 : 2);
            word.clear();
        }
    for (auto& n : kOtherNames) add(n.name, 2);  // an item the list does not name (a later version's) goes to the end
    for (auto& n : kBtnNames) add(n.name, 2);
}
static void SaveLayout() {
    std::wstring s;
    for (auto& [k, r] : g_layout) s += (s.empty() ? L"" : L",") + std::wstring(LayoutName(k)) + (r == 0 ? L":s" : r == 1 ? L":c" : L":e");
    Wh_SetStringValue(L"layoutOver", s.c_str());
    Wh_SetStringValue(L"layoutBase", g_layoutBase.c_str());
}

static void SaveOrder() {
    Wh_SetStringValue(L"orderOver", OrderToString().c_str());
    Wh_SetStringValue(L"orderBase", g_btnOrderBase.c_str());
}

// Text on a dark background goes nearly white, on a light one nearly black, keeping a trace of its own hue
static D2D1_COLOR_F Vivid(D2D1_COLOR_F t, D2D1_COLOR_F bg) {
    if (!g_s.vividText) return t;
    float lum = .2126f * bg.r + .7152f * bg.g + .0722f * bg.b, k = lum < .5f ? 1.f : 0.f, m = lum < .5f ? .72f : .8f;
    return D2D1::ColorF(t.r + (k - t.r) * m, t.g + (k - t.g) * m, t.b + (k - t.b) * m, 1);
}
static void LoadSettings() {
    {
        std::wstring bs = StrSetting(L"barSide");
        g_s.barSide = bs == L"right" ? 2 : bs == L"top" ? 1 : bs == L"bottom" ? 3 : 0;
        { const std::wstring d = StrSetting(L"dock"); g_s.dock = d == L"left" ? 1 : d == L"bottom" ? 2 : 0; }
        g_s.musicPlayer = Wh_GetIntSetting(L"musicPlayer") != 0;
        g_s.dockPlank = StrSetting(L"dockStyle") == L"plank";
        if (g_s.dock) g_s.barSide = 1;  // with a dock the bar is the top bar
        g_s.barRight = g_s.barSide == 2;
        g_s.barHz = g_s.barSide == 1 || g_s.barSide == 3;
    }
    g_s.autoHide = Wh_GetIntSetting(L"autoHide") != 0;
    g_s.smartHide = Wh_GetIntSetting(L"smartHide") != 0;
    g_s.hideOnDesktop = Wh_GetIntSetting(L"hideOnDesktop") != 0;
    { const std::wstring v = StrSetting(L"nameSpeed"); g_s.nameMorphMs = v == L"slow" ? 700 : v == L"fast" ? 220 : 400; }
    g_s.barBlur = Wh_GetIntSetting(L"barBlur") != 0;
    g_s.buttonSize = std::clamp((int)Wh_GetIntSetting(L"buttonSize"), 16, 48);
    g_s.barOpacity = std::clamp((int)Wh_GetIntSetting(L"barOpacity"), 10, 100);
    LoadOrder();
    {
        static const PCWSTR kSets[] = {L"macos", L"hyprland", L"arch", L"gnome", L"phosphor", L"lucide", L"material", L"pixel", L"glyph", L"glyphbold"};
        const std::wstring is = StrSetting(L"iconStyle");
        g_s.iconSet = 0;  // the line, filled and duotone styles of older versions become macOS
        for (int i = 0; i < (int)ARRAYSIZE(kSets); i++) if (is == kSets[i]) g_s.iconSet = std::min(i, kWinGlyphs);
        g_s.macIcons = g_s.iconSet != kWinGlyphs;
    }
    auto flag = [](PCWSTR k) { return Ovr(k, std::to_wstring(Wh_GetIntSetting(k) != 0)) == L"1"; };
    g_s.showCpu = flag(L"showCpu"); g_s.showRam = flag(L"showRam"); g_s.showDisk = flag(L"showDisk"); g_s.showTemp = flag(L"showTemp"); g_s.showWatt = flag(L"showWatt");
    g_s.hyprCpu = flag(L"hyprCpu"); g_s.hyprRam = flag(L"hyprRam"); g_s.hyprBat = flag(L"hyprBattery"); g_s.hyprDisk = flag(L"hyprDisk");
    g_s.showNet = flag(L"showNet");
    g_s.showWeather = flag(L"showWeather");
    g_s.notesKeep = flag(L"notesKeep");
    g_s.showShelf = flag(L"showShelf");
    g_s.quickLook = flag(L"quickLook");
    g_s.showDownloads = flag(L"showDownloads");
    g_s.showLaunch = flag(L"showLaunch");
    g_s.showWall = flag(L"showWallpaper");
    g_s.showGame = flag(L"showGaming");
    g_s.showWork = flag(L"showWorkspaces");
    g_s.workKey = flag(L"workspaceHotkey");
    g_s.gameAuto = flag(L"gameAuto");
    g_s.gamePower = flag(L"gamePower");
    g_s.gameDnd = flag(L"gameDnd");
    g_s.gameApps = StrSetting(L"gameApps");
    {
        std::wstring ls = StrSetting(L"liveStyle");
        g_s.liveStyle = ls == L"icon" ? 1 : ls == L"ring" ? 2 : 0;
        g_s.liveRate = std::clamp(_wtoi(Ovr(L"liveRate", StrSetting(L"liveRate")).c_str()), 1, 5);
        g_s.netBits = Ovr(L"netUnit", StrSetting(L"netUnit")) == L"bits";
        g_s.wxF = Ovr(L"weatherUnit", StrSetting(L"weatherUnit")) == L"f";
        g_s.wxCity = StrSetting(L"weatherCity");
        g_s.launchPath = StrSetting(L"launchPath");
        if (g_s.launchPath.empty()) g_s.launchPath = L"calc.exe";
    }
    g_s.gestOn = Wh_GetIntSetting(L"gestOn") != 0;
    g_s.gestWin = Wh_GetIntSetting(L"gestWin") != 0;
    {
        std::wstring gs = StrSetting(L"gestSens");
        g_s.gestSwipe = gs == L"low" ? .3f : gs == L"high" ? .12f : .2f;
        static const PCWSTR kG[2][5] = {{L"g3Tap", L"g3Left", L"g3Right", L"g3Up", L"g3Down"}, {L"g4Tap", L"g4Left", L"g4Right", L"g4Up", L"g4Down"}};
        for (int i = 0; i < 2; i++) for (int j = 0; j < 5; j++) g_s.gestAct[i][j] = StrSetting(kG[i][j]);
    }
    {
        std::wstring st = StrSetting(L"swStyle"), sp = StrSetting(L"swSpeed"), sw = StrSetting(L"swWins");
        auto styleOf = [](const std::wstring& s) {
            static const PCWSTR kN[] = {L"carousel", L"coverflow", L"strip", L"deck", L"flip3d", L"fan", L"filmstrip", L"tunnel", L"orbit", L"wheel", L"stairs", L"spotlight", L"sidestage", L"cinema", L"duo", L"grid", L"mosaic", L"list", L"dock"};  // in the order of SwPlace
            for (int i = 0; i < (int)ARRAYSIZE(kN); i++) if (s == kN[i]) return i;
            return 0;
        };
        g_s.swStyle = styleOf(st);
        g_s.swAltStyle = styleOf(StrSetting(L"swAltStyle"));
        g_s.swAltSame = Wh_GetIntSetting(L"swAltSame") != 0;
        g_s.swSpeed = sp == L"slow" ? 0 : sp == L"fast" ? 2 : sp == L"instant" ? 3 : 1;
        g_s.swWins = sw == L"app" ? 1 : sw == L"desktop" ? 2 : 0;
        g_s.swThumbs = Wh_GetIntSetting(L"swThumbs") != 0;
        g_s.swAltTab = Wh_GetIntSetting(L"swAltTab") != 0;
        g_s.trail = Wh_GetIntSetting(L"cursorTrail") != 0;
        g_s.trailMs = std::clamp((int)Wh_GetIntSetting(L"trailMs"), 50, 3000);
        g_s.trailW = std::clamp((int)Wh_GetIntSetting(L"trailWidth"), 1, 40);
        { std::wstring ts = StrSetting(L"trailStyle"); g_s.trailStyle = ts == L"ghost" ? 1 : ts == L"rocket" ? 2 : ts == L"sparkle" ? 3 : ts == L"bubbles" ? 4 : ts == L"rainbow" ? 5 : ts == L"neon" ? 6 : ts == L"fire" ? 7 : ts == L"lightning" ? 8 : ts == L"comet" ? 9 : ts == L"hearts" ? 10 : ts == L"snow" ? 11 : ts == L"petals" ? 12 : ts == L"matrix" ? 13 : ts == L"notes" ? 14 : ts == L"pixels" ? 15 : ts == L"random" ? (int)(GetTickCount64() % 16) : 0; }
        { std::wstring bc = StrSetting(L"barCharacter"); g_s.barChar = bc == L"f1" ? 1 : bc == L"bike" ? 2 : bc == L"astronaut" ? 3 : bc == L"comet" ? 4 : bc == L"basketball" ? 5 : bc == L"cat" ? 6 : bc == L"ufo" ? 7 : bc == L"train" ? 8 : bc == L"rocket" ? 9 : bc == L"dino" ? 10 : bc == L"jet" ? 11 : bc == L"boat" ? 12 : bc == L"skater" ? 13 : bc == L"turtle" ? 14 : bc == L"helicopter" ? 15 : bc == L"bee" ? 16 : bc == L"balloon" ? 17 : bc == L"ghost" ? 18 : bc == L"random" ? 1 + (int)(GetTickCount64() / 7 % 18) : 0; g_s.barCharRandom = bc == L"random"; }
        g_s.barCharReact = Wh_GetIntSetting(L"barCharReact") != 0;
        { std::wstring bp = StrSetting(L"barCharPace"); g_s.barCharSpeed = bp == L"slow" ? 40 : bp == L"fast" ? 160 : 80; }  // pixels per second
        g_s.trailGrad = Wh_GetIntSetting(L"trailGradient") != 0;
        g_s.dlOrg = Wh_GetIntSetting(L"organiseDownloads") != 0;
        g_s.hide.clear();
        {
            std::wstring hs = StrSetting(L"searchHidden");
            for (size_t i = 0; i <= hs.size();) {
                size_t j = hs.find(L'|', i);
                if (j == std::wstring::npos) j = hs.size();
                std::wstring e = hs.substr(i, j - i);
                for (auto& c : e) { c = towlower(c); if (c == L'/') c = L'\\'; }
                while (!e.empty() && e.back() == L'\\') e.pop_back();
                if (!e.empty()) g_s.hide.push_back(e);
                i = j + 1;
            }
        }
        g_s.dlRoot = StrSetting(L"downloadsFolder");
        g_s.dlSiteFirst = StrSetting(L"downloadsLayout") == L"sitedate";
        g_s.dlOther = Wh_GetIntSetting(L"downloadsOther") != 0;
    }
    g_s.accentButtons = Wh_GetIntSetting(L"accentButtons") != 0;
    g_s.squeeze = Wh_GetIntSetting(L"squeezeBar") != 0;
    {
        std::wstring as = StrSetting(L"activeBarStyle");
        g_s.actStyle = as == L"off" ? 0 : as == L"ring" ? 2 : 1;  // the glow styles of older versions become the filling bubble
        g_s.actCol[1] = ParseColor(StrSetting(L"activeChargeColor").c_str(), D2D1::ColorF(0xa6e3a1));
        g_s.actCol[2] = ParseColor(StrSetting(L"activeDownloadColor").c_str(), D2D1::ColorF(0x89b4fa));
        g_s.actCol[3] = ParseColor(StrSetting(L"activeCopyColor").c_str(), D2D1::ColorF(0xf9e2af));
        g_s.actCol[4] = ParseColor(StrSetting(L"activeBusyColor").c_str(), D2D1::ColorF(0xcba6f7));
        g_s.actCharge = Wh_GetIntSetting(L"activeCharge") != 0;
        g_s.actDownload = Wh_GetIntSetting(L"activeDownload") != 0;
        g_s.actCopy = Wh_GetIntSetting(L"activeCopy") != 0;
        g_s.actBusy = Wh_GetIntSetting(L"activeBusy") != 0;
        g_s.actApps = StrSetting(L"activeBusyApps");
    }
    {
        std::wstring ge = StrSetting(L"glassEffect");
        g_s.glassFx = ge == L"frosted" ? 1 : ge == L"clear" ? 2 : ge == L"liquid" ? 3 : ge == L"mica" ? 4 : 0;
        g_s.glassBlur = std::clamp((int)Wh_GetIntSetting(L"glassBlur"), 0, 100);
        g_s.glassTint = std::clamp((int)Wh_GetIntSetting(L"glassTint"), 0, 100);
        g_s.glassEdge = std::clamp((int)Wh_GetIntSetting(L"glassEdge"), 0, 100);
        g_glassGen++;
    }
    g_s.wallOn = Wh_GetIntSetting(L"wallpaperOn") != 0;
    g_s.wallFolder = StrSetting(L"wallpaperFolder");
    g_s.wallTrans = StrSetting(L"wallpaperTransition");
    g_s.wallMin = std::clamp((int)Wh_GetIntSetting(L"wallpaperMinutes"), 0, 1440);
    g_s.wallMs = std::clamp((int)Wh_GetIntSetting(L"wallpaperMs"), 100, 5000);
    g_s.wallShuffle = Wh_GetIntSetting(L"wallpaperShuffle") != 0;
    g_s.showMedia = Wh_GetIntSetting(L"showMedia") != 0;
    g_s.showTray = Wh_GetIntSetting(L"showTray") != 0;
    g_s.calFeeds = StrSetting(L"calendarFeeds");
    g_s.meetNotify = Wh_GetIntSetting(L"meetingNotify") != 0;
    g_s.showMeet = Wh_GetIntSetting(L"showMeeting") != 0;
    LoadMeets();
    g_s.meetLead = std::clamp((int)Wh_GetIntSetting(L"meetingLeadMin"), 1, 120);
    g_s.showPomo = Wh_GetIntSetting(L"showPomodoro") != 0;
    g_s.showDnd = Wh_GetIntSetting(L"showDoNotDisturb") != 0;
    g_s.pomoDnd = Wh_GetIntSetting(L"pomodoroDnd") != 0;
    g_s.pomoWork = std::clamp(Wh_GetIntSetting(L"pomodoroWork"), 1, 180);
    g_s.pomoBreak = std::clamp(Wh_GetIntSetting(L"pomodoroBreak"), 1, 60);
    g_s.showClock = Wh_GetIntSetting(L"showClock") != 0;
    g_s.showCaf = Wh_GetIntSetting(L"showCaffeine") != 0;
    g_s.showMic = Wh_GetIntSetting(L"showMic") != 0;
    g_s.showVol = Wh_GetIntSetting(L"showVolume") != 0;
    g_s.showBri = Wh_GetIntSetting(L"showBrightness") != 0;
    g_s.showBt = Wh_GetIntSetting(L"showBluetooth") != 0;
    g_s.showWifi = Wh_GetIntSetting(L"showWifi") != 0;
    g_s.showBat = Wh_GetIntSetting(L"showBattery") != 0;
    g_s.barWidth = std::clamp((int)Wh_GetIntSetting(L"barWidth"), 20, 200);
    g_s.otherScreens = Wh_GetIntSetting(L"otherScreens") != 0;
    g_s.otherDots = Wh_GetIntSetting(L"otherDots") != 0;
    g_s.otherApps = Wh_GetIntSetting(L"otherApps") != 0;
    g_s.otherClock = Wh_GetIntSetting(L"otherClock") != 0;
    { std::wstring o = StrSetting(L"otherStyle"); g_s.otherStyle = o == L"solid" ? 1 : o == L"islands" ? 2 : o == L"hyprland" ? 3 : 0; }
    g_s.frameWidth = std::clamp((int)Wh_GetIntSetting(L"frameWidth"), 0, 100);
    g_s.cornerRadius = std::clamp((int)Wh_GetIntSetting(L"cornerRadius"), 0, 80);
    g_s.iconSize = std::clamp((int)Wh_GetIntSetting(L"iconSize"), 12, g_s.barWidth - 8);
    g_s.hotDelay = std::clamp((int)Wh_GetIntSetting(L"hotCornerDelayMs"), 0, 5000);
    g_s.clock24h = Wh_GetIntSetting(L"clock24h") != 0;
    g_s.clockAmPm = Wh_GetIntSetting(L"clockAmPm") != 0;
    { std::wstring bs = StrSetting(L"batteryStyle"); g_s.batStyle = bs == L"outline" ? 1 : bs == L"ring" ? 2 : bs == L"vertical" ? 3 : bs == L"pill" ? 4 : bs == L"dots" ? 5 : bs == L"number" ? 6 : bs == L"random" ? (int)(GetTickCount64() / 5 % 7) : 0; }
    { std::wstring sb = StrSetting(L"searchButton"); g_s.searchBtn = sb == L"off" ? 0 : sb == L"box" ? 2 : 1; }
    g_s.clockSec = Wh_GetIntSetting(L"clockSeconds") != 0;
    g_s.spotHotkey = Wh_GetIntSetting(L"spotlightHotkey") != 0;
    g_s.spotEverything = StrSetting(L"spotlightEngine") == L"startmenu";
    g_s.spotFiles = Wh_GetIntSetting(L"spotlightEverything") != 0;
    g_s.spotQuiet = Wh_GetIntSetting(L"spotlightHideSystem") != 0;
    g_s.hideTaskbar = Wh_GetIntSetting(L"hideTaskbar") != 0;
    g_s.copilotCtrl = Wh_GetIntSetting(L"copilotRightCtrl") != 0;
    g_s.clipHistory = Wh_GetIntSetting(L"clipHistory") != 0;
    { std::wstring st = StrSetting(L"soundTheme"); g_s.soundTheme = st == L"soft" ? 1 : st == L"glass" ? 2 : st == L"retro" ? 3 : 0; }
    g_s.soundVolume = std::clamp((int)Wh_GetIntSetting(L"soundVolume"), 0, 100);
    g_s.typeSound = Wh_GetIntSetting(L"typeSound") != 0;
    g_s.snippets = Wh_GetIntSetting(L"snippets") != 0;
    g_s.clipKeep = std::clamp((int)Wh_GetIntSetting(L"clipKeep"), 5, 200);
    g_s.meetingCal = StrSetting(L"meetingCalendar");
    g_s.researchUrl = StrSetting(L"researchUrl");
    g_s.wheelCycle = Wh_GetIntSetting(L"wheelCycle") != 0;
    g_s.wheelSkipMin = Wh_GetIntSetting(L"wheelSkipMinimized") != 0;
    g_s.wheelWrap = Wh_GetIntSetting(L"wheelWrapAround") != 0;
    g_s.wheelReverse = Wh_GetIntSetting(L"wheelReverse") != 0;
    g_s.wheelTabs = Wh_GetIntSetting(L"wheelBrowserTabs") != 0;
    g_s.browsers = StrSetting(L"wheelBrowsers");
    g_s.showDay = Wh_GetIntSetting(L"clockShowDay") != 0;
    g_s.showDate = Wh_GetIntSetting(L"clockShowDate") != 0;
    std::wstring ob = StrSetting(L"overviewBackground");
    g_s.ovMode = ob == L"acrylic" ? 1 : ob == L"solid" ? 2 : 0;
    std::wstring df = StrSetting(L"clockDateFormat");
    g_s.datePattern = df == L"mmm_d" ? L"MMM d" : df == L"dd_mm" ? L"dd/MM" : df == L"mm_dd" ? L"MM/dd" : L"d MMM";
    g_s.bg = ParseColor(StrSetting(L"backgroundColor").c_str(), D2D1::ColorF(0x11111b));
    g_s.accent = ParseColor(StrSetting(L"accentColor").c_str(), D2D1::ColorF(0x89b4fa));
    g_s.trailCol = ParseColor(StrSetting(L"trailColor").c_str(), g_s.accent);
    g_s.trailAccent = Wh_GetIntSetting(L"trailAccent") != 0;
    {
        std::wstring cp = StrSetting(L"clockPos");
        g_s.clockPos = cp == L"start" ? 1 : cp == L"center" ? 2 : 0;
    if (g_s.dock) g_s.clockPos = 2;  // and the clock is in its middle
        std::wstring ap = StrSetting(L"appsPos"), qp = StrSetting(L"qsPos");
        g_s.appsPos = ap == L"center" ? 1 : ap == L"end" ? 2 : 0;
        g_s.qsPos = qp == L"start" ? 0 : qp == L"center" ? 1 : 2;
        std::wstring mp = StrSetting(L"meetingPos");
        g_s.meetPos = mp == L"start" ? 0 : mp == L"center" ? 1 : mp == L"end" ? 2 : 3;
        g_s.islands = StrSetting(L"barStyle") == L"islands";
        g_s.hypr = StrSetting(L"barStyle") == L"hyprland";
        g_s.hyprApps = Wh_GetIntSetting(L"hyprApps") != 0;
        g_s.islandAccent = Wh_GetIntSetting(L"islandAccent") != 0;
        g_s.islandFloat = Wh_GetIntSetting(L"islandFloat") != 0;
        if (Floats()) g_s.iconSize = std::min(g_s.iconSize, FloatB() - 8);
        g_s.wgOn = Wh_GetIntSetting(L"widgetOn") != 0;
        { std::wstring st = StrSetting(L"widgetStyle"); g_s.wgStyle = st == L"card" ? 1 : st == L"disc" ? 2 : 0; }
        g_s.wgFont = StrSetting(L"widgetFont");
        g_s.wgSong = Wh_GetIntSetting(L"widgetSong") != 0;
        g_s.wgPins = Wh_GetIntSetting(L"widgetPins") != 0;
        g_s.wgStat = Wh_GetIntSetting(L"widgetStatus") != 0;
        g_s.wgSec = Wh_GetIntSetting(L"widgetSeconds") != 0;
        g_s.wgWx = Wh_GetIntSetting(L"widgetWeather") != 0;
        { std::wstring c = StrSetting(L"widgetColors"); g_s.wgCol = c == L"accent" ? 1 : c == L"plain" ? 2 : 0; }
        g_s.wgOut = Wh_GetIntSetting(L"widgetOutline") != 0;
        g_s.visW = Wh_GetIntSetting(L"visWidget") != 0;
        g_s.visB = Wh_GetIntSetting(L"visBar") != 0;
        g_s.visF = Wh_GetIntSetting(L"visFrame") != 0;
        if (Wh_GetIntSetting(L"lowResource")) { g_s.trail = false; g_s.barChar = 0; g_s.barCharRandom = false; g_s.visW = g_s.visB = g_s.visF = false; g_s.actCharge = false; }
        { std::wstring v = StrSetting(L"visStyle"); g_s.visStyle = v == L"mirror" ? 1 : v == L"wave" ? 2 : v == L"area" ? 3 : v == L"dots" ? 4 : 0; }
        g_s.visGain = std::clamp((int)Wh_GetIntSetting(L"visGain"), 20, 300);
    }
    g_s.text = ParseColor(StrSetting(L"textColor").c_str(), D2D1::ColorF(0xcdd6f4));
    {
        struct Theme { PCWSTR id; UINT bg, accent, text; };
        static const Theme themes[] = {
            {L"catppuccin", 0x11111b, 0x89b4fa, 0xcdd6f4}, {L"nord", 0x2e3440, 0x88c0d0, 0xeceff4},
            {L"gruvbox", 0x282828, 0xfabd2f, 0xebdbb2}, {L"dracula", 0x282a36, 0xbd93f9, 0xf8f8f2},
            {L"tokyonight", 0x1a1b26, 0x7aa2f7, 0xc0caf5}, {L"rosepine", 0x191724, 0xc4a7e7, 0xe0def4},
            {L"light", 0xeff1f5, 0x1e66f5, 0x4c4f69}};
        std::wstring th = StrSetting(L"theme");
        for (auto& t : themes) if (th == t.id) { g_s.bg = D2D1::ColorF(t.bg); g_s.accent = D2D1::ColorF(t.accent); g_s.text = D2D1::ColorF(t.text); }
    }
    g_s.autoCol = Wh_GetIntSetting(L"autoColors") != 0;
    g_s.vividText = Wh_GetIntSetting(L"vividText") != 0;
    if (g_s.autoCol && g_acHave) { g_s.bg = g_acTo[0]; g_s.accent = g_acTo[1]; g_s.text = g_acTo[2]; }  // a reload keeps the wallpaper colours
    g_s.text = Vivid(g_s.text, g_s.bg);
    g_s.corner[0] = StrSetting(L"hotCornerTopLeft");
    g_s.corner[1] = StrSetting(L"hotCornerTopRight");
    g_s.corner[2] = StrSetting(L"hotCornerBottomLeft");
    g_s.corner[3] = StrSetting(L"hotCornerBottomRight");
    LoadFiles();
    ShelfLoad();
    ql::Start();
    LocalSendLoad();
    LoadTrayPins();
    g_s.pinned.clear();
    for (int i = 0; i < 64; i++) {
        PCWSTR v = Wh_GetStringSetting(L"pinnedApps[%d]", i);
        std::wstring p = v;
        Wh_FreeStringSetting(v);
        if (p.empty()) break;
        g_s.pinned.push_back(p);
    }
    ApplyPinStore();
}

// ---------------------------------------------------------------- globals
enum { ID_REFRESH = 1, ID_HOT = 2, ID_PANELCLICK = 6, ID_TIP = 8, ID_ACT = 9, ID_VIS = 10, ID_CHAR = 11 };

struct Hit { RECT r; Kind kind; int idx; };
struct App {
    std::wstring key, exe, ikey;  // ikey: what its cached icon is filed under, when not key
    bool pinned = false;
    std::vector<HWND> wins;  // top of z-order first
    bool active = false, minimized = false;
    HICON winIcon = nullptr;  // the window's own icon (shared, never destroyed); used when there is no exe path
    std::wstring profDir, profile, label;  // browser profile folder and name; label: a web app's own name
    bool pwa = false;                      // an installed web app (WhatsApp Web...), not the browser itself
};

struct Strip {
    int edge = 0;  // 0 the bar, 1-3 the thin frame windows (4 flyout, 5 spotlight)
    int side = 0;  // the screen edge: 0 left 1 top 2 right 3 bottom
    HWND hwnd = nullptr;
    RECT rc{};  // window rect, screen coordinates
    HDC mdc = nullptr;
    HBITMAP dib = nullptr, old = nullptr;
    ID2D1DCRenderTarget* rt = nullptr;
    const RECT* mon = nullptr;  // the screen it is on; null: the main one
};

static ID2D1Brush* GlassBrush(Strip& st, ID2D1RenderTarget* rt, float op);  // null when the glass effect is off
static float GlassUnder(const Strip& st, bool hz, float m0, float m1, D2D1_COLOR_F out[2]);

// ---- ink that reads on what is really behind it (the Hyprland look's see-through bar)
static D2D1_COLOR_F g_under[2];  // the picture behind the item being drawn: the one leaving during a wallpaper change, and the present one
static float g_underBar[2];       // how light each picture is along the whole bar
static float g_underMix = 1;     // 0 the leaving one .. 1 the present one
static bool g_inkOn;             // only while such a bar is drawn
static float LinLum(D2D1_COLOR_F c) {  // relative luminance; the curve is close enough to sRGB's
    auto q = [](float v) { return v * v * (.8f + .2f * v); };
    return .2126f * q(c.r) + .7152f * q(c.g) + .0722f * q(c.b);
}
static float Contrast(float a, float b) { return (std::max(a, b) + .05f) / (std::min(a, b) + .05f); }
static D2D1_COLOR_F Readable(D2D1_COLOR_F c, D2D1_COLOR_F under, float want, float bar) {  // darker on a light picture, lighter on a dark one, as little as it takes
    // at .18 black and white read equally well; near it the whole bar decides, so neighbours on one plain colour do not differ
    const float u = LinLum(under), k = (u > .14f && u < .25f ? bar : u) > .18f ? 0.f : 1.f;
    for (int i = 0; i < 20; i++) {
        const float m = i / 20.f;
        const D2D1_COLOR_F q = D2D1::ColorF(c.r + (k - c.r) * m, c.g + (k - c.g) * m, c.b + (k - c.b) * m);
        const float l = LinLum(q);
        if ((k ? l > u : l < u) && Contrast(l, u) >= want) return q;
    }
    return D2D1::ColorF(k, k, k);
}
static D2D1_COLOR_F Ink(D2D1_COLOR_F c, float want) {
    if (!g_inkOn) return c;
    const D2D1_COLOR_F b = Readable(c, g_under[1], want, g_underBar[1]);
    if (g_underMix >= 1) return b;
    const D2D1_COLOR_F a = Readable(c, g_under[0], want, g_underBar[0]);
    return D2D1::ColorF(a.r + (b.r - a.r) * g_underMix, a.g + (b.g - a.g) * g_underMix, a.b + (b.b - a.b) * g_underMix);
}
static ID2D1Brush* GlassPrev(ID2D1RenderTarget* rt);
static void GlassRim(ID2D1RenderTarget* rt, D2D1_ROUNDED_RECT rr);
static void GlassDrop(ID2D1RenderTarget* rt);

static HANDLE g_thread;
static DWORD g_threadId;
static Strip g_strips[4];
static RECT g_mon;
static std::wstring g_wPath;  // the picture the wallpaper engine shows now
static HWND g_wpk;  // the wallpaper picker overlay, while it is up
static bool g_shown = true, g_caffeine = false;
static int g_hover = -1;
static std::vector<Hit> g_hits;
static std::vector<App> g_apps;
static std::vector<std::wstring> g_order;           // stable order of running, unpinned apps
static std::map<std::wstring, ID2D1Bitmap*> g_bmp;  // icon cache of the left strip's render target
static std::map<std::wstring, D2D1_COLOR_F> g_iconCol;  // the main colour of each cached icon, by the same key
static std::map<std::wstring, ID2D1Bitmap*> g_panelBmp;  // icons shown in flyout rows (tray apps)
static ID2D1Factory* g_d2d;
static IDWriteFactory* g_dw;
static IWICImagingFactory* g_wic;
static IDWriteTextFormat *g_glyphFmt, *g_clockFmt, *g_symFmt, *g_smallFmt, *g_panelFmt, *g_panelTitleFmt,
    *g_panelRightFmt, *g_panelSmallFmt, *g_spotFmt, *g_nameFmt, *g_spotSubFmt;
static Strip g_panel;          // the flyout beside the sidebar (edge 4)
static Strip g_spot;           // the Spotlight search box (edge 5)
static Strip g_tip;            // the small "42%" label shown while the wheel changes a level (edge 6)
static HWND g_ov;              // the Activities overview window
static bool g_pinBoth;  // the pinned apps flyout also lists the pinned files and folders (when opened from the desktop widget)
static int g_panelKind = -1;   // K_BAT, K_CLOCK or -1
static POINT g_menuOrigin;     // where an app's right-click menu was opened
static DWORD g_menuAway;       // since when the pointer has been away from that menu (it closes after 100 ms)
static bool g_panelKeep;       // opened by a key or a swipe: it waits for the pointer before the away timer counts
static DWORD g_panelAway;      // since when the pointer has been away from the sidebar and the flyout
static int g_tick;
static BYTE g_stripA = 255;        // 0 while the change of look plays: the overlay shows the bar and frame then
static std::vector<HWND> g_kept;   // windows a reload uses again, in the order they are built
static float g_barT = 1, g_barTarget = 1;  // auto-hide: 1 shown, 0 hidden
static bool g_briOk;           // brightness can be read and set
static float g_vol[2] = {-1, -1};  // render, capture
static bool g_mute[2];
static UINT g_msgReload, g_msgWall;
static DWORD g_hotSince;
static int g_hotActive = -1;
static bool g_hotBlock;       // after a wake from sleep or a display change the pointer can land in a corner by itself: no corner fires until it has left
static ULONGLONG g_wakeAt;    // when the PC last woke or its displays changed

template <class T> static void Rel(T*& p) { if (p) { p->Release(); p = nullptr; } }

static void ClearIcons() {
    for (auto& [k, b] : g_bmp) b->Release();
    g_bmp.clear();
    g_iconCol.clear();
}

// ---------------------------------------------------------------- audio
static IAudioEndpointVolume* Endpoint(EDataFlow flow) {
    IMMDeviceEnumerator* en = nullptr;
    IMMDevice* dev = nullptr;
    IAudioEndpointVolume* vol = nullptr;
    if (SUCCEEDED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(&en)))) {
        if (SUCCEEDED(en->GetDefaultAudioEndpoint(flow, eConsole, &dev)))
            dev->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr, (void**)&vol);
        Rel(dev);
        Rel(en);
    }
    return vol;  // null when there is no device
}

struct AudioState { float vol[2] = {-1, -1}; bool mute[2] = {}; };
static AudioState AudioQuery() {  // any thread
    AudioState s;
    for (int i = 0; i < 2; i++) {
        IAudioEndpointVolume* v = Endpoint(i ? eCapture : eRender);
        if (v) {
            float l = 0; BOOL m = FALSE;
            v->GetMasterVolumeLevelScalar(&l);
            v->GetMute(&m);
            s.vol[i] = l; s.mute[i] = m;
            v->Release();
        }
    }
    return s;
}
static ULONGLONG g_audAt;  // (and g_wifiAt) last changed or read by the UI thread: a background answer that began before this is out of date
static void AudioTake(const AudioState& s) { for (int i = 0; i < 2; i++) { g_vol[i] = s.vol[i]; g_mute[i] = s.mute[i]; } }
static void ReadAudio() { AudioTake(AudioQuery()); g_audAt = GetTickCount64(); }

// Sound devices for the panels: every active output (flow 0) and input (flow 1), the default one marked.
struct AudioDev { std::wstring id, name; bool def; };
static std::vector<AudioDev> g_aud[2];

static void ReadAudioDevs(int flow) {
    std::vector<AudioDev> out;
    IMMDeviceEnumerator* en = nullptr;
    if (SUCCEEDED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(&en)))) {
        std::wstring defId;
        IMMDevice* d = nullptr;
        if (SUCCEEDED(en->GetDefaultAudioEndpoint(flow ? eCapture : eRender, eConsole, &d))) {
            PWSTR id = nullptr;
            if (SUCCEEDED(d->GetId(&id))) { defId = id; CoTaskMemFree(id); }
            Rel(d);
        }
        IMMDeviceCollection* col = nullptr;
        UINT n = 0;
        if (SUCCEEDED(en->EnumAudioEndpoints(flow ? eCapture : eRender, DEVICE_STATE_ACTIVE, &col)) && SUCCEEDED(col->GetCount(&n))) {
            static const PROPERTYKEY kName = {{0xa45c254e, 0xdf1c, 0x4efd, {0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0}}, 14};  // PKEY_Device_FriendlyName
            for (UINT i = 0; i < n; i++) {
                IMMDevice* dev = nullptr;
                if (FAILED(col->Item(i, &dev))) continue;
                PWSTR id = nullptr;
                IPropertyStore* ps = nullptr;
                PROPVARIANT v;
                PropVariantInit(&v);
                if (SUCCEEDED(dev->GetId(&id)) && SUCCEEDED(dev->OpenPropertyStore(STGM_READ, &ps)) && SUCCEEDED(ps->GetValue(kName, &v)) && v.vt == VT_LPWSTR)
                    out.push_back({id, v.pwszVal, defId == id});
                PropVariantClear(&v);
                if (id) CoTaskMemFree(id);
                Rel(ps);
                Rel(dev);
            }
            Rel(col);
        }
        Rel(en);
    }
    g_aud[flow].swap(out);
}

// The undocumented but long-stable interface the Windows Sound settings use to change the default device.
struct __declspec(uuid("f8679f50-850a-41cf-9c72-430f290290c8")) IPolicyConfig : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetMixFormat(PCWSTR, void**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetDeviceFormat(PCWSTR, INT, void**) = 0;
    virtual HRESULT STDMETHODCALLTYPE ResetDeviceFormat(PCWSTR) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDeviceFormat(PCWSTR, void*, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetProcessingPeriod(PCWSTR, INT, void*, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetProcessingPeriod(PCWSTR, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetShareMode(PCWSTR, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetShareMode(PCWSTR, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetPropertyValue(PCWSTR, BOOL, const PROPERTYKEY&, PROPVARIANT*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetPropertyValue(PCWSTR, BOOL, const PROPERTYKEY&, PROPVARIANT*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDefaultEndpoint(PCWSTR, ERole) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetEndpointVisibility(PCWSTR, INT) = 0;
};

static void SetDefaultDevice(const std::wstring& id) {
    static const GUID kIid = {0xf8679f50, 0x850a, 0x41cf, {0x9c, 0x72, 0x43, 0x0f, 0x29, 0x02, 0x90, 0xc8}};
    static const GUID kClsid = {0x870af99c, 0x171d, 0x4f9e, {0xaf, 0x0d, 0xe6, 0x3d, 0xf4, 0x0c, 0x2b, 0xc9}};
    IPolicyConfig* pc = nullptr;
    if (SUCCEEDED(CoCreateInstance(kClsid, nullptr, CLSCTX_ALL, kIid, (void**)&pc)) && pc) {
        for (ERole r : {eConsole, eMultimedia, eCommunications}) pc->SetDefaultEndpoint(id.c_str(), r);
        pc->Release();
    }
}

// wheel 0 toggles mute, otherwise steps the level by 5 %
static void AudioAct(int i, int wheel) {
    IAudioEndpointVolume* v = Endpoint(i ? eCapture : eRender);
    if (!v) return;
    if (wheel == 0) {
        BOOL m = FALSE;
        v->GetMute(&m);
        v->SetMute(!m, nullptr);
    } else {
        float l = 0;
        v->GetMasterVolumeLevelScalar(&l);
        v->SetMasterVolumeLevelScalar(std::clamp(l + 0.05f * wheel, 0.f, 1.f), nullptr);
    }
    v->Release();
}

// A power request is process-wide and does not depend on which thread asked, unlike SetThreadExecutionState
static HANDLE g_powerReq;

// Closing the lid puts the PC to sleep and stops every program, whatever power requests there are. While caffeine is on the lid does nothing
// but turn the screen off. The setting before that is kept in state.ini: back when caffeine ends, or on the next start after a crash.
static const GUID kSubButtons = {0x4f971e89, 0xeebd, 0x4455, {0xa8, 0xde, 0x9e, 0x59, 0x04, 0x0e, 0x73, 0x47}}, kLidAction = {0x5ca83367, 0x6e45, 0x459f, {0xa2, 0x7b, 0x47, 0x6b, 0x1d, 0x01, 0xc9, 0x36}};
static void LidStay(bool on) {  // shortcut: a power plan picked while caffeine is on keeps its own lid setting until caffeine is turned on again
    WCHAR old[96];
    Wh_GetStringValue(L"lidBak", old, ARRAYSIZE(old));
    if (on == (old[0] != 0)) return;
    GUID *cur = nullptr, g{};
    if (PowerGetActiveScheme(nullptr, &cur) != ERROR_SUCCESS) return;
    const GUID act = *cur;
    LocalFree(cur);
    DWORD ac = 0, dc = 0;
    if (on) {
        g = act;
        if (PowerReadACValueIndex(nullptr, &g, &kSubButtons, &kLidAction, &ac) || PowerReadDCValueIndex(nullptr, &g, &kSubButtons, &kLidAction, &dc)) return;  // no lid
        WCHAR id[40];
        StringFromGUID2(g, id, ARRAYSIZE(id));
        swprintf_s(old, L"%s %lu %lu", id, ac, dc);
        if (!Wh_SetStringValue(L"lidBak", old)) return;
        PowerWriteACValueIndex(nullptr, &g, &kSubButtons, &kLidAction, 0);
        PowerWriteDCValueIndex(nullptr, &g, &kSubButtons, &kLidAction, 0);
    } else {
        if (wcslen(old) > 38 && swscanf_s(old + 38, L"%lu %lu", &ac, &dc) == 2) {
            old[38] = 0;
            if (SUCCEEDED(IIDFromString(old, &g))) {
                DWORD v = 0;  // changed by hand since: that stays
                if (!PowerReadACValueIndex(nullptr, &g, &kSubButtons, &kLidAction, &v) && !v) PowerWriteACValueIndex(nullptr, &g, &kSubButtons, &kLidAction, ac);
                if (!PowerReadDCValueIndex(nullptr, &g, &kSubButtons, &kLidAction, &v) && !v) PowerWriteDCValueIndex(nullptr, &g, &kSubButtons, &kLidAction, dc);
            }
        }
        Wh_SetStringValue(L"lidBak", L"");
    }
    if (IsEqualGUID(g, act)) PowerSetActiveScheme(nullptr, &g);  // takes effect now
}

static void ApplyCaffeine() {
    LidStay(g_caffeine);
    if (!g_powerReq) {
        REASON_CONTEXT rc{};
        rc.Version = POWER_REQUEST_CONTEXT_VERSION;
        rc.Flags = POWER_REQUEST_CONTEXT_SIMPLE_STRING;
        rc.Reason.SimpleReasonString = (LPWSTR)L"Sidebar caffeine";
        g_powerReq = PowerCreateRequest(&rc);
        if (g_powerReq == INVALID_HANDLE_VALUE) { g_powerReq = nullptr; Wh_Log(L"PowerCreateRequest failed"); return; }
    }
    for (POWER_REQUEST_TYPE t : {PowerRequestDisplayRequired, PowerRequestSystemRequired})
        g_caffeine ? PowerSetRequest(g_powerReq, t) : PowerClearRequest(g_powerReq, t);
    Wh_Log(L"Caffeine %s", g_caffeine ? L"on" : L"off");
}

// ---------------------------------------------------------------- battery
// batclass.h is a driver header: the few IOCTLs and structs needed are declared here.
#define WH_IOCTL_BATTERY_QUERY_TAG CTL_CODE(0x29, 0x10, METHOD_BUFFERED, FILE_READ_ACCESS)
#define WH_IOCTL_BATTERY_QUERY_INFORMATION CTL_CODE(0x29, 0x11, METHOD_BUFFERED, FILE_READ_ACCESS)
#define WH_IOCTL_BATTERY_QUERY_STATUS CTL_CODE(0x29, 0x13, METHOD_BUFFERED, FILE_READ_ACCESS)
struct WhBatQuery { ULONG tag; ULONG level; ULONG atRate; };  // level 0 = BatteryInformation
struct WhBatInfo {
    ULONG caps; UCHAR tech; UCHAR reserved[3]; UCHAR chem[4];
    ULONG design, full, alert1, alert2, critBias, cycles;
};
struct WhBatWait { ULONG tag, timeout, powerState, low, high; };
struct WhBatStatus { ULONG powerState, capacity, voltage; LONG rate; };

struct Bat {
    bool present = false, charging = false, ac = false, saver = false, detail = false;
    int pct = 0, mins = -1;
    double rateW = 0, fullWh = 0, designWh = 0;
    ULONG cycles = 0;
} g_bat;
static HANDLE g_batDev = INVALID_HANDLE_VALUE;

static void OpenBatteryDevice() {
    if (g_batDev != INVALID_HANDLE_VALUE) return;
    static const GUID kBattery = {0x72631e54, 0x78a4, 0x11d0, {0xbc, 0xf7, 0x00, 0xaa, 0x00, 0xb7, 0xb3, 0x2a}};
    HDEVINFO set = SetupDiGetClassDevsW(&kBattery, nullptr, nullptr, DIGCF_PRESENT | DIGCF_DEVICEINTERFACE);
    if (set == INVALID_HANDLE_VALUE) return;
    SP_DEVICE_INTERFACE_DATA di{sizeof(di)};
    if (SetupDiEnumDeviceInterfaces(set, nullptr, &kBattery, 0, &di)) {
        DWORD need = 0;
        SetupDiGetDeviceInterfaceDetailW(set, &di, nullptr, 0, &need, nullptr);
        std::vector<BYTE> buf(need);
        auto* d = (SP_DEVICE_INTERFACE_DETAIL_DATA_W*)buf.data();
        d->cbSize = sizeof(*d);
        if (need && SetupDiGetDeviceInterfaceDetailW(set, &di, d, need, nullptr, nullptr))
            g_batDev = CreateFileW(d->DevicePath, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE,
                                   nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    }
    SetupDiDestroyDeviceInfoList(set);
}

// The cheap fields always; power draw, health and cycles (an IOCTL to the battery driver) only with detail
// The traveller's reactions: a happy double hop with sparkles (started here), and a nap after two idle minutes (the bar's
// traveller frame checks for that). Asleep it stops where it is and only redraws a few times a second.
static ULONGLONG g_charHop;
static bool g_charNap;
static void CharCheer() { if (g_s.barChar && g_s.barCharReact) g_charHop = GetTickCount64(); }

static void ReadBattery(bool detail) {
    SYSTEM_POWER_STATUS sps;
    if (!GetSystemPowerStatus(&sps) || (sps.BatteryFlag & 128) || sps.BatteryFlag == 255) {
        g_bat.present = false;
        return;
    }
    g_bat.present = true;
    g_bat.pct = sps.BatteryLifePercent == 255 ? 0 : sps.BatteryLifePercent;
    static int wasAc = -1;  // the charger going in: a cheer (not at start-up)
    if (sps.ACLineStatus == 1 && wasAc == 0) CharCheer();
    wasAc = sps.ACLineStatus == 1;
    g_bat.ac = sps.ACLineStatus == 1;
    g_bat.saver = sps.SystemStatusFlag == 1;
    g_bat.charging = (sps.BatteryFlag & 8) != 0 && g_bat.pct < 100;  // strict: a charge limit or a full battery on AC is not charging
    g_bat.mins = sps.BatteryLifeTime == (DWORD)-1 ? -1 : (int)(sps.BatteryLifeTime / 60);
    if (!detail) return;
    OpenBatteryDevice();
    if (g_batDev == INVALID_HANDLE_VALUE) return;
    ULONG wait = 0, tag = 0;
    DWORD got = 0;
    if (!DeviceIoControl(g_batDev, WH_IOCTL_BATTERY_QUERY_TAG, &wait, sizeof(wait), &tag, sizeof(tag), &got, nullptr) ||
        !tag)
        return;
    WhBatQuery q{tag, 0, 0};
    WhBatInfo info{};
    if (DeviceIoControl(g_batDev, WH_IOCTL_BATTERY_QUERY_INFORMATION, &q, sizeof(q), &info, sizeof(info), &got,
                        nullptr)) {
        g_bat.designWh = info.design / 1000.0;
        g_bat.fullWh = info.full / 1000.0;
        g_bat.cycles = info.cycles;
    }
    WhBatWait bw{tag, 0, 0, 0, 0};
    WhBatStatus bs{};
    if (DeviceIoControl(g_batDev, WH_IOCTL_BATTERY_QUERY_STATUS, &bw, sizeof(bw), &bs, sizeof(bs), &got, nullptr))
        g_bat.rateW = bs.rate == (LONG)0x80000000 ? 0 : bs.rate / 1000.0;  // negative while discharging
    g_bat.detail = true;
}

// ---------------------------------------------------------------- Wi-Fi, Bluetooth
static HANDLE g_wlan;
static bool g_wifiHas, g_wifiOn, g_wifiRadio, g_btSeen, g_btOn;
static GUID g_wlanGuid;  // the Wi-Fi adapter in use
static std::wstring g_wifiSsid;  // the network it is connected to
static bool g_wlanGuidOk;
static ULONGLONG g_wifiAt;

// Switches the software radio of every Wi-Fi adapter on or off (off when any is on)
static void ReadWifi();
static void ToggleWifi() {
    ReadWifi();  // a fresh handle and the real state
    if (!g_wlan) return;
    WLAN_INTERFACE_INFO_LIST* list = nullptr;
    if (WlanEnumInterfaces(g_wlan, nullptr, &list) != ERROR_SUCCESS) return;
    bool turnOn = !g_wifiRadio;
    for (DWORD k = 0; k < list->dwNumberOfItems; k++) {
        GUID guid = list->InterfaceInfo[k].InterfaceGuid;
        WLAN_RADIO_STATE* rs = nullptr;
        DWORD sz = 0;
        if (WlanQueryInterface(g_wlan, &guid, wlan_intf_opcode_radio_state, nullptr, &sz, (void**)&rs, nullptr) == ERROR_SUCCESS) {
            for (DWORD i = 0; i < rs->dwNumberOfPhys; i++) {
                WLAN_PHY_RADIO_STATE s{i, turnOn ? dot11_radio_state_on : dot11_radio_state_off, dot11_radio_state_unknown};
                DWORD err = WlanSetInterface(g_wlan, &guid, wlan_intf_opcode_radio_state, sizeof(s), &s, nullptr);
                Wh_Log(L"Wi-Fi radio %s: %lu", turnOn ? L"on" : L"off", err);
            }
            WlanFreeMemory(rs);
        }
    }
    WlanFreeMemory(list);
    // shown at once; the background check confirms it when the radio has had time to follow
    g_wifiRadio = turnOn;
    if (!turnOn) { g_wifiOn = false; g_wifiSsid.clear(); }
    g_wifiAt = GetTickCount64() + 700;
}

// A PC can list several Wi-Fi interfaces (a second card, the Wi-Fi Direct virtual adapter). The one that is connected wins, else the first
// with its radio on, else the first; the radio counts as on when any of them is.
static bool WifiIfUp();  // defined with the other adapter-table code

struct WifiState { bool has = false, on = false, radio = false, guidOk = false; GUID guid{}; std::wstring ssid; };
static WifiState WifiQuery(HANDLE& wlan) {  // any thread, each with a handle of its own
    // A fresh handle each time: after the radio is switched off and on (or the WLAN service restarts) an old one can keep answering with errors
    if (wlan) { WlanCloseHandle(wlan, nullptr); wlan = nullptr; }
    WifiState st;
    DWORD ver;
    if (WlanOpenHandle(2, nullptr, &ver, &wlan) != ERROR_SUCCESS) { wlan = nullptr; return st; }
    WLAN_INTERFACE_INFO_LIST* list = nullptr;
    if (WlanEnumInterfaces(wlan, nullptr, &list) != ERROR_SUCCESS) return st;
    int best = -1;
    for (DWORD i = 0; i < list->dwNumberOfItems; i++) {
        GUID g = list->InterfaceInfo[i].InterfaceGuid;
        DWORD sz = 0;
        bool conn = false, radioOn = true;
        std::wstring ssid;
        WLAN_CONNECTION_ATTRIBUTES* attr = nullptr;
        if (WlanQueryInterface(wlan, &g, wlan_intf_opcode_current_connection, nullptr, &sz, (void**)&attr, nullptr) == ERROR_SUCCESS) {
            conn = attr->isState == wlan_interface_state_connected;
            if (conn) {
                const DOT11_SSID& d = attr->wlanAssociationAttributes.dot11Ssid;
                int len = MultiByteToWideChar(CP_UTF8, 0, (PCSTR)d.ucSSID, (int)d.uSSIDLength, nullptr, 0);
                ssid.assign(len, 0);
                MultiByteToWideChar(CP_UTF8, 0, (PCSTR)d.ucSSID, (int)d.uSSIDLength, ssid.data(), len);
            }
            WlanFreeMemory(attr);
        }
        WLAN_RADIO_STATE* rs = nullptr;
        if (WlanQueryInterface(wlan, &g, wlan_intf_opcode_radio_state, nullptr, &sz, (void**)&rs, nullptr) == ERROR_SUCCESS) {
            radioOn = rs->dwNumberOfPhys && rs->PhyRadioState[0].dot11SoftwareRadioState == dot11_radio_state_on &&
                      rs->PhyRadioState[0].dot11HardwareRadioState == dot11_radio_state_on;
            WlanFreeMemory(rs);
        }
        st.radio |= radioOn || conn;
        if (conn && !st.on) { st.on = true; st.ssid = ssid; best = (int)i; }
        else if (best < 0 && radioOn) best = (int)i;
    }
    if (list->dwNumberOfItems) {
        st.has = st.guidOk = true;
        st.guid = list->InterfaceInfo[best < 0 ? 0 : best].InterfaceGuid;
    }
    WlanFreeMemory(list);
    // If the WLAN API says nothing useful, an operational Wi-Fi adapter in the network table still means connected
    if (!st.on && WifiIfUp()) st.has = st.on = st.radio = true;
    return st;
}
static void WifiTake(const WifiState& s) {
    g_wifiHas = s.has; g_wifiOn = s.on; g_wifiRadio = s.radio; g_wlanGuidOk = s.guidOk; g_wlanGuid = s.guid; g_wifiSsid = s.ssid;
}
static void ReadWifi() { WifiTake(WifiQuery(g_wlan)); g_wifiAt = GetTickCount64(); }

static void ReadBluetooth() {
    BLUETOOTH_FIND_RADIO_PARAMS p{sizeof(p)};
    HANDLE radio = nullptr;
    HBLUETOOTH_RADIO_FIND f = BluetoothFindFirstRadio(&p, &radio);
    g_btOn = f != nullptr;
    if (f) {
        g_btSeen = true;
        BluetoothFindRadioClose(f);
        CloseHandle(radio);
    }
}

// Flip the Bluetooth radio through WinRT Windows.Devices.Radios, on its own thread (the calls are async)
static DWORD WINAPI ToggleBluetoothThread(void*) {
    using namespace ABI::Windows::Devices::Radios;
    using namespace ABI::Windows::Foundation;
    using namespace ABI::Windows::Foundation::Collections;
    if (FAILED(RoInitialize(RO_INIT_MULTITHREADED))) return 0;
    auto wait = [](IUnknown* op) {  // poll an async operation until it leaves "started"
        IAsyncInfo* ai = nullptr;
        if (FAILED(op->QueryInterface(__uuidof(IAsyncInfo), (void**)&ai))) return;
        AsyncStatus st = AsyncStatus::Started;
        for (int i = 0; i < 150 && SUCCEEDED(ai->get_Status(&st)) && st == AsyncStatus::Started; i++) Sleep(20);
        ai->Release();
    };
    HSTRING cls = nullptr;
    WindowsCreateString(RuntimeClass_Windows_Devices_Radios_Radio, (UINT32)wcslen(RuntimeClass_Windows_Devices_Radios_Radio), &cls);
    IRadioStatics* statics = nullptr;
    if (SUCCEEDED(RoGetActivationFactory(cls, __uuidof(IRadioStatics), (void**)&statics))) {
        IAsyncOperation<IVectorView<Radio*>*>* op = nullptr;
        if (SUCCEEDED(statics->GetRadiosAsync(&op))) {
            wait(op);
            IVectorView<Radio*>* radios = nullptr;
            unsigned n = 0;
            if (SUCCEEDED(op->GetResults(&radios))) {
                radios->get_Size(&n);
                for (unsigned i = 0; i < n; i++) {
                    IRadio* r = nullptr;
                    RadioKind kind;
                    RadioState state;
                    if (FAILED(radios->GetAt(i, &r))) continue;
                    if (SUCCEEDED(r->get_Kind(&kind)) && kind == RadioKind_Bluetooth && SUCCEEDED(r->get_State((RadioState**)&state))) {
                        IAsyncOperation<RadioAccessStatus>* set = nullptr;
                        if (SUCCEEDED(r->SetStateAsync(state == RadioState_On ? RadioState_Off : RadioState_On, &set))) {
                            wait(set);
                            set->Release();
                        }
                    }
                    r->Release();
                }
                radios->Release();
            }
            op->Release();
        }
        statics->Release();
    }
    WindowsDeleteString(cls);
    RoUninitialize();
    return 0;
}
static void ToggleBluetooth() {
    if (HANDLE t = CreateThread(nullptr, 0, ToggleBluetoothThread, nullptr, 0, nullptr)) CloseHandle(t);
}


// ---------------------------------------------------------------- now playing (Windows media session)
// One worker thread owns every WinRT call; the UI reads the strings under g_mCs and sends commands through g_mCmd.
namespace wmc = winrt::Windows::Media::Control;
static CRITICAL_SECTION g_mCs;
static bool MediaWanted() { return g_s.showMedia || (g_s.wgOn && g_s.wgStyle == 2); }  // the bar buttons or the music disc
static HANDLE g_mEv, g_mThread;
static bool g_mStop, g_mHas, g_mPlaying;
static std::wstring g_mTitle, g_mArtist;
static double g_mPos, g_mDur;  // seconds: where the song was at g_mPosAt, and how long it is (0 when the app does not say)
static ULONGLONG g_mPosAt;
static LONG g_mCmd;  // 1 previous, 2 play/pause, 3 next
static CRITICAL_SECTION g_calCs;  // the calendar events, below

// After a play/pause press the button flips at once (the app takes a moment to confirm); the worker keeps that
// guess until the session reports the new state or this deadline passes.
static ULONGLONG g_mHoldUntil;
static bool g_mHoldVal;
static void MediaChanged() {  // asks the sidebar to redraw: from any thread, without waiting for its half-second tick
    if (g_strips[0].hwnd) PostMessage(g_strips[0].hwnd, WM_APP + 8, 0, 0);
}

static DWORD WINAPI MediaThread(void*) {
    try {
        winrt::init_apartment(winrt::apartment_type::multi_threaded);
        std::optional<wmc::GlobalSystemMediaTransportControlsSessionManager> mgr;
        std::optional<wmc::GlobalSystemMediaTransportControlsSession> cur;  // the session whose events we follow
        winrt::event_token tPlay{}, tProps{};
        ULONGLONG fastUntil = 0;
        for (;;) {
            bool stop;
            EnterCriticalSection(&g_mCs);
            stop = g_mStop;
            LeaveCriticalSection(&g_mCs);
            if (stop) break;
            try {
                if (!MediaWanted()) {  // asked for nothing: stay idle and holding no session
                    EnterCriticalSection(&g_mCs);
                    g_mHas = false;
                    LeaveCriticalSection(&g_mCs);
                } else {
                    if (!mgr) {
                        mgr = wmc::GlobalSystemMediaTransportControlsSessionManager::RequestAsync().get();
                        mgr->CurrentSessionChanged([](auto&&, auto&&) { SetEvent(g_mEv); });
                    }
                    auto s = mgr->GetCurrentSession();
                    // Follow the current session's own change events, so a pause from the keyboard shows at once
                    if (s && (!cur || cur->SourceAppUserModelId() != s.SourceAppUserModelId())) {
                        if (cur) { cur->PlaybackInfoChanged(tPlay); cur->MediaPropertiesChanged(tProps); }
                        cur = s;
                        tPlay = s.PlaybackInfoChanged([](auto&&, auto&&) { SetEvent(g_mEv); });
                        tProps = s.MediaPropertiesChanged([](auto&&, auto&&) { SetEvent(g_mEv); });
                    } else if (!s) {
                        cur.reset();
                    }
                    LONG cmd = InterlockedExchange(&g_mCmd, 0);
                    if (s && cmd) {
                        if (cmd == 1) s.TrySkipPreviousAsync().get();
                        else if (cmd == 2) s.TryTogglePlayPauseAsync().get();
                        else if (cmd == 3) s.TrySkipNextAsync().get();
                        fastUntil = GetTickCount64() + 2500;  // the app confirms a moment later: look again soon
                    }
                    std::wstring t, a;
                    bool playing = false;
                    double pos = 0, dur = 0;
                    if (s) {
                        // A session that is closing can hand back empty (null) objects instead of throwing: using one is an access violation, which catch(...) cannot catch, so each is checked
                        auto p = s.TryGetMediaPropertiesAsync().get();
                        if (p) {
                            t = p.Title().c_str();
                            a = p.Artist().c_str();
                        }
                        auto pi = s.GetPlaybackInfo();
                        playing = pi && pi.PlaybackStatus() == wmc::GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing;
                        try {
                            auto tl = s.GetTimelineProperties();
                            if (tl) {
                                dur = (tl.EndTime() - tl.StartTime()).count() / 1e7;
                                pos = (tl.Position() - tl.StartTime()).count() / 1e7;
                                if (playing) pos += (winrt::clock::now() - tl.LastUpdatedTime()).count() / 1e7;  // the app reported it a while ago
                                if (dur < 1 || dur > 86400 * 2) dur = 0;
                            }
                        } catch (...) {}
                    }
                    EnterCriticalSection(&g_mCs);
                    bool was = g_mHas, wasPlaying = g_mPlaying;
                    std::wstring wasT = g_mTitle;
                    if (GetTickCount64() < g_mHoldUntil && playing != g_mHoldVal) playing = g_mHoldVal;  // not confirmed yet
                    else g_mHoldUntil = 0;
                    g_mHas = (bool)s;
                    g_mPlaying = playing;
                    g_mTitle = t;
                    g_mArtist = a;
                    g_mPos = std::clamp(pos, 0.0, std::max(dur, 0.0));
                    g_mDur = dur;
                    g_mPosAt = GetTickCount64();
                    bool changed = was != g_mHas || wasPlaying != playing || wasT != t;
                    LeaveCriticalSection(&g_mCs);
                    if (changed) MediaChanged();
                }
            } catch (...) {}
            // events and commands wake it at once; right after a press it also looks every 250 ms until the app has confirmed
            WaitForSingleObject(g_mEv, !MediaWanted() ? 5000 : GetTickCount64() < fastUntil || GetTickCount64() < g_mHoldUntil ? 250 : 5000);
        }
    } catch (...) {}
    return 0;
}
static void StartMedia() {
    InitializeCriticalSection(&g_mCs);
    InitializeCriticalSection(&g_calCs);
    g_mEv = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_mThread = CreateThread(nullptr, 0, MediaThread, nullptr, 0, nullptr);
}
static void StopMedia() {
    if (!g_mThread) return;
    EnterCriticalSection(&g_mCs);
    g_mStop = true;
    LeaveCriticalSection(&g_mCs);
    SetEvent(g_mEv);
    WaitForSingleObject(g_mThread, 5000);
    CloseHandle(g_mThread);
    CloseHandle(g_mEv);
    g_mThread = nullptr;
}
namespace mp { static bool Owns(); static bool Playing(); static void Cmd(int c); static void Toggle(const RECT& b); static void Stop(); }
static void MediaCmd(LONG c) {
    if (mp::Owns()) { mp::Cmd((int)c); return; }  // our own player, not another app
    if (c == 2) {  // flip the button now; the session confirms (or corrects it) within a moment
        EnterCriticalSection(&g_mCs);
        g_mHoldVal = !g_mPlaying;
        g_mPlaying = g_mHoldVal;
        g_mHoldUntil = GetTickCount64() + 1500;
        LeaveCriticalSection(&g_mCs);
        MediaChanged();
    }
    InterlockedExchange(&g_mCmd, c);
    SetEvent(g_mEv);
    if (!g_mHas) {  // no app has a media session: the media key still reaches players that listen for it
        const WORD vk = c == 1 ? VK_MEDIA_PREV_TRACK : c == 2 ? VK_MEDIA_PLAY_PAUSE : VK_MEDIA_NEXT_TRACK;
        keybd_event(vk, 0, KEYEVENTF_EXTENDEDKEY, 0);
        keybd_event(vk, 0, KEYEVENTF_EXTENDEDKEY | KEYEVENTF_KEYUP, 0);
    }
}


// ---------------------------------------------------------------- Do Not Disturb and the focus timer
// Do Not Disturb is the switch Settings itself flips: banners off for every app, toasts still reach the Action Center.
static bool g_dnd;
static void GameToggle();
static bool g_game;  // gaming mode is on
static const WCHAR kNotifKey[] = L"Software\\Microsoft\\Windows\\CurrentVersion\\Notifications\\Settings";
static void ReadDnd() {
    DWORD v = 1, n = sizeof(v);
    if (RegGetValueW(HKEY_CURRENT_USER, kNotifKey, L"NOC_GLOBAL_SETTING_TOASTS_ENABLED", RRF_RT_REG_DWORD, nullptr, &v, &n) != ERROR_SUCCESS)
        v = 1;  // never set: banners are on
    g_dnd = v == 0;
}
static void SetDnd(bool on) {
    DWORD v = on ? 0 : 1;
    RegSetKeyValueW(HKEY_CURRENT_USER, kNotifKey, L"NOC_GLOBAL_SETTING_TOASTS_ENABLED", REG_DWORD, &v, sizeof(v));
    g_dnd = on;
}

// The lengths picked in the clock flyout, in seconds: focus, break, timer. Stored in the mod's storage; until the
// first change the "Focus minutes" / "Break minutes" settings give the first two.
static int& Pick(int i) {
    static int v[3];
    static bool loaded;
    if (!loaded) {
        loaded = true;
        WCHAR b[64] = L"";
        Wh_GetStringValue(L"clockPick", b, ARRAYSIZE(b));
        if (swscanf(b, L"%d,%d,%d", &v[0], &v[1], &v[2]) != 3) v[0] = v[1] = v[2] = 0;
        if (v[0] <= 0) v[0] = g_s.pomoWork * 60;
        if (v[1] <= 0) v[1] = g_s.pomoBreak * 60;
        if (v[2] <= 0) v[2] = 300;
    }
    return v[i];
}
static void SavePicks() {
    WCHAR b[64];
    swprintf_s(b, L"%d,%d,%d", Pick(0), Pick(1), Pick(2));
    Wh_SetStringValue(L"clockPick", b);
}
enum { SND_TICK, SND_OPEN, SND_CLOSE, SND_CHIME, SND_KEY, SND_ENTER, SND_N };
static void Sound(int id, int theme = 0);
enum { PH_IDLE, PH_WORK, PH_BREAK };
static int g_phase = PH_IDLE;
static bool g_pRun, g_pDndBefore;
static ULONGLONG g_pEnd, g_pLeft;  // while running: the tick it ends at; while paused: milliseconds left
static int& Pick(int i);
static ULONGLONG PomoLen(int ph) { return (ULONGLONG)Pick(ph == PH_WORK ? 0 : 1) * 1000; }
static ULONGLONG PomoLeft() {
    ULONGLONG now = GetTickCount64();
    return g_pRun ? (g_pEnd > now ? g_pEnd - now : 0) : g_pLeft;
}
static void PomoEnter(int ph) {
    int prev = g_phase;
    if (ph != prev) Sound(SND_CHIME);
    g_phase = ph;
    g_pRun = ph != PH_IDLE;
    g_pLeft = ph == PH_IDLE ? 0 : PomoLen(ph);
    g_pEnd = GetTickCount64() + g_pLeft;
    if (!g_s.pomoDnd) return;
    if (ph == PH_WORK) {
        if (prev == PH_IDLE) g_pDndBefore = g_dnd;  // what to put back when the whole session ends
        SetDnd(true);
    } else if (ph == PH_BREAK) SetDnd(false);
    else if (prev != PH_IDLE) SetDnd(g_pDndBefore);
}
static void PomoToggle() {
    if (g_phase == PH_IDLE) PomoEnter(PH_WORK);
    else if (g_pRun) { g_pLeft = PomoLeft(); g_pRun = false; }
    else { g_pEnd = GetTickCount64() + g_pLeft; g_pRun = true; }
}
static void PomoSkip() { PomoEnter(g_phase == PH_WORK ? PH_BREAK : PH_WORK); }

// Plain countdown timer and stopwatch of the clock flyout
static int g_tmState;  // 0 idle, 1 running, 2 paused
static ULONGLONG g_tmEnd, g_tmLeft, g_tmLen;
static bool g_swRun;
static ULONGLONG g_swStart, g_swAcc;  // ms
static ULONGLONG TimerLeft() {
    ULONGLONG now = GetTickCount64();
    return g_tmState == 1 ? (g_tmEnd > now ? g_tmEnd - now : 0) : g_tmLeft;
}
static ULONGLONG StopwatchMs() { return g_swAcc + (g_swRun ? GetTickCount64() - g_swStart : 0); }
static void TimerAction(int what) {  // 0 start / pause / resume, 1 cancel
    if (what == 1) { g_tmState = 0; return; }
    if (g_tmState == 0) { g_tmLen = g_tmLeft = (ULONGLONG)Pick(2) * 1000; g_tmEnd = GetTickCount64() + g_tmLeft; g_tmState = 1; }
    else if (g_tmState == 1) { g_tmLeft = TimerLeft(); g_tmState = 2; }
    else { g_tmEnd = GetTickCount64() + g_tmLeft; g_tmState = 1; }
}
static void TimerTick() {
    if (g_tmState == 1 && TimerLeft() == 0) { MessageBeep(MB_ICONASTERISK); g_tmState = 0; }
}
static void PomoTick() {  // a finished phase rolls into the next one
    TimerTick();
    if (g_pRun && PomoLeft() == 0) {
        MessageBeep(MB_ICONASTERISK);
        PomoSkip();
    }
}


// ---------------------------------------------------------------- calendar (private ICS links: Google, Outlook, ...)
// Fetched only while the clock flyout is open (at most every 10 minutes), on a short-lived thread. Recurring events
// are expanded for -2..+12 months. shortcut: a TZID other than the PC's is read as local time, BYDAY with an
// ordinal ("2nd Tuesday") repeats on the same date instead; upgrade with a tz database if that ever matters.
struct CalEv { long long s, e; bool allDay; std::wstring title, link; };  // minutes since 1601, local time; link = how to join, if the event has one
static std::vector<CalEv> g_evs;
static volatile LONG g_calBusy;
static ULONGLONG g_calLast;
static bool g_calLoaded;
static int g_calFail;
static int g_calY, g_calM, g_calSel;  // month on show, selected day (0 none)

static long long MinOf(const SYSTEMTIME& st) {
    FILETIME ft;
    if (!SystemTimeToFileTime(&st, &ft)) return -1;
    return (((long long)ft.dwHighDateTime << 32) | ft.dwLowDateTime) / 600000000LL;
}
static SYSTEMTIME StOf(long long min) {
    long long t = min * 600000000LL;
    FILETIME ft;
    ft.dwLowDateTime = (DWORD)t;
    ft.dwHighDateTime = (DWORD)(t >> 32);
    SYSTEMTIME st{};
    FileTimeToSystemTime(&ft, &st);
    return st;
}
static long long DayMin(int y, int m, int d) {
    SYSTEMTIME st{};
    st.wYear = (WORD)y; st.wMonth = (WORD)m; st.wDay = (WORD)d;
    return MinOf(st);
}

// 20261203T101500Z, 20261203T101500 or 20261203 -> local minutes
static bool ParseDt(const std::wstring& v, bool& allDay, long long& out) {
    if (v.size() < 8) return false;
    auto num = [&](size_t p, size_t n) { return _wtoi(v.substr(p, n).c_str()); };
    SYSTEMTIME st{};
    st.wYear = (WORD)num(0, 4); st.wMonth = (WORD)num(4, 2); st.wDay = (WORD)num(6, 2);
    allDay = v.size() < 15;
    if (!allDay) { st.wHour = (WORD)num(9, 2); st.wMinute = (WORD)num(11, 2); st.wSecond = (WORD)num(13, 2); }
    if (!allDay && v.back() == L'Z') {
        SYSTEMTIME loc;
        if (SystemTimeToTzSpecificLocalTime(nullptr, &st, &loc)) st = loc;
    }
    out = MinOf(st);
    return out >= 0;
}

struct RawEv {
    std::wstring uid, title, rrule, conf, loc, desc, link;
    long long s = 0, e = 0, recId = -1;
    bool has = false, allDay = false, cancelled = false, hasEnd = false;
    std::vector<long long> ex;
};

static std::wstring IcsUnescape(const std::wstring& v) {
    std::wstring r;
    for (size_t i = 0; i < v.size(); i++) {
        if (v[i] == L'\\' && i + 1 < v.size()) {
            i++;
            r += (v[i] == L'n' || v[i] == L'N') ? L' ' : v[i];
        } else r += v[i];
    }
    return r;
}

// How to join an event: the conference field Google and Outlook write, a web address in the location, or a Zoom / Meet / Teams / Webex
// address inside the description. The caller still checks the scheme (MeetLink) before anything opens it.
static std::wstring IcsJoinLink(const RawEv& r) {
    if (!r.conf.empty()) return r.conf;
    if (r.loc.rfind(L"http", 0) == 0) return r.loc;
    static const PCWSTR hosts[] = {L"zoom.us", L"meet.google.com", L"teams.microsoft.com", L"teams.live.com", L"webex.com", L"whereby.com", L"meet.jit.si", L"gotomeeting.com"};
    for (size_t p = r.desc.find(L"https://"); p != std::wstring::npos; p = r.desc.find(L"https://", p + 8)) {
        size_t e = r.desc.find_first_of(L" <>\"'", p);
        std::wstring u = r.desc.substr(p, e == std::wstring::npos ? e : e - p);
        for (PCWSTR h : hosts) if (u.find(h) != std::wstring::npos) return u;
    }
    return L"";
}

static void ParseIcs(const std::wstring& text, std::vector<RawEv>& raw) {
    // unfold: a line starting with a space or tab continues the previous one
    std::vector<std::wstring> lines;
    size_t i = 0;
    while (i < text.size()) {
        size_t e = text.find(L'\n', i);
        if (e == std::wstring::npos) e = text.size();
        std::wstring ln = text.substr(i, e - i);
        if (!ln.empty() && ln.back() == L'\r') ln.pop_back();
        if (!ln.empty() && (ln[0] == L' ' || ln[0] == L'\t') && !lines.empty()) lines.back() += ln.substr(1);
        else lines.push_back(ln);
        i = e + 1;
    }
    RawEv cur;
    bool in = false;
    for (auto& ln : lines) {
        if (ln == L"BEGIN:VEVENT") { cur = RawEv(); in = true; continue; }
        if (ln == L"END:VEVENT") {
            if (in && cur.has) { cur.link = IcsJoinLink(cur); raw.push_back(cur); }
            in = false;
            continue;
        }
        if (!in) continue;
        size_t colon = ln.find(L':');
        if (colon == std::wstring::npos) continue;
        std::wstring key = ln.substr(0, colon), val = ln.substr(colon + 1);
        size_t semi = key.find(L';');
        if (semi != std::wstring::npos) key = key.substr(0, semi);
        bool ad;
        long long t;
        if (key == L"DTSTART") { if (ParseDt(val, ad, t)) { cur.s = t; cur.allDay = ad; cur.has = true; } }
        else if (key == L"DTEND") { if (ParseDt(val, ad, t)) { cur.e = t; cur.hasEnd = true; } }
        else if (key == L"SUMMARY") cur.title = IcsUnescape(val);
        else if (key == L"X-GOOGLE-CONFERENCE" || key == L"X-MICROSOFT-SKYPETEAMSMEETINGURL") cur.conf = val;
        else if (key == L"LOCATION") cur.loc = IcsUnescape(val);
        else if (key == L"DESCRIPTION") cur.desc = IcsUnescape(val);
        else if (key == L"UID") cur.uid = val;
        else if (key == L"RRULE") cur.rrule = val;
        else if (key == L"STATUS") cur.cancelled = val == L"CANCELLED";
        else if (key == L"RECURRENCE-ID") { if (ParseDt(val, ad, t)) cur.recId = t; }
        else if (key == L"EXDATE") {
            size_t p = 0;
            while (p <= val.size()) {
                size_t c = val.find(L',', p);
                if (c == std::wstring::npos) c = val.size();
                if (ParseDt(val.substr(p, c - p), ad, t)) cur.ex.push_back(t);
                p = c + 1;
            }
        }
    }
}

static void ExpandEv(const RawEv& r, long long w0, long long w1, std::vector<CalEv>& out,
                     const std::vector<std::pair<std::wstring, long long>>& overridden) {
    long long len = r.hasEnd ? std::max(0LL, r.e - r.s) : (r.allDay ? 1440 : 0);
    auto emit = [&](long long occ) {
        if (occ + len < w0 || occ >= w1) return;
        for (long long x : r.ex) if (x == occ || (r.allDay && x / 1440 == occ / 1440)) return;
        for (auto& o : overridden) if (o.second == occ && o.first == r.uid) return;
        out.push_back({occ, occ + len, r.allDay, r.title, r.link});
    };
    if (r.rrule.empty()) { emit(r.s); return; }
    std::wstring freq;
    int interval = 1, count = 0, mask = 0;
    long long until = -1;
    size_t p = 0;
    while (p <= r.rrule.size()) {
        size_t sc = r.rrule.find(L';', p);
        if (sc == std::wstring::npos) sc = r.rrule.size();
        std::wstring kv = r.rrule.substr(p, sc - p);
        size_t eq = kv.find(L'=');
        if (eq != std::wstring::npos) {
            std::wstring k = kv.substr(0, eq), v = kv.substr(eq + 1);
            bool ad;
            long long t;
            if (k == L"FREQ") freq = v;
            else if (k == L"INTERVAL") interval = std::max(1, _wtoi(v.c_str()));
            else if (k == L"COUNT") count = _wtoi(v.c_str());
            else if (k == L"UNTIL") { if (ParseDt(v, ad, t)) until = ad ? t + 1439 : t; }
            else if (k == L"BYDAY") {
                static const WCHAR* names[7] = {L"MO", L"TU", L"WE", L"TH", L"FR", L"SA", L"SU"};
                for (int d = 0; d < 7; d++) if (v.find(names[d]) != std::wstring::npos) mask |= 1 << d;
            }
        }
        p = sc + 1;
    }
    long long startDay = r.s / 1440, tod = r.s % 1440;
    int n = 0;
    auto take = [&](long long day) {  // false once the rule is exhausted
        long long occ = day * 1440 + tod;
        if ((count && ++n > count) || (until >= 0 && occ > until)) return false;
        emit(occ);
        return true;
    };
    if (freq == L"DAILY") {
        for (long long d = startDay; d * 1440 < w1; d += interval) if (!take(d)) break;
    } else if (freq == L"WEEKLY") {
        if (!mask) mask = 1 << (startDay % 7);  // days since 1601-01-01 count from a Monday
        for (long long d = startDay; d * 1440 < w1; d++)
            if ((mask >> (d % 7) & 1) && ((d / 7 - startDay / 7) % interval == 0) && !take(d)) break;
    } else if (freq == L"MONTHLY" || freq == L"YEARLY") {
        SYSTEMTIME ss = StOf(r.s);
        bool yearly = freq == L"YEARLY";
        for (int k = 0; k < 4000; k += interval) {
            int y = ss.wYear, m = ss.wMonth - 1;
            if (yearly) y += k; else { m += k; y += m / 12; m %= 12; }
            long long dm = DayMin(y, m + 1, ss.wDay);
            if (dm < 0) continue;  // the 31st in a short month: skipped
            if (dm >= w1) break;
            if (!take(dm / 1440)) break;
        }
    } else emit(r.s);
}

static std::string HttpGet(std::wstring url) {
    std::string body;
    if (url.rfind(L"webcal://", 0) == 0) url = L"https://" + url.substr(9);
    URL_COMPONENTSW uc{};
    uc.dwStructSize = sizeof(uc);
    uc.dwHostNameLength = uc.dwUrlPathLength = uc.dwExtraInfoLength = (DWORD)-1;
    if (!WinHttpCrackUrl(url.c_str(), 0, 0, &uc) || !uc.lpszHostName) return body;
    std::wstring host(uc.lpszHostName, uc.dwHostNameLength), path(uc.lpszUrlPath, uc.dwUrlPathLength + uc.dwExtraInfoLength);
    HINTERNET s = WinHttpOpen(L"Mozilla/5.0", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY, nullptr, nullptr, 0);
    if (!s) return body;
    WinHttpSetTimeouts(s, 5000, 5000, 10000, 20000);
    if (HINTERNET c = WinHttpConnect(s, host.c_str(), uc.nPort, 0)) {
        DWORD fl = uc.nScheme == INTERNET_SCHEME_HTTPS ? WINHTTP_FLAG_SECURE : 0;
        if (HINTERNET rq = WinHttpOpenRequest(c, L"GET", path.c_str(), nullptr, nullptr, nullptr, fl)) {
            DWORD status = 0, sz = sizeof(status);
            if (WinHttpSendRequest(rq, nullptr, 0, nullptr, 0, 0, 0) && WinHttpReceiveResponse(rq, nullptr) &&
                WinHttpQueryHeaders(rq, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, nullptr, &status, &sz, nullptr) &&
                status == 200) {
                char buf[8192];
                DWORD got;
                while (WinHttpReadData(rq, buf, sizeof(buf), &got) && got && body.size() < (16u << 20)) body.append(buf, got);
            }
            WinHttpCloseHandle(rq);
        }
        WinHttpCloseHandle(c);
    }
    WinHttpCloseHandle(s);
    return body;
}

static DWORD WINAPI CalThread(void* arg) {
    std::wstring* feeds = (std::wstring*)arg;
    std::vector<RawEv> raw;
    int fail = 0;
    size_t p = 0;
    while (p < feeds->size()) {  // links are split on whitespace, commas and semicolons
        size_t e = feeds->find_first_of(L" \t\r\n,;", p);
        if (e == std::wstring::npos) e = feeds->size();
        std::wstring url = feeds->substr(p, e - p);
        p = e + 1;
        if (url.empty()) continue;
        std::string body = HttpGet(url);
        if (body.find("BEGIN:VCALENDAR") == std::string::npos) { fail++; continue; }
        int n = MultiByteToWideChar(CP_UTF8, 0, body.data(), (int)body.size(), nullptr, 0);
        std::wstring w(n, L'\0');
        MultiByteToWideChar(CP_UTF8, 0, body.data(), (int)body.size(), w.data(), n);
        ParseIcs(w, raw);
    }
    delete feeds;
    SYSTEMTIME now;
    GetLocalTime(&now);
    long long m = MinOf(now), w0 = m - 62 * 1440, w1 = m + 366 * 1440;
    std::vector<std::pair<std::wstring, long long>> overridden;  // single instances moved or edited: hide the rule's own
    for (auto& r : raw) if (r.recId >= 0) overridden.push_back({r.uid, r.recId});
    std::vector<CalEv> out;
    for (auto& r : raw) if (!r.cancelled) ExpandEv(r, w0, w1, out, overridden);
    std::sort(out.begin(), out.end(), [](const CalEv& a, const CalEv& b) { return a.s < b.s; });
    EnterCriticalSection(&g_calCs);
    g_evs.swap(out);
    g_calFail = fail;
    g_calLoaded = true;
    g_calLast = GetTickCount64();
    LeaveCriticalSection(&g_calCs);
    InterlockedExchange(&g_calBusy, 0);
    return 0;
}

static void CalRefresh() {
    if (g_s.calFeeds.empty() || g_calBusy) return;
    if (g_calLoaded && GetTickCount64() - g_calLast < 600000) return;
    if (InterlockedCompareExchange(&g_calBusy, 1, 0)) return;
    HANDLE t = CreateThread(nullptr, 0, CalThread, new std::wstring(g_s.calFeeds), 0, nullptr);
    if (t) CloseHandle(t);
    else InterlockedExchange(&g_calBusy, 0);
}

static void CalReset() {
    SYSTEMTIME t;
    GetLocalTime(&t);
    g_calY = t.wYear; g_calM = t.wMonth; g_calSel = t.wDay;
}

// 0 = Monday ... 6 = Sunday, the first column of the grid
static int CalFirstDay() {
    DWORD v = 0;
    GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, LOCALE_IFIRSTDAYOFWEEK | LOCALE_RETURN_NUMBER, (LPWSTR)&v, 2);
    return (int)(v % 7);
}

static const float kCalH = 244, kCalHead = 36, kCalWk = 24, kCalRow = 30;

// which days of the month on show have events
static void CalDays(bool has[32]) {
    memset(has, 0, 32);
    long long a = DayMin(g_calY, g_calM, 1), b = DayMin(g_calM == 12 ? g_calY + 1 : g_calY, g_calM == 12 ? 1 : g_calM + 1, 1);
    EnterCriticalSection(&g_calCs);
    for (auto& e : g_evs) {
        if (e.e < a && e.s < a) continue;
        if (e.s >= b) break;
        long long lastMin = e.allDay || e.e > e.s ? e.e - 1 : e.s;
        for (long long d = std::max(e.s, a) / 1440; d <= std::min(lastMin, b - 1) / 1440; d++) has[d - a / 1440 + 1] = true;
    }
    LeaveCriticalSection(&g_calCs);
}

static void CalClick(float x, float y, float W) {
    if (y < kCalHead) {
        int dir = x > W - 16 - 30 ? 1 : x > W - 16 - 62 ? -1 : 0;
        SYSTEMTIME t;
        GetLocalTime(&t);
        if (dir) {
            g_calM += dir;
            if (g_calM < 1) { g_calM = 12; g_calY--; }
            if (g_calM > 12) { g_calM = 1; g_calY++; }
        } else { g_calY = t.wYear; g_calM = t.wMonth; }
        g_calSel = g_calY == t.wYear && g_calM == t.wMonth ? t.wDay : 1;
        return;
    }
    float cw = (W - 32) / 7;
    int row = (int)((y - kCalHead - kCalWk) / kCalRow), col = (int)((x - 16) / cw);
    if (row < 0 || row > 5 || col < 0 || col > 6) return;
    int first = (int)((DayMin(g_calY, g_calM, 1) / 1440 % 7 - CalFirstDay() + 7) % 7);
    int day = row * 7 + col - first + 1;
    if (day >= 1 && DayMin(g_calY, g_calM, day) >= 0) g_calSel = day;
}

// ---------------------------------------------------------------- brightness
// Laptop panel through the video driver, otherwise DDC/CI on the primary monitor
#define WH_IOCTL_VIDEO_QUERY_SUPPORTED_BRIGHTNESS 0x230496
#define WH_IOCTL_VIDEO_QUERY_DISPLAY_BRIGHTNESS 0x230498
#define WH_IOCTL_VIDEO_SET_DISPLAY_BRIGHTNESS 0x23049C
struct WhDisplayBrightness { UCHAR policy, ac, dc; };

static HANDLE OpenLcd() {
    return CreateFileW(L"\\\\.\\LCD", GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                       OPEN_EXISTING, 0, nullptr);
}

// WMI (root\WMI, WmiMonitorBrightness): how Snapdragon / OLED laptops expose their panel, where the video-driver
// IOCTL above is not available. Returns the percentage, or -1; sets it first when absPct >= 0.
static IWbemServices* g_wbem;

static IWbemServices* Wbem() {
    if (g_wbem) return g_wbem;
    IWbemLocator* loc = nullptr;
    if (FAILED(CoCreateInstance(CLSID_WbemLocator, nullptr, CLSCTX_INPROC_SERVER, IID_IWbemLocator, (void**)&loc)))
        return nullptr;
    BSTR ns = SysAllocString(L"ROOT\\WMI");
    HRESULT hr = loc->ConnectServer(ns, nullptr, nullptr, nullptr, 0, nullptr, nullptr, &g_wbem);
    SysFreeString(ns);
    loc->Release();
    if (FAILED(hr)) { g_wbem = nullptr; return nullptr; }
    CoSetProxyBlanket(g_wbem, RPC_C_AUTHN_WINNT, RPC_C_AUTHZ_NONE, nullptr, RPC_C_AUTHN_LEVEL_CALL,
                      RPC_C_IMP_LEVEL_IMPERSONATE, nullptr, EOAC_NONE);
    return g_wbem;
}

// The first active instance of a class, or null
static IWbemClassObject* WbemFirst(IWbemServices* s, PCWSTR query) {
    BSTR lang = SysAllocString(L"WQL"), q = SysAllocString(query);
    IEnumWbemClassObject* en = nullptr;
    IWbemClassObject* o = nullptr;
    if (SUCCEEDED(s->ExecQuery(lang, q, WBEM_FLAG_FORWARD_ONLY | WBEM_FLAG_RETURN_IMMEDIATELY, nullptr, &en)) && en) {
        ULONG n = 0;
        if (en->Next(2000, 1, &o, &n) != S_OK) o = nullptr;
        en->Release();
    }
    SysFreeString(lang);
    SysFreeString(q);
    return o;
}

static int WmiBrightness(int absPct) {
    IWbemServices* s = Wbem();
    if (!s) return -1;
    int cur = -1;
    if (IWbemClassObject* o = WbemFirst(s, L"SELECT * FROM WmiMonitorBrightness WHERE Active=TRUE")) {
        VARIANT v;
        VariantInit(&v);
        if (SUCCEEDED(o->Get(L"CurrentBrightness", 0, &v, nullptr, nullptr)) && v.vt != VT_NULL) cur = v.bVal;
        VariantClear(&v);
        o->Release();
    }
    if (cur < 0 || absPct < 0 || absPct == cur) return cur;

    int result = cur;
    IWbemClassObject* inst = WbemFirst(s, L"SELECT * FROM WmiMonitorBrightnessMethods WHERE Active=TRUE");
    BSTR cls = SysAllocString(L"WmiMonitorBrightnessMethods"), method = SysAllocString(L"WmiSetBrightness");
    IWbemClassObject *def = nullptr, *inDef = nullptr, *in = nullptr;
    if (inst && SUCCEEDED(s->GetObject(cls, 0, nullptr, &def, nullptr)) &&
        SUCCEEDED(def->GetMethod(L"WmiSetBrightness", 0, &inDef, nullptr)) &&
        SUCCEEDED(inDef->SpawnInstance(0, &in))) {
        VARIANT t, b, path;
        VariantInit(&t); VariantInit(&b); VariantInit(&path);
        t.vt = VT_I4; t.lVal = 1;
        b.vt = VT_I4; b.lVal = std::clamp(absPct, 0, 100);
        in->Put(L"Timeout", 0, &t, 0);
        in->Put(L"Brightness", 0, &b, 0);
        if (SUCCEEDED(inst->Get(L"__PATH", 0, &path, nullptr, nullptr)) && path.vt == VT_BSTR) {
            HRESULT hr = s->ExecMethod(path.bstrVal, method, 0, nullptr, in, nullptr, nullptr);
            if (SUCCEEDED(hr)) result = b.lVal;
            else Wh_Log(L"WmiSetBrightness failed: 0x%08lX", (ULONG)hr);
        }
        VariantClear(&path);
    }
    Rel(in); Rel(inDef); Rel(def); Rel(inst);
    SysFreeString(cls);
    SysFreeString(method);
    return result;
}

// step: 0 reads only; +1/-1 moves one notch. Returns the percentage, or -1 when unsupported.
static int Brightness(int step, int absPct = -1) {
    if (HANDLE h = OpenLcd(); h != INVALID_HANDLE_VALUE) {
        UCHAR lv[256];
        DWORD n = 0;
        WhDisplayBrightness cur{};
        int res = -1;
        if (DeviceIoControl(h, WH_IOCTL_VIDEO_QUERY_SUPPORTED_BRIGHTNESS, nullptr, 0, lv, sizeof(lv), &n, nullptr) &&
            n && DeviceIoControl(h, WH_IOCTL_VIDEO_QUERY_DISPLAY_BRIGHTNESS, nullptr, 0, &cur, sizeof(cur), &n,
                                 nullptr)) {
            std::vector<int> levels(lv, lv + std::min<DWORD>(n, 256));
            std::sort(levels.begin(), levels.end());
            int now = g_bat.present && !g_bat.ac ? cur.dc : cur.ac, to = now;
            if (step > 0) { for (int v : levels) if (v > now) { to = v; break; } }
            if (step < 0) { for (int v : levels) if (v < now) to = v; }
            if (absPct >= 0) {  // the supported level nearest the request
                to = levels[0];
                for (int v : levels) if (abs(v - absPct) < abs(to - absPct)) to = v;
            }
            if (to != now) {
                WhDisplayBrightness set{3, (UCHAR)to, (UCHAR)to};  // 3 = apply to both AC and battery
                DeviceIoControl(h, WH_IOCTL_VIDEO_SET_DISPLAY_BRIGHTNESS, &set, sizeof(set), nullptr, 0, &n, nullptr);
            }
            res = to;
        }
        CloseHandle(h);
        if (res >= 0) return res;
    }
    {
        int now = WmiBrightness(-1);
        if (now >= 0) return step || absPct >= 0 ? WmiBrightness(absPct >= 0 ? absPct : std::clamp(now + 5 * step, 0, 100)) : now;
    }
    int res = -1;
    HMONITOR mon = MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY);
    DWORD count = 0;
    if (GetNumberOfPhysicalMonitorsFromHMONITOR(mon, &count) && count) {
        std::vector<PHYSICAL_MONITOR> pm(count);
        if (GetPhysicalMonitorsFromHMONITOR(mon, count, pm.data())) {
            DWORD lo, cur, hi;
            if (GetMonitorBrightness(pm[0].hPhysicalMonitor, &lo, &cur, &hi) && hi > lo) {
                int pct = (int)((cur - lo) * 100 / (hi - lo));
                if (step || absPct >= 0) {
                    pct = absPct >= 0 ? std::clamp(absPct, 0, 100) : std::clamp(pct + 5 * step, 0, 100);
                    SetMonitorBrightness(pm[0].hPhysicalMonitor, lo + (hi - lo) * pct / 100);
                }
                res = pct;
            }
            DestroyPhysicalMonitors(count, pm.data());
        }
    }
    return res;
}

// ---------------------------------------------------------------- windows / apps
static std::wstring ExeOfUncached(HWND h, DWORD pid);
static std::wstring ExeOf(HWND h) {  // cached per window and process: the 500 ms refresh asked every window again, and an elevated one cost a process snapshot
    DWORD pid = 0;
    GetWindowThreadProcessId(h, &pid);
    static thread_local std::map<HWND, std::pair<DWORD, std::wstring>> cache;
    auto it = cache.find(h);
    if (it != cache.end() && it->second.first == pid) return it->second.second;
    if (cache.size() > 400) cache.clear();
    std::wstring r = ExeOfUncached(h, pid);
    if (!r.empty()) cache[h] = {pid, r};
    return r;
}
static std::wstring ExeOfUncached(HWND h, DWORD pid) {
    HANDLE p = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!p) {  // shortcut: only programs in System32 (Task Manager, regedit...) are found this way
        std::wstring r;
        HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
        if (snap != INVALID_HANDLE_VALUE) {
            PROCESSENTRY32W pe{sizeof(pe)};
            for (BOOL ok = Process32FirstW(snap, &pe); ok && r.empty(); ok = Process32NextW(snap, &pe)) {
                if (pe.th32ProcessID != pid) continue;
                WCHAR sys[MAX_PATH];
                UINT n = GetSystemDirectoryW(sys, MAX_PATH);
                std::wstring f = std::wstring(sys, n) + L"\\" + pe.szExeFile;
                if (GetFileAttributesW(f.c_str()) != INVALID_FILE_ATTRIBUTES) r = f;
            }
            CloseHandle(snap);
        }
        return r;
    }
    WCHAR buf[MAX_PATH * 2];
    DWORD n = ARRAYSIZE(buf);
    std::wstring r;
    if (QueryFullProcessImageNameW(p, 0, buf, &n)) r = buf;
    CloseHandle(p);
    return r;
}

static std::wstring Lower(std::wstring s) {
    for (auto& c : s) c = towlower(c);
    return s;
}

// The name Windows keeps for a window, without asking its program: a busy one would hold the bar up, and went missing from the overview.
static int WinText(HWND w, WCHAR* b, int n) {
    b[0] = 0;
    return InternalGetWindowText(w, b, n);
}
static bool IsTaskbarWindow(HWND h) {
    if (!IsWindowVisible(h) || GetWindow(h, GW_OWNER)) return false;
    LONG ex = GetWindowLong(h, GWL_EXSTYLE);
    if ((ex & WS_EX_TOOLWINDOW) && !(ex & WS_EX_APPWINDOW)) return false;
    { WCHAR t[2]; if (!WinText(h, t, 2)) return false; }
    BOOL cloaked = FALSE;
    DwmGetWindowAttribute(h, DWMWA_CLOAKED, &cloaked, sizeof(cloaked));
    if (cloaked) return false;
    for (auto& s : g_strips) if (s.hwnd == h) return false;
    if (h == g_panel.hwnd || h == g_spot.hwnd || h == g_tip.hwnd || h == g_ov) return false;
    return true;
}

static HICON WindowIconAsk(HWND h) {
    DWORD_PTR r = 0;
    for (WPARAM w : {(WPARAM)ICON_BIG, (WPARAM)ICON_SMALL2}) {
        SendMessageTimeoutW(h, WM_GETICON, w, 0, SMTO_ABORTIFHUNG, 50, &r);
        if (r) return (HICON)r;
    }
    return (HICON)GetClassLongPtrW(h, GCLP_HICON);
}

// Asking another program for its icon can wait up to 50 ms a try. The answer is kept for 10 s (also when it is none), so a busy window
// (a terminal under WSL load) is asked once in a while instead of twice every refresh, which froze the bar.
static HICON WindowIcon(HWND h) {
    static std::map<HWND, std::pair<HICON, ULONGLONG>> cache;
    const ULONGLONG now = GetTickCount64();
    auto it = cache.find(h);
    if (it != cache.end() && now - it->second.second < 10000) return it->second.first;
    if (cache.size() > 256) cache.clear();
    HICON ic = WindowIconAsk(h);
    cache[h] = {ic, now};
    return ic;
}

// The name a person knows an app by: the exe's FileDescription, else its file name; a window title without a path
static std::map<std::wstring, std::wstring> g_nameCache;
static std::wstring g_fgName;
static HWND g_wheelTarget;     // the window the last wheel notch switched to
static ULONGLONG g_wheelUntil; // how long to trust it

static std::wstring AppDisplayName(const std::wstring& exe, HWND w) {
    if (exe.empty()) {
        WCHAR b[128] = L"";
        if (w) WinText(w, b, ARRAYSIZE(b));
        return b;
    }
    auto it = g_nameCache.find(exe);
    if (it != g_nameCache.end()) return it->second;
    std::wstring name;
    DWORD ignored = 0, sz = GetFileVersionInfoSizeW(exe.c_str(), &ignored);
    if (sz) {
        std::vector<BYTE> buf(sz);
        struct Lang { WORD lang, page; }* tr = nullptr;
        UINT len = 0;
        if (GetFileVersionInfoW(exe.c_str(), 0, sz, buf.data()) &&
            VerQueryValueW(buf.data(), L"\\VarFileInfo\\Translation", (void**)&tr, &len) && len >= sizeof(Lang)) {
            WCHAR q[80];
            swprintf_s(q, L"\\StringFileInfo\\%04x%04x\\FileDescription", tr[0].lang, tr[0].page);
            PWSTR v = nullptr;
            UINT vl = 0;
            if (VerQueryValueW(buf.data(), q, (void**)&v, &vl) && vl) name = v;
        }
    }
    if (name.empty()) {
        name = PathFindFileNameW(exe.c_str());
        if (name.size() > 4 && _wcsicmp(name.c_str() + name.size() - 4, L".exe") == 0) name.resize(name.size() - 4);
    }
    if (name == Lower(name)) name[0] = (WCHAR)towupper(name[0]);  // "claude" -> "Claude"
    return g_nameCache[exe] = name;
}

// 48 px shell icon of a file; null on failure. Caller destroys.
// *generic is set when the shell had no icon of its own for an .exe and gave the stock application icon (packaged
// apps under WindowsApps are not readable, so they land there); the caller then looks for a better one.
static HICON ShellIcon(const std::wstring& path, bool* generic = nullptr) {
    SHFILEINFOW fi{};
    if (!SHGetFileInfoW(path.c_str(), 0, &fi, sizeof(fi), SHGFI_SYSICONINDEX)) return nullptr;
    static int genericExe = -2;
    if (genericExe == -2) {
        SHFILEINFOW g{};
        genericExe = SHGetFileInfoW(L"x.exe", FILE_ATTRIBUTE_NORMAL, &g, sizeof(g), SHGFI_USEFILEATTRIBUTES | SHGFI_SYSICONINDEX) ? g.iIcon : -1;
    }
    if (generic) *generic = fi.iIcon == genericExe;
    IImageList* il = nullptr;
    HICON ic = nullptr;
    if (SUCCEEDED(SHGetImageList(SHIL_EXTRALARGE, IID_PPV_ARGS(&il)))) {
        il->GetIcon(fi.iIcon, ILD_TRANSPARENT, &ic);
        il->Release();
    }
    return ic;
}

// The icon Windows shows for an app in its Start menu, found through the window's app id (AppUserModelID). This is
// the only way to the icon of a packaged (Store) app, whose exe is unreadable and whose window is a host's frame.
// Returns a 64 px 32-bit bitmap the caller deletes, or null.
static HBITMAP AumidImage(const std::wstring& id);
static HBITMAP AumidBitmap(HWND h) {
    static const PROPERTYKEY kAumid = {{0x9F4C2855, 0x9F79, 0x4B39, {0xA8, 0xD0, 0xE1, 0xD4, 0x2D, 0xE1, 0xD5, 0xF3}}, 5};
    IPropertyStore* ps = nullptr;
    std::wstring id;
    if (SUCCEEDED(SHGetPropertyStoreForWindow(h, IID_PPV_ARGS(&ps)))) {
        PROPVARIANT v;
        PropVariantInit(&v);
        if (SUCCEEDED(ps->GetValue(kAumid, &v)) && v.vt == VT_LPWSTR && v.pwszVal) id = v.pwszVal;
        PropVariantClear(&v);
        ps->Release();
    }
    return AumidImage(id);
}

static HBITMAP AumidImage(const std::wstring& id) {
    if (id.empty()) return nullptr;
    HBITMAP hb = nullptr;
    IShellItemImageFactory* f = nullptr;
    if (SUCCEEDED(SHCreateItemFromParsingName((L"shell:AppsFolder\\" + id).c_str(), nullptr, IID_PPV_ARGS(&f)))) {
        if (FAILED(f->GetImage({64, 64}, SIIGBF_ICONONLY | SIIGBF_BIGGERSIZEOK, &hb))) hb = nullptr;
        f->Release();
    }
    return hb;
}

// ---------------------------------------------------------------- browser profiles and installed web apps
// Chromium browsers put the profile name in the window title ("Page - Personal - Microsoft Edge") and installed web
// apps in windows whose title has no browser name at all ("WhatsApp Web - WhatsApp"). The profile names come from
// the browser's own "Local State" file. shortcut: Edge, Chrome and Brave only; a profile shows only when the
// browser has more than one.
struct Prof { std::wstring dir, name; };
struct BrowserDef { PCWSTR exe, suffix, dataDir; std::vector<Prof> profs; ULONGLONG read; };
static BrowserDef g_browsers[] = {
    {L"msedge.exe", L"Microsoft Edge", L"Microsoft\\Edge\\User Data"},
    {L"chrome.exe", L"Google Chrome", L"Google\\Chrome\\User Data"},
    {L"brave.exe", L"Brave", L"BraveSoftware\\Brave-Browser\\User Data"},
};

static std::wstring JsonStr(const std::string& s, size_t& i) {  // i at the opening quote; leaves i after the closing one
    std::string o;
    for (i++; i < s.size() && s[i] != '"'; i++) {
        if (s[i] == '\\' && i + 1 < s.size()) {
            i++;
            if (s[i] == 'u' && i + 4 < s.size()) {
                unsigned cp = (unsigned)strtoul(s.substr(i + 1, 4).c_str(), nullptr, 16);
                i += 4;
                if (cp < 0x80) o += (char)cp;
                else if (cp < 0x800) { o += (char)(0xC0 | cp >> 6); o += (char)(0x80 | (cp & 63)); }
                else { o += (char)(0xE0 | cp >> 12); o += (char)(0x80 | ((cp >> 6) & 63)); o += (char)(0x80 | (cp & 63)); }
            } else o += s[i];
        } else o += s[i];
    }
    i++;
    int n = MultiByteToWideChar(CP_UTF8, 0, o.data(), (int)o.size(), nullptr, 0);
    std::wstring w(n, 0);
    MultiByteToWideChar(CP_UTF8, 0, o.data(), (int)o.size(), w.data(), n);
    return w;
}

static std::vector<Prof> ParseProfiles(const std::string& js) {
    std::vector<Prof> v;
    size_t p = js.find("\"info_cache\"");
    if (p == std::string::npos || (p = js.find('{', p)) == std::string::npos) return v;
    p++;
    auto ws = [&] { while (p < js.size() && (js[p] == ' ' || js[p] == ',' || js[p] == '\n' || js[p] == '\r' || js[p] == '\t' || js[p] == ':')) p++; };
    for (;;) {
        ws();
        if (p >= js.size() || js[p] != '"') break;
        Prof pr;
        pr.dir = JsonStr(js, p);
        ws();
        if (p >= js.size() || js[p] != '{') break;
        int depth = 0;
        for (; p < js.size(); ) {
            char c = js[p];
            if (c == '"') {
                std::wstring s = JsonStr(js, p);
                size_t q = p;
                while (q < js.size() && js[q] == ' ') q++;
                if (depth == 1 && s == L"name" && q < js.size() && js[q] == ':') {
                    q++;
                    while (q < js.size() && js[q] == ' ') q++;
                    if (q < js.size() && js[q] == '"') { pr.name = JsonStr(js, q); p = q; }
                }
                continue;
            }
            p++;
            if (c == '{' || c == '[') depth++;
            else if ((c == '}' || c == ']') && --depth == 0) break;
        }
        v.push_back(pr);
    }
    return v;
}

static BrowserDef* BrowserOf(const std::wstring& exe) {
    PCWSTR fn = PathFindFileNameW(exe.c_str());
    for (auto& b : g_browsers) if (_wcsicmp(fn, b.exe) == 0) return &b;
    return nullptr;
}

static const std::vector<Prof>& ProfilesOf(BrowserDef& b) {
    if (!b.read || GetTickCount64() - b.read > 60000) {
        b.read = GetTickCount64();
        b.profs.clear();
        WCHAR base[MAX_PATH];
        if (GetEnvironmentVariableW(L"LOCALAPPDATA", base, MAX_PATH)) {
            std::wstring path = std::wstring(base) + L"\\" + b.dataDir + L"\\Local State";
            if (HANDLE h = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING, 0, nullptr); h != INVALID_HANDLE_VALUE) {
                DWORD sz = GetFileSize(h, nullptr), got = 0;
                std::string js(sz, 0);
                if (sz < (8u << 20) && ReadFile(h, js.data(), sz, &got, nullptr)) b.profs = ParseProfiles(js);
                CloseHandle(h);
            }
        }
    }
    return b.profs;
}

// What a window of a browser is: an installed web app (pwa, label), or a window of a profile (dir, name)
struct WinId { bool pwa = false; std::wstring dir, name, label; };

// The command a browser window relaunches with (the taskbar's "pin" command line); it names the profile folder
static std::wstring RelaunchOf(HWND h) {
    static const PROPERTYKEY kRelaunch = {{0x9F4C2855, 0x9F79, 0x4B39, {0xA8, 0xD0, 0xE1, 0xD4, 0x2D, 0xE1, 0xD5, 0xF3}}, 2};
    std::wstring r;
    IPropertyStore* ps = nullptr;
    if (SUCCEEDED(SHGetPropertyStoreForWindow(h, IID_PPV_ARGS(&ps)))) {
        PROPVARIANT v;
        PropVariantInit(&v);
        if (SUCCEEDED(ps->GetValue(kRelaunch, &v)) && v.vt == VT_LPWSTR) r = v.pwszVal;
        PropVariantClear(&v);
        ps->Release();
    }
    return r;
}

static WinId ClassifyWindow(const std::wstring& exe, HWND h) {
    WinId id;
    BrowserDef* b = BrowserOf(exe);
    if (!b) return id;
    WCHAR t[256] = L"";
    WinText(h, t, ARRAYSIZE(t));
    std::wstring s, rl = RelaunchOf(h);
    for (WCHAR* c = t; *c; c++) if (!(*c >= 0x200B && *c <= 0x200F) && *c != 0xFEFF) s += *c;  // Edge hides a zero-width space in "Microsoft Edge"
    size_t cut = s.rfind(L" - ");
    bool own = s.size() >= wcslen(b->suffix) && s.compare(s.size() - wcslen(b->suffix), std::wstring::npos, b->suffix) == 0;
    if (!own || rl.find(L"--app-id=") != std::wstring::npos) {  // an installed web app (or a popup), named by the end of its title
        if (!t[0]) return id;
        id.pwa = true;
        id.label = cut == std::wstring::npos ? s : s.substr(cut + 3);
        return id;
    }
    size_t p = rl.find(L"--profile-directory=");
    if (p == std::wstring::npos) return id;
    p += 20;
    bool quoted = p < rl.size() && rl[p] == L'"';
    if (quoted) p++;
    size_t e = rl.find(quoted ? L'"' : L' ', p);
    std::wstring dir = rl.substr(p, e == std::wstring::npos ? e : e - p);
    auto& profs = ProfilesOf(*b);
    if (profs.size() > 1)
        for (auto& pr : profs) if (pr.dir == dir) { id.dir = dir; id.name = pr.name; }
    return id;
}

static std::wstring PinEntry(const std::wstring& exe, const std::wstring& dir) { return dir.empty() ? exe : exe + L"::" + dir; }

static void SplitPin(const std::wstring& entry, std::wstring& exe, std::wstring& dir) {
    size_t c = entry.rfind(L"::");
    exe = c == std::wstring::npos ? entry : entry.substr(0, c);
    dir = c == std::wstring::npos ? L"" : entry.substr(c + 2);
}

// Two paths name the same program when they differ only in case, slashes or the 32-bit view of System32 (a 32-bit build starts
// "System32\x.exe" as "SysWOW64\x.exe"; on ARM it can be SysArm32). pass 1 also accepts the same file name, for a moved install.
static std::wstring NormPath(std::wstring s) {
    for (auto& c : s) { c = towlower(c); if (c == L'/') c = L'\\'; }
    for (const WCHAR* v : {L"\\syswow64\\", L"\\sysarm32\\", L"\\sysnative\\"})
        for (size_t p; (p = s.find(v)) != std::wstring::npos;) s.replace(p, wcslen(v), L"\\system32\\");
    return s;
}

static bool SameExe(const std::wstring& pin, const std::wstring& run, int pass) {
    std::wstring a = NormPath(pin), b = NormPath(run);
    if (a == b) return true;
    auto name = [](const std::wstring& p) { size_t s = p.find_last_of(L'\\'); return s == std::wstring::npos ? p : p.substr(s + 1); };
    return pass == 1 && !a.empty() && name(a) == name(b);
}

// Starts a program or file. A 32-bit build cannot see 64-bit-only programs in System32 (they are not in SysWOW64), so those go through
// Sysnative, the way a 32-bit process reaches the real System32.
// A Store app's exe (Program Files\WindowsApps\<name>_<version>_<arch>__<publisher>\x.exe) cannot be started by path, and the folder
// changes with every update. It is started by its AppUserModelID instead, found in the Apps folder by the package family
// (name + publisher) taken from that folder name. shortcut: starts the package's first app.
static std::wstring PackagedId(const std::wstring& exe) {  // the Apps-folder id (AppUserModelID) of a Store app's exe, or empty
    std::wstring low = Lower(exe);
    size_t w = low.find(L"\\windowsapps\\");
    if (w == std::wstring::npos) return L"";
    size_t a = w + 13, b = low.find(L'\\', a);
    std::wstring dir = low.substr(a, b == std::wstring::npos ? b : b - a);
    size_t u1 = dir.find(L'_'), u2 = dir.rfind(L'_');
    if (u1 == std::wstring::npos || u1 == u2) return L"";
    std::wstring fam = dir.substr(0, u1) + dir.substr(u2) + L"!", found;
    IShellItem* f = nullptr;
    if (SUCCEEDED(SHCreateItemFromParsingName(L"shell:AppsFolder", nullptr, IID_PPV_ARGS(&f)))) {
        IEnumShellItems* en = nullptr;
        if (SUCCEEDED(f->BindToHandler(nullptr, BHID_EnumItems, IID_PPV_ARGS(&en)))) {
            IShellItem* it;
            while (found.empty() && en->Next(1, &it, nullptr) == S_OK) {
                PWSTR id = nullptr;
                if (SUCCEEDED(it->GetDisplayName(SIGDN_PARENTRELATIVEPARSING, &id))) {
                    if (!_wcsnicmp(id, fam.c_str(), fam.size())) found = id;
                    CoTaskMemFree(id);
                }
                it->Release();
            }
            en->Release();
        }
        f->Release();
    }
    return found;
}

static bool RunPackaged(const std::wstring& exe) {
    std::wstring id = PackagedId(exe);
    return !id.empty() && (INT_PTR)ShellExecuteW(nullptr, L"open", (L"shell:AppsFolder\\" + id).c_str(), nullptr, nullptr, SW_SHOWNORMAL) > 32;
}

static void ShellRun(PCWSTR verb, const std::wstring& file, PCWSTR args) {
    if (!_wcsicmp(verb, L"open") && RunPackaged(file)) return;
    std::wstring f = file;
    BOOL wow = FALSE;
    if (IsWow64Process(GetCurrentProcess(), &wow) && wow) {
        WCHAR win[MAX_PATH];
        UINT n = GetWindowsDirectoryW(win, MAX_PATH);
        std::wstring sys32 = std::wstring(win, n) + L"\\System32\\", wow64 = std::wstring(win, n) + L"\\SysWOW64\\";
        if (NormPath(f).starts_with(NormPath(sys32))) {
            std::wstring rest = f.substr(sys32.size());
            if (GetFileAttributesW((wow64 + rest).c_str()) == INVALID_FILE_ATTRIBUTES) f = std::wstring(win, n) + L"\\Sysnative\\" + rest;
        }
    }
    ShellExecuteW(nullptr, verb, f.c_str(), args, nullptr, SW_SHOWNORMAL);
}

static BOOL CALLBACK EnumProc(HWND h, LPARAM lp) {
    if (!IsTaskbarWindow(h)) return TRUE;
    auto* running = (std::vector<std::pair<std::wstring, HWND>>*)lp;
    std::wstring key = Lower(ExeOf(h));
    // Packaged apps all live in ApplicationFrameHost, and elevated ones give no path: one entry per window
    if (key.empty() || key.ends_with(L"\\applicationframehost.exe")) key = L"hwnd:" + std::to_wstring((UINT_PTR)h);
    running->push_back({key, h});
    return TRUE;
}

// Rebuilds g_apps from these windows, with or without the pinned apps. Returns true when anything visible changed.
static bool AppsFrom(const std::vector<std::pair<std::wstring, HWND>>& running, bool pins) {
    // Just after a wheel switch Windows has not moved the foreground yet: trust the window we asked for
    HWND fg = g_wheelTarget && GetTickCount64() < g_wheelUntil ? g_wheelTarget : GetForegroundWindow();

    std::vector<App> apps;
    if (pins) for (auto& p : g_s.pinned) {
        App a; a.key = Lower(p); a.pinned = true;
        SplitPin(p, a.exe, a.profDir);
        apps.push_back(a);
    }
    // A pinned app takes the first window of its exe (and profile); an installed web app is never taken
    auto find = [&](const std::wstring& k, const WinId& id) -> App* {
        for (int pass = 0; pass < 2; pass++) {  // the same path first, then the same file name
            for (auto& a : apps)
                if (a.pinned && a.wins.empty() && SameExe(a.exe, k, pass) && a.profDir == id.dir) return &a;
            if (!id.dir.empty())  // a plain browser pin takes a profile's window when that profile is not pinned itself
                for (auto& a : apps)
                    if (a.pinned && a.wins.empty() && SameExe(a.exe, k, pass) && a.profDir.empty()) return &a;
        }
        return nullptr;
    };
    // One icon per window: a pinned app's icon takes the first window of its exe, every other window gets an icon
    // of its own (key "w:<hwnd>"), in first-seen order
    std::map<std::wstring, std::pair<std::wstring, HWND>> loose;  // window key -> exe key, window
    for (auto& [k, h] : running) {
        WinId id = ClassifyWindow(k, h);
        App* p = id.pwa ? nullptr : find(k, id);
        if (p) { p->wins.push_back(h); continue; }
        std::wstring wk = L"w:" + std::to_wstring((UINT_PTR)h);
        loose[wk] = {k, h};
        if (std::find(g_order.begin(), g_order.end(), wk) == g_order.end()) g_order.push_back(wk);
    }
    std::vector<std::wstring> still;
    for (auto& wk : g_order) {
        auto it = loose.find(wk);
        if (it == loose.end()) continue;
        still.push_back(wk);
        App a;
        a.key = wk;
        a.ikey = it->second.first;  // windows of one exe share a cached icon
        a.wins.push_back(it->second.second);
        if (!a.ikey.starts_with(L"hwnd:")) a.exe = ExeOf(a.wins[0]);
        apps.push_back(a);
    }
    g_order = still;

    for (auto& a : apps) {
        a.minimized = !a.wins.empty() && std::all_of(a.wins.begin(), a.wins.end(), [](HWND h) { return IsIconic(h); });
        a.active = std::find(a.wins.begin(), a.wins.end(), fg) != a.wins.end();
        if (!a.wins.empty()) {
            WinId id = ClassifyWindow(Lower(ExeOf(a.wins[0])), a.wins[0]);
            a.pwa = id.pwa;
            a.label = id.label;
            if (a.profDir.empty()) a.profDir = id.dir;
            a.profile = id.name;
            if (a.pwa) a.ikey.clear();  // its own icon, not the browser's
        }
        else if (!a.profDir.empty())
            if (BrowserDef* bd = BrowserOf(a.exe))
                for (auto& pr : ProfilesOf(*bd)) if (pr.dir == a.profDir) a.profile = pr.name;
        if ((a.exe.empty() || a.pwa) && !a.wins.empty()) a.winIcon = WindowIcon(a.wins[0]);
    }
    for (auto& a : apps)
        if (a.active) {
            g_fgName = !a.label.empty() ? a.label : AppDisplayName(a.exe, a.wins.empty() ? nullptr : a.wins[0]);
            if (!a.profile.empty()) g_fgName += L" \x00B7 " + a.profile;
            break;
        }
    // Drop cached icons of apps that are gone
    for (auto it = g_bmp.begin(); it != g_bmp.end();) {
        bool keep = std::any_of(apps.begin(), apps.end(), [&](const App& a) { return a.key == it->first || a.ikey == it->first; }) ||
                    (it->first.starts_with(L"file:") &&
                     std::find(g_files.begin(), g_files.end(), it->first.substr(5)) != g_files.end());
        if (keep) ++it;
        else { it->second->Release(); it = g_bmp.erase(it); }
    }

    bool changed = apps.size() != g_apps.size();
    for (size_t i = 0; !changed && i < apps.size(); i++)
        changed = apps[i].key != g_apps[i].key || apps[i].wins.size() != g_apps[i].wins.size() ||
                  apps[i].active != g_apps[i].active || apps[i].minimized != g_apps[i].minimized;
    g_apps = std::move(apps);
    return changed;
}

static HWND volatile g_focusWant;  // the window FocusSoon was asked for last
static void Focus(HWND h, bool soon = false) {
    // An elevated window (Task Manager, an admin tool) ignores ShowWindow from this process; SwitchToThisWindow is what Alt+Tab uses and is not blocked
    if (IsIconic(h)) { ShowWindow(h, SW_RESTORE); if (IsIconic(h)) SwitchToThisWindow(h, TRUE); }
    if (soon && g_focusWant != h) return;  // that program took its time and another window was picked since
    // We just received the wheel or click, so a plain call is normally allowed. A tapped Alt key opens Office's ribbon
    // key tips (Excel, Word) and swallows the switch, so it is only the last resort.
    if (SetForegroundWindow(h) && GetForegroundWindow() == h) return;
    HWND fg = GetForegroundWindow();
    DWORD fp = 0, ft = fg ? GetWindowThreadProcessId(fg, &fp) : 0, me = GetCurrentThreadId();
    bool att = ft && ft != me && fp != GetCurrentProcessId() && AttachThreadInput(me, ft, TRUE);  // never to our own bar: it would wait along
    BringWindowToTop(h);
    SetForegroundWindow(h);
    if (att) AttachThreadInput(me, ft, FALSE);
    if (GetForegroundWindow() == h) return;
    keybd_event(VK_MENU, 0, 0, 0);  // lets SetForegroundWindow through
    keybd_event(VK_MENU, 0, KEYEVENTF_KEYUP, 0);
    SetForegroundWindow(h);
    if (GetForegroundWindow() != h) SwitchToThisWindow(h, TRUE);
}
// The same on a thread of its own. Restoring and raising a window waits for its program, and taking the front waits for the one that has it:
// on the bar's thread a busy program froze the bar, with the overview or the switcher still covering the screen.
static void FocusSoon(HWND h) {
    g_focusWant = h;
    if (HANDLE t = CreateThread(nullptr, 0, [](LPVOID p) CALLBACK -> DWORD { Focus((HWND)p, true); return 0; }, h, 0, nullptr)) CloseHandle(t);
}

static void SendChord(std::initializer_list<WORD> keys);
static void QtHub();
static void AltTabApply(bool on);

// Wheel notches are handled on a worker thread: reading a browser's tab strip over UI Automation can take a while
// and must not stall the sidebar. The UI thread snapshots the window sequence; the worker owns the stepping.
struct WheelJob { std::vector<HWND> seq; std::vector<char> browser; int dir; bool wrap; };
static std::vector<WheelJob> g_jobs;
static CRITICAL_SECTION g_jobCs;
static HANDLE g_jobEv, g_worker;
static bool g_workerStop;

// Tab count and selected tab of a browser window; false when UI Automation shows no tab strip (then it is a plain window)
static bool BrowserTabs(IUIAutomation* ua, HWND h, int& cnt, int& sel) {
    IUIAutomationElement* root = nullptr;
    IUIAutomationCondition* cond = nullptr;
    IUIAutomationElementArray* arr = nullptr;
    VARIANT v{};
    v.vt = VT_I4;
    v.lVal = UIA_TabItemControlTypeId;
    cnt = 0; sel = -1;
    if (SUCCEEDED(ua->ElementFromHandle(h, &root)) && root &&
        SUCCEEDED(ua->CreatePropertyCondition(UIA_ControlTypePropertyId, v, &cond)) &&
        SUCCEEDED(root->FindAll(TreeScope_Descendants, cond, &arr)) && arr) {
        arr->get_Length(&cnt);
        for (int i = 0; i < cnt && sel < 0; i++) {
            IUIAutomationElement* e = nullptr;
            IUIAutomationSelectionItemPattern* p = nullptr;
            if (SUCCEEDED(arr->GetElement(i, &e)) && e) {
                if (SUCCEEDED(e->GetCurrentPatternAs(UIA_SelectionItemPatternId, IID_PPV_ARGS(&p))) && p) {
                    BOOL s = FALSE;
                    if (SUCCEEDED(p->get_CurrentIsSelected(&s)) && s) sel = i;
                    p->Release();
                }
                e->Release();
            }
        }
    }
    if (arr) arr->Release();
    if (cond) cond->Release();
    if (root) root->Release();
    return cnt > 0 && sel >= 0;
}

static void RunWheelJob(IUIAutomation* ua, const WheelJob& j) {
    ULONGLONG now = GetTickCount64();
    HWND current = g_wheelTarget && now < g_wheelUntil ? g_wheelTarget : GetForegroundWindow();
    auto it = std::find(j.seq.begin(), j.seq.end(), current);
    int n = (int)j.seq.size(), cur = it == j.seq.end() ? -1 : (int)(it - j.seq.begin()), next;
    if (cur >= 0 && j.browser[cur] && ua) {
        int cnt, sel;
        if (BrowserTabs(ua, current, cnt, sel)) {
            int t = sel + j.dir;
            // Another tab that way, or the only window, where the browser's own tab switch wraps
            if ((t >= 0 && t < cnt) || (n == 1 && j.wrap && cnt > 1)) {
                Focus(current);
                SendChord({VK_CONTROL, j.dir > 0 ? (WORD)VK_NEXT : (WORD)VK_PRIOR});
                g_wheelTarget = current;
                g_wheelUntil = GetTickCount64() + 500;
                return;
            }
        }
    }
    if (cur < 0) next = j.dir > 0 ? 0 : n - 1;
    else {
        next = cur + j.dir;
        if (next < 0 || next >= n) {
            if (!j.wrap) return;
            next = (next + n) % n;
        }
    }
    g_wheelTarget = j.seq[next];
    g_wheelUntil = GetTickCount64() + 500;
    Focus(g_wheelTarget);
    // Land on the first tab going forward and the last going back, so the tabs continue the same run
    if (next != cur && j.browser[next]) {
        Sleep(120);
        SendChord({VK_CONTROL, j.dir > 0 ? (WORD)'1' : (WORD)'9'});
    }
}

static DWORD WINAPI WheelWorker(void*) {
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    IUIAutomation* ua = nullptr;
    CoCreateInstance(CLSID_CUIAutomation, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&ua));
    bool stop = false;
    while (!stop) {
        WaitForSingleObject(g_jobEv, INFINITE);
        for (;;) {
            WheelJob j;
            EnterCriticalSection(&g_jobCs);
            stop = g_workerStop;
            bool have = !stop && !g_jobs.empty();
            if (have) { j = std::move(g_jobs.front()); g_jobs.erase(g_jobs.begin()); }
            LeaveCriticalSection(&g_jobCs);
            if (!have) break;
            RunWheelJob(ua, j);
            if (g_strips[0].hwnd) PostMessage(g_strips[0].hwnd, WM_APP + 7, 0, 0);
        }
    }
    if (ua) ua->Release();
    CoUninitialize();
    return 0;
}

static void StartWheelWorker() {
    InitializeCriticalSection(&g_jobCs);
    g_workerStop = false;
    g_jobEv = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_worker = CreateThread(nullptr, 0, WheelWorker, nullptr, 0, nullptr);
}

static void StopWheelWorker() {
    if (!g_worker) return;
    EnterCriticalSection(&g_jobCs);
    g_workerStop = true;
    LeaveCriticalSection(&g_jobCs);
    SetEvent(g_jobEv);
    WaitForSingleObject(g_worker, 5000);
    CloseHandle(g_worker);
    CloseHandle(g_jobEv);
    DeleteCriticalSection(&g_jobCs);
    g_worker = nullptr;
}

static bool IsBrowserExe(const std::wstring& exe) {
    if (exe.empty() || g_s.browsers.empty()) return false;
    std::wstring n = PathFindFileNameW(exe.c_str());
    for (auto& c : n) c = (wchar_t)towlower(c);
    size_t p = 0;
    while (p <= g_s.browsers.size()) {
        size_t q = g_s.browsers.find(L',', p);
        if (q == std::wstring::npos) q = g_s.browsers.size();
        std::wstring b = g_s.browsers.substr(p, q - p);
        while (!b.empty() && b.front() == L' ') b.erase(b.begin());
        while (!b.empty() && b.back() == L' ') b.pop_back();
        for (auto& c : b) c = (wchar_t)towlower(c);
        if (!b.empty() && b == n) return true;
        p = q + 1;
    }
    return false;
}

// One wheel notch over the app list: the next (dir +1) or previous window. The sequence is the running apps in
// sidebar order, each app's windows together in a stable order; browsers step through their tabs first.
static void CycleWindows(int dir) {
    WheelJob j;
    for (auto& a : g_apps) {
        std::vector<HWND> ws = a.wins;
        std::sort(ws.begin(), ws.end());
        bool br = g_s.wheelTabs && IsBrowserExe(a.exe);
        for (HWND h : ws)
            if (!(g_s.wheelSkipMin && IsIconic(h))) { j.seq.push_back(h); j.browser.push_back(br); }
    }
    if (j.seq.empty() || !g_worker) return;
    j.dir = g_s.wheelReverse ? -dir : dir;
    j.wrap = g_s.wheelWrap;
    EnterCriticalSection(&g_jobCs);
    g_jobs.push_back(std::move(j));
    LeaveCriticalSection(&g_jobCs);
    SetEvent(g_jobEv);
}

static void ClickApp(const App& a, bool middle) {
    if (a.wins.empty() || middle) {
        if (!a.exe.empty()) {
            std::wstring args = a.profDir.empty() ? L"" : L"--profile-directory=\"" + a.profDir + L"\"";  // that browser profile
            ShellRun(L"open", a.exe, args.empty() ? nullptr : args.c_str());
        }
        return;
    }
    HWND top = a.wins[0];
    if (a.active && !IsIconic(top)) ShowWindowAsync(GetForegroundWindow(), SW_MINIMIZE);
    else FocusSoon(top);
}

// ---------------------------------------------------------------- drawing
static ID2D1Bitmap* IconBitmap(ID2D1RenderTarget* rt, const App& a,
                               std::map<std::wstring, ID2D1Bitmap*>& cache = g_bmp) {
    const std::wstring& ck = a.ikey.empty() ? a.key : a.ikey;
    auto it = cache.find(ck);
    if (it != cache.end()) return it->second;
    bool generic = false;
    HICON ic = a.exe.empty() || a.pwa ? nullptr : ShellIcon(a.exe, &generic);
    bool own = ic != nullptr;
    // The exe's own icon is best. A stock icon (or an unreadable packaged exe, or a Store app's frame window) means the
    // real one is the app's Start-menu icon, else the window's own icon.
    HBITMAP hb = nullptr;
    bool packaged = Lower(a.exe).find(L"\\windowsapps\\") != std::wstring::npos;
    if ((!ic || generic || packaged) && !a.pwa && !a.wins.empty()) hb = AumidBitmap(a.wins[0]);
    if (!hb && packaged && !a.pwa) hb = AumidImage(PackagedId(a.exe));  // the window has no app id: look the package up in the Apps folder
    if (!hb && (generic || packaged) && !a.pwa && !a.wins.empty())
        if (HICON w = a.winIcon ? a.winIcon : WindowIcon(a.wins[0])) { if (own) DestroyIcon(ic); ic = w; own = false; }
    if (!hb && !ic) ic = a.winIcon;
    ID2D1Bitmap* bmp = nullptr;
    if (hb || ic) {
        IWICBitmap* wb = nullptr;
        IWICFormatConverter* conv = nullptr;
        HRESULT hr = hb ? g_wic->CreateBitmapFromHBITMAP(hb, nullptr, WICBitmapUseAlpha, &wb) : g_wic->CreateBitmapFromHICON(ic, &wb);
        if (SUCCEEDED(hr) && SUCCEEDED(g_wic->CreateFormatConverter(&conv)) &&
            SUCCEEDED(conv->Initialize(wb, GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone, nullptr, 0,
                                       WICBitmapPaletteTypeCustom))) {
            rt->CreateBitmapFromWicBitmap(conv, &bmp);
            // The icon's own colour, for the active app's pill: vivid pixels count most, white, black and grey little
            UINT w = 0, h = 0;
            conv->GetSize(&w, &h);
            if (bmp && w && h && w * h <= 1 << 20) {
                std::vector<DWORD> px((size_t)w * h);
                if (SUCCEEDED(conv->CopyPixels(nullptr, w * 4, (UINT)(px.size() * 4), (BYTE*)px.data()))) {
                    double sr = 0, sg = 0, sb = 0, sw = 0;
                    for (DWORD p : px) {
                        float al = (p >> 24) / 255.f;
                        if (al < 0.5f) continue;
                        float r = ((p >> 16) & 255) / 255.f / al, g = ((p >> 8) & 255) / 255.f / al, b = (p & 255) / 255.f / al;
                        r = std::min(r, 1.f); g = std::min(g, 1.f); b = std::min(b, 1.f);
                        float mx = std::max({r, g, b}), mn = std::min({r, g, b}), sat = mx > 0 ? (mx - mn) / mx : 0;
                        float wt = sat * sat * mx + 0.002f;
                        sr += r * wt; sg += g * wt; sb += b * wt; sw += wt;
                    }
                    if (sw > 0) g_iconCol[ck] = D2D1::ColorF((float)(sr / sw), (float)(sg / sw), (float)(sb / sw));
                }
            }
        }
        Rel(conv);
        Rel(wb);
        if (own) DestroyIcon(ic);
    }
    if (hb) DeleteObject(hb);
    if (bmp) cache[ck] = bmp;
    return bmp;
}

static void Text(ID2D1RenderTarget* rt, IDWriteTextFormat* f, PCWSTR s, D2D1_RECT_F r, ID2D1Brush* b) {
    rt->DrawText(s, (UINT32)wcslen(s), f, r, b, D2D1_DRAW_TEXT_OPTIONS_NONE);
}
// The sliver between the corner of a square of side r and a circle of radius r centred (cx, cy).
// sx, sy point from the centre toward the square's outer corner.
static void FillCorner(ID2D1RenderTarget* rt, ID2D1Brush* br, float cx, float cy, float r, float sx, float sy,
                       bool cw) {
    if (r <= 0) return;
    ID2D1PathGeometry* g = nullptr;
    ID2D1GeometrySink* s = nullptr;
    g_d2d->CreatePathGeometry(&g);
    g->Open(&s);
    s->BeginFigure(D2D1::Point2F(cx + sx * r, cy + sy * r), D2D1_FIGURE_BEGIN_FILLED);
    s->AddLine(D2D1::Point2F(cx, cy + sy * r));
    s->AddArc(D2D1::ArcSegment(D2D1::Point2F(cx + sx * r, cy), D2D1::SizeF(r, r), 0,
                               cw ? D2D1_SWEEP_DIRECTION_CLOCKWISE : D2D1_SWEEP_DIRECTION_COUNTER_CLOCKWISE,
                               D2D1_ARC_SIZE_SMALL));
    s->EndFigure(D2D1_FIGURE_END_CLOSED);
    s->Close();
    rt->FillGeometry(g, br);
    Rel(s);
    Rel(g);
}

// ---------------------------------------------------------------- activity bubbles
// A round bubble beside the quick-settings icons for each thing that is going on. Everything is a cheap heuristic:
// charging from the battery state, downloads from partial files in Downloads, copies from disk throughput,
// "busy" from the CPU time of a list of programs. Detection runs from the 500 ms refresh tick, throttled.
enum Activity { ACT_NONE, ACT_CHARGE, ACT_DOWNLOAD, ACT_COPY, ACT_BUSY, ACT_N };
static bool g_actTimer, g_dlOn, g_dlPaused, g_cpOn, g_cpWin, g_busyOn;
static ULONGLONG g_actTick;
static std::wstring g_dlPath;  // the newest partial download
static float g_copyPct = -1;   // real progress of an Explorer copy window, -1 unknown
static volatile LONG g_termPctBits, g_termBusy;  // terminal percentage (float bits) written by TermThread
static volatile bool g_termErr;  // the terminal text looked like a failure
// What a bubble shows: running, stalled (yellow, breathing), failed (red, shaking), finished (a check mark), canceled (drains)
enum ActState { AS_RUN, AS_PAUSED, AS_ERROR, AS_DONE, AS_CANCEL };
struct Job {
    ActState st = AS_RUN;
    bool on = false, show = false;             // detected now / its bubble is wanted (also while it plays its end)
    ULONGLONG since = 0, endT = 0;
    float target = -1, last = -1, fill = 0;    // real progress (-1 unknown), the last one seen in this run, the eased one that is drawn
    float a = 0;                               // eased 0..1: the bubble's size, its opacity and the room it takes
    int lost = 0, lostPct = 0;
    bool Ending() const { return st == AS_DONE || st == AS_ERROR || st == AS_CANCEL; }
};
static Job g_job[ACT_N];

// The checks that can take 10-100 ms (Wi-Fi, sound, downloads, copies, busy programs) run on one worker thread, so they never hold up a frame.
struct ScanJob { bool wifi = false, audio = false, dl = false, busy = false, copy = false; std::wstring apps; ULONGLONG t = 0; };
struct WifiUse { ULONGLONG id = 0, in = 0, out = 0; };  // bytes moved since the Wi-Fi connected; id 0: not on Wi-Fi
static WifiUse g_wifiUse;
struct ScanOut { ScanJob did; WifiState wifi; WifiUse use; AudioState audio; bool dlOn = false, dlPaused = false, cpOn = false, cpWin = false, busyOn = false; float copyPct = -1; std::wstring dlPath; };
static ScanOut g_sc;  // the worker's own

static void DownloadScan() {
    static WCHAR dir[MAX_PATH];
    if (!dir[0]) {
        PWSTR p = nullptr;
        if (FAILED(SHGetKnownFolderPath(FOLDERID_Downloads, 0, nullptr, &p))) return;
        wcsncpy_s(dir, p, _TRUNCATE);
        CoTaskMemFree(p);
    }
    static const PCWSTR pats[] = {L"*.crdownload", L"*.part", L"*.opdownload", L"*.download", L"*.partial"};
    FILETIME nf;
    GetSystemTimeAsFileTime(&nf);
    ULONGLONG now = ((ULONGLONG)nf.dwHighDateTime << 32) | nf.dwLowDateTime;
    // The newest partial file decides: written within 5 s = downloading, 5-60 s ago = stalled (paused), older = ignored.
    ULONGLONG best = ~0ULL;
    std::wstring bestPath;
    for (PCWSTR p : pats) {
        WCHAR q[MAX_PATH + 16];
        swprintf_s(q, L"%ls\\%ls", dir, p);
        WIN32_FIND_DATAW fd;
        HANDLE h = FindFirstFileExW(q, FindExInfoBasic, &fd, FindExSearchNameMatch, nullptr, 0);
        if (h == INVALID_HANDLE_VALUE) continue;
        do {
            ULONGLONG w = ((ULONGLONG)fd.ftLastWriteTime.dwHighDateTime << 32) | fd.ftLastWriteTime.dwLowDateTime;
            ULONGLONG age = now >= w ? now - w : 0;
            if (age < best) { best = age; bestPath = std::wstring(dir) + L"\\" + fd.cFileName; }
        } while (FindNextFileW(h, &fd));
        FindClose(h);
    }
    g_sc.dlOn = best < 50000000ULL;
    g_sc.dlPaused = !g_sc.dlOn && best < 600000000ULL;
    if (g_sc.dlOn || g_sc.dlPaused) g_sc.dlPath = bestPath;
}

// A partial download that vanished was either finished (renamed to the name without the extension) or canceled.
static bool DownloadFinished() {
    std::wstring f = g_dlPath;
    size_t dot = f.rfind(L'.');
    return dot != std::wstring::npos && GetFileAttributesW(f.substr(0, dot).c_str()) != INVALID_FILE_ATTRIBUTES;
}

// Explorer's copy/move/delete progress window is titled "NN% complete": a real percentage, no hooks needed.
// Phone (MTP) and network copies keep the title "Copying...", so the dialog's own progress bar is read through UI Automation
// on a worker thread (Explorer can be busy and a blocked call must not freeze the bar).
static volatile LONG g_cpUiaBits = 0x80000000, g_cpUiaBusy;  // float bits, a negative value means unknown
static HWND g_cpHwnd;
static DWORD WINAPI CopyUiaThread(LPVOID) {
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    float pct = -1;
    IUIAutomation* ua = nullptr;
    if (SUCCEEDED(CoCreateInstance(CLSID_CUIAutomation, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&ua))) && ua) {
        IUIAutomationElement *root = nullptr, *bar = nullptr;
        if (SUCCEEDED(ua->ElementFromHandle(g_cpHwnd, &root)) && root) {
            IUIAutomationCondition* cond = nullptr;
            VARIANT cv;
            VariantInit(&cv);
            cv.vt = VT_I4;
            cv.lVal = UIA_ProgressBarControlTypeId;
            ua->CreatePropertyCondition(UIA_ControlTypePropertyId, cv, &cond);
            if (cond) { root->FindFirst(TreeScope_Descendants, cond, &bar); cond->Release(); }
            IUIAutomationRangeValuePattern* rv = nullptr;
            if (bar && SUCCEEDED(bar->GetCurrentPatternAs(UIA_RangeValuePatternId, IID_PPV_ARGS(&rv))) && rv) {
                double v = -1, lo = 0, hi = 100;
                rv->get_CurrentValue(&v); rv->get_CurrentMinimum(&lo); rv->get_CurrentMaximum(&hi);
                if (v >= 0 && hi > lo) pct = (float)std::clamp((v - lo) / (hi - lo), 0.0, 1.0);
                rv->Release();
            }
            if (bar) bar->Release();
            root->Release();
        }
        ua->Release();
    }
    g_cpUiaBits = *(volatile LONG*)&pct;
    InterlockedExchange(&g_cpUiaBusy, 0);
    CoUninitialize();
    return 0;
}

static BOOL CALLBACK CopyWinProc(HWND w, LPARAM out) {
    if (!IsWindowVisible(w)) return TRUE;
    WCHAR c[64], t[128];
    GetClassNameW(w, c, ARRAYSIZE(c));
    WinText(w, t, ARRAYSIZE(t));
    bool match = !wcscmp(c, L"OperationStatusWindow") || wcsstr(t, L"% complete") ||
                 (!wcsncmp(t, L"Copying", 7) || !wcsncmp(t, L"Moving", 6) || !wcsncmp(t, L"Deleting", 8) || !wcsncmp(t, L"Preparing", 9));
    if (!match) return TRUE;
    std::wstring e = ExeOf(w);
    size_t sl = e.rfind(L'\\');
    if (_wcsicmp(e.c_str() + (sl == std::wstring::npos ? 0 : sl + 1), L"explorer.exe")) return TRUE;
    *(HWND*)out = w;
    return FALSE;
}

static void CopyScan() {
    g_sc.cpWin = false;
    g_sc.copyPct = -1;
    HWND w = nullptr;
    EnumWindows(CopyWinProc, (LPARAM)&w);
    if (!w) { g_cpHwnd = nullptr; return; }
    g_sc.cpWin = true;
    WCHAR t[128];
    if (WinText(w, t, ARRAYSIZE(t)))
        for (WCHAR* p = wcschr(t, L'%'); p; p = nullptr) {
            WCHAR* s = p;
            while (s > t && iswdigit(s[-1])) s--;
            if (s < p) g_sc.copyPct = std::clamp(_wtoi(s) / 100.f, 0.f, 1.f);
        }
    if (g_sc.copyPct < 0) {  // title has no number: ask the progress bar
        if (w != g_cpHwnd) { g_cpHwnd = w; g_cpUiaBits = 0x80000000; }
        float f = *(volatile float*)&g_cpUiaBits;
        if (f >= 0) g_sc.copyPct = f;
        if (InterlockedCompareExchange(&g_cpUiaBusy, 1, 0) == 0) {
            HANDLE h = CreateThread(nullptr, 0, CopyUiaThread, nullptr, 0, nullptr);
            if (h) CloseHandle(h); else InterlockedExchange(&g_cpUiaBusy, 0);
        }
    }
}

// Terminal output: the last "NN%" on screen of a Windows Terminal / console window (pytest prints "[ 55%]").
// UI Automation can be slow, so it runs on its own short-lived thread, at most one at a time.
static DWORD WINAPI TermThread(LPVOID) {
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    IUIAutomation* ua = nullptr;
    float pct = -1;
    bool err = false;
    if (SUCCEEDED(CoCreateInstance(CLSID_CUIAutomation, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&ua))) && ua) {
        HWND fg = GetForegroundWindow();
        for (PCWSTR cls : {L"CASCADIA_HOSTING_WINDOW_CLASS", L"ConsoleWindowClass"}) {
            for (HWND w = nullptr; (w = FindWindowExW(nullptr, w, cls, nullptr));) {
                if (!IsWindowVisible(w) || IsIconic(w) || (pct >= 0 && w != fg)) continue;
                IUIAutomationElement *root = nullptr, *tc = nullptr;
                if (FAILED(ua->ElementFromHandle(w, &root)) || !root) continue;
                IUIAutomationElement* target = root;
                if (cls[0] == L'C' && cls[1] == L'A') {  // Windows Terminal: the text lives in a TermControl
                    IUIAutomationCondition* cond = nullptr;
                    VARIANT v;
                    VariantInit(&v);
                    v.vt = VT_BSTR;
                    v.bstrVal = SysAllocString(L"TermControl");
                    ua->CreatePropertyCondition(UIA_ClassNamePropertyId, v, &cond);
                    VariantClear(&v);
                    if (cond) { root->FindFirst(TreeScope_Descendants, cond, &tc); cond->Release(); }
                    if (tc) target = tc;
                }
                IUIAutomationTextPattern* tp = nullptr;
                if (SUCCEEDED(target->GetCurrentPatternAs(UIA_TextPatternId, IID_PPV_ARGS(&tp))) && tp) {
                    IUIAutomationTextRangeArray* rs = nullptr;
                    if (SUCCEEDED(tp->GetVisibleRanges(&rs)) && rs) {
                        int n = 0;
                        rs->get_Length(&n);
                        for (int i = 0; i < n; i++) {
                            IUIAutomationTextRange* r = nullptr;
                            BSTR txt = nullptr;
                            if (SUCCEEDED(rs->GetElement(i, &r)) && r && SUCCEEDED(r->GetText(20000, &txt)) && txt) {
                                std::wstring s(txt, SysStringLen(txt));
                                for (size_t k = s.rfind(L'%'); k != std::wstring::npos && k > 0; k = k ? s.rfind(L'%', k - 1) : std::wstring::npos) {
                                    size_t b = k;
                                    while (b > 0 && iswdigit(s[b - 1])) b--;
                                    if (b < k && k - b <= 3) { pct = std::min(_wtoi(s.substr(b, k - b).c_str()), 100) / 100.f; break; }
                                    if (k == 0) break;
                                }
                                std::wstring low = s;
                                for (auto& c : low) c = towlower(c);
                                err = low.find(L" failed") != std::wstring::npos || low.find(L" error") != std::wstring::npos ||
                                      low.find(L"traceback") != std::wstring::npos;
                            }
                            if (txt) SysFreeString(txt);
                            if (r) r->Release();
                        }
                        rs->Release();
                    }
                    tp->Release();
                }
                if (tc) tc->Release();
                root->Release();
            }
        }
        ua->Release();
    }
    g_termPctBits = *(volatile LONG*)&pct;  // a float in a LONG, so the UI thread reads it atomically
    g_termErr = err;
    InterlockedExchange(&g_termBusy, 0);
    CoUninitialize();
    return 0;
}

static void TermScan() {
    if (InterlockedCompareExchange(&g_termBusy, 1, 0) != 0) return;
    HANDLE t = CreateThread(nullptr, 0, TermThread, nullptr, 0, nullptr);
    if (t) CloseHandle(t);
    else InterlockedExchange(&g_termBusy, 0);
}

// shortcut: the PDH query handle is never closed (one handle until the process exits); fine for a bar that lives with the session.
static void DiskSample() {
    static PDH_HQUERY q;
    static PDH_HCOUNTER c;
    static bool tried;
    static int streak, hold;
    if (!tried) {
        tried = true;
        if (PdhOpenQueryW(nullptr, 0, &q) == ERROR_SUCCESS &&
            PdhAddEnglishCounterW(q, L"\\PhysicalDisk(_Total)\\Disk Bytes/sec", 0, &c) == ERROR_SUCCESS)
            PdhCollectQueryData(q);
        else
            q = nullptr;
        return;
    }
    PDH_FMT_COUNTERVALUE v;
    if (!q || PdhCollectQueryData(q) != ERROR_SUCCESS || PdhGetFormattedCounterValue(c, PDH_FMT_DOUBLE, nullptr, &v) != ERROR_SUCCESS)
        return;
    streak = v.doubleValue > 40e6 ? streak + 1 : 0;  // two hot seconds in a row start it, three quiet ones end it
    if (streak >= 2) hold = 3;
    else if (hold) hold--;
    g_sc.cpOn = hold > 0;
}

static void BusyScan() {
    static std::map<DWORD, ULONGLONG> prev;  // pid -> CPU time (100 ns units) at the last scan
    static ULONGLONG at;
    static int hold;
    std::vector<std::wstring> names;
    for (size_t i = 0, j; i < g_sc.did.apps.size(); i = j + 1) {
        j = g_sc.did.apps.find_first_of(L",;|\n ", i);
        if (j == std::wstring::npos) j = g_sc.did.apps.size();
        if (j > i) names.push_back(g_sc.did.apps.substr(i, j - i));
    }
    ULONGLONG nowT = GetTickCount64(), elapsed = (nowT - at) * 10000;
    std::map<DWORD, ULONGLONG> cur;
    ULONGLONG used = 0;
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) return;
    PROCESSENTRY32W pe{sizeof(pe)};
    for (BOOL ok = Process32FirstW(snap, &pe); ok; ok = Process32NextW(snap, &pe)) {
        bool hit = false;
        for (auto& n : names) if (!_wcsicmp(n.c_str(), pe.szExeFile)) { hit = true; break; }
        if (!hit) continue;
        HANDLE p = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pe.th32ProcessID);
        if (!p) continue;
        FILETIME c, e, k, u;
        if (GetProcessTimes(p, &c, &e, &k, &u)) {
            ULONGLONG tot = (((ULONGLONG)k.dwHighDateTime << 32) | k.dwLowDateTime) + (((ULONGLONG)u.dwHighDateTime << 32) | u.dwLowDateTime);
            cur[pe.th32ProcessID] = tot;
            auto it = prev.find(pe.th32ProcessID);
            if (it != prev.end() && tot >= it->second) used += tot - it->second;
        }
        CloseHandle(p);
    }
    CloseHandle(snap);
    prev.swap(cur);
    bool first = at == 0;
    at = nowT;
    if (first || !elapsed) return;
    if ((double)used / (double)elapsed > 0.30) hold = 2;  // over 30% of one core; stays on for one more scan
    else if (hold) hold--;
    g_sc.busyOn = hold > 0;
}

static HANDLE g_scanEv;
static volatile LONG g_scanBusy;
static ScanJob g_scanJob;  // written by the UI thread only while the worker is idle
static const UINT WM_SCAN = WM_APP + 49;
// Windows counts a card's bytes from the start of the PC. What the counter said when this connection was first seen is kept in state.ini, so
// the total goes on after a restart of the bar. now.id is the time the connection was made: a new one starts at zero.
// shortcut: a connection made while the bar was not running counts from the bar's start.
static WifiUse WifiSession(const WifiUse& now) {
    static WifiUse base;
    if (!now.id) return now;
    if (!base.id) {
        WCHAR b[96];
        Wh_GetStringValue(L"wifiSess", b, ARRAYSIZE(b));
        swscanf_s(b, L"%llu %llu %llu", &base.id, &base.in, &base.out);
    }
    const bool fresh = base.id != now.id, reset = now.in < base.in || now.out < base.out;  // reset: the card was switched off and on
    if (fresh || reset) {
        base = fresh ? now : WifiUse{now.id, 0, 0};
        Wh_SetStringValue(L"wifiSess", (std::to_wstring(base.id) + L" " + std::to_wstring(base.in) + L" " + std::to_wstring(base.out)).c_str());
    }
    return {now.id, now.in - base.in, now.out - base.out};
}
static WifiUse WifiCounter() {  // on the scan thread: 10 ms the first time
    static INetworkListManager* nm;
    WifiUse o;
    IEnumNetworkConnections* en = nullptr;
    if (!nm && FAILED(CoCreateInstance(CLSID_NetworkListManager, nullptr, CLSCTX_ALL, IID_PPV_ARGS(&nm)))) return o;
    if (FAILED(nm->GetNetworkConnections(&en)) || !en) { Rel(nm); nm = nullptr; return o; }  // its service restarted: asked anew next time
    INetworkConnection* nc = nullptr;
    for (ULONG n = 0; !o.id && en->Next(1, &nc, &n) == S_OK && nc;) {
        GUID g;
        INetwork* net = nullptr;
        MIB_IF_ROW2 row{};
        DWORD d1, d2;
        ULARGE_INTEGER at{};
        if (SUCCEEDED(nc->GetAdapterId(&g)) && !ConvertInterfaceGuidToLuid(&g, &row.InterfaceLuid) && !GetIfEntry2(&row) && row.Type == IF_TYPE_IEEE80211 &&
            SUCCEEDED(nc->GetNetwork(&net)) && SUCCEEDED(net->GetTimeCreatedAndConnected(&d1, &d2, &at.LowPart, &at.HighPart)))
            o = {at.QuadPart, row.InOctets, row.OutOctets};
        Rel(net);
        Rel(nc);
        nc = nullptr;
    }
    Rel(en);
    return o;
}
static DWORD WINAPI ScanThread(LPVOID) {
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    HANDLE wlan = nullptr;
    for (;;) {
        WaitForSingleObject(g_scanEv, INFINITE);
        g_sc.did = g_scanJob;
        if (g_sc.did.wifi) { g_sc.wifi = WifiQuery(wlan); if (g_s.showNet) g_sc.use = WifiSession(WifiCounter()); }
        if (g_sc.did.audio) g_sc.audio = AudioQuery();
        if (g_sc.did.dl) DownloadScan();
        if (g_sc.did.busy) BusyScan();
        if (g_sc.did.copy) { CopyScan(); DiskSample(); }
        ScanOut* o = new ScanOut(g_sc);
        const HWND bar = g_strips[0].hwnd;
        if (!bar || !PostMessageW(bar, WM_SCAN, 0, (LPARAM)o)) delete o;
        InterlockedExchange(&g_scanBusy, 0);
    }
}
static void ScanKick(int tick) {  // from the 500 ms refresh
    static ScanJob want;  // kept while the worker is busy, so a slow round delays a check but never drops it
    want.audio = true;
    want.wifi |= tick % 4 == 0;
    if (g_s.actStyle) {
        want.dl |= tick % 4 == 0 && g_s.actDownload;
        want.busy |= tick % 4 == 0 && g_s.actBusy;
        want.copy |= tick % 2 == 0 && g_s.actCopy;
    }
    if (!g_scanEv) {
        g_scanEv = CreateEventW(nullptr, FALSE, FALSE, nullptr);
        if (HANDLE t = CreateThread(nullptr, 0, ScanThread, nullptr, 0, nullptr)) CloseHandle(t);
    }
    if (InterlockedCompareExchange(&g_scanBusy, 1, 0) != 0) return;
    want.t = GetTickCount64();
    want.apps = g_s.actApps;
    g_scanJob = want;
    want = ScanJob();
    SetEvent(g_scanEv);
}
static void ScanTake(const ScanOut& o) {
    if (o.did.audio && o.did.t > g_audAt) AudioTake(o.audio);
    if (o.did.wifi && o.did.t > g_wifiAt) WifiTake(o.wifi);
    if (o.did.wifi) g_wifiUse = o.use;
    if (o.did.dl) { g_dlOn = o.dlOn; g_dlPaused = o.dlPaused; if (o.dlOn || o.dlPaused) g_dlPath = o.dlPath; }
    if (o.did.busy) g_busyOn = o.busyOn;
    if (o.did.copy) { g_cpOn = o.cpOn; g_cpWin = o.cpWin; g_copyPct = o.copyPct; }
}

static IDWriteTextFormat* NumFmt();
static ID2D1StrokeStyle* RoundStroke();
// One bubble around c. The number is the percent; a job that reports none shows its sign instead, and keeps moving.
static void DrawBubble(ID2D1RenderTarget* rt, Activity k, const Job& j, D2D1_POINT_2F c, float r, D2D1_COLOR_F col, ID2D1Brush* tx) {
    const ULONGLONG now = GetTickCount64();
    const float t = (float)(now % 600000) / 1000.f, el = j.Ending() ? (float)(now - j.endT) / 1000.f : 0.f;
    float a = j.a;
    r *= .5f + .5f * a;
    if (j.st == AS_PAUSED) a *= .7f + .3f * sinf(t * 1.8f);
    if (j.st == AS_ERROR) c.x += sinf(t * 45) * 2 * std::max(0.f, 1 - el / 1.8f);
    ID2D1SolidColorBrush* br = nullptr;
    rt->CreateSolidColorBrush(col, &br);
    if (!br) return;
    const D2D1_ELLIPSE ball = D2D1::Ellipse(c, r, r);
    const bool known = j.target >= 0, ring = g_s.actStyle == 2;
    const float f = std::clamp(j.fill, 0.f, 1.f);
    auto sign = [&] {
        const float s = r / 12;
        auto line = [&](std::initializer_list<D2D1_POINT_2F> p) {
            for (auto q = p.begin(); q + 1 != p.end(); q++) rt->DrawLine(D2D1::Point2F(c.x + q->x * s, c.y + q->y * s), D2D1::Point2F(c.x + q[1].x * s, c.y + q[1].y * s), tx, 1.7f, RoundStroke());
        };
        if (j.st == AS_DONE) line({{-4.5f, .5f}, {-1.5f, 3.5f}, {4.5f, -3.5f}});
        else if (j.st == AS_ERROR) { line({{0, -5}, {0, 1}}); line({{0, 4.5f}, {0, 4.6f}}); }
        else if (known && k != ACT_DOWNLOAD) {
            WCHAR n[8];
            swprintf_s(n, L"%d", (int)(f * 100 + .5f));
            if (IDWriteTextFormat* tf = NumFmt()) rt->DrawText(n, (UINT32)wcslen(n), tf, D2D1::RectF(c.x - r, c.y - 8, c.x + r, c.y + 8), tx);
        } else if (k == ACT_DOWNLOAD) { line({{0, -5}, {0, 4.5f}}); line({{-3.5f, 1}, {0, 4.5f}, {3.5f, 1}}); }
        else if (k == ACT_COPY) { line({{-4.5f, -4.5f}, {1.5f, -4.5f}, {1.5f, 1.5f}, {-4.5f, 1.5f}, {-4.5f, -4.5f}}); line({{4.5f, -1.5f}, {4.5f, 4.5f}, {-1.5f, 4.5f}}); }
        else { line({{-4.5f, -3.5f}, {-1, 0}, {-4.5f, 3.5f}}); line({{1, 3.5f}, {5, 3.5f}}); }
    };
    br->SetOpacity(.22f * a);
    rt->FillEllipse(ball, br);
    br->SetOpacity(a);
    const float txOp = tx->GetOpacity();
    tx->SetOpacity(txOp * a);
    if (ring) {
        const float w = 2.2f, rr = r - w / 2, from = known ? 0.f : t * 1.1f, part = known ? f : .3f;  // unknown: a piece of the ring goes round
        auto pt = [&](float v) { const float g = (v - .25f) * 6.2831853f; return D2D1::Point2F(c.x + rr * cosf(g), c.y + rr * sinf(g)); };
        if (part >= .995f) rt->DrawEllipse(D2D1::Ellipse(c, rr, rr), br, w);
        else if (part > .005f) {
            ID2D1PathGeometry* g = nullptr;
            ID2D1GeometrySink* s = nullptr;
            if (SUCCEEDED(g_d2d->CreatePathGeometry(&g)) && SUCCEEDED(g->Open(&s))) {
                s->BeginFigure(pt(from), D2D1_FIGURE_BEGIN_HOLLOW);
                s->AddArc(D2D1::ArcSegment(pt(from + part), D2D1::SizeF(rr, rr), 0, D2D1_SWEEP_DIRECTION_CLOCKWISE, part > .5f ? D2D1_ARC_SIZE_LARGE : D2D1_ARC_SIZE_SMALL));
                s->EndFigure(D2D1_FIGURE_END_OPEN);
                s->Close();
                rt->DrawGeometry(g, br, w, RoundStroke());
            }
            Rel(s);
            Rel(g);
        }
    } else {  // water: the part of the circle under a wave
        const float lv = known ? f : .5f + .12f * sinf(t * 1.6f), top = c.y + r - 2 * r * lv, amp = lv <= .01f || lv >= .99f ? 0.f : r * .1f;
        ID2D1EllipseGeometry* e = nullptr;
        ID2D1PathGeometry *g = nullptr, *water = nullptr;
        ID2D1GeometrySink* s = nullptr;
        if (SUCCEEDED(g_d2d->CreateEllipseGeometry(ball, &e)) && SUCCEEDED(g_d2d->CreatePathGeometry(&g)) && SUCCEEDED(g->Open(&s))) {
            s->BeginFigure(D2D1::Point2F(c.x - r - 1, c.y + r + 1), D2D1_FIGURE_BEGIN_FILLED);
            for (int i = 0; i <= 16; i++) { const float x = -r - 1 + (2 * r + 2) * i / 16; s->AddLine(D2D1::Point2F(c.x + x, top + amp * sinf(x / r * 3.2f + t * 3))); }
            s->AddLine(D2D1::Point2F(c.x + r + 1, c.y + r + 1));
            s->EndFigure(D2D1_FIGURE_END_CLOSED);
            s->Close();
            Rel(s);
            if (SUCCEEDED(g_d2d->CreatePathGeometry(&water)) && SUCCEEDED(water->Open(&s))) {
                e->CombineWithGeometry(g, D2D1_COMBINE_MODE_INTERSECT, nullptr, .1f, s);
                s->Close();
                br->SetOpacity(.5f * a);  // soft, so the number in the text colour reads above and below the water line
                rt->FillGeometry(water, br);
            }
        }
        Rel(s); Rel(water); Rel(g); Rel(e);
        br->SetOpacity(.8f * a);
        rt->DrawEllipse(D2D1::Ellipse(c, r - .5f, r - .5f), br, 1);
    }
    sign();
    tx->SetOpacity(txOp);
    Rel(br);
}

static void Tint(ID2D1RenderTarget* rt, D2D1_RECT_F rf, D2D1_COLOR_F c, float alpha, float radius) {
    ID2D1SolidColorBrush* b = nullptr;
    c.a = alpha;
    rt->CreateSolidColorBrush(c, &b);
    rt->FillRoundedRectangle(D2D1::RoundedRect(rf, radius, radius), b);
    Rel(b);
}

// ---- font: "match" takes the one that goes with the icon style, anything else is the first family of the "fontName" list that is
// installed (DirectWrite would silently substitute otherwise)
static WCHAR g_font[64] = L"Segoe UI";
static IDWriteFontCollection* g_fontCol;  // holds g_font when it is one of our own; null: the installed fonts
struct IconFont { PCWSTR installed, own; int res, files; };
static const IconFont kIconFonts[] = {  // in the order of the icon styles
    {L"SF Pro Text, SF Pro Display", L"Inter", 10, 1}, {L"", L"JetBrains Mono", 11, 1}, {L"", L"Fira Code", 12, 1}, {L"", L"Cantarell", 13, 2}, {L"", L"Nunito", 15, 1},
    {L"", L"Geist", 16, 1}, {L"", L"Roboto", 17, 1}, {L"", L"JetBrains Mono", 11, 1}, {L"Segoe UI Variable Text, Segoe UI", L"", 0, 0}};

static bool OwnFont(const IconFont& f) {  // out of the exe, for this program only; nothing is installed
    static IDWriteFontCollection* made[ARRAYSIZE(kIconFonts)];  // kept: going back to a style costs nothing
    IDWriteFontCollection*& col = made[&f - kIconFonts];
    if (!col) {
        IDWriteFactory5* dw = nullptr;
        IDWriteInMemoryFontFileLoader* ld = nullptr;
        IDWriteFontSetBuilder1* sb = nullptr;
        IDWriteFontSet* set = nullptr;
        IDWriteFontCollection1* c1 = nullptr;
        bool ok = f.files && SUCCEEDED(g_dw->QueryInterface(IID_PPV_ARGS(&dw))) && SUCCEEDED(dw->CreateInMemoryFontFileLoader(&ld)) && SUCCEEDED(dw->RegisterFontFileLoader(ld)) &&
                  SUCCEEDED(dw->CreateFontSetBuilder(&sb));
        for (int i = 0; i < f.files && ok; i++) {
            HRSRC r = FindResourceW(nullptr, MAKEINTRESOURCEW(f.res + i), RT_RCDATA);
            const DWORD n = r ? SizeofResource(nullptr, r) : 0;
            void* p = r ? LockResource(LoadResource(nullptr, r)) : nullptr;
            IDWriteFontFile* ff = nullptr;
            ok = p && SUCCEEDED(ld->CreateInMemoryFontFileReference(dw, p, n, nullptr, &ff)) && SUCCEEDED(sb->AddFontFile(ff));
            Rel(ff);
            DWORD cnt = 0;
            if (ok) AddFontMemResourceEx(p, n, nullptr, &cnt);  // the overview and the switcher draw with GDI
        }
        UINT32 idx;
        BOOL has = FALSE;
        if (ok && SUCCEEDED(sb->CreateFontSet(&set)) && SUCCEEDED(dw->CreateFontCollectionFromFontSet(set, &c1)) && SUCCEEDED(c1->FindFamilyName(f.own, &idx, &has)) && has) { col = c1; c1 = nullptr; }
        // the loader stays registered: the collection reads from it
        Rel(c1); Rel(set); Rel(sb); Rel(ld); Rel(dw);
    }
    if (!col) return false;
    wcscpy_s(g_font, f.own);
    g_fontCol = col;
    return true;
}
static void PickFont() {
    std::wstring list = StrSetting(L"fontName"), name;
    const bool match = list == L"match" || list == L"SF Pro Display, Inter, Segoe UI";  // the second was the default before
    const IconFont& mf = kIconFonts[std::clamp(g_s.iconSet, 0, (int)ARRAYSIZE(kIconFonts) - 1)];
    if (match) list = mf.installed;
    g_fontCol = nullptr;
    wcscpy_s(g_font, L"Segoe UI");
    IDWriteFontCollection* fc = nullptr;
    g_dw->GetSystemFontCollection(&fc, FALSE);
    BOOL ok = FALSE;
    for (size_t i = 0; i <= list.size() && fc; i++) {
        if (i < list.size() && list[i] != L',') { name += list[i]; continue; }
        size_t a = name.find_first_not_of(L' '), b = name.find_last_not_of(L' ');
        name = a == std::wstring::npos ? L"" : name.substr(a, b - a + 1);
        UINT32 idx;
        if (!name.empty() && name.size() < 64 && SUCCEEDED(fc->FindFamilyName(name.c_str(), &idx, &ok)) && ok) {
            wcscpy_s(g_font, name.c_str());
            break;
        }
        name.clear();
    }
    Rel(fc);
    if (match && !ok) OwnFont(mf);
}


// ---- live info for the CPU / memory, network speed and weather buttons
// Samples are taken on the 500 ms refresh tick, every liveRate seconds, only while one of these buttons (or its flyout) is on screen.
static const int kHist = 60;
static float g_cpu, g_ram;                  // percent
static ULONGLONG g_ramUsed, g_ramTotal;     // bytes
static double g_netDn, g_netUp;             // bytes per second
static float g_hCpu[kHist], g_hRam[kHist], g_hDn[kHist], g_hUp[kHist], g_hTmp[kHist], g_hW[kHist];
static std::atomic<float> g_tempC{-1}, g_watt{-1};  // -1: this PC does not report it
static std::atomic<PCWSTR> g_wattOf{L""};           // what the watts are measured on
static int g_hN;                            // samples taken so far; the newest is at (g_hN - 1) % kHist
static ULONGLONG g_netTotIn, g_netTotOut;   // bytes moved since the bar started
static std::string g_netName;               // the busiest adapter
static std::wstring g_netIp;                // and its IPv4 address
struct TopProc { std::wstring name; float cpu; float mb; };
static std::vector<TopProc> g_topCpu, g_topRam;
static int g_procCount;
static std::map<DWORD, ULONGLONG> g_procPrev;
static ULONGLONG g_procWall;

// iphlpapi is loaded by hand (its headers clash with the ones already included here)
struct FsIfRow {
    WCHAR name[256];
    DWORD index, type, mtu, speed, physLen;
    BYTE phys[8];
    DWORD admin, oper, lastChange, inOct, inU, inN, inDisc, inErr, inUnk, outOct, outU, outN, outDisc, outErr, outQ, descrLen;
    BYTE descr[256];
};
struct FsIpRow { DWORD addr, index, mask, bcast, reasm; WORD u1, type; };

static ULONGLONG FtU(const FILETIME& f) { return ((ULONGLONG)f.dwHighDateTime << 32) | f.dwLowDateTime; }

static bool WifiIfUp() {
    static HMODULE ip = LoadLibraryW(L"iphlpapi.dll");
    typedef DWORD(WINAPI * TableFn)(void*, PULONG, BOOL);
    static TableFn getIf = ip ? (TableFn)GetProcAddress(ip, "GetIfTable") : nullptr;
    if (!getIf) return false;
    ULONG sz = 0;
    getIf(nullptr, &sz, FALSE);
    std::vector<BYTE> buf(sz ? sz : 1);
    if (!sz || getIf(buf.data(), &sz, FALSE) != 0) return false;
    DWORD n = *(DWORD*)buf.data();
    FsIfRow* rows = (FsIfRow*)(buf.data() + 4);
    for (DWORD i = 0; i < n; i++)
        if (rows[i].type == 71 && rows[i].oper == 5) return true;  // IEEE 802.11, operational
    return false;
}

struct NetNow { double dn = 0, up = 0; ULONGLONG totIn = 0, totOut = 0; std::string name; std::wstring ip; };
static std::mutex g_netMu;
static NetNow g_netNew;  // written by the sampling thread, copied to the g_net... values on the bar's own thread
static void NetSample() {
    static NetNow o;
    static ULONGLONG lastMs;
    static DWORD prevIn[64], prevOut[64], prevIdx[64];
    static int prevN;
    ULONGLONG now = GetTickCount64();
    double dt = lastMs ? (now - lastMs) / 1000.0 : 0;
    lastMs = now;
    static HMODULE ip = LoadLibraryW(L"iphlpapi.dll");
    typedef DWORD(WINAPI * TableFn)(void*, PULONG, BOOL);
    static TableFn getIf = ip ? (TableFn)GetProcAddress(ip, "GetIfTable") : nullptr;
    static TableFn getIp = ip ? (TableFn)GetProcAddress(ip, "GetIpAddrTable") : nullptr;
    if (getIf) {
        ULONG sz = 0;
        getIf(nullptr, &sz, FALSE);
        std::vector<BYTE> buf(sz ? sz : 1);
        if (sz && getIf(buf.data(), &sz, FALSE) == 0) {
            DWORD n = *(DWORD*)buf.data();
            FsIfRow* rows = (FsIfRow*)(buf.data() + 4);
            double dn = 0, up = 0, best = -1;
            DWORD bestIdx = 0, in[64], out[64], idx[64];
            int m = 0;
            for (DWORD r = 0; r < n && m < 64; r++) {
                FsIfRow& x = rows[r];
                bool real = (x.type == 6 || x.type == 71 || x.type == 23 || x.type == 243 || x.type == 244) && (x.oper == 4 || x.oper == 5);
                // Windows lists every filter driver on a card as a card of its own ("...-QoS Packet Scheduler-0000"), with the same bytes again
                const std::string nm((const char*)x.descr, std::min<DWORD>(x.descrLen, sizeof x.descr));
                const size_t e = nm.find_last_not_of('\0');
                if (!real || (e != std::string::npos && e > 5 && nm[e - 4] == '-' && std::all_of(nm.begin() + e - 3, nm.begin() + e + 1, [](char ch) { return ch >= '0' && ch <= '9'; }))) continue;
                in[m] = x.inOct; out[m] = x.outOct; idx[m] = x.index;
                for (int p = 0; p < prevN; p++)
                    if (prevIdx[p] == x.index && dt > 0) {
                        DWORD di = x.inOct - prevIn[p], dO = x.outOct - prevOut[p];  // 32-bit counters: the unsigned difference survives one wrap
                        dn += di / dt; up += dO / dt;
                        o.totIn += di; o.totOut += dO;
                        if ((double)di + dO > best) {
                            best = (double)di + dO;
                            bestIdx = x.index;
                            o.name.assign((const char*)x.descr, x.descrLen > 0 ? x.descrLen - 1 : 0);
                        }
                    }
                m++;
            }
            memcpy(prevIn, in, sizeof(DWORD) * m); memcpy(prevOut, out, sizeof(DWORD) * m); memcpy(prevIdx, idx, sizeof(DWORD) * m);
            prevN = m;
            o.dn = dn; o.up = up;
            if (bestIdx && getIp) {
                ULONG s2 = 0;
                getIp(nullptr, &s2, FALSE);
                std::vector<BYTE> b2(s2 ? s2 : 1);
                if (s2 && getIp(b2.data(), &s2, FALSE) == 0) {
                    DWORD cnt = *(DWORD*)b2.data();
                    FsIpRow* ir = (FsIpRow*)(b2.data() + 4);
                    for (DWORD i = 0; i < cnt; i++)
                        if (ir[i].index == bestIdx && ir[i].addr && (ir[i].addr & 255) != 127) {
                            WCHAR t[24];
                            swprintf_s(t, L"%u.%u.%u.%u", ir[i].addr & 255, ir[i].addr >> 8 & 255, ir[i].addr >> 16 & 255, ir[i].addr >> 24);
                            o.ip = t;
                            break;
                        }
                }
            }
        }
    }
    std::lock_guard<std::mutex> lk(g_netMu);
    g_netNew = o;
}

// The temperature and the power draw, without administrator rights: the hottest thermal zone; the battery while it
// runs down, else the system's energy meter, else the processor's own meter.
// shortcut: the PDH query handle is never closed, like DiskSample's.
static void SensSample() {
    static PDH_HQUERY q;
    static PDH_HCOUNTER ct, cw;
    static bool tried;
    if (!tried) {
        tried = true;
        if (PdhOpenQueryW(nullptr, 0, &q) != ERROR_SUCCESS) q = nullptr;
        if (q && PdhAddEnglishCounterW(q, L"\\Thermal Zone Information(*)\\High Precision Temperature", 0, &ct) != ERROR_SUCCESS) ct = nullptr;
        if (q && PdhAddEnglishCounterW(q, L"\\Energy Meter(*)\\Power", 0, &cw) != ERROR_SUCCESS) cw = nullptr;
        if (q) PdhCollectQueryData(q);
    }
    const bool ok = q && PdhCollectQueryData(q) == ERROR_SUCCESS;
    auto each = [&](PDH_HCOUNTER c, auto fn) {
        DWORD sz = 0, n = 0;
        if (!ok || !c || PdhGetFormattedCounterArrayW(c, PDH_FMT_DOUBLE, &sz, &n, nullptr) != (PDH_STATUS)PDH_MORE_DATA) return;
        std::vector<BYTE> b(sz);
        auto* it = (PDH_FMT_COUNTERVALUE_ITEM_W*)b.data();
        if (PdhGetFormattedCounterArrayW(c, PDH_FMT_DOUBLE, &sz, &n, it) != ERROR_SUCCESS) return;
        for (DWORD i = 0; i < n; i++) if (it[i].FmtValue.CStatus == ERROR_SUCCESS || it[i].FmtValue.CStatus == PDH_CSTATUS_NEW_DATA) fn(it[i].szName, it[i].FmtValue.doubleValue);
    };
    double t = -1, sys = -1, pkg = -1;
    each(ct, [&](PCWSTR, double v) { v = v / 10 - 273.15; if (v > 0 && v < 150) t = std::max(t, v); });
    each(cw, [&](PCWSTR name, double v) {
        if (v <= 0) return;
        if (!_wcsicmp(name, L"sys")) sys = v / 1000;
        else if (StrStrIW(name, L"_PKG")) pkg = std::max(pkg, 0.) + v / 1000;
    });
    static double lastSys = -1;  // two readings close together can find the meter not yet updated: keep the last value for a moment
    static ULONGLONG lastAt;
    if (sys >= 0) { lastSys = sys; lastAt = GetTickCount64(); }
    else if (GetTickCount64() - lastAt < 5000) sys = lastSys;
    // While the battery runs down it knows best what the whole PC takes; the system meter can leave parts out, such as the screen.
    typedef LONG(WINAPI * PowerFn)(int, void*, ULONG, void*, ULONG);
    static PowerFn info = (PowerFn)GetProcAddress(LoadLibraryW(L"powrprof.dll"), "CallNtPowerInformation");
    SYSTEM_BATTERY_STATE bs{};
    PCWSTR of = L"The whole PC, from the battery";
    if (info && !info(5 /* SystemBatteryState */, nullptr, 0, &bs, sizeof bs) && bs.BatteryPresent && bs.Discharging && (LONG)bs.Rate < 0 && bs.Rate != 0x80000000) sys = -(double)(LONG)bs.Rate / 1000;
    else if (sys >= 0) of = L"The system meter";
    else { sys = pkg; of = L"The processor"; }
    g_tempC = (float)t;
    g_wattOf = of;
    g_watt = (float)sys;
}
static bool SensUsed() { return g_s.showTemp || g_s.showWatt || g_panelKind == K_TEMP || g_panelKind == K_WATT; }

static std::atomic<bool> g_liveBusy;
static DWORD WINAPI LiveThread(void* sens) {  // reading the network takes 30 ms: on the bar's own thread that was two lost frames every second
    NetSample();
    if (sens) SensSample();
    g_liveBusy = false;
    return 0;
}

static void LiveSample() {
    static ULONGLONG pi, pk, pu;
    FILETIME fi, fk, fu;
    if (GetSystemTimes(&fi, &fk, &fu)) {
        ULONGLONG i = FtU(fi), k = FtU(fk), u = FtU(fu);
        if (pk && k + u > pk + pu) g_cpu = (float)std::clamp(100.0 * (1.0 - (double)(i - pi) / (double)((k - pk) + (u - pu))), 0.0, 100.0);
        pi = i; pk = k; pu = u;
    }
    MEMORYSTATUSEX ms{sizeof(ms)};
    if (GlobalMemoryStatusEx(&ms)) {
        g_ram = (float)ms.dwMemoryLoad;
        g_ramTotal = ms.ullTotalPhys;
        g_ramUsed = ms.ullTotalPhys - ms.ullAvailPhys;
    }
    {
        std::lock_guard<std::mutex> lk(g_netMu);
        g_netDn = g_netNew.dn; g_netUp = g_netNew.up; g_netTotIn = g_netNew.totIn; g_netTotOut = g_netNew.totOut; g_netName = g_netNew.name; g_netIp = g_netNew.ip;
    }
    if (!g_liveBusy.exchange(true)) {
        if (HANDLE t = CreateThread(nullptr, 0, LiveThread, SensUsed() ? (void*)1 : nullptr, 0, nullptr)) CloseHandle(t);
        else g_liveBusy = false;
    }
    int pos = g_hN % kHist;
    g_hTmp[pos] = std::max(0.f, g_tempC.load()); g_hW[pos] = std::max(0.f, g_watt.load());
    g_hCpu[pos] = g_cpu; g_hRam[pos] = g_ram; g_hDn[pos] = (float)g_netDn; g_hUp[pos] = (float)g_netUp;
    g_hN++;
}

// The three busiest programs by CPU and by memory (only read while a details flyout is open)
static void ProcSample() {
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) return;
    ULONGLONG wall = GetTickCount64();
    std::map<DWORD, std::pair<std::wstring, std::pair<float, float>>> cur;  // pid -> name, (cpu %, MB)
    std::map<DWORD, ULONGLONG> next;
    SYSTEM_INFO si;
    GetSystemInfo(&si);
    PROCESSENTRY32W pe{sizeof(pe)};
    int count = 0;
    for (BOOL ok = Process32FirstW(snap, &pe); ok; ok = Process32NextW(snap, &pe)) {
        count++;
        if (!pe.th32ProcessID) continue;
        HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pe.th32ProcessID);
        if (!h) continue;
        FILETIME c, e, k, u;
        PROCESS_MEMORY_COUNTERS pm{sizeof(pm)};
        float cpu = 0, mb = 0;
        if (GetProcessTimes(h, &c, &e, &k, &u)) {
            ULONGLONG t = FtU(k) + FtU(u);
            next[pe.th32ProcessID] = t;
            auto it = g_procPrev.find(pe.th32ProcessID);
            if (it != g_procPrev.end() && g_procWall && wall > g_procWall && t >= it->second)
                cpu = (float)((t - it->second) / 10000.0 / (double)(wall - g_procWall) / si.dwNumberOfProcessors * 100);
        }
        if (GetProcessMemoryInfo(h, &pm, sizeof(pm))) mb = pm.WorkingSetSize / 1048576.f;
        CloseHandle(h);
        std::wstring nm = pe.szExeFile;
        if (nm.size() > 4 && !_wcsicmp(nm.c_str() + nm.size() - 4, L".exe")) nm.resize(nm.size() - 4);
        cur[pe.th32ProcessID] = {nm, {cpu, mb}};
    }
    CloseHandle(snap);
    g_procPrev.swap(next);
    g_procWall = wall;
    g_procCount = count;
    // merge the same program (a browser runs many processes)
    std::map<std::wstring, std::pair<float, float>> by;
    for (auto& [pid, v] : cur) { auto& s = by[v.first]; s.first += v.second.first; s.second += v.second.second; }
    std::vector<TopProc> all;
    for (auto& [n, v] : by) all.push_back({n, v.first, v.second});
    auto top = [&](bool byCpu, std::vector<TopProc>& out) {
        std::vector<TopProc> t = all;
        std::sort(t.begin(), t.end(), [&](const TopProc& a, const TopProc& b) { return byCpu ? a.cpu > b.cpu : a.mb > b.mb; });
        t.resize(std::min<size_t>(3, t.size()));
        out.swap(t);
    };
    top(true, g_topCpu);
    top(false, g_topRam);
}

// speed text: compact "1.2M" for the bar, full "1.23 MB/s" for the flyout
static void FmtSpeed(double bps, WCHAR* out, size_t n, bool compact) {
    double v = g_s.netBits ? bps * 8 : bps, base = g_s.netBits ? 1000 : 1024;
    const WCHAR* u = L"KMG";
    int ui = -1;
    while (v >= base && ui < 2) { v /= base; ui++; }
    if (ui < 0) {
        if (compact) swprintf_s(out, n, L"%d", (int)v);
        else swprintf_s(out, n, g_s.netBits ? L"%d bps" : L"%d B/s", (int)v);
        return;
    }
    if (compact) swprintf_s(out, n, v < 10 ? L"%.1f%c" : L"%.0f%c", v, u[ui]);
    else swprintf_s(out, n, v < 10 ? L"%.2f %c%s" : L"%.1f %c%s", v, u[ui], g_s.netBits ? L"bps" : L"B/s");
}

// ---- weather: Open-Meteo (no key). The place comes from the typed city, else from the IP address (ipwho.is).
struct Wx {
    bool ok = false, failed = false;
    float t = 0, feels = 0, wind = 0, dmax[3] = {}, dmin[3] = {};
    int code = 0, hum = 0, dcode[3] = {};
    std::wstring place;
    ULONGLONG at = 0;
};
static Wx g_wx;
static std::mutex g_wxMu;
static bool g_wxBusy;
static ULONGLONG g_wxTry;

static bool JNum(const std::string& s, const char* key, size_t from, double& out) {
    std::string k = std::string("\"") + key + "\":";
    for (size_t p = s.find(k, from); p != std::string::npos; p = s.find(k, p + 1)) {
        size_t q = p + k.size();
        while (q < s.size() && s[q] == ' ') q++;  // ipwho.is pretty-prints
        if (q < s.size() && (isdigit((unsigned char)s[q]) || s[q] == '-')) { out = atof(s.c_str() + q); return true; }
    }
    return false;
}
static bool JArr(const std::string& s, const char* key, size_t from, double* out, int n) {
    std::string k = std::string("\"") + key + "\":[";
    size_t p = s.find(k, from);
    if (p == std::string::npos) return false;
    const char* c = s.c_str() + p + k.size();
    for (int i = 0; i < n; i++) {
        out[i] = atof(c);
        while (*c && *c != ',' && *c != ']') c++;
        if (*c == ',') c++;
    }
    return true;
}
static std::wstring JStr(const std::string& s, const char* key) {
    std::string k = std::string("\"") + key + "\":";
    size_t p = s.find(k);
    if (p == std::string::npos) return L"";
    p += k.size();
    while (p < s.size() && s[p] == ' ') p++;
    if (p >= s.size() || s[p] != '"') return L"";
    p++;
    size_t e = s.find('"', p);
    if (e == std::string::npos) return L"";
    int n = MultiByteToWideChar(CP_UTF8, 0, s.data() + p, (int)(e - p), nullptr, 0);
    std::wstring r(n, 0);
    MultiByteToWideChar(CP_UTF8, 0, s.data() + p, (int)(e - p), &r[0], n);
    return r;
}
static std::string UrlEnc(const std::wstring& w) {
    int n = WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), nullptr, 0, nullptr, nullptr);
    std::string u(n, 0), o;
    WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), &u[0], n, nullptr, nullptr);
    for (unsigned char c : u) {
        if (isalnum(c)) o += (char)c;
        else { char t[4]; sprintf_s(t, "%%%02X", c); o += t; }
    }
    return o;
}

static DWORD WINAPI WxThread(void* arg) {
    std::wstring* city = (std::wstring*)arg;
    Wx w;
    double lat = 0, lon = 0;
    bool got = false;
    std::string g;
    if (!city->empty()) {
        std::string u = "https://geocoding-api.open-meteo.com/v1/search?count=1&name=" + UrlEnc(*city);
        g = HttpGet(std::wstring(u.begin(), u.end()));
        got = JNum(g, "latitude", 0, lat) && JNum(g, "longitude", 0, lon);
        if (got) w.place = JStr(g, "name");
    } else {
        g = HttpGet(L"https://ipwho.is/");
        got = JNum(g, "latitude", 0, lat) && JNum(g, "longitude", 0, lon);
        if (got) w.place = JStr(g, "city");
    }
    if (got) {
        char u[400];
        sprintf_s(u, "https://api.open-meteo.com/v1/forecast?latitude=%.3f&longitude=%.3f&current=temperature_2m,apparent_temperature,relative_humidity_2m,weather_code,wind_speed_10m&daily=weather_code,temperature_2m_max,temperature_2m_min&forecast_days=3&timezone=auto", lat, lon);
        std::string r = HttpGet(std::wstring(u, u + strlen(u)));
        size_t cur = r.find("\"current\":{");
        double v;
        if (cur != std::string::npos && JNum(r, "temperature_2m", cur, v)) {
            w.t = (float)v;
            if (JNum(r, "apparent_temperature", cur, v)) w.feels = (float)v;
            if (JNum(r, "relative_humidity_2m", cur, v)) w.hum = (int)v;
            if (JNum(r, "weather_code", cur, v)) w.code = (int)v;
            if (JNum(r, "wind_speed_10m", cur, v)) w.wind = (float)v;
            double a[3] = {};
            size_t dly = r.find("\"daily\":{");
            if (dly != std::string::npos) {
                if (JArr(r, "temperature_2m_max", dly, a, 3)) for (int i = 0; i < 3; i++) w.dmax[i] = (float)a[i];
                if (JArr(r, "temperature_2m_min", dly, a, 3)) for (int i = 0; i < 3; i++) w.dmin[i] = (float)a[i];
                if (JArr(r, "weather_code", dly, a, 3)) for (int i = 0; i < 3; i++) w.dcode[i] = (int)a[i];
            }
            w.ok = true;
        }
    }
    w.failed = !w.ok;
    w.at = GetTickCount64();
    {
        std::lock_guard<std::mutex> lk(g_wxMu);
        if (w.ok || !g_wx.ok) g_wx = w;  // a failed refresh keeps the last good reading
        else g_wx.failed = true;
    }
    delete city;
    g_wxBusy = false;
    return 0;
}

// Fetch when first needed, then every 30 minutes (a failed try is repeated after 2 minutes)
static void WxTick(bool force = false) {
    if (g_wxBusy || (!g_s.showWeather && !(g_s.wgOn && g_s.wgWx) && !force)) return;
    ULONGLONG now = GetTickCount64();
    bool stale = !g_wx.at || now - g_wx.at > 30ull * 60000;
    if (g_wx.failed && now - g_wxTry < 120000) stale = false;
    if (!force && !stale) return;
    if (force && now - g_wxTry < 5000) return;
    g_wxBusy = true;
    g_wxTry = now;
    if (HANDLE t = CreateThread(nullptr, 0, WxThread, new std::wstring(g_s.wxCity), 0, nullptr)) CloseHandle(t);
    else g_wxBusy = false;
}

static Wx WxGet() { std::lock_guard<std::mutex> lk(g_wxMu); return g_wx; }
// 0 sun, 1 partly cloudy, 2 cloud, 3 fog, 4 rain, 5 snow, 6 storm
static int WxKind(int c) {
    if (c == 0) return 0;
    if (c <= 2) return 1;
    if (c == 3) return 2;
    if (c == 45 || c == 48) return 3;
    if ((c >= 51 && c <= 67) || (c >= 80 && c <= 82)) return 4;
    if ((c >= 71 && c <= 77) || c == 85 || c == 86) return 5;
    if (c >= 95) return 6;
    return 2;
}
static PCWSTR WxName(int c) {
    static const PCWSTR n[] = {L"Clear", L"Partly cloudy", L"Cloudy", L"Fog", L"Rain", L"Snow", L"Thunderstorm"};
    return n[WxKind(c)];
}
static float WxTemp(float c) { return g_s.wxF ? c * 9 / 5 + 32 : c; }

// A plain toast through the PowerShell app id, which Windows always allows to notify. The text goes inside a PowerShell string:
// only letters, digits, spaces and a few safe marks are passed on, so a calendar title cannot break out of it.
static void ToastText(const std::wstring& text, const std::wstring& url = L"") {
    std::wstring t, u;
    for (WCHAR c : text) {
        if (iswalnum(c) || c == L' ' || wcschr(L".,:-_/!?%+#()", c)) t += c;
        if (t.size() >= 120) break;
    }
    // a link opens when the toast is clicked: only web, Zoom and Teams links, and only characters that cannot end the PowerShell string
    if (url.size() <= 400 && (url.rfind(L"https://", 0) == 0 || url.rfind(L"http://", 0) == 0 || url.rfind(L"zoommtg://", 0) == 0 || url.rfind(L"msteams:", 0) == 0)) {
        u = url;
        for (WCHAR c : u) if (!(iswalnum(c) || wcschr(L"-._~:/?#@!&=+%,;", c))) { u.clear(); break; }
    }
    WCHAR cmd[3000];
    swprintf_s(cmd, L"-NoProfile -WindowStyle Hidden -Command \"[void][Windows.UI.Notifications.ToastNotificationManager, Windows.UI.Notifications, ContentType=WindowsRuntime]; "
                    L"$t=[Windows.UI.Notifications.ToastNotificationManager]::GetTemplateContent(1); "
                    L"[void]$t.GetElementsByTagName('text').Item(0).AppendChild($t.CreateTextNode('%s')); "
                    L"%s"
                    L"[Windows.UI.Notifications.ToastNotificationManager]::CreateToastNotifier('{1AC14E77-02E7-4E5D-B744-2EB1AE5198B7}\\WindowsPowerShell\\v1.0\\powershell.exe').Show([Windows.UI.Notifications.ToastNotification]::new($t))\"",
               t.c_str(),
               u.empty() ? L"" : (L"$t.DocumentElement.SetAttribute('activationType','protocol'); $t.DocumentElement.SetAttribute('launch','" + u + L"'); ").c_str());
    ShellExecuteW(nullptr, L"open", L"powershell.exe", cmd, nullptr, SW_HIDE);
}

// ---------------------------------------------------------------- meetings you add yourself (the meeting button next to the clock)
// Kept in the mod's storage as one line each: start (local minutes since 1601), minutes before to notify, title, link.
struct Meet { long long s; int lead; std::wstring title, link; };
static std::vector<Meet> g_meets;  // sorted by start; only the bar's own thread touches it

static std::wstring MeetClean(std::wstring v) {
    for (auto& c : v) if (c == L'\t' || c == L'\n' || c == L'\r' || c == L'|') c = L' ';
    return v;
}
static void SaveMeets() {
    std::wstring all;
    for (auto& m : g_meets) {
        if (!all.empty()) all += L"\n";
        all += std::to_wstring(m.s) + L"\t" + std::to_wstring(m.lead) + L"\t" + MeetClean(m.title) + L"\t" + MeetClean(m.link);
    }
    Wh_SetStringValue(L"meetings", all.c_str());
}
static void LoadMeets() {
    g_meets.clear();
    std::vector<WCHAR> buf(32768, 0);
    Wh_GetStringValue(L"meetings", buf.data(), buf.size());
    std::wstring all = buf.data();
    SYSTEMTIME now;
    GetLocalTime(&now);
    const long long keep = MinOf(now) - 1440;  // what ended yesterday or before is dropped
    for (size_t p = 0; !all.empty() && p <= all.size();) {
        size_t e = all.find(L'\n', p);
        if (e == std::wstring::npos) e = all.size();
        std::wstring ln = all.substr(p, e - p);
        p = e + 1;
        std::vector<std::wstring> f;
        for (size_t q = 0;;) {
            size_t t = ln.find(L'\t', q);
            if (t == std::wstring::npos) { f.push_back(ln.substr(q)); break; }
            f.push_back(ln.substr(q, t - q));
            q = t + 1;
        }
        if (f.size() < 3) continue;
        Meet m{_wtoi64(f[0].c_str()), std::clamp(_wtoi(f[1].c_str()), 0, 720), f[2], f.size() > 3 ? f[3] : L""};
        if (m.s >= keep && g_meets.size() < 60) g_meets.push_back(m);
    }
    std::sort(g_meets.begin(), g_meets.end(), [](const Meet& a, const Meet& b) { return a.s < b.s; });
}
// what a user typed as a link: web, Zoom and Teams links as they are, a bare address gets https://, anything else is dropped
static std::wstring MeetLink(std::wstring l) {
    while (!l.empty() && (l.front() == L' ' || l.front() == L'"')) l.erase(l.begin());
    while (!l.empty() && (l.back() == L' ' || l.back() == L'"')) l.pop_back();
    if (l.empty() || l.rfind(L"https://", 0) == 0 || l.rfind(L"http://", 0) == 0 || l.rfind(L"zoommtg://", 0) == 0 || l.rfind(L"msteams:", 0) == 0) return l;
    return l.find(L':') != std::wstring::npos ? std::wstring() : L"https://" + l;
}

struct MeetItem { long long s; std::wstring title, link; };
// meetings from your own list and from the calendar links, now to the next `days` days (one that began in the last 30 minutes still counts)
static std::vector<MeetItem> MeetUpcoming(int days, size_t max) {
    SYSTEMTIME now;
    GetLocalTime(&now);
    const long long m = MinOf(now), to = m + (long long)days * 1440;
    std::vector<MeetItem> v;
    for (auto& x : g_meets) if (x.s >= m - 30 && x.s < to) v.push_back({x.s, x.title, x.link});
    EnterCriticalSection(&g_calCs);
    for (auto& e : g_evs) {
        if (e.s >= to) break;
        if (!e.allDay && e.e > m && e.s >= m - 30) v.push_back({e.s, e.title, MeetLink(e.link)});
    }
    LeaveCriticalSection(&g_calCs);
    std::sort(v.begin(), v.end(), [](const MeetItem& a, const MeetItem& b) { return a.s < b.s; });
    if (v.size() > max) v.resize(max);
    return v;
}
static bool MeetSoon() {  // a meeting starts within the hour: the button lights up
    SYSTEMTIME now;
    GetLocalTime(&now);
    auto v = MeetUpcoming(1, 1);
    return !v.empty() && v[0].s <= MinOf(now) + 60;
}

static int DiskPct() {  // how full the system drive is
    static ULONGLONG at;
    static int pct;
    if (const ULONGLONG now = GetTickCount64(); !at || now - at > 30000) {
        at = now;
        WCHAR d[MAX_PATH] = L"C:\\";
        GetWindowsDirectoryW(d, MAX_PATH);
        d[3] = 0;
        ULARGE_INTEGER fr, tot;
        if (GetDiskFreeSpaceExW(d, nullptr, &tot, &fr) && tot.QuadPart) pct = (int)(100 - 100.0 * fr.QuadPart / tot.QuadPart + .5);
    }
    return pct;
}

// the live number shown with the button; false when there is none yet
static bool LiveLabel(Kind k, WCHAR* b, size_t n) {
    if (k == K_CPU || k == K_RAM || k == K_DISK) { swprintf_s(b, n, L"%d%%", k == K_DISK ? DiskPct() : (int)((k == K_CPU ? g_cpu : g_ram) + .5f)); return true; }
    if (k == K_TEMP || k == K_WATT) {
        const float v = k == K_TEMP ? g_tempC : g_watt;
        if (v < 0) wcscpy_s(b, n, L"\x2013");
        else swprintf_s(b, n, k == K_TEMP ? L"%d\xB0" : L"%dW", (int)lroundf(k == K_TEMP ? WxTemp(v) : v));
        return true;
    }
    if (k == K_NET) { FmtSpeed(g_netDn, b, n, true); return true; }
    if (k == K_WEATHER) {
        Wx w = WxGet();
        if (!w.ok) return false;
        swprintf_s(b, n, L"%d\xB0", (int)lroundf(WxTemp(w.t)));
        return true;
    }
    return false;
}
// 0..1 fill of the ring style
static float LiveFrac(Kind k) {
    if (k == K_CPU || k == K_RAM) return (k == K_CPU ? g_cpu : g_ram) / 100;
    if (k == K_DISK) return DiskPct() / 100.f;
    if (k == K_TEMP) return std::clamp(g_tempC / 100, 0.f, 1.f);
    if (k == K_WATT) return std::clamp(g_watt / 65, 0.f, 1.f);  // a full ring is what a laptop charger gives
    if (k == K_NET) return std::clamp((float)(log10(1 + g_netDn + g_netUp) / 8), 0.f, 1.f);
    if (k == K_WEATHER) return std::clamp((WxTemp(WxGet().t) - (g_s.wxF ? 14.f : -10.f)) / (g_s.wxF ? 90.f : 50.f), 0.f, 1.f);
    return 0;
}
// the tint of the icon-only style
static D2D1_COLOR_F LiveTint(Kind k) {
    if (k == K_CPU || k == K_RAM || k == K_DISK || k == K_TEMP) {
        const float l = 100 * LiveFrac(k) - (k == K_DISK || k == K_RAM ? 10 : 0);  // a disk or memory at 65 % is nothing to look at
        return l < 60 ? D2D1::ColorF(0.45f, 0.90f, 0.55f) : l < 85 ? D2D1::ColorF(1.f, 0.78f, 0.28f) : D2D1::ColorF(1.f, 0.42f, 0.42f);
    }
    if (k == K_NET) return g_netDn + g_netUp > 10240 ? g_s.accent : g_s.text;
    if (k == K_WATT) return D2D1::ColorF(1.f, 0.78f, 0.28f);
    Wx w = WxGet();
    switch (WxKind(w.code)) {
        case 0: case 1: return D2D1::ColorF(1.f, 0.78f, 0.28f);
        case 4: return D2D1::ColorF(0.40f, 0.65f, 1.f);
        case 5: return D2D1::ColorF(0.85f, 0.93f, 1.f);
        case 6: return D2D1::ColorF(0.72f, 0.58f, 1.f);
        default: return g_s.text;
    }
}
static bool IsLiveKind(Kind k) { return k == K_CPU || k == K_RAM || k == K_DISK || k == K_TEMP || k == K_WATT || k == K_NET || k == K_WEATHER; }
// small bold digits for inside icons
static IDWriteTextFormat *g_numFmt, *g_ckFmt[3], *g_dayFmt;  // made when first drawn
static IDWriteTextFormat* NumFmt() {
    IDWriteTextFormat*& tf = g_numFmt;
    if (!tf && SUCCEEDED(g_dw->CreateTextFormat(g_font, g_fontCol, DWRITE_FONT_WEIGHT_BOLD, DWRITE_FONT_STYLE_NORMAL,
                                                DWRITE_FONT_STRETCH_NORMAL, 10, L"", &tf))) {
        tf->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
        tf->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        tf->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
    }
    return tf;
}

// ---- the icon sets: paths made by tools/icons.mjs, drawn around a centre
enum Ico { IC_MIC, IC_MICOFF, IC_VOL, IC_VOLLOW, IC_MUTE, IC_CAF, IC_WIFI, IC_BT, IC_BRI, IC_PLAY, IC_PAUSE, IC_PREV, IC_NEXT, IC_TIMER, IC_DND, IC_TRAY, IC_CPU, IC_NET,
           IC_LAUNCH, IC_AI, IC_MEET, IC_WALL, IC_GAME, IC_SEARCH, IC_POWER, IC_RAM, IC_DISK, IC_TEMP, IC_WATT, IC_WX /* seven, in the order of WxKind */, IC_N = IC_WX + 7 };
struct IcoDef { float w; bool evenOdd; const char* d; };  // w: line width, 0 for a filled icon
static const IcoDef kIcons[kWinGlyphs][IC_N] = {
#include "icons.inc"
};
static ID2D1PathGeometry* IcoGeo(int set, int i) {  // built once, then kept: a frame only draws it
    static ID2D1PathGeometry* geo[kWinGlyphs][IC_N];
    ID2D1PathGeometry*& g = geo[set][i];
    if (g) return g;
    ID2D1GeometrySink* sk = nullptr;
    if (FAILED(g_d2d->CreatePathGeometry(&g)) || FAILED(g->Open(&sk))) { Rel(g); return nullptr; }
    sk->SetFillMode(kIcons[set][i].evenOdd ? D2D1_FILL_MODE_ALTERNATE : D2D1_FILL_MODE_WINDING);
    const char* p = kIcons[set][i].d;
    bool open = false;
    auto n = [&] { char* e; const float v = strtof(p, &e); p = e; return v; };
    auto pt = [&] { const float x = n(); return D2D1::Point2F(x, n()); };
    while (*p) switch (*p++) {
        case 'M': if (open) sk->EndFigure(D2D1_FIGURE_END_OPEN); sk->BeginFigure(pt(), D2D1_FIGURE_BEGIN_FILLED); open = true; break;
        case 'L': sk->AddLine(pt()); break;
        case 'C': { const D2D1_POINT_2F a = pt(), b = pt(); sk->AddBezier(D2D1::BezierSegment(a, b, pt())); break; }
        case 'A': {
            const float rx = n(), ry = n(), rot = n();
            const bool large = n() != 0, cw = n() != 0;
            sk->AddArc(D2D1::ArcSegment(pt(), D2D1::SizeF(rx, ry), rot, cw ? D2D1_SWEEP_DIRECTION_CLOCKWISE : D2D1_SWEEP_DIRECTION_COUNTER_CLOCKWISE, large ? D2D1_ARC_SIZE_LARGE : D2D1_ARC_SIZE_SMALL));
            break;
        }
        case 'Z': if (open) sk->EndFigure(D2D1_FIGURE_END_CLOSED); open = false; break;
    }
    if (open) sk->EndFigure(D2D1_FIGURE_END_OPEN);
    if (FAILED(sk->Close())) Rel(g);
    Rel(sk);
    return g;
}
static ID2D1StrokeStyle* RoundStroke() {
    static ID2D1StrokeStyle* ss;
    if (!ss) g_d2d->CreateStrokeStyle(D2D1::StrokeStyleProperties(D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND, D2D1_LINE_JOIN_ROUND), nullptr, 0, &ss);
    return ss;
}
static void DrawIco(ID2D1RenderTarget* rt, int i, D2D1_POINT_2F c, ID2D1Brush* br, float scale = 1) {
    const int set = g_s.iconSet == kWinGlyphs ? 5 : g_s.iconSet;  // what Windows has no glyph for takes the thin lines of Lucide
    ID2D1PathGeometry* g = IcoGeo(set, i);
    if (!g) return;
    D2D1_MATRIX_3X2_F old;
    rt->GetTransform(&old);
    D2D1_MATRIX_3X2_F m = D2D1::Matrix3x2F::Scale(scale, scale) * D2D1::Matrix3x2F::Translation(c.x, c.y) * old;
    if (set == 7 && m._11 > .8f && m._11 < 1.2f) m = D2D1::Matrix3x2F::Translation(roundf(m._31), roundf(m._32));  // pixel art is only sharp when its squares land on whole pixels
    rt->SetTransform(m);
    if (const float w = kIcons[set][i].w) rt->DrawGeometry(g, br, w, RoundStroke());
    else rt->FillGeometry(g, br);
    rt->SetTransform(old);
}
static D2D1_COLOR_F InkOn(ID2D1Brush* fill) {  // a number drawn on this fill: dark on a light fill, white on a dark one
    D2D1_COLOR_F c = ((ID2D1SolidColorBrush*)fill)->GetColor();
    return (0.299f * c.r + 0.587f * c.g + 0.114f * c.b) > 0.55f ? D2D1::ColorF(0.07f, 0.07f, 0.09f) : D2D1::ColorF(1.f, 1.f, 1.f);
}
static void MacIcon(ID2D1RenderTarget* rt, Kind k, D2D1_RECT_F rf, ID2D1Brush* br, bool muted, int pct, bool charging) {
    ID2D1StrokeStyle* ss = RoundStroke();
    const float w = 1.7f, cx = (rf.left + rf.right) / 2, cy = (rf.top + rf.bottom) / 2;
    auto P = [&](float x, float y) { return D2D1::Point2F(cx + x, cy + y); };
    auto line = [&](float x0, float y0, float x1, float y1) { rt->DrawLine(P(x0, y0), P(x1, y1), br, w, ss); };
    auto arc = [&](float ox, float oy, float r, float a0, float a1) {  // degrees, 0 = right, 90 = down
        ID2D1PathGeometry* g = nullptr;
        ID2D1GeometrySink* sk = nullptr;
        if (FAILED(g_d2d->CreatePathGeometry(&g))) return;
        g->Open(&sk);
        const float d = 3.14159265f / 180;
        sk->BeginFigure(P(ox + r * cosf(a0 * d), oy + r * sinf(a0 * d)), D2D1_FIGURE_BEGIN_HOLLOW);
        sk->AddArc(D2D1::ArcSegment(P(ox + r * cosf(a1 * d), oy + r * sinf(a1 * d)), D2D1::SizeF(r, r), 0,
                                    D2D1_SWEEP_DIRECTION_CLOCKWISE, a1 - a0 > 180 ? D2D1_ARC_SIZE_LARGE : D2D1_ARC_SIZE_SMALL));
        sk->EndFigure(D2D1_FIGURE_END_OPEN);
        sk->Close();
        rt->DrawGeometry(g, br, w, ss);
        Rel(sk);
        Rel(g);
    };
    if (IsLiveKind(k) && g_s.liveStyle == 2) {  // ring gauge: the ring fills with the load, the number sits inside
        const float frac = LiveFrac(k), r = 11;
        br->SetOpacity(0.28f);
        rt->DrawEllipse(D2D1::Ellipse(P(0, 0), r, r), br, w, ss);
        br->SetOpacity(1);
        if (frac >= 0.995f) rt->DrawEllipse(D2D1::Ellipse(P(0, 0), r, r), br, w, ss);
        else if (frac > 0.01f) arc(0, 0, r, -90, -90 + 360 * frac);
        WCHAR t[16] = L"";
        LiveLabel(k, t, ARRAYSIZE(t));
        if (size_t n = wcslen(t); n && t[n - 1] == L'%') t[n - 1] = 0;
        if (IDWriteTextFormat* tf = NumFmt(); tf && t[0]) rt->DrawText(t, (UINT32)wcslen(t), tf, D2D1::RectF(cx - 11, cy - 8, cx + 11, cy + 8), br);
        return;
    }
    switch (k) {
        case K_BAT: {  // macOS look: an outline with a bar inside; upright on a vertical bar
            IDWriteTextFormat* tf = NumFmt();
            if (g_s.batStyle) {  // the other models: 1 outline with the percent beside, 2 ring, 3 vertical cell, 4 pill, 5 dots, 6 percent only
                const float f = std::clamp(pct, 0, 100) / 100.f;
                ID2D1SolidColorBrush* dk = nullptr;
                rt->CreateSolidColorBrush(InkOn(br), &dk);
                WCHAR t[8];
                swprintf_s(t, L"%d", pct);
                auto RR = [](float l, float tp, float r, float b, float rad) { return D2D1::RoundedRect(D2D1::RectF(l, tp, r, b), rad, rad); };
                auto bolt = [&](float x, float y, float s, ID2D1Brush* b) {  // a small lightning bolt centred on (x, y), s = half its height
                    ID2D1PathGeometry* g = nullptr;
                    ID2D1GeometrySink* sk = nullptr;
                    if (FAILED(g_d2d->CreatePathGeometry(&g)) || FAILED(g->Open(&sk))) { Rel(g); return; }
                    sk->BeginFigure(D2D1::Point2F(x + s * .25f, y - s), D2D1_FIGURE_BEGIN_FILLED);
                    for (auto q : {D2D1::Point2F(x - s * .5f, y + s * .1f), D2D1::Point2F(x, y + s * .1f), D2D1::Point2F(x - s * .25f, y + s), D2D1::Point2F(x + s * .5f, y - s * .1f), D2D1::Point2F(x, y - s * .1f)}) sk->AddLine(q);
                    sk->EndFigure(D2D1_FIGURE_END_CLOSED);
                    sk->Close();
                    rt->FillGeometry(g, b);
                    Rel(sk);
                    Rel(g);
                };
                switch (g_s.batStyle) {
                    case 1: {  // an outlined body, its fill inside, the percent beside it
                        const float bl = cx - 15, br2 = cx - 1;
                        br->SetOpacity(0.9f);
                        rt->DrawRoundedRectangle(RR(bl, cy - 6.5f, br2, cy + 6.5f, 3.5f), br, 1.4f);
                        br->SetOpacity(1);
                        rt->FillRoundedRectangle(RR(br2 + 1.2f, cy - 2.2f, br2 + 3.f, cy + 2.2f, .9f), br);
                        if (pct > 0) rt->FillRoundedRectangle(RR(bl + 2.4f, cy - 4.3f, bl + 2.4f + std::max(2.f, (br2 - bl - 4.8f) * f), cy + 4.3f, 1.8f), br);
                        if (charging && dk) bolt(bl + (br2 - bl) / 2, cy, 4.2f, dk);
                        if (tf) rt->DrawText(t, (UINT32)wcslen(t), tf, D2D1::RectF(cx + 3, cy - 8, cx + 17, cy + 8), br);
                        break;
                    }
                    case 2: {  // a ring that fills clockwise, the number inside
                        const float r = 11;
                        br->SetOpacity(0.28f);
                        rt->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), r, r), br, w, ss);
                        br->SetOpacity(1);
                        if (f >= 0.995f) rt->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), r, r), br, w, ss);
                        else if (f > 0.01f) arc(0, 0, r, -90, -90 + 360 * f);
                        if (tf) rt->DrawText(t, (UINT32)wcslen(t), tf, D2D1::RectF(cx - 11, cy - 8, cx + 11, cy + 8), br);
                        break;
                    }
                    case 3: {  // an upright cell that fills from the bottom
                        const float l = cx - 6.5f, r = cx + 6.5f, tp = cy - 8.5f, bt = cy + 10.5f;
                        rt->FillRoundedRectangle(RR(cx - 2.6f, tp - 2.6f, cx + 2.6f, tp + 1.f, 1.f), br);
                        br->SetOpacity(0.35f);
                        rt->FillRoundedRectangle(RR(l, tp, r, bt, 3.2f), br);
                        br->SetOpacity(1);
                        if (pct > 0) rt->FillRoundedRectangle(RR(l, std::min(bt - 4.f, bt - (bt - tp) * f), r, bt, 3.2f), br);
                        if (charging && dk) bolt(cx, (tp + bt) / 2, 4.6f, dk);
                        break;
                    }
                    case 4: {  // a slim pill that fills left to right, the percent inside
                        const float l = cx - 14, r = cx + 14, tp = cy - 6.5f, bt = cy + 6.5f;
                        br->SetOpacity(0.35f);
                        rt->FillRoundedRectangle(RR(l, tp, r, bt, 6.5f), br);
                        br->SetOpacity(1);
                        if (pct > 0) rt->FillRoundedRectangle(RR(l, tp, l + std::max(13.f, 28.f * f), bt, 6.5f), br);
                        if (tf && dk) rt->DrawText(t, (UINT32)wcslen(t), tf, D2D1::RectF(l, tp, r, bt), dk);
                        break;
                    }
                    case 5: {  // five dots that fill as it charges
                        for (int i = 0; i < 5; i++) {
                            br->SetOpacity(0.28f + 0.72f * std::clamp(pct / 20.f - i, 0.f, 1.f));
                            rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx - 12 + i * 6, cy), 2.4f, 2.4f), br);
                        }
                        br->SetOpacity(1);
                        if (charging) bolt(cx, cy - 9.5f, 3.f, br);
                        break;
                    }
                    default: {  // the percent alone, a dot beside it for the state
                        const bool low = !charging && pct <= 20;
                        ID2D1SolidColorBrush* st = nullptr;
                        rt->CreateSolidColorBrush(charging ? D2D1::ColorF(0.45f, 0.90f, 0.55f) : low ? D2D1::ColorF(1.f, 0.42f, 0.42f) : g_s.text, &st);
                        if (tf) rt->DrawText(t, (UINT32)wcslen(t), tf, D2D1::RectF(cx - 14, cy - 9, cx + 10, cy + 9), br);
                        if (st) rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx + 11.5f, cy), 2.6f, 2.6f), st);
                        Rel(st);
                    }
                }
                Rel(dk);
                break;
            }
            const bool lightInk = LinLum(g_s.text) > .18f;  // the same colours, darker on a light bar
            const bool low = !g_bat.ac && pct <= 20;
            ID2D1SolidColorBrush* st = nullptr;
            rt->CreateSolidColorBrush(charging ? D2D1::ColorF(lightInk ? 0x30D158 : 0x1B8A36) : low ? D2D1::ColorF(lightInk ? 0xFF453A : 0xC8231A) : g_bat.saver ? D2D1::ColorF(lightInk ? 0xFFD60A : 0x9A6B00)
                                      : ((ID2D1SolidColorBrush*)br)->GetColor(), &st);
            // drawn lying down around (0, 0); a vertical bar turns it so the tip points up, the bolt always stands
            D2D1_MATRIX_3X2_F old;
            rt->GetTransform(&old);
            const auto mid = D2D1::Matrix3x2F::Translation(cx, cy) * old;
            ID2D1PathGeometry *bolt = nullptr, *wide = nullptr, *mask = nullptr;
            ID2D1GeometrySink* sk = nullptr;
            auto turn = g_s.barHz ? D2D1::Matrix3x2F::Identity() : D2D1::Matrix3x2F::Rotation(-90);
            const D2D1_POINT_2F bc = g_s.barHz ? D2D1::Point2F(-1.2f, 0) : D2D1::Point2F(0, 1.2f);
            const float bs = g_s.barHz ? 1.f : .78f;  // smaller when upright: the charge must stay visible beside it
            if (charging && SUCCEEDED(g_d2d->CreatePathGeometry(&bolt)) && SUCCEEDED(bolt->Open(&sk))) {
                sk->BeginFigure(D2D1::Point2F(bc.x + 2.4f * bs, bc.y - 9.6f * bs), D2D1_FIGURE_BEGIN_FILLED);
                for (auto q : {D2D1::Point2F(-4.8f, 1.6f), D2D1::Point2F(-.6f, 1.6f), D2D1::Point2F(-2.4f, 9.6f), D2D1::Point2F(4.8f, -1.6f), D2D1::Point2F(.6f, -1.6f)}) sk->AddLine(D2D1::Point2F(bc.x + q.x * bs, bc.y + q.y * bs));
                sk->EndFigure(D2D1_FIGURE_END_CLOSED);
                sk->Close();
                Rel(sk);
                // everything but the bolt and a gap around it
                ID2D1RectangleGeometry* all = nullptr;
                if (SUCCEEDED(g_d2d->CreatePathGeometry(&wide)) && SUCCEEDED(wide->Open(&sk))) { bolt->Widen(3.f * bs, ss, nullptr, .1f, sk); sk->Close(); Rel(sk); }
                if (SUCCEEDED(g_d2d->CreateRectangleGeometry(D2D1::RectF(-20, -20, 20, 20), &all)) && SUCCEEDED(g_d2d->CreatePathGeometry(&mask)) && SUCCEEDED(mask->Open(&sk))) {
                    all->CombineWithGeometry(wide, D2D1_COMBINE_MODE_EXCLUDE, nullptr, .1f, sk);
                    sk->Close();
                    Rel(sk);
                }
                Rel(all);
            }
            rt->SetTransform(mid);
            if (mask) rt->PushLayer(D2D1::LayerParameters(D2D1::InfiniteRect(), mask), nullptr);
            rt->SetTransform(turn * mid);
            br->SetOpacity(0.75f);
            rt->DrawRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(-13.3f, -6.3f, 10.9f, 6.3f), 4, 4), br, 1.4f);
            rt->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(12.8f, -2.4f, 14.7f, 2.4f), 1, 1), br);
            br->SetOpacity(1);
            if (st && pct > 0) rt->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(-11.2f, -4.2f, -11.2f + std::max(2.4f, 20 * std::min(pct, 100) / 100.f), 4.2f), 2.2f, 2.2f), st);
            rt->SetTransform(mid);
            if (mask) rt->PopLayer();
            if (bolt) rt->FillGeometry(bolt, br);
            rt->SetTransform(old);
            Rel(mask); Rel(wide); Rel(bolt); Rel(st);
            break;
        }
        case K_POMO: {  // a ring that empties as the phase runs, the minutes left inside
            if (g_phase == PH_IDLE) { DrawIco(rt, IC_TIMER, P(0, 0), br); break; }
            auto circle = D2D1::Ellipse(P(0, 0), 9.5f, 9.5f);
            float frac = std::min(1.f, (float)PomoLeft() / (float)PomoLen(g_phase));
            br->SetOpacity(0.35f);
            rt->DrawEllipse(circle, br, w, ss);
            br->SetOpacity(1);
            line(-2, -12.5f, 2, -12.5f);
            if (frac >= 0.995f) rt->DrawEllipse(circle, br, w, ss);
            else if (frac > 0.005f) arc(0, 0, 9.5f, -90, -90 + 360 * frac);
            WCHAR t[8];
            swprintf_s(t, L"%llu", (PomoLeft() + 59999) / 60000);
            if (IDWriteTextFormat* tf = NumFmt(); tf) rt->DrawText(t, (UINT32)wcslen(t), tf, D2D1::RectF(cx - 9, cy - 8, cx + 9, cy + 8), br);
            break;
        }
        case K_VOL: DrawIco(rt, muted ? IC_MUTE : g_vol[0] < 0.5f ? IC_VOLLOW : IC_VOL, P(0, 0), br); break;
        case K_MIC: DrawIco(rt, muted ? IC_MICOFF : IC_MIC, P(0, 0), br); break;
        case K_MEDIA: DrawIco(rt, g_mPlaying || mp::Playing() ? IC_PAUSE : IC_PLAY, P(0, 0), br); break;
        case K_WEATHER: DrawIco(rt, IC_WX + std::clamp(WxKind(WxGet().code), 0, 6), P(0, 0), br); break;
        default:
            static const struct { Kind k; Ico i; } kMap[] = {{K_WIFI, IC_WIFI}, {K_BT, IC_BT}, {K_BRI, IC_BRI}, {K_CAF, IC_CAF}, {K_DND, IC_DND}, {K_TRAY, IC_TRAY}, {K_MEDPREV, IC_PREV},
                {K_MEDNEXT, IC_NEXT}, {K_CPU, IC_CPU}, {K_RAM, IC_RAM}, {K_DISK, IC_DISK}, {K_TEMP, IC_TEMP}, {K_WATT, IC_WATT}, {K_NET, IC_NET}, {K_LAUNCH, IC_LAUNCH}, {K_MEET, IC_MEET}, {K_WALL, IC_WALL}, {K_GAME, IC_GAME}};
            for (auto& e : kMap) if (e.k == k) DrawIco(rt, e.i, P(0, 0), br);
    }
}

// ---- animated positions: damped springs, so icons and the highlight pill glide instead of jumping
struct Anim { float x = 0, v = 0, t = 0; bool init = false; };
static std::map<std::wstring, Anim> g_ay;  // the y of each list item, by key, from the start of the list (so the island can move under it)
static std::map<std::wstring, Anim> g_ayGap;  // 1 when the item sits after the open name gap, 0 before it: eases when the active app changes
static Anim g_pillY, g_pillOp;             // the highlight pill under the active app
static Anim g_deskA, g_ringA[4];           // the current-desktop mark among the dots; the room a gauge's label takes
static Anim g_nameLen;                     // the room the name takes beside the active icon
static std::wstring g_nameCur, g_namePrev;
static float g_nameW, g_namePrevW;
static double g_nameT0;
static bool g_nameSliding;
static RECT g_listRect;                    // where the wheel cycles apps
// milliseconds from the precise clock: GetTickCount64 moves in 15.6 ms jumps, about one whole frame
static double NowMs() {
    static const double f = [] { LARGE_INTEGER q; QueryPerformanceFrequency(&q); return 1000.0 / (double)q.QuadPart; }();
    LARGE_INTEGER c;
    QueryPerformanceCounter(&c);
    return (double)c.QuadPart * f;
}
static volatile bool g_ovPump, g_swPump, g_wpkPump;  // the overview, the window switcher and the wallpaper picker want their next frame
static volatile bool g_animOn, g_slideRun, g_trailRun, g_charOn;  // what needs a frame each refresh: springs, the auto-hide slide, the cursor trail, the traveller
static double g_animLast, g_slideLast;
static HANDLE g_frameEv;
static void FrameKick() { if (g_frameEv) SetEvent(g_frameEv); }  // wakes the pump at once
static bool CharSeen() { return g_charOn && g_shown && (g_barT > 0 || g_slideRun); }  // not while auto-hide has the bar off the screen
static bool g_wBusy;  // the wallpaper is changing: the bar's colours and glass go with it
static bool Moving() { return g_wBusy || g_animOn || g_slideRun || g_trailRun || g_ovPump || g_swPump || g_wpkPump; }
static bool FramesOn() { return g_shown && (g_animOn || (CharSeen() && !g_charNap)); }  // the bar is being redrawn every refresh anyway

static float TextWidth(IDWriteTextFormat* f, const std::wstring& s) {
    IDWriteTextLayout* l = nullptr;
    if (FAILED(g_dw->CreateTextLayout(s.c_str(), (UINT32)s.size(), f, 1000, 40, &l))) return 100;
    DWRITE_TEXT_METRICS m{};
    l->GetMetrics(&m);
    Rel(l);
    return m.widthIncludingTrailingWhitespace;
}

static std::map<Kind, std::pair<std::wstring, float>> g_lblW;  // the room of each number on the bar, for the text it was measured with
static std::map<Kind, float> g_roomW;                          // and of its longest usual text

static float Track(Anim& a, float target) {
    a.t = target;
    if (!a.init) { a.init = true; a.x = target; }  // a new item starts in place
    return a.x;
}

static bool SpringAnim(Anim& a, float dt) {
    const float k = 520.f, c = 2 * sqrtf(k) * 0.92f;
    int n = std::max(1, (int)ceilf(dt / 0.004f));
    float h = dt / n;
    for (int i = 0; i < n; i++) { a.v += (-k * (a.x - a.t) - c * a.v) * h; a.x += a.v * h; }
    if (fabsf(a.x - a.t) < 0.25f && fabsf(a.v) < 3.f) { a.x = a.t; a.v = 0; return false; }
    return true;
}

static bool StepAnims(float dt) {
    bool moving = false;
    for (auto& [key, a] : g_ay) moving |= SpringAnim(a, dt);
    for (auto& [key, a] : g_ayGap) moving |= SpringAnim(a, dt);
    moving |= SpringAnim(g_pillY, dt);
    moving |= SpringAnim(g_pillOp, dt);
    moving |= SpringAnim(g_deskA, dt);
    for (auto& a : g_ringA) moving |= SpringAnim(a, dt);
    moving |= SpringAnim(g_nameLen, dt * 300.f / std::max(g_s.nameMorphMs, 1)) | g_nameSliding;  // the gap keeps pace with the name
    return moving;
}

static bool AnimsUnsettled() {
    auto un = [](const Anim& a) { return a.x != a.t || a.v != 0; };
    for (auto& [key, a] : g_ay) if (un(a)) return true;
    for (auto& [key, a] : g_ayGap) if (un(a)) return true;
    for (auto& a : g_ringA) if (un(a)) return true;
    return un(g_deskA) || un(g_pillY) || un(g_pillOp) || un(g_nameLen) || g_nameSliding;
}

// ---------------------------------------------------------------- music visualizer
// What the PC is playing, from the default output device (WASAPI loopback): 32 bands, low to high, each 0..1 and smoothed.
// One worker thread runs only while a visualizer is switched on. shortcut: follows the output device that was default when it
// started; a device change shows after the next settings reload.
static volatile LONG g_visGen;
static float g_vis[32], g_visBass;
static volatile ULONGLONG g_visAt;  // when sound was last heard
static bool g_visRun;
static bool VisWanted() { return (g_s.wgOn && g_s.visW) || g_s.visB || g_s.visF; }

static void VisFft(float* re, float* im, int n) {
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) { std::swap(re[i], re[j]); std::swap(im[i], im[j]); }
    }
    for (int len = 2; len <= n; len <<= 1) {
        float ang = -6.2831853f / len, wr = cosf(ang), wi = sinf(ang);
        for (int i = 0; i < n; i += len) {
            float cr = 1, ci = 0;
            for (int k = 0; k < len / 2; k++) {
                int a = i + k, b = i + k + len / 2;
                float tr = re[b] * cr - im[b] * ci, ti = re[b] * ci + im[b] * cr;
                re[b] = re[a] - tr; im[b] = im[a] - ti; re[a] += tr; im[a] += ti;
                float nr = cr * wr - ci * wi; ci = cr * wi + ci * wr; cr = nr;
            }
        }
    }
}

static void VisAnalyse(const float* in, float sr) {
    const int N = 1024;
    float re[N], im[N];
    for (int i = 0; i < N; i++) { re[i] = in[i] * (0.5f - 0.5f * cosf(6.2831853f * i / (N - 1))); im[i] = 0; }
    VisFft(re, im, N);
    const float hi = std::min(16000.f, sr / 2 - 100), lo = 50.f, gain = g_s.visGain / 100.f;
    float peak = 0, bass = 0;
    for (int b = 0; b < 32; b++) {
        float f0 = lo * powf(hi / lo, b / 32.f), f1 = lo * powf(hi / lo, (b + 1) / 32.f);
        int k0 = std::max(1, (int)(f0 * N / sr)), k1 = std::max(k0, (int)(f1 * N / sr));
        float m = 0;
        for (int k = k0; k <= k1 && k < N / 2; k++) m = std::max(m, sqrtf(re[k] * re[k] + im[k] * im[k]));
        float db = 20 * log10f(m / (N / 4.f) + 1e-6f);
        float v = std::clamp((db + 66.f) / 50.f * gain, 0.f, 1.f);
        v *= 0.82f + 0.18f * b / 31.f;  // the highs carry little energy: lift them a touch
        float& o = g_vis[b];
        o = v > o ? o + (v - o) * 0.65f : o * 0.86f + v * 0.14f;
        peak = std::max(peak, o);
        if (b < 5) bass += o / 5;
    }
    g_visBass = bass;
    if (peak > 0.06f) g_visAt = GetTickCount64();
}

static DWORD WINAPI VisThread(LPVOID p) {
    LONG gen = (LONG)(INT_PTR)p;
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    while (gen == g_visGen) {
        IMMDeviceEnumerator* en = nullptr;
        IMMDevice* dev = nullptr;
        IAudioClient* ac = nullptr;
        IAudioCaptureClient* cap = nullptr;
        WAVEFORMATEX* wf = nullptr;
        bool ok = SUCCEEDED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, __uuidof(IMMDeviceEnumerator), (void**)&en)) &&
                  SUCCEEDED(en->GetDefaultAudioEndpoint(eRender, eConsole, &dev)) &&
                  SUCCEEDED(dev->Activate(__uuidof(IAudioClient), CLSCTX_ALL, nullptr, (void**)&ac)) && SUCCEEDED(ac->GetMixFormat(&wf)) &&
                  SUCCEEDED(ac->Initialize(AUDCLNT_SHAREMODE_SHARED, AUDCLNT_STREAMFLAGS_LOOPBACK, 2000000, 0, wf, nullptr)) &&
                  SUCCEEDED(ac->GetService(__uuidof(IAudioCaptureClient), (void**)&cap)) && SUCCEEDED(ac->Start());
        if (ok) {
            const int ch = std::max<int>(wf->nChannels, 1);
            const bool flt = wf->wBitsPerSample == 32;
            const float sr = (float)wf->nSamplesPerSec;
            float ring[1024];
            int fill = 0;
            ULONGLONG heard = GetTickCount64();
            while (gen == g_visGen) {
                Sleep(GetTickCount64() - heard > 2000 ? 100 : 12);  // after 2 s of silence look 10 times a second, not 80
                bool got = false;
                UINT32 pk = 0;
                while (SUCCEEDED(cap->GetNextPacketSize(&pk)) && pk) {
                    BYTE* d = nullptr;
                    UINT32 fr = 0;
                    DWORD fl = 0;
                    if (FAILED(cap->GetBuffer(&d, &fr, &fl, nullptr, nullptr))) break;
                    for (UINT32 i = 0; i < fr; i++) {
                        float v = 0;
                        if (!(fl & AUDCLNT_BUFFERFLAGS_SILENT) && d) {
                            for (int c = 0; c < ch; c++) v += flt ? ((float*)d)[i * ch + c] : ((short*)d)[i * ch + c] / 32768.f;
                            v /= ch;
                            if (fabsf(v) > 1e-4f) heard = GetTickCount64();
                        }
                        ring[fill++] = v;
                        if (fill == 1024) {
                            VisAnalyse(ring, sr);
                            memmove(ring, ring + 512, 512 * sizeof(float));
                            fill = 512;
                            got = true;
                        }
                    }
                    cap->ReleaseBuffer(fr);
                }
                if (!got) {  // nothing playing: the bars fall back
                    float peak = 0;
                    for (float& o : g_vis) { o *= 0.88f; peak = std::max(peak, o); }
                    g_visBass *= 0.88f;
                    if (peak < 0.004f) { for (float& o : g_vis) o = 0; g_visBass = 0; }
                }
            }
            ac->Stop();
        } else Sleep(2000);
        if (cap) cap->Release();
        if (wf) CoTaskMemFree(wf);
        if (ac) ac->Release();
        if (dev) dev->Release();
        if (en) en->Release();
    }
    CoUninitialize();
    return 0;
}

static void VisStop() {
    InterlockedIncrement(&g_visGen);
    g_visRun = false;
    for (float& o : g_vis) o = 0;
    g_visBass = 0;
}

// Everything that moves on the bar steps once per screen refresh: a thread waits for each refresh (DwmFlush) and asks the bar for a frame.
// Timers gave uneven steps (15 to 31 ms), which showed as stutter. With nothing moving the thread sleeps.
static volatile LONG g_charGen, g_charPending;
static DWORD WINAPI FramePump(void* p) {
    const LONG gen = (LONG)(INT_PTR)p;
    while (g_charGen == gen) {
        if (!Moving()) {
            if (!CharSeen()) { WaitForSingleObject(g_frameEv, 250); if (!Moving()) continue; }
            else if (g_charNap) WaitForSingleObject(g_frameEv, 200);  // asleep: only the floating z's move
        }
        if ((!g_charNap || Moving()) && FAILED(DwmFlush())) Sleep(16);
        const HWND bar = g_strips[0].hwnd;
        if (bar && !InterlockedExchange(&g_charPending, 1) && !PostMessageW(bar, WM_APP + 43, 0, 0)) g_charPending = 0;  // one at a time: never queue frames
    }
    return 0;
}

static void VisTick();
static void VisApply() {
    const LONG gen = InterlockedIncrement(&g_charGen);  // stops the running pump
    g_charOn = g_s.barChar != 0;
    if (!g_frameEv) g_frameEv = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (g_strips[0].hwnd) {
        g_charPending = 0;
        if (HANDLE th = CreateThread(nullptr, 0, FramePump, (void*)(INT_PTR)gen, 0, nullptr)) CloseHandle(th);
    }
    if (g_strips[0].hwnd) KillTimer(g_strips[0].hwnd, ID_VIS);
    if (!VisWanted()) { if (g_visRun) VisStop(); return; }
    if (!g_visRun) {
        g_visRun = true;
        InterlockedIncrement(&g_visGen);
        if (HANDLE t = CreateThread(nullptr, 0, VisThread, (LPVOID)(INT_PTR)g_visGen, 0, nullptr)) CloseHandle(t);
    }
    if ((g_s.visB || g_s.visF) && g_strips[0].hwnd) SetTimer(g_strips[0].hwnd, ID_VIS, 33, nullptr);
}

// the value of the spectrum at t (0..1 along the width), smoothly between bands
static float VisAt(float t) {
    float x = std::clamp(t, 0.f, 1.f) * 31.f;
    int i = (int)x, j = std::min(i + 1, 31);
    return g_vis[i] + (g_vis[j] - g_vis[i]) * (x - i);
}

// The spectrum inside r, in one of five looks, filled with a gradient from c1 (low notes) to c2 (high notes)
static void DrawVis(ID2D1RenderTarget* rt, D2D1_RECT_F r, int style, D2D1_COLOR_F c1, D2D1_COLOR_F c2, float alpha) {
    const float w = r.right - r.left, h = r.bottom - r.top;
    if (w < 8 || h < 4) return;
    ID2D1GradientStopCollection* gs = nullptr;
    ID2D1LinearGradientBrush* br = nullptr;
    D2D1_GRADIENT_STOP st[2] = {{0.f, c1}, {1.f, c2}};
    if (FAILED(rt->CreateGradientStopCollection(st, 2, &gs))) return;
    rt->CreateLinearGradientBrush(D2D1::LinearGradientBrushProperties(D2D1::Point2F(r.left, 0), D2D1::Point2F(r.right, 0)), gs, &br);
    gs->Release();
    if (!br) return;
    br->SetOpacity(alpha);
    const int n = std::clamp((int)(w / 7), 8, 32);
    const float slot = w / n, bw = std::max(slot * 0.62f, 2.f);
    if (style == 2 || style == 3) {  // a smooth line (or a filled shape) through the spectrum
        ID2D1PathGeometry* pg = nullptr;
        ID2D1GeometrySink* sk = nullptr;
        if (SUCCEEDED(g_d2d->CreatePathGeometry(&pg)) && SUCCEEDED(pg->Open(&sk))) {
            const int pts = std::clamp((int)(w / 6), 12, 64);
            auto Y = [&](int i) { return r.bottom - 1 - VisAt((float)i / pts) * (h - 2); };
            sk->BeginFigure(D2D1::Point2F(r.left, style == 3 ? r.bottom : Y(0)), style == 3 ? D2D1_FIGURE_BEGIN_FILLED : D2D1_FIGURE_BEGIN_HOLLOW);
            if (style == 3) sk->AddLine(D2D1::Point2F(r.left, Y(0)));
            for (int i = 1; i <= pts; i++) {
                float x0 = r.left + w * (i - 1) / pts, x1 = r.left + w * i / pts, xm = (x0 + x1) / 2;
                sk->AddBezier(D2D1::BezierSegment(D2D1::Point2F(xm, Y(i - 1)), D2D1::Point2F(xm, Y(i)), D2D1::Point2F(x1, Y(i))));
            }
            if (style == 3) sk->AddLine(D2D1::Point2F(r.right, r.bottom));
            sk->EndFigure(style == 3 ? D2D1_FIGURE_END_CLOSED : D2D1_FIGURE_END_OPEN);
            sk->Close();
            sk->Release();
            if (style == 3) { br->SetOpacity(alpha * 0.8f); rt->FillGeometry(pg, br); }  // the filled look has no outline round the base
            else rt->DrawGeometry(pg, br, 2.5f);
            pg->Release();
        }
    } else {
        for (int i = 0; i < n; i++) {
            float v = VisAt((i + 0.5f) / n), x = r.left + slot * i + (slot - bw) / 2;
            if (style == 4) {  // stacks of dots
                const float d = std::max(bw, 3.f) * 0.9f;
                int cnt = (int)(v * h / (d + 2));
                for (int k = 0; k <= cnt; k++) rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(x + bw / 2, r.bottom - d / 2 - k * (d + 2)), d / 2, d / 2), br);
            } else if (style == 1) {  // mirrored round the middle
                float bh = std::max(v * h, 3.f);
                rt->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(x, (r.top + r.bottom - bh) / 2, x + bw, (r.top + r.bottom + bh) / 2), bw / 2, bw / 2), br);
            } else {
                float bh = std::max(v * h, 3.f);
                rt->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(x, r.bottom - bh, x + bw, r.bottom), bw / 2, bw / 2), br);
            }
        }
    }
    br->Release();
}

// The accent at full brightness (a grey accent stays white): the active app's pill and the clock use it
static D2D1_COLOR_F Bright(D2D1_COLOR_F c) {
    float mx = std::max({c.r, c.g, c.b}), mn = std::min({c.r, c.g, c.b});
    float s = mx > 0 ? (mx - mn) / mx : 0;
    if (s < 0.05f) return D2D1::ColorF(1, 1, 1);
    s = std::max(s, 0.5f);
    float h;
    if (mx == c.r) h = std::fmod((c.g - c.b) / (mx - mn), 6.f);
    else if (mx == c.g) h = (c.b - c.r) / (mx - mn) + 2;
    else h = (c.r - c.g) / (mx - mn) + 4;
    if (h < 0) h += 6;
    float x = 1 - std::fabs(std::fmod(h, 2.f) - 1), m = 1 - s;  // value 1, saturation s
    float r = 1, g = x, b = 0;
    int k = (int)h;
    if (k == 1) { r = x; g = 1; b = 0; } else if (k == 2) { r = 0; g = 1; b = x; } else if (k == 3) { r = 0; g = x; b = 1; }
    else if (k == 4) { r = x; g = 0; b = 1; } else if (k == 5) { r = 1; g = 0; b = x; }
    return D2D1::ColorF(r * s + m, g * s + m, b * s + m);
}

// The pictures for the traveller are optional: PNG files in a "traveller" folder next to frameshell.exe (f1.png, bike.png, astronaut.png,
// basketball.png), all facing right. A missing file falls back to the drawn figure. shortcut: looked for again every 5 s, not watched.
static ID2D1Bitmap* TravellerSprite(ID2D1RenderTarget* rt, int kind) {
    static ID2D1Bitmap* bmp[6];
    static ULONGLONG tried[6];
    static ID2D1RenderTarget* owner;
    static const PCWSTR names[6] = {nullptr, L"f1.png", L"bike.png", L"astronaut.png", nullptr, L"basketball.png"};
    if (owner != rt) { for (auto& b : bmp) Rel(b); memset(tried, 0, sizeof tried); owner = rt; }
    if (kind >= 6 || !names[kind] || !g_wic) return nullptr;
    if (bmp[kind]) return bmp[kind];
    const ULONGLONG now = GetTickCount64();
    if (tried[kind] && now - tried[kind] < 5000) return nullptr;
    tried[kind] = now ? now : 1;
    WCHAR p[MAX_PATH];
    GetModuleFileNameW(nullptr, p, MAX_PATH);
    std::wstring path = p;
    path = path.substr(0, path.find_last_of(L'\\') + 1) + L"traveller\\" + names[kind];
    IWICBitmapDecoder* dec = nullptr;
    IWICBitmapFrameDecode* fr = nullptr;
    IWICFormatConverter* cv = nullptr;
    if (SUCCEEDED(g_wic->CreateDecoderFromFilename(path.c_str(), nullptr, GENERIC_READ, WICDecodeMetadataCacheOnDemand, &dec)) && SUCCEEDED(dec->GetFrame(0, &fr)) &&
        SUCCEEDED(g_wic->CreateFormatConverter(&cv)) &&
        SUCCEEDED(cv->Initialize(fr, GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone, nullptr, 0, WICBitmapPaletteTypeCustom)))
        rt->CreateBitmapFromWicBitmap(cv, &bmp[kind]);
    Rel(cv); Rel(fr); Rel(dec);
    return bmp[kind];
}

// A little figure that travels the length of the bar and back, drawn behind the icons. It is drawn facing +x in a box about 34 x 16 and then
// turned to the bar's direction. kind: 1 F1 car, 2 bike, 3 astronaut, 4 comet, 5 basketball, 6 cat, 7 UFO, 8 train, 9 rocket. m0..m1 is the stretch of the bar it may use.
static ULONGLONG g_charSwapT;  // a portal swap in progress: when it started, and the figure coming out
static int g_charSwapTo;
static void CharShuffle() {
    if (!g_s.barCharRandom || !g_s.barChar || g_charSwapT) return;
    int k = 1 + (int)(GetTickCount64() / 7 % 17);
    if (k >= g_s.barChar) k++;  // never the same one again
    g_charSwapTo = k;
    g_charSwapT = GetTickCount64();
}

static float CharFade(float gap) {  // how well the traveller shows, that many pixels from the clock: the time stays readable behind it
    const float k = std::clamp(gap / 36.f, 0.f, 1.f);
    return .08f + .92f * k * k * (3 - 2 * k);
}
static void DrawBarChar(ID2D1RenderTarget* rt, int kind, bool hz, float cx, float ox, float oy, float m0, float m1, float B, float clk, float clkLen) {
    const float swP = g_charSwapT ? (GetTickCount64() - g_charSwapT) / 800.f : 1.f;
    if (swP >= .5f && g_charSwapTo) { g_s.barChar = kind = g_charSwapTo; g_charSwapTo = 0; }  // the swap happens deep in the portal
    if (swP >= 1) g_charSwapT = 0;
    const float sc = std::clamp((B - 10.f) / 24.f, .55f, 1.4f), half = 24.f * sc, speed = (float)g_s.barCharSpeed;
    const float L = m1 - m0 - 2 * half;
    if (L < 24.f) return;
    LARGE_INTEGER qc, qf;  // a microsecond clock: GetTickCount64 steps in 15.6 ms jumps, which made the glide stutter
    QueryPerformanceCounter(&qc);
    QueryPerformanceFrequency(&qf);
    const double real = (double)qc.QuadPart / (double)qf.QuadPart;
    static double clock, last;  // the traveller's own time: it stands still while it naps and carries on from the same spot
    if (!g_charNap) clock += std::clamp(real - last, 0.0, .25);
    last = real;
    const float t = (float)fmod(clock, 100000.0), leg = L / speed, pause = 1.4f, cyc = 2 * (leg + pause), u = fmodf(t, cyc);
    float pos, dir = 1;
    if (u < leg) pos = u * speed;
    else if (u < leg + pause) pos = L;
    else if (u < 2 * leg + pause) { pos = L - (u - leg - pause) * speed; dir = -1; }
    else { pos = 0; dir = -1; }
    const bool moving = (u < leg) || (u >= leg + pause && u < 2 * leg + pause);
    const float travelled = t * speed;  // wheels turn with the ground
    const D2D1_MATRIX_3X2_F keep = D2D1::Matrix3x2F::Translation(ox, oy);
    const D2D1_POINT_2F at = hz ? D2D1::Point2F(m0 + half + pos, cx) : D2D1::Point2F(cx, m0 + half + pos);
    struct Fade { ID2D1RenderTarget* rt = nullptr; ~Fade() { if (rt) rt->PopLayer(); } } fade;
    const float mid = m0 + half + pos, op = clkLen > 0 ? CharFade(std::max(clk - mid - half, mid - half - clk - clkLen)) : 1.f;
    if (op < 1) {
        const float r = 48 * sc;
        rt->PushLayer(D2D1::LayerParameters(D2D1::RectF(at.x - r, at.y - r, at.x + r, at.y + r), nullptr, D2D1_ANTIALIAS_MODE_ALIASED, D2D1::IdentityMatrix(), op), nullptr);
        fade.rt = rt;
    }
    D2D1_MATRIX_3X2_F loc = D2D1::Matrix3x2F::Identity();  // the basketball bounces across the bar's thickness, squashes on landing and spins
    if (kind == 5) {
        const float ph = fmodf(t / .72f, 1.f), h = 4 * ph * (1 - ph), amp = std::max(1.5f, (B / 2 - 3.f) / sc - 8.5f);
        const float sq = h < .14f ? .72f + h / .14f * .28f : 1.f;  // flat for a moment as it lands
        loc = D2D1::Matrix3x2F::Scale(2.f - sq, sq) * D2D1::Matrix3x2F::Rotation(t * 300.f * dir) * D2D1::Matrix3x2F::Translation(0, amp * (1.f - 2.f * h) + (1.f - sq) * 8.5f);
    }
    const float hopP = g_charHop ? (GetTickCount64() - g_charHop) / 1200.f : 1.f;
    if (hopP < 1) {  // two hops across the bar's thickness
        const float ph = fmodf(hopP * 2, 1.f), amp = std::max(3.f, (B / 2 - 3.f) / sc - 6.f);
        loc = loc * D2D1::Matrix3x2F::Translation(0, -4 * ph * (1 - ph) * amp);
    } else g_charHop = 0;
    if (swP < 1) {  // into the portal: shrinking and spinning faster; then out of it the other way
        const float s = swP < .5f ? 1 - swP * 2 : swP * 2 - 1, e = s * s * (3 - 2 * s);
        loc = loc * D2D1::Matrix3x2F::Scale(std::max(e, .02f), std::max(e, .02f)) * D2D1::Matrix3x2F::Rotation((1 - e) * 540.f * (swP < .5f ? 1 : -1));
    }
    const D2D1_MATRIX_3X2_F outer = D2D1::Matrix3x2F::Scale(sc * dir, sc) * D2D1::Matrix3x2F::Rotation(hz ? 0.f : 90.f) * D2D1::Matrix3x2F::Translation(at.x, at.y) * keep;
    if (g_charNap || hopP < 1 || swP < 1) {  // drawn behind the figure, in the bar's own direction (not mirrored with the figure)
        ID2D1SolidColorBrush* br = nullptr;
        rt->CreateSolidColorBrush(g_s.text, &br);  // the text colour always reads on the bar (an accent island would hide accent sparkles)
        if (br) {
            const D2D1_MATRIX_3X2_F flat = D2D1::Matrix3x2F::Scale(sc, sc) * D2D1::Matrix3x2F::Rotation(hz ? 0.f : 90.f) * D2D1::Matrix3x2F::Translation(at.x, at.y) * keep;
            rt->SetTransform(flat);
            if (swP < 1) {  // the portal: a dark core in a ring, with a swirl turning inside it, opening and closing again
                const float op = sinf(3.14159f * swP), rx = 17 * op + 1, ry = 10 * op + 1;
                ID2D1SolidColorBrush* core = nullptr;
                rt->CreateSolidColorBrush(D2D1::ColorF(0, 0, 0, .55f * op), &core);
                if (core) { rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(0, 0), rx, ry), core); core->Release(); }
                br->SetOpacity(op);
                rt->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(0, 0), rx, ry), br, 1.6f);
                for (int i = 0; i < 3; i++) {  // three ever smaller ovals, each turned a little further: a spinning swirl
                    const float f = .75f - i * .2f;
                    br->SetOpacity(op * (.75f - i * .2f));
                    rt->SetTransform(D2D1::Matrix3x2F::Rotation((float)fmod(real * 500.0, 360.0) + i * 60.f) * flat);
                    rt->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(0, 0), rx * f, ry * f * .6f), br, 1.f);
                }
                rt->SetTransform(flat);
            } else if (g_charNap) {  // three z's drifting up and away, growing as they go
                for (int i = 0; i < 3; i++) {
                    const float ph = (float)fmod(real * .45 + i / 3.0, 1.0), s = 2.5f + ph * 3.5f, x = 10 + ph * 14, y = -4 - ph * 10;
                    br->SetOpacity(.85f * sinf(3.14159f * ph));
                    rt->DrawLine(D2D1::Point2F(x, y - s), D2D1::Point2F(x + s, y - s), br, 1.3f);
                    rt->DrawLine(D2D1::Point2F(x + s, y - s), D2D1::Point2F(x, y), br, 1.3f);
                    rt->DrawLine(D2D1::Point2F(x, y), D2D1::Point2F(x + s, y), br, 1.3f);
                }
            } else {  // sparkles that pop out around it and fade
                for (int i = 0; i < 5; i++) {
                    const float a = i * 1.2566f + .3f, r = 12 + hopP * 14, cx2 = cosf(a) * r * 1.4f, cy2 = sinf(a) * r * .55f, s = 3.f * (1 - hopP) + 1;
                    br->SetOpacity(1 - hopP);
                    rt->DrawLine(D2D1::Point2F(cx2 - s, cy2), D2D1::Point2F(cx2 + s, cy2), br, 1.4f);
                    rt->DrawLine(D2D1::Point2F(cx2, cy2 - s), D2D1::Point2F(cx2, cy2 + s), br, 1.4f);
                }
            }
            br->Release();
        }
    }
    rt->SetTransform(loc * outer);
    if (ID2D1Bitmap* sp = TravellerSprite(rt, kind)) {  // the pictures, in the folder next to the exe
        static const float hh[6] = {0, 15.f, 22.f, 30.f, 0, 17.f};
        const D2D1_SIZE_F sz = sp->GetSize();
        const float ph2 = hh[kind], pw = ph2 * sz.width / sz.height, sway = kind == 3 ? sinf(t * 2.2f) * 1.4f : 0.f;
        if (kind == 3) rt->SetTransform(D2D1::Matrix3x2F::Translation(0, sway) * outer);
        rt->DrawBitmap(sp, D2D1::RectF(-pw / 2, -ph2 / 2, pw / 2, ph2 / 2), .95f, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
        rt->SetTransform(keep);
        return;
    }
    // the body in the text colour, the details in the bar's own colour so they show on an accent island too
    ID2D1SolidColorBrush *bd = nullptr, *dt = nullptr, *cb = nullptr;
    rt->CreateSolidColorBrush(g_s.text, &bd);
    rt->CreateSolidColorBrush(g_s.bg, &dt);
    rt->CreateSolidColorBrush(D2D1::ColorF(1.f, 1.f, 1.f), &cb);
    if (bd && dt && cb) {
        bd->SetOpacity(.7f);
        dt->SetOpacity(.85f);
        auto P = [](float x, float y) { return D2D1::Point2F(x, y); };
        auto wheel = [&](float x, float y, float r) {  // a tyre with a spoke that turns
            rt->FillEllipse(D2D1::Ellipse(P(x, y), r, r), bd);
            rt->FillEllipse(D2D1::Ellipse(P(x, y), r * .45f, r * .45f), dt);
            const float a = moving ? travelled / (r * sc) : 0.f;
            rt->DrawLine(P(x - cosf(a) * r * .8f, y - sinf(a) * r * .8f), P(x + cosf(a) * r * .8f, y + sinf(a) * r * .8f), dt, 1.1f);
        };
        auto poly = [&](std::initializer_list<D2D1_POINT_2F> pts, ID2D1Brush* b) {
            ID2D1PathGeometry* pg = nullptr;
            ID2D1GeometrySink* sk = nullptr;
            if (FAILED(g_d2d->CreatePathGeometry(&pg)) || FAILED(pg->Open(&sk))) { Rel(pg); return; }
            bool first = true;
            for (auto& p : pts) { if (first) sk->BeginFigure(p, D2D1_FIGURE_BEGIN_FILLED); else sk->AddLine(p); first = false; }
            sk->EndFigure(D2D1_FIGURE_END_CLOSED);
            sk->Close(); sk->Release();
            rt->FillGeometry(pg, b);
            pg->Release();
        };
        const float PI2 = 6.2831853f;
        auto E = [&](float x, float y, float r) { return D2D1::Ellipse(P(x, y), r, r); };
        auto C = [&](float r, float g, float b, float o = 1.f) -> ID2D1Brush* { cb->SetColor(D2D1::ColorF(r, g, b)); cb->SetOpacity(o); return cb; };
        const float st = u < leg ? u : (u >= leg + pause && u < 2 * leg + pause) ? u - leg - pause : 99.f;  // seconds since pulling away
        auto puffs = [&](float x0, float y0, int n, float rate) {  // exhaust smoke drifting back while it moves
            if (!moving) return;
            for (int k = 0; k < n; k++) {
                const float a = fmodf(t * rate + (float)k / n, 1.f);
                rt->FillEllipse(E(x0 - a * 17.f, y0 - a * 3.f - sinf(a * 6.f + k) * .8f, .9f + a * 3.2f), C(.78f, .78f, .82f, (1.f - a) * .5f));
            }
        };
        auto burnout = [&](float x0, float y0) {  // a thick cloud of tyre smoke each time it pulls away
            if (st > 1.1f) return;
            const float k0 = 1.f - st / 1.1f;
            for (int k = 0; k < 8; k++) {
                const float a = fmodf(t * 2.4f + (float)k / 8.f, 1.f);
                rt->FillEllipse(E(x0 - 2.f - a * 22.f, y0 - a * 5.f - sinf(a * 5.f + k * 2.f) * 1.4f, 1.8f + a * 5.f), C(.85f, .85f, .88f, k0 * (1.f - a) * .6f));
            }
        };
        auto tyre = [&](float x, float y, float r) {  // a black tyre with a red soft-compound ring, a rim and spokes that turn
            rt->FillEllipse(E(x, y, r), C(.04f, .04f, .06f, .98f));
            rt->DrawEllipse(E(x, y, r * .8f), C(.92f, .15f, .2f, .9f), .9f);
            rt->FillEllipse(E(x, y, r * .55f), C(.74f, .76f, .82f));
            const float a = moving ? travelled / (r * sc) : 0.f;
            for (int k = 0; k < 3; k++) {
                const float an = a + k * 1.0471976f;
                rt->DrawLine(P(x - cosf(an) * r * .5f, y - sinf(an) * r * .5f), P(x + cosf(an) * r * .5f, y + sinf(an) * r * .5f), C(.14f, .15f, .2f), 1.2f);
            }
            rt->FillEllipse(E(x, y, r * .13f), C(.14f, .15f, .2f));
        };
        if (kind == 1) {  // F1 car, side view: a navy and blue body with red and yellow accents, halo, big wings, red-ringed tyres
            burnout(-13.f, 5.f);
            puffs(-19.f, -.5f, 5, 1.5f);
            rt->DrawLine(P(-14.6f, -5.4f), P(-14.6f, -.8f), C(.07f, .1f, .28f), 1.4f);                                             // rear wing pillar
            poly({P(-19.6f, -8.4f), P(-13.2f, -8.4f), P(-13.2f, -5.f), P(-15.4f, -1.2f), P(-18.4f, -1.2f)}, C(.16f, .3f, .72f));    // rear wing endplate
            rt->DrawLine(P(-19.6f, -7.2f), P(-13.2f, -7.2f), C(.07f, .1f, .28f), 1.2f);
            rt->DrawLine(P(-19.2f, -5.8f), P(-13.4f, -5.8f), C(.92f, .15f, .2f), 1.f);
            poly({P(-16.f, 3.2f), P(22.f, 3.6f), P(22.f, 4.8f), P(-16.f, 4.8f)}, C(.05f, .06f, .12f));                                // floor
            poly({P(23.f, 2.4f), P(15.f, .9f), P(9.f, -.2f), P(4.5f, -1.2f), P(1.5f, -3.4f), P(-4.f, -3.8f), P(-7.5f, -2.2f), P(-15.f, -.9f), P(-15.5f, 3.f), P(22.f, 3.4f)}, C(.16f, .3f, .72f));  // body
            poly({P(1.5f, -3.4f), P(-1.8f, -3.7f), P(-1.8f, -2.3f), P(1.f, -2.2f)}, C(.07f, .1f, .28f));                                // airbox
            rt->DrawLine(P(-9.f, .7f), P(8.f, 1.3f), C(.92f, .15f, .2f), 1.2f);                                                        // red sidepod stripe
            rt->DrawLine(P(1.f, -3.f), P(-8.f, -1.6f), C(1.f, .8f, .12f), .9f);                                                        // yellow engine cover line
            rt->FillEllipse(D2D1::Ellipse(P(5.f, -.8f), 3.f, 1.1f), C(.05f, .06f, .14f));                                              // cockpit
            rt->FillEllipse(E(4.6f, -2.f, 1.7f), C(1.f, .8f, .12f));                                                                   // helmet
            rt->FillEllipse(D2D1::Ellipse(P(5.5f, -2.f), .8f, .6f), C(.05f, .06f, .14f));
            rt->DrawLine(P(8.f, -.2f), P(6.4f, -3.3f), C(.9f, .92f, .96f), 1.f);                                                       // halo
            rt->DrawLine(P(6.4f, -3.3f), P(2.4f, -2.7f), C(.9f, .92f, .96f), 1.f);
            rt->DrawLine(P(-9.f, 1.4f), P(-4.5f, .5f), C(.7f, .72f, .78f), .7f);                                                       // wishbones
            rt->DrawLine(P(14.f, 2.f), P(10.f, .8f), C(.7f, .72f, .78f), .7f);
            tyre(-9.f, 1.4f, 4.3f);
            tyre(14.f, 2.f, 3.7f);
            rt->FillRectangle(D2D1::RectF(17.f, 4.2f, 25.f, 5.2f), C(.07f, .1f, .28f));                                                // front wing
            poly({P(25.4f, 2.4f), P(25.4f, 5.4f), P(17.f, 5.4f), P(18.6f, 4.3f)}, C(.92f, .15f, .2f));
            rt->FillEllipse(E(22.6f, 2.5f, .9f), C(1.f, .8f, .12f));                                                                   // nose tip
        } else if (kind == 2) {  // sportbike, side view: blue fairing, tucked rider in white leathers, spinning wheels, exhaust and tyre smoke
            burnout(-13.f, 5.4f);
            puffs(-15.f, -1.2f, 5, 1.5f);
            rt->DrawLine(P(-10.5f, 1.3f), P(-2.f, .4f), C(.1f, .12f, .2f), 1.3f);                                                      // swingarm
            rt->DrawLine(P(-1.f, 2.6f), P(-14.f, -.7f), C(.78f, .8f, .86f), 1.5f);                                                     // exhaust
            rt->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(-3.f, -.8f, 5.5f, 2.8f), 1.f, 1.f), C(.1f, .12f, .2f));              // engine
            poly({P(-14.f, -3.9f), P(-9.f, -4.5f), P(-3.f, -3.5f), P(-3.f, -1.8f), P(-10.f, -2.2f), P(-14.f, -2.4f)}, C(.16f, .3f, .72f));  // tail
            poly({P(12.8f, -1.4f), P(9.8f, -4.8f), P(4.8f, -5.f), P(-.5f, -4.3f), P(-3.4f, -4.3f), P(-3.4f, -2.2f), P(1.f, -.8f), P(7.f, 1.2f), P(10.4f, .6f)}, C(.16f, .3f, .72f));  // fairing and tank
            poly({P(9.8f, -4.8f), P(8.6f, -7.3f), P(6.3f, -5.1f)}, C(.62f, .82f, 1.f, .75f));                                          // screen
            rt->DrawLine(P(0.f, -3.4f), P(10.f, -3.1f), C(.92f, .15f, .2f), 1.1f);                                                     // red stripe
            rt->FillEllipse(D2D1::Ellipse(P(12.3f, -2.3f), .9f, 1.1f), C(1.f, .88f, .4f));                                              // headlight
            rt->DrawLine(P(7.6f, -3.6f), P(10.5f, 1.3f), C(.8f, .82f, .86f), 1.5f);                                                    // fork
            rt->DrawLine(P(-3.f, -4.6f), P(1.8f, -2.f), C(.07f, .1f, .28f), 2.6f);                                                     // thigh
            rt->DrawLine(P(1.8f, -2.f), P(-.2f, 1.9f), C(.07f, .1f, .28f), 2.1f);                                                      // shin
            rt->DrawLine(P(-3.f, -4.7f), P(3.8f, -7.6f), C(.93f, .94f, .97f), 3.3f);                                                   // back
            rt->DrawLine(P(3.8f, -7.2f), P(8.4f, -4.8f), C(.93f, .94f, .97f), 1.8f);                                                   // arm
            rt->FillEllipse(E(5.7f, -8.7f, 1.9f), C(.92f, .15f, .2f));                                                                 // helmet
            rt->FillEllipse(D2D1::Ellipse(P(6.6f, -8.8f), .9f, .7f), C(.05f, .06f, .14f));
            tyre(-10.5f, 1.3f, 4.7f);
            tyre(10.5f, 1.3f, 4.7f);
        } else if (kind == 3) {  // astronaut: floating, bobbing, arms and legs swinging slowly
            const float bob = sinf(t * 2.2f) * 1.6f, sw = sinf(t * 3.1f);
            rt->SetTransform(D2D1::Matrix3x2F::Translation(0, bob) * D2D1::Matrix3x2F::Scale(sc * dir * .85f, sc * .85f) * D2D1::Matrix3x2F::Rotation(hz ? 0.f : 90.f) *
                             D2D1::Matrix3x2F::Translation(at.x, at.y) * keep);
            rt->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(-7.f, -1.f, -3.f, 6.f), 1.5f, 1.5f), bd);  // backpack
            rt->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(-3.5f, -1.f, 3.5f, 7.f), 2.f, 2.f), bd);   // body
            rt->DrawLine(P(1, 1), P(5.5f + sw * 1.5f, 3.5f - sw * 1.5f), bd, 2.f);                              // arms
            rt->DrawLine(P(-1, 1), P(-4.f - sw * 1.5f, 4.f), bd, 2.f);
            rt->DrawLine(P(-1, 7), P(-3.f + sw * 2.f, 11.f), bd, 2.2f);                                         // legs
            rt->DrawLine(P(1.5f, 7), P(3.f - sw * 2.f, 11.f), bd, 2.2f);
            rt->FillEllipse(D2D1::Ellipse(P(0, -4.5f), 4.6f, 4.6f), bd);                                        // helmet
            rt->FillEllipse(D2D1::Ellipse(P(1.4f, -4.5f), 2.7f, 2.1f), dt);                                     // visor
        } else if (kind == 10) {  // dinosaur: a green T-rex trotting, tail up, legs swinging
            const float g = moving ? travelled * .4f : 0.f, bob = moving ? fabsf(sinf(g)) * 1.3f : sinf(t * 2.f) * .4f;
            rt->SetTransform(D2D1::Matrix3x2F::Translation(0, -bob) * loc * outer);
            for (int k = 0; k < 2; k++) {  // legs: the far one darker
                const float hx = k ? -1.5f : 2.5f, s = sinf(g + k * 3.14f) * 3.2f;
                ID2D1Brush* lc = k ? C(.2f, .55f, .3f) : C(.32f, .74f, .42f);
                rt->DrawLine(P(hx, 3.6f), P(hx + s, 8.f), lc, 2.6f);
                rt->DrawLine(P(hx + s, 8.f), P(hx + s + 2.4f, 8.3f), lc, 2.f);
            }
            poly({P(-7.f, -1.f), P(-18.f, -4.6f), P(-7.f, 3.4f)}, C(.32f, .74f, .42f));                           // tail
            rt->FillEllipse(D2D1::Ellipse(P(0, 0), 9.f, 5.2f), C(.32f, .74f, .42f));                                // body
            rt->FillEllipse(D2D1::Ellipse(P(1.f, 2.4f), 6.f, 2.4f), C(.62f, .88f, .55f));                           // belly
            poly({P(5.f, -3.f), P(9.f, -8.5f), P(12.f, -5.5f), P(7.f, .5f)}, C(.32f, .74f, .42f));                  // neck
            rt->FillEllipse(D2D1::Ellipse(P(12.8f, -7.6f), 5.2f, 3.3f), C(.32f, .74f, .42f));                       // head
            rt->DrawLine(P(10.5f, -6.2f), P(17.6f, -6.4f), C(.1f, .3f, .15f), .9f);                                 // mouth
            rt->FillEllipse(E(13.6f, -8.8f, .95f), C(.05f, .08f, .1f));                                             // eye
            rt->DrawLine(P(6.f, 0.f), P(8.8f, 2.2f), C(.2f, .55f, .3f), 1.5f);                                      // little arm
            for (int k = 0; k < 4; k++) poly({P(-5.f + k * 3.4f, -4.8f), P(-3.6f + k * 3.4f, -7.2f), P(-2.2f + k * 3.4f, -4.7f)}, C(.2f, .55f, .3f));  // back spikes
        } else if (kind == 11) {  // jet: a white airliner with a contrail and a flickering engine glow
            rt->SetTransform(D2D1::Matrix3x2F::Rotation(sinf(t * 1.3f) * 3.f) * loc * outer);
            for (int k = 0; k < 10; k++) {
                const float a = fmodf(t * 1.4f + k / 10.f, 1.f);
                rt->FillEllipse(E(-15.f - a * 30.f, .3f + sinf(a * 5.f + k) * .6f, .9f + a * 2.2f), C(.95f, .96f, 1.f, (1.f - a) * .6f));
            }
            poly({P(4.f, 1.2f), P(-6.f, 7.f), P(-9.5f, 7.f), P(-3.f, 1.2f)}, C(.66f, .7f, .8f));                    // wing
            poly({P(-9.f, -2.f), P(-15.f, -9.f), P(-12.f, -9.f), P(-5.f, -2.f)}, C(.9f, .92f, .96f));               // fin
            rt->FillEllipse(D2D1::Ellipse(P(0, 0), 14.f, 2.7f), C(.92f, .94f, .98f));                              // fuselage
            poly({P(12.f, -2.2f), P(19.f, .3f), P(12.f, 2.5f)}, C(.92f, .94f, .98f));                              // nose
            rt->DrawLine(P(-12.f, 1.f), P(12.f, 1.f), C(.92f, .15f, .2f), .8f);                                     // stripe
            rt->FillEllipse(D2D1::Ellipse(P(11.f, -1.2f), 2.f, .9f), C(.35f, .55f, .9f));                           // cockpit
            for (int k = 0; k < 6; k++) rt->FillEllipse(E(-7.f + k * 2.8f, -.7f, .55f), C(.3f, .38f, .55f));       // windows
            const float fl = 1.4f + .5f * sinf(t * 40.f);
            rt->FillEllipse(D2D1::Ellipse(P(-14.4f, .2f), fl, 1.3f), C(1.f, .6f, .15f, .9f));                       // engine glow
        } else if (kind == 12) {  // sailboat: rocks on a moving wave line, flag flapping
            const float roll = sinf(t * 2.1f) * 5.f, bobY = sinf(t * 1.7f) * .8f;
            rt->SetTransform(D2D1::Matrix3x2F::Rotation(roll, P(0, 6.f)) * D2D1::Matrix3x2F::Translation(0, bobY) * loc * outer);
            poly({P(-11.f, 2.f), P(11.f, 2.f), P(7.6f, 6.4f), P(-7.6f, 6.4f)}, C(.85f, .25f, .25f));                // hull
            rt->DrawLine(P(-10.2f, 3.3f), P(10.2f, 3.3f), C(.95f, .95f, .98f), .9f);
            poly({P(.8f, -11.f), P(.8f, .8f), P(9.5f, .8f)}, C(.96f, .96f, .99f, .96f));                            // main sail
            poly({P(-.8f, -9.f), P(-.8f, .8f), P(-8.f, .8f)}, C(.82f, .9f, 1.f, .96f));                             // jib
            rt->DrawLine(P(0, 2.f), P(0, -11.6f), C(.9f, .9f, .94f), 1.1f);                                         // mast
            poly({P(0, -11.6f), P(3.f + sinf(t * 10.f) * .6f, -10.7f), P(0, -9.9f)}, C(.92f, .15f, .2f));          // flag
            rt->SetTransform(loc * outer);
            ID2D1PathGeometry* wg = nullptr;
            ID2D1GeometrySink* wk = nullptr;
            if (SUCCEEDED(g_d2d->CreatePathGeometry(&wg)) && SUCCEEDED(wg->Open(&wk))) {
                wk->BeginFigure(P(-16.f, 6.6f), D2D1_FIGURE_BEGIN_HOLLOW);
                for (float x = -14.f; x <= 16.f; x += 2.f) wk->AddLine(P(x, 6.6f + sinf((x + t * 30.f) * .35f) * 1.2f));
                wk->EndFigure(D2D1_FIGURE_END_OPEN);
                wk->Close();
                rt->DrawGeometry(wg, C(.5f, .75f, 1.f, .8f), 1.4f);
            }
            if (wk) wk->Release();
            if (wg) wg->Release();
        } else if (kind == 13) {  // skateboarder: rolls along and every couple of seconds pops an ollie with a kickflip
            const float p = fmodf(t / 1.8f, 1.f), air = p < .5f ? p / .5f : -1.f, h = air >= 0 ? sinf(air * 3.14159f) * 5.f : 0.f;
            const float fc = air >= 0 ? cosf(air * PI2) : 1.f;
            rt->SetTransform(D2D1::Matrix3x2F::Translation(0, -h) * loc * outer);
            const D2D1_MATRIX_3X2_F bm = D2D1::Matrix3x2F::Scale(1.f, fc, P(0, 6.4f)) * D2D1::Matrix3x2F::Translation(0, -h) * loc * outer;
            rt->SetTransform(bm);
            rt->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(-9.f, 5.6f, 9.f, 7.2f), .8f, .8f), C(.92f, .15f, .2f));       // deck
            rt->DrawLine(P(-9.f, 6.2f), P(-11.f, 4.8f), C(.92f, .15f, .2f), 1.5f);                                                // kicked nose and tail
            rt->DrawLine(P(9.f, 6.2f), P(11.f, 4.8f), C(.92f, .15f, .2f), 1.5f);
            rt->SetTransform(D2D1::Matrix3x2F::Translation(0, -h) * loc * outer);
            wheel(-5.5f, 8.2f, 1.6f);
            wheel(5.5f, 8.2f, 1.6f);
            const float arm = sinf(t * 3.f) * 1.2f;
            rt->DrawLine(P(0, -1.2f), P(-1.6f, 2.6f), C(.07f, .1f, .28f), 2.3f);                                                   // legs
            rt->DrawLine(P(-1.6f, 2.6f), P(-3.2f, 5.2f), C(.07f, .1f, .28f), 2.1f);
            rt->DrawLine(P(0, -1.2f), P(2.2f, 2.8f), C(.07f, .1f, .28f), 2.3f);
            rt->DrawLine(P(2.2f, 2.8f), P(3.4f, 5.2f), C(.07f, .1f, .28f), 2.1f);
            rt->DrawLine(P(0, -1.2f), P(.8f, -8.f), C(.3f, .7f, 1.f), 3.4f);                                                       // body
            rt->DrawLine(P(.8f, -7.2f), P(-4.f + arm, -3.8f), C(.3f, .7f, 1.f), 1.7f);                                             // arms
            rt->DrawLine(P(.8f, -7.2f), P(5.2f - arm, -4.2f), C(.3f, .7f, 1.f), 1.7f);
            rt->FillEllipse(E(1.f, -10.9f, 2.2f), C(.96f, .8f, .65f));                                                             // head
            poly({P(-1.2f, -11.4f), P(1.2f, -13.6f), P(4.f, -11.f)}, C(.92f, .15f, .2f));                                          // cap
        } else if (kind == 14) {  // turtle: a green shell, a nodding head and little paddling legs
            const float g = moving ? travelled * .25f : 0.f;
            rt->SetTransform(D2D1::Matrix3x2F::Translation(0, moving ? sinf(g * 2.f) * .5f : 0.f) * loc * outer);
            for (int k = 0; k < 2; k++) rt->FillEllipse(D2D1::Ellipse(P((k ? -5.f : 4.f) + sinf(g + k * 3.14f) * 1.6f, 5.f), 2.2f, 1.8f), C(.45f, .7f, .3f));
            poly({P(-9.f, 3.4f), P(-12.5f, 4.8f), P(-8.5f, 4.9f)}, C(.45f, .7f, .3f));                    // tail
            rt->FillEllipse(D2D1::Ellipse(P(12.2f + sinf(g) * .6f, -.8f), 3.2f, 2.5f), C(.55f, .8f, .35f));  // head
            rt->FillEllipse(E(13.4f + sinf(g) * .6f, -1.5f, .7f), C(.05f, .08f, .1f));                     // eye
            rt->FillEllipse(D2D1::Ellipse(P(0, 0), 9.5f, 6.6f), C(.2f, .5f, .3f));                          // shell
            rt->DrawEllipse(D2D1::Ellipse(P(0, -.4f), 5.6f, 3.6f), C(.35f, .7f, .42f), 1.f);
            for (int k = -1; k <= 1; k++) rt->DrawLine(P(k * 3.6f, -3.6f), P(k * 3.4f, 3.2f), C(.35f, .7f, .42f), .9f);
            rt->FillRectangle(D2D1::RectF(-8.4f, 4.f, 8.4f, 5.4f), C(.85f, .8f, .5f));                      // belly
        } else if (kind == 15) {  // helicopter: red, hovering, the rotor a blur
            rt->SetTransform(D2D1::Matrix3x2F::Translation(0, sinf(t * 3.f) * 1.2f) * loc * outer);
            const float rl = 3.f + 11.f * fabsf(cosf(t * 41.f)), tl = 1.2f + 2.6f * fabsf(cosf(t * 53.f));
            poly({P(-5.f, -2.f), P(-16.f, -4.f), P(-16.f, -1.8f), P(-5.f, 2.f)}, C(.9f, .25f, .25f));       // tail boom
            rt->FillEllipse(D2D1::Ellipse(P(0, 0), 8.f, 5.4f), C(.9f, .25f, .25f));                           // body
            rt->FillEllipse(D2D1::Ellipse(P(3.4f, -1.2f), 3.6f, 2.6f), C(.7f, .88f, 1.f, .95f));             // window
            rt->DrawLine(P(-16.f, -2.9f - tl), P(-16.f, -2.9f + tl), C(.85f, .85f, .9f, .85f), 1.3f);          // tail rotor
            rt->DrawLine(P(0, -5.f), P(0, -7.6f), dt, 1.3f);
            rt->DrawLine(P(-rl, -7.8f), P(rl, -7.8f), C(.85f, .86f, .92f, .85f), 1.5f);                      // main rotor
            rt->DrawLine(P(-5.5f, 7.f), P(6.5f, 7.f), dt, 1.3f);                                              // skid
            rt->DrawLine(P(-2.f, 4.8f), P(-2.6f, 7.f), dt, 1.1f);
            rt->DrawLine(P(3.f, 4.8f), P(3.6f, 7.f), dt, 1.1f);
        } else if (kind == 16) {  // bee: striped, buzzing in a little zigzag, wings a blur
            rt->SetTransform(D2D1::Matrix3x2F::Translation(0, sinf(t * 4.f) * 2.f) * loc * outer);
            const float wh = 1.2f + 2.8f * fabsf(cosf(t * 47.f));
            rt->FillEllipse(D2D1::Ellipse(P(-1.f, -5.f), 4.4f, wh), C(.9f, .95f, 1.f, .7f));                  // wings
            rt->FillEllipse(D2D1::Ellipse(P(1.5f, -5.4f), 3.6f, wh * .8f), C(.9f, .95f, 1.f, .55f));
            poly({P(-6.8f, -.9f), P(-10.2f, 0.f), P(-6.8f, .9f)}, C(.12f, .1f, .08f));                       // sting
            rt->FillEllipse(D2D1::Ellipse(P(0, 0), 7.f, 4.6f), C(1.f, .8f, .15f));                           // body
            rt->DrawLine(P(-2.3f, -4.2f), P(-2.3f, 4.2f), C(.12f, .1f, .08f), 1.8f);
            rt->DrawLine(P(2.2f, -3.9f), P(2.2f, 3.9f), C(.12f, .1f, .08f), 1.8f);
            rt->FillEllipse(E(7.2f, -.3f, 2.7f), C(.15f, .12f, .1f));                                         // head
            rt->FillEllipse(E(8.3f, -1.1f, .75f), C(1.f, 1.f, 1.f));                                          // eye
            rt->DrawLine(P(8.2f, -2.5f), P(10.4f, -5.2f), C(.12f, .1f, .08f), .9f);                           // antenna
        } else if (kind == 17) {  // hot-air balloon: drifting, swaying under its envelope
            rt->SetTransform(D2D1::Matrix3x2F::Rotation(sinf(t * 1.6f) * 5.f, P(0, 7.f)) * D2D1::Matrix3x2F::Translation(0, sinf(t * 2.f) * 1.2f) * loc * outer);
            rt->DrawLine(P(-3.6f, 3.6f), P(-2.2f, 7.2f), bd, 1.f);
            rt->DrawLine(P(3.6f, 3.6f), P(2.2f, 7.2f), bd, 1.f);
            rt->FillEllipse(D2D1::Ellipse(P(0, -3.f), 7.f, 7.8f), C(.95f, .3f, .35f));                       // envelope
            rt->FillEllipse(D2D1::Ellipse(P(0, -3.f), 3.f, 7.8f), C(1.f, .85f, .3f));
            rt->FillEllipse(D2D1::Ellipse(P(0, -3.f), 1.1f, 7.8f), C(.95f, .3f, .35f));
            rt->FillRectangle(D2D1::RectF(-2.8f, 7.2f, 2.8f, 10.f), C(.62f, .42f, .22f));                    // basket
            rt->FillEllipse(D2D1::Ellipse(P(0, 5.4f), .9f, 1.3f + .5f * sinf(t * 30.f)), C(1.f, .8f, .3f)); // burner flame
        } else if (kind == 18) {  // ghost: a floaty white sheet with a wavy hem and dark eyes
            rt->SetTransform(D2D1::Matrix3x2F::Translation(0, sinf(t * 3.f) * 1.3f) * loc * outer);
            rt->FillEllipse(D2D1::Ellipse(P(0, -1.f), 7.9f, 6.9f), C(.25f, .3f, .5f, .55f));  // a soft rim so it also shows on a light bar
            rt->FillRectangle(D2D1::RectF(-7.9f, -1.f, 7.9f, 5.2f), C(.25f, .3f, .5f, .55f));
            for (int k = 0; k < 3; k++) rt->FillEllipse(E(-4.67f + k * 4.67f, 5.2f + sinf(t * 6.f + k * 2.f) * .6f, 3.1f), C(.25f, .3f, .5f, .55f));
            ID2D1Brush* gw = C(.93f, .95f, 1.f, .98f);
            rt->FillEllipse(D2D1::Ellipse(P(0, -1.f), 7.f, 6.f), gw);
            rt->FillRectangle(D2D1::RectF(-7.f, -1.f, 7.f, 5.2f), gw);
            for (int k = 0; k < 3; k++) rt->FillEllipse(E(-4.67f + k * 4.67f, 5.2f + sinf(t * 6.f + k * 2.f) * .6f, 2.35f), gw);
            rt->FillEllipse(D2D1::Ellipse(P(1.2f, -2.2f), 1.1f, 1.6f), C(.1f, .1f, .2f));
            rt->FillEllipse(D2D1::Ellipse(P(4.8f, -2.2f), 1.1f, 1.6f), C(.1f, .1f, .2f));
            rt->FillEllipse(D2D1::Ellipse(P(3.f, 1.6f), 1.1f, 1.f), C(.1f, .1f, .2f));
        } else if (kind == 6) {  // cat: a walking side view, tail swaying, legs swinging while it moves
            const float g = moving ? travelled * .45f : 0.f, sway = sinf(t * 3.f) * 2.f;
            rt->DrawLine(P(-9, -1), P(-12.f + sway * .3f, -6.f + sway), bd, 1.8f);                      // tail
            for (int k = 0; k < 4; k++) {                                                                  // legs: two pairs, out of step
                const float x = k < 2 ? -6.f + k * 2.f : 5.f + (k - 2) * 2.f, s = sinf(g + (k % 2) * 3.14f) * 2.4f;
                rt->DrawLine(P(x, 2.f), P(x + s, 7.5f), bd, 1.7f);
            }
            rt->FillEllipse(D2D1::Ellipse(P(0, 0), 10.f, 4.8f), bd);                                       // body
            rt->FillEllipse(D2D1::Ellipse(P(10.5f, -2.5f), 4.f, 3.8f), bd);                                // head
            poly({P(8.2f, -5.f), P(9.2f, -9.f), P(11.2f, -5.8f)}, bd);                                     // ears
            poly({P(11.f, -5.8f), P(13.2f, -9.f), P(13.8f, -4.8f)}, bd);
            rt->FillEllipse(D2D1::Ellipse(P(12.2f, -3.2f), .9f, 1.1f), dt);                                // eye
        } else if (kind == 7) {  // UFO: a bobbing saucer with blinking lights and now and then a beam
            const float bob = sinf(t * 3.f) * 1.6f;
            ID2D1SolidColorBrush* gl = nullptr;
            rt->CreateSolidColorBrush(D2D1::ColorF(1.f, .93f, .45f), &gl);
            if (gl && sinf(t * .8f) > .55f) {
                gl->SetOpacity(.3f);
                poly({P(-4.f, 3.f + bob), P(4.f, 3.f + bob), P(10.f, 17.f), P(-10.f, 17.f)}, gl);
            }
            rt->FillEllipse(D2D1::Ellipse(P(0, -2.f + bob), 6.f, 5.2f), dt);                               // dome
            rt->DrawEllipse(D2D1::Ellipse(P(0, -2.f + bob), 6.f, 5.2f), bd, 1.2f);
            rt->FillEllipse(D2D1::Ellipse(P(0, bob), 13.f, 3.8f), bd);                                     // saucer
            for (int k = -1; k <= 1; k++) {
                const bool on = ((int)(t * 4.f) + k + 1) % 3 == 0;
                if (gl) { gl->SetOpacity(on ? 1.f : .25f); rt->FillEllipse(D2D1::Ellipse(P(k * 6.5f, .3f + bob), 1.3f, 1.3f), gl); }
            }
            Rel(gl);
        } else if (kind == 8) {  // train: an engine with a smoking chimney and two carriages, wheels turning
            rt->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(-21.f, -4.f, -11.f, 4.5f), 1.2f, 1.2f), bd);  // carriages
            rt->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(-9.f, -4.f, 1.f, 4.5f), 1.2f, 1.2f), bd);
            for (float x : {-18.f, -14.f, -6.f, -2.f}) rt->FillRectangle(D2D1::RectF(x - 1.1f, -2.6f, x + 1.1f, -.6f), dt);  // windows
            rt->FillRectangle(D2D1::RectF(1.f, 1.f, 3.f, 2.f), bd);                                                          // couplings
            rt->FillRectangle(D2D1::RectF(-11.f, 1.f, -9.f, 2.f), bd);
            rt->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(3.f, -2.5f, 17.f, 4.5f), 1.2f, 1.2f), bd);                // boiler
            rt->FillRectangle(D2D1::RectF(3.f, -6.f, 8.f, -2.5f), bd);                                                       // cab
            rt->FillRectangle(D2D1::RectF(4.5f, -4.8f, 6.5f, -3.4f), dt);
            rt->FillRectangle(D2D1::RectF(12.f, -7.f, 14.5f, -2.5f), bd);                                                    // chimney
            for (int k = 0; k < 3; k++) {                                                                                    // smoke puffs
                const float a = fmodf(t * 1.2f + k / 3.f, 1.f);
                bd->SetOpacity(.5f * (1.f - a));
                rt->FillEllipse(D2D1::Ellipse(P(13.f - a * 9.f, -8.f - a * 7.f), 1.6f + a * 2.2f, 1.6f + a * 2.2f), bd);
            }
            bd->SetOpacity(.7f);
            for (float x : {-18.f, -14.f, -6.f, -2.f, 6.f, 14.f}) wheel(x, 5.f, 2.2f);
        } else if (kind == 9) {  // rocket: flying sideways with a flickering flame
            const float fl = 5.f + 3.f * sinf(t * 38.f) + 2.f * sinf(t * 23.f);
            ID2D1SolidColorBrush* og = nullptr;
            rt->CreateSolidColorBrush(D2D1::ColorF(1.f, .55f, .1f), &og);
            if (og) {
                poly({P(-9.f, -2.4f), P(-9.f - fl, 0.f), P(-9.f, 2.4f)}, og);
                og->SetColor(D2D1::ColorF(1.f, .93f, .55f));
                poly({P(-9.f, -1.2f), P(-9.f - fl * .55f, 0.f), P(-9.f, 1.2f)}, og);
                og->Release();
            }
            poly({P(-9.f, -3.6f), P(-13.f, -8.f), P(-5.f, -3.6f)}, bd);                                     // fins
            poly({P(-9.f, 3.6f), P(-13.f, 8.f), P(-5.f, 3.6f)}, bd);
            rt->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(-10.f, -3.8f, 7.f, 3.8f), 2.f, 2.f), bd);  // body
            poly({P(6.f, -3.8f), P(15.f, 0.f), P(6.f, 3.8f)}, bd);                                          // nose
            rt->FillEllipse(D2D1::Ellipse(P(1.f, 0), 2.3f, 2.3f), dt);                                      // window
        } else if (kind == 5) {  // basketball: an orange ball with its seams
            ID2D1SolidColorBrush* og = nullptr;
            rt->CreateSolidColorBrush(D2D1::ColorF(0xE8741E), &og);
            if (og) {
                rt->FillEllipse(D2D1::Ellipse(P(0, 0), 6.5f, 6.5f), og);
                rt->DrawLine(P(-6.5f, 0), P(6.5f, 0), dt, 1.f);
                rt->DrawLine(P(0, -6.5f), P(0, 6.5f), dt, 1.f);
                rt->DrawEllipse(D2D1::Ellipse(P(-6.5f, 0), 4.f, 6.f), dt, 1.f);
                rt->DrawEllipse(D2D1::Ellipse(P(6.5f, 0), 4.f, 6.f), dt, 1.f);
                og->Release();
            }
        } else {  // comet: a bright head with a tail of fading dots
            for (int i = 6; i >= 1; i--) {
                bd->SetOpacity(.5f * (1.f - i / 7.f));
                rt->FillEllipse(D2D1::Ellipse(P(-i * 3.2f, 0), 3.f - i * .35f, 3.f - i * .35f), bd);
            }
            bd->SetOpacity(.85f);
            rt->FillEllipse(D2D1::Ellipse(P(0, 0), 3.4f, 3.4f), bd);
        }
    }
    Rel(bd);
    Rel(dt);
    Rel(cb);
    rt->SetTransform(keep);
}

// Frame thickness 0 means no frame at all: the three frame strips (and their rounded corners) are not shown and reserve nothing.
// Before, 0 was raised to 1 px, so a hairline frame and its corners stayed on screen.
static bool StripOn(const Strip& s) { return s.side == g_s.barSide || g_s.frameWidth > 0; }

// ---------------------------------------------------------------- Windows desktops, as dots on the bar
// Explorer keeps the list and the current one in the registry; there is no public call to switch, so the dots press Win+Ctrl+arrow.
// shortcut: the bar shows at most 12 dots; the others are still reached with the wheel over the dots.
static const PCWSTR kDeskKey = L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\VirtualDesktops";
static int g_deskN = 1, g_deskCur;
static ULONGLONG g_deskHold;  // while our own switch is under way the desktops passed on the way are not shown
static volatile LONG g_deskBusy;

static int DeskParse(const std::vector<GUID>& ids, const GUID* cur) {  // the current one's place; the first when it is not known (never switched yet)
    for (size_t i = 0; cur && i < ids.size(); i++) if (IsEqualGUID(ids[i], *cur)) return (int)i;
    return 0;
}
static void DeskRead() {
    if (GetTickCount64() < g_deskHold) return;
    std::vector<GUID> ids(64);
    DWORD n = (DWORD)(ids.size() * sizeof(GUID)), m = sizeof(GUID);
    if (RegGetValueW(HKEY_CURRENT_USER, kDeskKey, L"VirtualDesktopIDs", RRF_RT_REG_BINARY, nullptr, ids.data(), &n) != ERROR_SUCCESS) n = 0;
    ids.resize(n / sizeof(GUID));
    GUID cur;
    const bool has = RegGetValueW(HKEY_CURRENT_USER, kDeskKey, L"CurrentVirtualDesktop", RRF_RT_REG_BINARY, nullptr, &cur, &m) == ERROR_SUCCESS && m == sizeof(GUID);
    g_deskN = std::max(1, (int)ids.size());
    g_deskCur = DeskParse(ids, has ? &cur : nullptr);
}
static DWORD WINAPI DeskWatch(void*) {  // tells the bar at once when the desktop changes, however it was changed
    HKEY k;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, kDeskKey, 0, KEY_NOTIFY, &k) != ERROR_SUCCESS) return 0;  // the half-second refresh still sees it
    while (RegNotifyChangeKeyValue(k, FALSE, REG_NOTIFY_CHANGE_LAST_SET, nullptr, FALSE) == ERROR_SUCCESS)
        PostMessageW(g_strips[0].hwnd, WM_APP + 9, 0, 0);
    RegCloseKey(k);
    return 0;
}
static void SendChord(std::initializer_list<WORD> keys);
static DWORD WINAPI DeskThread(void* p) {
    const int by = (int)(INT_PTR)p;
    for (int i = 0; i < abs(by); i++) SendChord({VK_LWIN, VK_CONTROL, (WORD)(by < 0 ? VK_LEFT : VK_RIGHT)});
    InterlockedExchange(&g_deskBusy, 0);
    return 0;
}
static void DeskGo(int to) {
    to = std::clamp(to, 0, g_deskN - 1);
    if (to == g_deskCur || InterlockedExchange(&g_deskBusy, 1)) return;
    HANDLE t = CreateThread(nullptr, 0, DeskThread, (void*)(INT_PTR)(to - g_deskCur), 0, nullptr);
    if (!t) { InterlockedExchange(&g_deskBusy, 0); return; }
    CloseHandle(t);
    g_deskHold = GetTickCount64() + 300 + 100 * abs(to - g_deskCur);
    g_deskCur = to;
}

// ---- the Hyprland look's gauges
static void DrawRing(ID2D1RenderTarget* rt, D2D1_POINT_2F c, float r, float w, float f, D2D1_COLOR_F col) {  // a gauge that fills clockwise from the top
    ID2D1SolidColorBrush* b = nullptr;
    rt->CreateSolidColorBrush(col, &b);
    if (!b) return;
    b->SetOpacity(0.25f);
    rt->DrawEllipse(D2D1::Ellipse(c, r, r), b, w);
    b->SetOpacity(1);
    ID2D1PathGeometry* g = nullptr;
    ID2D1GeometrySink* sk = nullptr;
    if (f >= 0.995f) rt->DrawEllipse(D2D1::Ellipse(c, r, r), b, w);
    else if (f > 0.01f && SUCCEEDED(g_d2d->CreatePathGeometry(&g)) && SUCCEEDED(g->Open(&sk))) {
        const float a = 6.2831853f * f;
        sk->BeginFigure(D2D1::Point2F(c.x, c.y - r), D2D1_FIGURE_BEGIN_HOLLOW);
        sk->AddArc(D2D1::ArcSegment(D2D1::Point2F(c.x + r * sinf(a), c.y - r * cosf(a)), D2D1::SizeF(r, r), 0, D2D1_SWEEP_DIRECTION_CLOCKWISE,
                                    f > .5f ? D2D1_ARC_SIZE_LARGE : D2D1_ARC_SIZE_SMALL));
        sk->EndFigure(D2D1_FIGURE_END_OPEN);
        sk->Close();
        rt->DrawGeometry(g, b, w);
    }
    Rel(sk); Rel(g); Rel(b);
}
static void PowerMenu(HWND owner) {
    HMENU m = CreatePopupMenu();
    AppendMenuW(m, MF_STRING, 1, L"Lock");
    AppendMenuW(m, MF_STRING, 2, L"Sign out");
    AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(m, MF_STRING, 3, L"Restart");
    AppendMenuW(m, MF_STRING, 4, L"Shut down");
    POINT p;
    GetCursorPos(&p);
    SetForegroundWindow(owner);
    const int c = TrackPopupMenu(m, TPM_RETURNCMD | TPM_RIGHTBUTTON, p.x, p.y, 0, owner, nullptr);
    DestroyMenu(m);
    if (c == 1) LockWorkStation();
    else if (c) ShellExecuteW(nullptr, L"open", L"shutdown.exe", c == 2 ? L"/l" : c == 3 ? L"/r /t 0" : L"/s /t 0", nullptr, SW_HIDE);  // not forced: a program with unsaved work can still stop it
}

static std::wstring g_gapKey;  // the app whose name gap is open

static bool InOrder(Kind k) { return std::find(g_btnOrder.begin(), g_btnOrder.end(), k) != g_btnOrder.end(); }  // a name left out of the order hides the button
static bool QsFolds(Kind k) {  // the buttons a squeezed side bar keeps in its flyout
    return k == K_LAUNCH || k == K_WALL || k == K_GAME || k == K_WEATHER || k == K_MEDNEXT || k == K_MEDIA || k == K_MEDPREV || k == K_DND || k == K_CAF || k == K_MIC ||
           k == K_VOL || k == K_BRI || k == K_BT || k == K_WIFI || k == K_BAT || (k == K_POMO && g_phase == PH_IDLE);
}
static void DrawStrip(Strip& st) {
    if (!StripOn(st)) return;
    const bool mini = st.mon != nullptr;  // another screen: only the dots, its apps and the clock
    struct Own { bool isl = g_s.islands, hy = g_s.hypr, work = g_s.showWork, clock = g_s.showClock; ~Own() { g_s.islands = isl; g_s.hypr = hy; g_s.showWork = work; g_s.showClock = clock; } } own;
    if (mini) {  // drawn with its own choices
        if (g_s.otherStyle) { g_s.islands = g_s.otherStyle == 2; g_s.hypr = g_s.otherStyle == 3; }
        g_s.showWork = g_s.otherDots;
        g_s.showClock = g_s.otherClock;
    }
    // islands filled with the accent: the bar's text and icons draw in dark or white, whichever reads on it
    const bool onAcc = g_s.islands && g_s.islandAccent && st.edge == 0;
    const bool ink = g_s.hypr && st.edge == 0;  // Hyprland: every item takes its colours from the picture behind it
    struct Keep { D2D1_COLOR_F t, a; bool on; ~Keep() { if (on) { g_s.text = t; g_s.accent = a; } g_inkOn = false; } } keep{g_s.text, g_s.accent, onAcc || ink};
    if (onAcc) {
        float lum = .2126f * g_s.accent.r + .7152f * g_s.accent.g + .0722f * g_s.accent.b;
        g_s.text = lum > .5f ? D2D1::ColorF(.07f, .07f, .1f) : D2D1::ColorF(1, 1, 1);
        g_s.accent = keep.a;
    }
    const D2D1_COLOR_F islandFill = keep.a;
    ID2D1DCRenderTarget* rt = st.rt;
    int W = st.rc.right - st.rc.left, H = st.rc.bottom - st.rc.top;
    RECT r{0, 0, W, H};
    rt->BindDC(st.mdc, &r);
    rt->BeginDraw();
    rt->Clear(D2D1::ColorF(0, 0));
    ID2D1SolidColorBrush *bg = nullptr, *tx = nullptr, *ac = nullptr;
    rt->CreateSolidColorBrush(g_s.bg, &bg);
    if (bg) bg->SetOpacity(g_s.barOpacity / 100.f);
    rt->CreateSolidColorBrush(g_s.text, &tx);
    rt->CreateSolidColorBrush(onAcc ? g_s.text : g_s.accent, &ac);  // the accent on an island of the same accent would be invisible

    const float B = (float)g_s.barWidth, F = (float)g_s.frameWidth, R = (float)g_s.cornerRadius;
    const int side = st.side;  // the screen edge this window sits on: 0 left, 1 top, 2 right, 3 bottom
    const bool bar = st.edge == 0, hz = bar && (side == 1 || side == 3);
    const bool flt = Floats();  // the frame goes on under the bar, and the islands sit between it and the windows
    float th[4] = {F, F, F, F};  // thickness of each edge
    if (!flt) th[g_s.barSide] = B;
    // where the bar's content starts in its window: a right-hand bar has the corner area first, floating islands the frame and a gap
    const float ox = !bar ? 0 : (side == 2 ? R : 0) + (!flt || hz ? 0 : side == 0 ? F + kFloatGap : kFloatGap);
    const float oy = !bar || !flt || !hz ? 0 : side == 1 ? F + kFloatGap : kFloatGap;
    // The left and right windows carry the rounded inner corners; the top and bottom ones are plain
    ID2D1Brush* glass = GlassBrush(st, rt, g_s.barOpacity / 100.f);
    auto paintBar = [&](ID2D1Brush* fb) {
        if (g_s.islands && bar && !flt) return;  // islands: the capsules are painted behind the blocks instead
        if (side == 1 || side == 3) {
            rt->FillRectangle(side == 1 ? D2D1::RectF(0, 0, (float)W, th[1]) : D2D1::RectF(0, H - th[3], (float)W, (float)H), fb);
        } else if (side == 2) {
            rt->FillRectangle(D2D1::RectF(W - th[2], 0, (float)W, (float)H), fb);
            FillCorner(rt, fb, W - th[2] - R, th[1] + R, R, 1, -1, true);
            FillCorner(rt, fb, W - th[2] - R, H - th[3] - R, R, 1, 1, false);
        } else {
            rt->FillRectangle(D2D1::RectF(0, 0, th[0], (float)H), fb);
            FillCorner(rt, fb, th[0] + R, th[1] + R, R, -1, -1, false);
            FillCorner(rt, fb, th[0] + R, H - th[3] - R, R, -1, 1, true);
        }
    };
    if (glass) {  // the glass picture; while the wallpaper changes the leaving picture is painted first and the new one fades in over it
        if (ID2D1Brush* old = GlassPrev(rt)) paintBar(old);
        paintBar(glass);
    } else paintBar(bg);  // the flat colour
    if (glass && g_s.glassEdge > 0 && !(g_s.islands && bar && !flt)) {  // a bright line along the inner edge; liquid glass adds a soft inner glow
        ID2D1SolidColorBrush* wb = nullptr;
        rt->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 0.55f * g_s.glassEdge / 100.f), &wb);
        if (wb) {
            const bool vert = side == 0 || side == 2;
            const float p = side == 0 ? th[0] - 0.6f : side == 2 ? W - th[2] + 0.6f : side == 1 ? th[1] - 0.6f : H - th[3] + 0.6f;
            const float inward = side == 0 || side == 1 ? -2.5f : 2.5f;
            const float a0 = vert ? th[1] + R : th[0] + R, a1 = vert ? H - th[3] - R : W - th[2] - R;
            auto seg = [&](float off, float wd) {
                rt->DrawLine(vert ? D2D1::Point2F(p + off, a0) : D2D1::Point2F(a0, p + off),
                             vert ? D2D1::Point2F(p + off, a1) : D2D1::Point2F(a1, p + off), wb, wd);
            };
            seg(0, 1.2f);
            if (g_s.glassFx == 3) { wb->SetOpacity(0.35f); seg(inward, 3); }
            wb->Release();
        }
    }
    if (g_s.visF && (!bar || flt) && g_visBass > 0.01f) {  // the inner edge of the frame glows and swells with the bass
        ID2D1SolidColorBrush* gb = nullptr;
        rt->CreateSolidColorBrush(Bright(g_s.accent), &gb);
        if (gb) {
            const bool vert = side == 0 || side == 2;
            const float b = std::min(g_visBass * 1.4f, 1.f);
            const float p = side == 0 ? th[0] - 0.6f : side == 2 ? W - th[2] + 0.6f : side == 1 ? th[1] - 0.6f : H - th[3] + 0.6f;
            const float dir = side == 0 || side == 1 ? -1.f : 1.f;  // from the edge, towards the middle of the frame
            const float a0 = vert ? th[1] + R : th[0] + R, a1 = vert ? H - th[3] - R : W - th[2] - R;
            auto seg = [&](float off, float wd, float op) {
                gb->SetOpacity(op);
                rt->DrawLine(vert ? D2D1::Point2F(p + off, a0) : D2D1::Point2F(a0, p + off), vert ? D2D1::Point2F(p + off, a1) : D2D1::Point2F(a1, p + off), gb, wd);
            };
            seg(dir * 5.f * b, 10.f * b + 2.f, 0.10f + 0.22f * b);
            seg(dir * 2.f * b, 5.f * b + 1.5f, 0.25f + 0.35f * b);
            seg(0, 1.2f + 1.8f * b, 0.45f + 0.5f * b);
            gb->Release();
        }
    }
    const float contentB = flt ? (float)FloatB() : B;
    if (bar) {
        const float B = contentB;  // everything on the bar is laid out in its own strip, from 0 to B
        rt->SetTransform(D2D1::Matrix3x2F::Translation(ox, oy));
        const bool hy = g_s.hypr, noApps = mini ? !g_s.otherApps : hy && !g_s.hyprApps;
        const int hovKind = g_hover >= 0 && g_hover < (int)g_hits.size() ? (int)g_hits[g_hover].kind : -1;
        const bool discs = g_s.accentButtons && !hy;  // Hyprland: bare icons
        g_hits.clear();
        const float cx = B / 2, isz = (float)g_s.iconSize, item = isz + 10, gap = 4, btn = (float)g_s.buttonSize;
        const bool oneLine = hz && B < 40;  // a menu-bar-thin bar has no room for a second line: "Thu 3 Dec 11:54 PM"
        // The layout runs along a main axis (down a vertical bar, across a horizontal one); Rc and Pt turn
        // (main, cross) coordinates into screen ones so one body serves every side.
        const float M = hz ? (float)W : (float)H;
        auto at = [&](float m0, float m1) {  // before an item is drawn: the text and accent colours that read there
            if (!ink) return;
            g_under[0] = g_under[1] = g_s.bg;  // shortcut: a flat bar counts as solid, see-through ones (opacity under 100, no glass) need the wallpaper here too
            g_underMix = glass ? GlassUnder(st, hz, m0 - 24, m1 + 24, g_under) : 1.f;
            g_inkOn = true;
            const D2D1_COLOR_F a = keep.a;
            const float gy = .3f * a.r + .59f * a.g + .11f * a.b, k = .45f;  // plain icons: the wallpaper's colour, softer than the "on" one
            g_s.text = Ink(D2D1::ColorF(a.r + (gy - a.r) * k, a.g + (gy - a.g) * k, a.b + (gy - a.b) * k), 9.f);
            g_s.accent = Ink(a, 4.5f);
            tx->SetColor(g_s.text);
            ac->SetColor(g_s.accent);
        };
        if (ink) {
            g_under[0] = g_under[1] = g_s.bg;
            if (glass) GlassUnder(st, hz, 0, M, g_under);
            for (int i = 0; i < 2; i++) g_underBar[i] = LinLum(g_under[i]);
        }
        at(0, M);
        const float startM = hz ? th[0] : th[1], endM = hz ? th[2] : th[3];
        auto Rc = [&](float m0, float c0, float m1, float c1) {
            return hz ? D2D1::RectF(m0, c0, m1, c1) : D2D1::RectF(c0, m0, c1, m1);
        };
        auto Pt = [&](float m, float c) { return hz ? D2D1::Point2F(m, c) : D2D1::Point2F(c, m); };
        auto AddHit = [&](D2D1_RECT_F rf, Kind k, int idx) {
            int id = (int)g_hits.size();
            g_hits.push_back({{(LONG)(rf.left + ox), (LONG)(rf.top + oy), (LONG)(rf.right + ox), (LONG)(rf.bottom + oy)}, k, idx});
            return id;
        };

        // The stack at the far end, built backwards: clock, then caffeine, mic, volume, brightness, Bluetooth, Wi-Fi, battery
        float y = 0;  // where the quick-settings stack ends; set when the blocks are placed, below
        SYSTEMTIME t;
        GetLocalTime(&t);
        int hr = t.wHour;
        if (!g_s.clock24h) hr = hr % 12 ? hr % 12 : 12;
        const bool apOn = !g_s.clock24h && g_s.clockAmPm;
        WCHAR clk[32];  // "10:04", "10:04:07 AM" on a horizontal bar; two stacked numbers on a side bar (seconds and AM/PM go under them)
        if (hz) {
            swprintf_s(clk, L"%02d:%02d", hr, t.wMinute);
            if (g_s.clockSec) swprintf_s(clk + wcslen(clk), 8, L":%02d", t.wSecond);
            if (apOn) swprintf_s(clk + wcslen(clk), 8, L" %s", t.wHour < 12 ? L"AM" : L"PM");
        } else swprintf_s(clk, L"%02d\n%02d", hr, t.wMinute);
        WCHAR one[96] = L"";  // a thin bar: "Thu 3 Dec  11:54:07 PM" on one line
        if (oneLine) {
            WCHAR d1[32] = L"", t1[40];
            if (g_s.showDay || g_s.showDate) GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &t, L"ddd d MMM", d1, ARRAYSIZE(d1), nullptr);
            std::wstring pat = g_s.clock24h ? L"HH:mm" : L"h:mm";
            if (g_s.clockSec) pat += L":ss";
            if (apOn) pat += L" tt";
            GetTimeFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &t, pat.c_str(), t1, ARRAYSIZE(t1));
            swprintf_s(one, L"%s%s%s", d1, d1[0] ? L"  " : L"", t1);
        }
        const int extraLines = (g_s.clockSec ? 1 : 0) + (apOn ? 1 : 0);  // side bar only
        auto widest = [&](const WCHAR* s) {  // the text's width with every digit as a 0, so the clock does not jump as the digits change
            std::wstring z = s;
            for (auto& c : z) if (c >= L'0' && c <= L'9') c = L'0';
            return TextWidth(g_clockFmt, z);
        };
        float clockLen = !g_s.showClock ? 0 : oneLine ? widest(one) + 20 : hz ? std::max(64.f, widest(clk) + 16) : 44 + 15 * (extraLines + (g_s.showDay ? 1 : 0) + (g_s.showDate ? 1 : 0));
        float yc = 0;  // the clock's place, set with the other blocks below; drawn by drawClock
        auto drawClock = [&]() { if (g_s.showClock) {
            at(yc, yc + clockLen);
            ID2D1SolidColorBrush* ck = nullptr;  // the clock text, bright
            rt->CreateSolidColorBrush(onAcc || hy ? g_s.text : Bright(g_s.accent), &ck);
            D2D1_RECT_F rf = Rc(yc, 4, yc + clockLen, B - 4);
            int id = AddHit(rf, K_CLOCK, 0);
            float crad = discs ? std::min(rf.right - rf.left, rf.bottom - rf.top) / 2 : 10;  // pill like the buttons
            if (discs) Tint(rt, rf, onAcc ? g_s.text : g_s.accent, onAcc ? 0.1f : 0.24f, crad);  // same tint as the music capsule
            if (g_hover == id) Tint(rt, rf, g_s.text, 0.12f, crad);
            WCHAR day[32] = L"", date[32] = L"";
            if (g_s.showDay) {  // THU
                GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &t, L"ddd", day, ARRAYSIZE(day), nullptr);
                for (WCHAR* c = day; *c; c++) *c = towupper(*c);
            }
            if (g_s.showDate)
                GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &t, g_s.datePattern.c_str(), date, ARRAYSIZE(date), nullptr);
            if (oneLine) {
                Text(rt, g_clockFmt, one, rf, ck);
            } else if (hz) {
                bool sub = g_s.showDay || g_s.showDate;
                Text(rt, g_clockFmt, clk, sub ? D2D1::RectF(yc, cx - 19, yc + clockLen, cx + 1) : rf, ck);
                WCHAR both[64];
                swprintf_s(both, L"%s%s%s", day, day[0] && date[0] ? L" " : L"", date);
                if (sub) Text(rt, g_smallFmt, both, D2D1::RectF(yc, cx + 1, yc + clockLen, cx + 17), ck);
            } else {
                Text(rt, g_clockFmt, clk, D2D1::RectF(4, yc, B - 4, yc + 44), ck);
                float ly = yc + 44;
                if (g_s.clockSec) {
                    WCHAR ss[8];
                    swprintf_s(ss, L"%02d", t.wSecond);
                    Text(rt, g_smallFmt, ss, D2D1::RectF(0, ly, B, ly + 15), ck);
                    ly += 15;
                }
                if (apOn) {
                    Text(rt, g_smallFmt, t.wHour < 12 ? L"AM" : L"PM", D2D1::RectF(0, ly, B, ly + 15), ck);
                    ly += 15;
                }
                if (g_s.showDay) {
                    Text(rt, g_smallFmt, day, D2D1::RectF(0, ly, B, ly + 15), ck);
                    ly += 15;
                }
                if (g_s.showDate) Text(rt, g_smallFmt, date, D2D1::RectF(0, ly, B, ly + 15), ck);
            }
            Rel(ck);
        } };

        ID2D1SolidColorBrush* warn = nullptr;
        rt->CreateSolidColorBrush(D2D1::ColorF(0xf38ba8), &warn);
        ID2D1SolidColorBrush* green = nullptr;
        rt->CreateSolidColorBrush(D2D1::ColorF(0xa6e3a1), &green);
        WCHAR batLabel[8] = L"";
        const bool batMac = g_s.macIcons && !g_s.batStyle;  // the macOS battery: the percent left of it, below it on a vertical bar
        if (g_bat.present) swprintf_s(batLabel, batMac && (hz || B >= 34) ? L"%d%%" : L"%d", g_bat.pct);
        // The room a button's text takes: beside the icon on a flat bar, under it on a bar at the side. A live number gets the room of
        // its usual longest text, so the buttons around it do not move with every new value.
        const float textGap = g_s.iconSet == 7 ? 8.f : 5.f;  // pixel art fills its whole box
        auto textLen = [&](Kind k, PCWSTR t) {
            if (!t || (g_s.macIcons && !IsLiveKind(k) && !(k == K_BAT && batMac))) return 0.f;
            if (!hz) return 13.f;
            auto& c = g_lblW[k];
            if (c.first == t) return c.second;  // measuring is slow: only when the text is new
            float w = TextWidth(g_smallFmt, t);
            if (PCWSTR room = k == K_CPU || k == K_RAM || k == K_DISK ? L"##%" : k == K_TEMP ? L"##\xB0" : k == K_WATT ? L"##W" : k == K_NET ? L"###K" : nullptr) {
                float& most = g_roomW[k];
                for (WCHAR d = L'0'; !most && d <= L'9'; d++) {  // digits differ in width in some fonts: the widest one counts
                    static float best;
                    std::wstring x = room;
                    std::replace(x.begin(), x.end(), L'#', d);
                    best = std::max(d == L'0' ? 0 : best, TextWidth(g_smallFmt, x));
                    if (d == L'9') most = best;
                }
                w = std::max(w, most);
            }
            c = {t, w + textGap};
            return c.second;
        };
        auto btnLen = [&](auto& b) { return btn + textLen(b.k, b.label); };
        bool lowBat = g_bat.present && !g_bat.charging && !g_bat.ac && g_bat.pct <= 15;
        WCHAR lbl[8][16];  // the live numbers (style "icon with number")
        auto num = [&](Kind k, int i) -> PCWSTR {
            if (g_s.liveStyle || mini || !LiveLabel(k, lbl[i], 16)) return nullptr;
            if (size_t n = wcslen(lbl[i]); n && !hz && B < 34 && lbl[i][n - 1] == L'%') lbl[i][n - 1] = 0;
            return lbl[i];
        };
        struct Btn {
            Kind k; int idx; PCWSTR glyph; IDWriteTextFormat* fmt; bool on; bool slash; bool show; PCWSTR label;
            ID2D1Brush* onBrush;
        } btns[] = {
            {K_MEET, 0, L"", g_glyphFmt, MeetSoon(), false, g_s.showMeet && (g_s.meetPos == 3 || !g_layout.empty()), nullptr, ac},  // placed elsewhere: a slot of its own, below
            {K_LAUNCH, 0, L"", g_glyphFmt, false, false, g_s.showLaunch, nullptr, ac},
            {K_WALL, 0, L"", g_glyphFmt, g_wpk != nullptr, false, g_s.showWall, nullptr, ac},
            {K_GAME, 0, L"", g_glyphFmt, g_game, false, g_s.showGame, nullptr, ac},
            {K_LSEND, 0, L"\xE724", g_glyphFmt, false, false, g_s.showSend && !mini, nullptr, ac},
            {K_WEATHER, 0, L"", g_glyphFmt, false, false, g_s.showWeather, num(K_WEATHER, 1), ac},
            {K_NET, 0, L"", g_glyphFmt, false, false, g_s.showNet, num(K_NET, 2), ac},
            {K_CPU, 0, L"", g_glyphFmt, false, false, g_s.showCpu && !hy, num(K_CPU, 3), ac},
            {K_RAM, 0, L"", g_glyphFmt, false, false, g_s.showRam && !hy, num(K_RAM, 4), ac},
            {K_DISK, 0, L"", g_glyphFmt, false, false, g_s.showDisk && !hy, num(K_DISK, 5), ac},
            {K_TEMP, 0, L"", g_glyphFmt, false, false, g_s.showTemp, num(K_TEMP, 6), ac},
            {K_WATT, 0, L"", g_glyphFmt, false, false, g_s.showWatt, num(K_WATT, 7), ac},
            {K_TRAY, 0, L"\xE70E", g_glyphFmt, false, false, g_s.showTray, nullptr, ac},
            {K_MEDNEXT, 0, L"\xE893", g_glyphFmt, false, false, g_s.showMedia && !mini, nullptr, ac},
            {K_MEDIA, 0, g_mPlaying || mp::Playing() ? L"\xE769" : L"\xE768", g_glyphFmt, g_mPlaying || mp::Playing(), false, g_s.showMedia && !mini, nullptr, ac},
            {K_MEDPREV, 0, L"\xE892", g_glyphFmt, false, false, g_s.showMedia && !mini, nullptr, ac},
            {K_POMO, 0, L"\xE916", g_glyphFmt, g_phase != PH_IDLE && g_pRun, false, g_s.showPomo, nullptr, ac},
            {K_DND, 0, L"\xE708", g_glyphFmt, g_dnd, false, g_s.showDnd, nullptr, ac},
            {K_CAF, 0, L"\x2615", g_symFmt, g_caffeine, false, g_s.showCaf, nullptr, ac},
            {K_MIC, 1, L"\xE720", g_glyphFmt, g_vol[1] >= 0 && !g_mute[1], g_mute[1], g_s.showMic, nullptr, ac},
            {K_VOL, 0, g_mute[0] ? L"\xE74F" : L"\xE767", g_glyphFmt, g_vol[0] >= 0 && !g_mute[0], false, g_s.showVol,
             nullptr, ac},
            {K_BRI, 0, L"\xE706", g_glyphFmt, true, false, g_briOk && g_s.showBri, nullptr, ac},
            {K_BT, 0, L"\xE702", g_glyphFmt, g_btOn, false, g_btSeen && g_s.showBt, nullptr, ac},
            {K_WIFI, 0, L"\xE701", g_glyphFmt, g_wifiOn, false, g_wifiHas && g_s.showWifi, nullptr, ac},
            {K_BAT, 0, g_bat.charging ? L"\xE83E" : L"\xE83F", g_glyphFmt, true, false,
             g_bat.present && g_s.showBat && !hy, batLabel, g_bat.charging ? (ID2D1Brush*)green : lowBat ? (ID2D1Brush*)warn : (ID2D1Brush*)ac},
        };
        // A squeezed side bar: Wi-Fi, volume and battery share one pill, the switches move into the flyout it opens. The live numbers, the
        // tray arrow, the Meetings button and a running timer stay on the bar.
        const Btn* pill[3];
        int pillN = 0;
        float pillLen = 0;
        const bool batNum = batMac || !g_s.macIcons;  // the other battery styles show their own number
        const float pSlot = std::min(btn, 26.f), pBat = std::min(btn, 30.f) + (batNum ? 13.f : 0.f);
        if (g_s.squeeze && !hz && !mini) {
            for (Kind k : {K_WIFI, K_VOL, K_BAT}) for (auto& b : btns) if (b.k == k && b.show && InOrder(k)) pill[pillN++] = &b;
            if (!pillN) for (auto& b : btns) if (b.k == K_VOL) pill[pillN++] = &b;  // the way into the flyout is always there
            for (auto& b : btns) if (QsFolds(b.k)) b.show = false;
            pillLen = 10;
            for (int i = 0; i < pillN; i++) pillLen += pill[i]->k == K_BAT ? pBat : pSlot;
        }
        int ai = -1;  // the active app: its name opens a gap after its icon
        const bool docked = g_s.dock && !mini;  // the apps are in the dock, not here
        for (size_t i = 0; !docked && i < g_apps.size() && i < 256; i++) if (g_apps[i].active) { ai = (int)i; break; }
        if (ai >= 0 && g_fgName != g_nameCur && g_nameFmt) {
            g_namePrev = g_nameCur;
            g_namePrevW = g_nameW;
            g_nameCur = g_fgName;
            g_nameW = std::min(TextWidth(g_nameFmt, g_nameCur), 160.f);
            g_nameT0 = NowMs();
        }
        float extra = Track(g_nameLen, ai >= 0 && !g_nameCur.empty() ? g_nameW + 14 : 0.f), nameY = 0;
        // gi = the app whose name gap is open. When no app is active any more (the overview, the desktop), the gap stays
        // with the last active app while it closes: dropping it at once snapped the island narrower under icons still sliding.
        if (ai >= 0) g_gapKey = g_apps[ai].key;
        int gi = ai;
        if (gi < 0 && extra > 0.5f)
            for (size_t i = 0; i < g_apps.size() && i < 256; i++) if (g_apps[i].key == g_gapKey) { gi = (int)i; break; }
        // Where the three blocks sit along the bar: the apps, the quick-settings stack and the clock, each at the start, the centre or the
        // end. A region (start / centre / end) holds its blocks in a fixed order; the centre one is kept clear of the other two.
        const float ds = 18;  // one dot
        const int dotN = g_s.showWork ? std::min(g_deskN, 12) : 0;
        const float pLen = dotN ? dotN * ds + ds : 0.f;  // the dots and the +
        const bool gauges = hy && !mini;
        struct Ring { Kind k; bool show; int pct; UINT col; PCWSTR name; } rings[] = {
            {K_CPU, gauges && g_s.hyprCpu, (int)(g_cpu + .5f), 0xcba6f7, L"CPU"}, {K_RAM, gauges && g_s.hyprRam, (int)(g_ram + .5f), 0xfab387, L"Memory"},
            {K_BAT, gauges && g_bat.present && g_s.hyprBat, g_bat.pct, lowBat ? 0xf38ba8u : 0xa6e3a1u, g_bat.charging ? L"Charging" : L"Battery"}, {K_DISK, gauges && g_s.hyprDisk, gauges ? DiskPct() : 0, 0x89dceb, L"Disk"}};
        const float ringW = std::min(btn, B - 4) + 2, vLen = gauges && hz && g_vol[0] >= 0 ? 92.f : 0.f;
        float ringL[4] = {}, hLen = gauges ? ringW : 0.f;  // the power button, then each gauge with its label (open while the pointer is on it)
        for (int i = 0; i < 4; i++) {
            if (!rings[i].show) continue;
            WCHAR t[32];
            swprintf_s(t, L"%s %d%%", rings[i].name, rings[i].pct);
            ringL[i] = Track(g_ringA[i], hz && hovKind == rings[i].k ? TextWidth(g_smallFmt, t) + 8 : 0.f);
            hLen += ringW + ringL[i];
        }
        float bubLen = 0;  // the activity bubbles come first in the quick-settings block; the room opens and closes with them
        if (!mini && g_s.actStyle) for (const Job& j : g_job) bubLen += j.a * (btn + gap);
        const int nA = docked ? 0 : (int)std::min<size_t>(g_apps.size(), 256);
        float aLen = nA * (item + gap) + (gi >= 0 ? extra : 0.f);
        if (!g_files.empty()) aLen += (nA ? 14.f : 0.f) + g_files.size() * (item + gap);
        const bool finder = g_s.showShelf || g_s.showDownloads;  // the search button also opens the Shelf and Downloads
        const float sBoxW = 96.f, sLen = !finder && (g_s.searchBtn == 0 || mini) ? 0.f : g_s.searchBtn == 2 && hz && !mini ? sBoxW + gap : item + gap;  // the search button before the apps
        aLen += sLen;
        aLen -= sLen;
        if (aLen > 0) aLen -= gap;
        float sSlot = aLen > 0 ? sLen : std::max(0.f, sLen - gap);  // the search button is an item of its own
        if (noApps) aLen = sSlot = 0;
        const bool custom = !g_layout.empty();
        const bool meetAlone = !custom && g_s.showMeet && g_s.meetPos != 3 && !mini;  // the Meetings button as a block of its own
        // The bar is a row of blocks in three places: start, centre, end. Every button is a block too.
        // t: A apps, S search, C clock, P desktop dots, V volume bar, H gauges, Q a button, M the Meetings button, L a docked live button
        enum { W_BTN, W_PIN, W_BUBBLES, W_PILL };
        struct Blk { char t; float len, at; int what; const Btn* b; int pin; };
        Blk bA{'A', aLen}, bS{'S', sSlot}, bC{'C', clockLen}, bP{'P', pLen}, bV{'V', vLen}, bH{'H', hLen};
        std::deque<Blk> slots;  // the buttons' blocks; a deque: the pointers into it stay good
        std::vector<Blk*> seq[3];
        auto place = [&](Blk& b, int r) { if (b.len > 0) seq[r].push_back(&b); };
        auto slot = [&](char t, int r, float len, int what, const Btn* b = nullptr, int pin = 0) {
            if (len <= 0) return;
            slots.push_back({t, len, 0, what, b, pin});
            seq[r].push_back(&slots.back());
        };
        auto button = [&](Kind k, int r, char t) {  // the media button is three: previous, play, next
            for (int i = (int)ARRAYSIZE(btns) - 1; i >= 0; i--) {
                const Btn& b = btns[i];
                if ((b.k == K_MEDPREV || b.k == K_MEDNEXT ? K_MEDIA : b.k) == k && b.show) slot(t, r, btnLen(b) + gap, W_BTN, &b);
            }
        };
        auto pins = [&](int r) { for (size_t i = 0; i < g_trayPins.size(); i++) slot('Q', r, btn + gap, W_PIN, nullptr, (int)i); };
        const int rA = hy ? 0 : g_s.appsPos, rQ = hy ? 2 : g_s.qsPos, rC = hy ? 1 : g_s.showClock ? (g_s.clockPos == 1 ? 0 : g_s.clockPos == 2 ? 1 : 2) : 2, rM = g_s.meetPos;
        if (!custom) {
            for (int r = 0; r < 3; r++)
                for (const char* p = r == 0 ? "PLMCAQ" : "VAQCMH"; *p; p++) {  // the Meetings button is the outermost: first at the start, last at the end
                    if (*p == 'P' && r == 0) place(bP, r);
                    else if (*p == 'L' && r == 0) { for (Kind k : g_btnOrder) if (docked && IsLiveKind(k)) button(k, r, 'L'); }
                    else if (*p == 'M' && meetAlone && rM == r) { for (auto& b : btns) if (b.k == K_MEET) slot('M', r, btn, W_BTN, &b); }
                    else if (*p == 'C' && rC == r) place(bC, r);
                    else if (*p == 'A' && rA == r) { place(bS, r); place(bA, r); }
                    else if (*p == 'Q' && rQ == r) {
                        slot('Q', r, bubLen, W_BUBBLES);
                        for (Kind k : g_btnOrder) if (!(docked && IsLiveKind(k))) button(k, r, 'Q');
                        if (pillN) slot('Q', r, pillLen + gap, W_PILL);
                        pins(r);
                    } else if (*p == 'V' && r == 2) place(bV, r);
                    else if (*p == 'H' && r == 2) place(bH, r);
                }
        } else {
            slot('Q', 2, bubLen, W_BUBBLES);
            place(bV, 2);
            int pillAt = -1;  // the squeezed pill goes where Wi-Fi, volume or battery is listed, after that place's buttons
            for (auto& [k, r] : g_layout) {
                if (k == K_SEARCH) place(bS, r);
                else if (k == K_APP) place(bA, r);
                else if (k == K_WORK) place(bP, r);
                else if (k == K_CLOCK) place(bC, r);
                else {
                    if (pillN && pillAt < 0 && (k == K_WIFI || k == K_VOL || k == K_BAT)) pillAt = r;
                    if (InOrder(k)) button(k, r, 'Q');
                    if (k == K_TRAY) pins(r);
                }
            }
            if (pillN) {
                const int r = pillAt < 0 ? 2 : pillAt;
                slot('Q', r, pillLen + gap, W_PILL);
                Blk* p = seq[r].back();
                seq[r].pop_back();
                size_t to = seq[r].size();
                while (to > 0 && !(seq[r][to - 1]->t == 'Q' && seq[r][to - 1]->what == W_BTN)) to--;
                seq[r].insert(to ? seq[r].begin() + to : seq[r].end(), p);
            }
            place(bH, 2);
        }
        auto gapBetween = [](const Blk& from, const Blk& to) {
            if (from.t == 'S' && to.t == 'A') return 0.f;  // the search button's room already holds its gap
            if ((from.t == 'Q' && (to.t == 'Q' || to.t == 'C')) || (from.t == 'L' && to.t == 'L')) return 0.f;  // so does a button's
            return from.t == 'C' && (to.t == 'A' || to.t == 'S') ? 12.f : 6.f;
        };
        float regTot[3] = {0, 0, 0}, regAt[3];
        for (int r = 0; r < 3; r++)
            for (size_t i = 0; i < seq[r].size(); i++) regTot[r] += seq[r][i]->len + (i ? gapBetween(*seq[r][i - 1], *seq[r][i]) : 0.f);
        // floating: a round island needs more room inside, and a gap to the frame's corner and to the next island
        const float inPad = flt ? 10.f : 7.f, edgeP = flt ? inPad + kFloatGap + std::max(0.f, R - B / 2 - kFloatGap) * .7f : 8.f, midP = flt ? 2 * inPad + 6 : 6.f;
        regAt[0] = startM + edgeP;
        regAt[2] = M - endM - edgeP - regTot[2];
        const float lo = regTot[0] > 0 ? regAt[0] + regTot[0] + midP : startM + edgeP, hi = (regTot[2] > 0 ? regAt[2] - midP : M - endM - edgeP) - regTot[1];
        regAt[1] = hi < lo ? lo : std::clamp(std::round((M - regTot[1]) / 2), lo, hi);
        for (int r = 0; r < 3; r++) {
            float p = regAt[r];
            for (size_t i = 0; i < seq[r].size(); i++) {
                if (i) p += gapBetween(*seq[r][i - 1], *seq[r][i]);
                seq[r][i]->at = p;
                p += seq[r][i]->len;
            }
        }
        yc = bC.at;
        if (g_s.islands) {  // floating islands: no bar, one capsule behind each group; the wallpaper shows between them
            struct Sp { float a, b; int r; };
            std::vector<Sp> sp;
            for (int r = 0; r < 3; r++)
                for (const Blk* o : seq[r]) if (o->t != 'V' && o->t != 'H') sp.push_back({o->at - inPad, o->at + o->len + inPad, r});
            std::sort(sp.begin(), sp.end(), [](const Sp& x, const Sp& y) { return x.a < y.a; });
            for (size_t k = 1; k < sp.size();) {  // groups in the same region share one capsule
                if (sp[k].r == sp[k - 1].r) { sp[k - 1].b = std::max(sp[k - 1].b, sp[k].b); sp.erase(sp.begin() + k); } else k++;
            }
            const float cr = std::min((B - 6) / 2, 16.f);
            ID2D1Brush* old = glass && !onAcc ? GlassPrev(rt) : nullptr;
            ID2D1SolidColorBrush* accFill = nullptr;
            if (onAcc) { rt->CreateSolidColorBrush(islandFill, &accFill); if (accFill) accFill->SetOpacity(std::max(g_s.barOpacity, 60) / 100.f); }
            for (auto& s : sp) {
                if (flt) {
                    const float fr = std::min(B / 2, R);
                    const D2D1_ROUNDED_RECT cap{Rc(s.a, 0, s.b, B), fr, fr};
                    if (old) rt->FillRoundedRectangle(cap, old);
                    rt->FillRoundedRectangle(cap, accFill ? (ID2D1Brush*)accFill : glass ? glass : (ID2D1Brush*)bg);
                    continue;
                }
                // an island that starts or ends at the frame flares into it (the frame is on the other side of a or b)
                const float fr = 18;
                const bool fl = s.a - startM < 24, fr2 = M - endM - s.b < 24;
                if (fl) s.a = startM;
                if (fr2) s.b = M - endM;
                ID2D1PathGeometry* pg = nullptr;
                ID2D1GeometrySink* sk = nullptr;
                if (FAILED(g_d2d->CreatePathGeometry(&pg)) || FAILED(pg->Open(&sk))) { Rel(pg); continue; }
                // every island hangs from the screen edge it sits on: its top is flush with that edge and flares out into it, d is the depth from it
                const bool topEdge = side == 0 || side == 1;
                const float a = s.a, b = s.b, D = B, r = std::min(cr, D * .55f), k = .4477f, f2 = std::min(fr, D * .45f);
                auto P = [&](float m, float d) { return Pt(m, topEdge ? d : B - d); };
                auto cub = [&](float m1, float d1, float m2, float d2, float m3, float d3) { sk->AddBezier(D2D1::BezierSegment(P(m1, d1), P(m2, d2), P(m3, d3))); };
                sk->BeginFigure(P(fl ? a : a - f2, 0), D2D1_FIGURE_BEGIN_FILLED);
                if (fl) {  // against the frame: straight down its wall, then a flare along the bottom
                    sk->AddLine(P(a, B));
                    cub(a + fr * .6f, B, a + fr * .4f, D, a + fr, D);
                } else {
                    cub(a - f2 * k, 0, a, f2 * k, a, f2);
                    sk->AddLine(P(a, D - r));
                    cub(a, D - r * k, a + r * k, D, a + r, D);
                }
                if (fr2) {
                    sk->AddLine(P(b - fr, D));
                    cub(b - fr * .4f, D, b - fr * .6f, B, b, B);
                    sk->AddLine(P(b, 0));
                } else {
                    sk->AddLine(P(b - r, D));
                    cub(b - r * k, D, b, D - r * k, b, D - r);
                    sk->AddLine(P(b, f2));
                    cub(b, f2 * k, b + f2 * k, 0, b + f2, 0);
                }
                sk->EndFigure(D2D1_FIGURE_END_CLOSED);
                sk->Close();
                sk->Release();
                if (old) rt->FillGeometry(pg, old);
                rt->FillGeometry(pg, accFill ? (ID2D1Brush*)accFill : glass ? glass : (ID2D1Brush*)bg);
                pg->Release();
            }
            Rel(accFill);
        }
        if (g_s.visB && bA.len > 0) {  // the music, faint behind the app icons
            D2D1_COLOR_F vc = g_s.text;
            vc.a = 1;
            const float a0 = bS.len > 0 && fabsf(bS.at + bS.len - bA.at) < .5f ? bS.at : bA.at, a1 = bA.at + bA.len;
            if (hz) DrawVis(rt, D2D1::RectF(a0, 2, a1, B - 2), g_s.visStyle, vc, vc, 0.28f);
            else {  // a vertical bar: draw it sideways and turn it
                float mx = (B) / 2, my = (a0 + a1) / 2;
                rt->SetTransform(D2D1::Matrix3x2F::Rotation(-90, D2D1::Point2F(mx, my)) * D2D1::Matrix3x2F::Translation(ox, oy));
                DrawVis(rt, D2D1::RectF(mx - (a1 - a0) / 2, my - (B - 4) / 2, mx + (a1 - a0) / 2, my + (B - 4) / 2), g_s.visStyle, vc, vc, 0.28f);
                rt->SetTransform(D2D1::Matrix3x2F::Translation(ox, oy));
            }
        }
        if (g_s.barChar && !mini) DrawBarChar(rt, g_s.barChar, hz, cx, ox, oy, startM, M - endM, B, yc, clockLen);  // behind the icons and the clock
        for (auto sl = slots.rbegin(); sl != slots.rend(); ++sl) {  // tray apps pinned to the bar: their own icon
            if (sl->what != W_PIN) continue;
            const size_t i = sl->pin;
            y = sl->at;
            D2D1_RECT_F rf = Rc(y, cx - btn / 2, y + btn, cx + btn / 2);
            int id = AddHit(rf, K_TRAYPIN, (int)i);
            if (g_hover == id) Tint(rt, rf, g_s.text, 0.12f, 10);
            App ta;
            ta.key = L"tray:" + g_trayPins[i];
            ta.exe = g_trayPins[i];
            float ts = std::min(isz, btn - 6.f);
            if (ID2D1Bitmap* bmp = IconBitmap(rt, ta))
                rt->DrawBitmap(bmp, Rc(y + (btn - ts) / 2, cx - ts / 2, y + (btn + ts) / 2, cx + ts / 2));
        }
        for (const Blk& sl : slots) if (sl.what == W_BUBBLES) {
            float m = sl.at;
            for (int k = 1; k < ACT_N; k++) {
                const Job& j = g_job[k];
                if (j.a <= .01f) continue;
                const float w = j.a * btn;
                at(m, m + w);
                D2D1_COLOR_F col = j.st == AS_PAUSED ? D2D1::ColorF(0xffd866) : j.st == AS_ERROR ? D2D1::ColorF(0xf38ba8) : g_s.actCol[k];
                if (onAcc && fabsf(col.r - g_s.accent.r) + fabsf(col.g - g_s.accent.g) + fabsf(col.b - g_s.accent.b) < .4f) col = D2D1::ColorF(0xffffff);  // its own colour is the bar's
                DrawBubble(rt, (Activity)k, j, Pt(m + w / 2, cx), std::min(btn / 2, B / 2 - 2), Ink(col, 3), tx);
                m += j.a * (btn + gap);
            }
        }
        drawClock();
        if (pLen > 0) {  // one ring per desktop; the mark of the current one glides between them
            for (int i = 0; i <= dotN; i++) {
                const float m = bP.at + i * ds;
                const D2D1_POINT_2F c = Pt(m + ds / 2, cx);
                at(m, m + ds);
                const bool hot = g_hover == AddHit(Rc(m, 1, m + ds, B - 1), K_WORK, i < dotN ? i : -1);
                tx->SetOpacity(hot || ink ? 1.f : 0.5f);
                if (i < dotN) rt->DrawEllipse(D2D1::Ellipse(c, 4.6f, 4.6f), tx, 1.5f);
                else {
                    rt->DrawLine(D2D1::Point2F(c.x - 4, c.y), D2D1::Point2F(c.x + 4, c.y), tx, 1.4f);
                    rt->DrawLine(D2D1::Point2F(c.x, c.y - 4), D2D1::Point2F(c.x, c.y + 4), tx, 1.4f);
                }
            }
            tx->SetOpacity(1);
            const D2D1_POINT_2F c = Pt(bP.at + Track(g_deskA, std::min(g_deskCur, dotN - 1) * ds) + ds / 2, cx);
            at((hz ? c.x : c.y) - ds / 2, (hz ? c.x : c.y) + ds / 2);
            ID2D1SolidColorBrush* mk = nullptr;
            rt->CreateSolidColorBrush(onAcc ? g_s.text : hy ? g_s.accent : Bright(g_s.accent), &mk);
            rt->DrawEllipse(D2D1::Ellipse(c, 4.6f, 4.6f), mk, 2.f);
            rt->FillEllipse(D2D1::Ellipse(c, 2.4f, 2.4f), mk);
            Rel(mk);
        }
        auto gCol = [&](UINT c) { return Ink(D2D1::ColorF(c), 3.5f); };  // pastel gauges, deeper on a light picture
        if (vLen > 0) {  // the volume: click, drag or wheel
            const D2D1_RECT_F v = Rc(bV.at, cx - 2.5f, bV.at + vLen - 8, cx + 2.5f);
            AddHit(Rc(bV.at, 1, bV.at + vLen - 8, B - 1), K_VBAR, 0);
            at(bV.at, bV.at + vLen);
            Tint(rt, v, g_s.text, 0.2f, 2.5f);
            const float f = std::clamp(g_vol[0], 0.f, 1.f);
            if (f > 0.01f) Tint(rt, D2D1::RectF(v.left, v.top, v.left + std::max(5.f, (v.right - v.left) * f), v.bottom), g_mute[0] ? g_s.text : gCol(0xfab387), g_mute[0] ? 0.3f : 1.f, 2.5f);
        }
        if (gauges) {
            float m = bH.at;
            for (int i = 0; i < 4; i++) {
                if (!rings[i].show) continue;
                at(m, m + ringL[i] + ringW);
                m += ringL[i];
                const bool hot = g_hover == AddHit(Rc(m, 1, m + ringW, B - 1), rings[i].k, 0);
                if (ringL[i] > 2) {
                    WCHAR t[32];
                    swprintf_s(t, L"%s %d%%", rings[i].name, rings[i].pct);
                    const D2D1_RECT_F tr = Rc(m - ringL[i], 0, m, B);
                    rt->PushAxisAlignedClip(tr, D2D1_ANTIALIAS_MODE_ALIASED);
                    Text(rt, g_smallFmt, t, tr, tx);
                    rt->PopAxisAlignedClip();
                }
                DrawRing(rt, Pt(m + ringW / 2, cx), ringW / 2 - 5, hot ? 3.4f : 2.6f, std::clamp(rings[i].pct / 100.f, 0.f, 1.f), gCol(rings[i].col));
                m += ringW;
            }
            at(m, m + ringW);
            const bool hot = g_hover == AddHit(Rc(m, 1, m + ringW, B - 1), K_POWER, 0);
            ID2D1SolidColorBrush* pb = nullptr;
            rt->CreateSolidColorBrush(Ink(D2D1::ColorF(0xf38ba8), 4.5f), &pb);  // a thin sign: stronger than the rings
            if (hot) Tint(rt, Rc(m + 1, cx - ringW / 2 + 1, m + ringW - 1, cx + ringW / 2 - 1), gCol(0xf38ba8), 0.22f, ringW / 2);
            if (pb) DrawIco(rt, IC_POWER, Pt(m + ringW / 2, cx), pb, std::min(1.f, btn / 28.f));
            Rel(pb);
        }
        for (const Blk& sl : slots) if (sl.what == W_PILL) {
            y = sl.at;
            const D2D1_RECT_F rf = Rc(y, 4, y + pillLen, B - 4);
            at(y, y + pillLen);
            const bool hot = g_hover == AddHit(rf, K_QS, 0) || g_panelKind == K_QS;
            const float rad = std::min((B - 8) / 2, 14.f);
            Tint(rt, rf, discs && !onAcc ? g_s.accent : g_s.text, discs && !onAcc ? 0.24f : 0.1f, rad);  // the clock's tint
            if (hot) Tint(rt, rf, g_s.text, 0.12f, rad);
            float m = y + 5;
            for (int i = 0; i < pillN; i++) {
                const Btn& b = *pill[i];
                const bool bat = b.k == K_BAT;
                const float s = bat ? std::min(btn, 30.f) : pSlot;
                const D2D1_RECT_F ir = Rc(m, cx - s / 2, m + s, cx + s / 2);
                ID2D1Brush* col = bat && b.onBrush != ac && !batMac ? b.onBrush : tx;
                if (!b.on && b.k == K_WIFI) tx->SetOpacity(0.4f);
                if (g_s.macIcons) {
                    D2D1_MATRIX_3X2_F old;
                    rt->GetTransform(&old);
                    const float z = s / 30.f;
                    rt->SetTransform(D2D1::Matrix3x2F::Scale(z, z, D2D1::Point2F(cx, m + s / 2)) * old);
                    MacIcon(rt, b.k, ir, col, b.k == K_VOL && g_mute[0], g_bat.pct, g_bat.charging);
                    rt->SetTransform(old);
                } else Text(rt, b.fmt, b.glyph, ir, col);
                tx->SetOpacity(1);
                if (bat && batNum) Text(rt, g_smallFmt, b.label, D2D1::RectF(0, m + s - 2, B, m + s + 13), tx);
                m += bat ? pBat : pSlot;
            }
        }
        for (auto sl = slots.rbegin(); sl != slots.rend(); ++sl) {  // last first: next is drawn before play, which shares its capsule
            if (sl->what != W_BTN) continue;
            Btn b = *sl->b;
            const float bh = btnLen(b);
            const bool batPc = b.k == K_BAT && batMac;
            const float tl = bh - btn;
            if (tl <= 0) b.label = nullptr;  // the other battery styles show their own number
            y = sl->at;
            D2D1_RECT_F rf = Rc(y, cx - btn / 2, y + bh, cx + btn / 2);
            int id = AddHit(rf, b.k, b.idx);
            at(y, y + bh);
            // Accent buttons: a toggle that is on gets a filled accent disc (a pill when it carries a label); one that is
            // off has none. Buttons that are not toggles keep a faint disc. Round shape = half the shorter side.
            bool toggle = b.k == K_MIC || b.k == K_VOL || b.k == K_CAF || b.k == K_WIFI || b.k == K_BT || b.k == K_DND || b.k == K_GAME ||
                          b.k == K_POMO || b.k == K_MEDIA || b.k == K_BRI;  // brightness is always on
            bool filled = discs && toggle && b.on;
            if (discs) {
                float ds = std::min(btn, bh) - 2, dcy = y + bh / 2;
                D2D1_RECT_F dr = b.label ? rf : Rc(dcy - ds / 2, cx - ds / 2, dcy + ds / 2, cx + ds / 2);
                float rad = std::min(dr.right - dr.left, dr.bottom - dr.top) / 2;
                bool media3 = b.k == K_MEDPREV || b.k == K_MEDIA || b.k == K_MEDNEXT;
                if (b.k == K_MEDNEXT) {  // previous, play and next share one capsule (this is the first of the three built)
                    D2D1_RECT_F cap = Rc(y - 2 * (btn + gap), cx - ds / 2, y + btn, cx + ds / 2);
                    Tint(rt, cap, onAcc ? g_s.text : g_s.accent, onAcc ? 0.1f : 0.24f, rad);  // clearly visible, like the clock pill
                }
                if (filled) Tint(rt, dr, onAcc ? g_s.text : g_s.accent, onAcc ? 0.24f : 0.95f, rad);  // on an accent island: the soft pill the active app has
                else if (!toggle && !media3 && b.k != K_BAT && !b.label) Tint(rt, dr, g_s.text, 0.08f, rad);  // the battery and the live numbers stand free, as on a Mac
                if (g_hover == id && !filled) Tint(rt, dr, g_s.text, 0.12f, rad);
            } else if (b.k == K_CAF && b.on) Tint(rt, rf, onAcc ? g_s.text : g_s.accent, 0.3f, 10);  // the cup glyph may not take a colour
            else if (g_hover == id) Tint(rt, rf, g_s.text, 0.12f, 10);
            ID2D1Brush* col = filled && !onAcc ? (ID2D1Brush*)bg : b.k == K_BAT ? (g_bat.charging && !(g_s.macIcons && !g_s.batStyle) ? (ID2D1Brush*)green : (ID2D1Brush*)tx) : b.on ? b.onBrush : tx;  // dark icon on the filled disc; the battery is green only while charging (the macOS one colours its own bar)
            bool mac = (g_s.macIcons && b.k != K_LSEND) || IsLiveKind(b.k) || b.k == K_LAUNCH || b.k == K_MEET || b.k == K_WALL || b.k == K_GAME;  // these have no Windows glyph
            auto icon = [&](D2D1_RECT_F r) {
                bool muted = b.k == K_VOL ? g_mute[0] : b.slash;
                D2D1_MATRIX_3X2_F old;
                rt->GetTransform(&old);
                float s = std::min(1.f, btn / 28.f);  // small buttons (menu-bar size) shrink the icon around its centre
                rt->SetTransform(D2D1::Matrix3x2F::Scale(s, s, D2D1::Point2F((r.left + r.right) / 2, (r.top + r.bottom) / 2)) * old);
                ID2D1SolidColorBrush* lt = nullptr;  // "icon only" style: tinted by load / weather
                if (!filled && IsLiveKind(b.k) && g_s.liveStyle == 1) rt->CreateSolidColorBrush(Ink(LiveTint(b.k), 4.5f), &lt);
                MacIcon(rt, b.k, r, lt ? (ID2D1Brush*)lt : col, muted, g_bat.pct, g_bat.charging);
                Rel(lt);
                rt->SetTransform(old);
            };
            if (b.label) {
                const float ti = hz && batPc ? tl : 0;  // the battery has its percent on the left
                const D2D1_RECT_F ir = Rc(y + ti, cx - btn / 2, y + ti + btn, cx + btn / 2);
                if (mac) icon(ir);
                else Text(rt, b.fmt, b.glyph, ir, col);
                Text(rt, g_smallFmt, b.label, ti ? Rc(y, 0, y + tl - textGap + 5, B) : hz ? Rc(y + btn + textGap - 5, 0, y + bh - 3, B) : Rc(y + btn - 2, 0, y + bh, B), col);
            } else {
                if (mac) icon(rf);
                else Text(rt, b.fmt, b.glyph, rf, col);
            }
            if (b.slash && !mac)
                rt->DrawLine(D2D1::Point2F(rf.left + 9, rf.top + 9), D2D1::Point2F(rf.right - 9, rf.bottom - 9), tx, 2);
        }
        Rel(warn);
        Rel(green);

        // apps, from the start of the bar, clipped before the stack
        // Every item's slot is a target; what is drawn is its spring-animated position, so icons slide when apps
        // open, close or reorder, and one highlight pill glides from the old active app to the new one.
        float appsTop = startM, appsEnd = M - endM;  // the free stretch the apps may use: from the block before them to the block after
        for (int r = 0; r < 3; r++)
            for (const Blk* o : seq[r]) {
                if (o == &bA || o->t == 'L') continue;
                if (o->at + o->len <= bA.at + 1) appsTop = std::max(appsTop, o->at + o->len + (o->t == 'S' ? 0 : 4));
                else if (o->at > bA.at) appsEnd = std::min(appsEnd, o->at);
            }
        if (bS.len > 0) {  // search: a magnifier, alone or in a wide box; either opens Spotlight
            const bool box = g_s.searchBtn == 2 && hz && sLen > item + gap;
            const float sw = box ? sBoxW : item;
            D2D1_RECT_F srf = Rc(bS.at, cx - item / 2, bS.at + sw, cx + item / 2);
            int sid = AddHit(srf, K_SEARCH, 0);
            at(bS.at, bS.at + sw);
            if (box || g_hover == sid || (g_spot.hwnd && g_spotHub)) Tint(rt, srf, g_s.text, g_hover == sid ? 0.2f : 0.1f, item / 2);
            DrawIco(rt, IC_SEARCH, Pt(bS.at + item / 2, cx), tx, std::min(1.f, isz / 24));
            if (box) Text(rt, g_smallFmt, L"Search", Rc(bS.at + item - 4, cx - item / 2, bS.at + sw - 6, cx + item / 2), tx);
            if (g_s.showShelf && !g_shelf.empty()) {  // how many files wait on the shelf
                const float br = std::max(6.f, isz * 0.24f);
                const D2D1_POINT_2F bc = Pt(bS.at + 5 + isz - br + 1, cx + isz / 2 - br + 1);
                ID2D1SolidColorBrush *fill = nullptr, *num = nullptr;
                rt->CreateSolidColorBrush(g_s.accent, &fill);
                rt->CreateSolidColorBrush(g_s.bg, &num);
                rt->FillEllipse(D2D1::Ellipse(bc, br, br), fill);
                const std::wstring n = g_shelf.size() > 9 ? L"9+" : std::to_wstring(g_shelf.size());
                Text(rt, g_smallFmt, n.c_str(), D2D1::RectF(bc.x - br - 2, bc.y - br, bc.x + br + 2, bc.y + br), num);
                Rel(fill);
                Rel(num);
            }
        }
        const float dotC = hz ? (side == 1 ? 3.f : B - 3) : (side == 2 ? B - 3 : 3.f);  // beside the screen edge
        if (noApps) { g_listRect = {}; g_nameSliding = false; } else {
        float ay = bA.at, listTop = ay;
        if (hz) g_listRect = {(LONG)appsTop, (LONG)oy, (LONG)(appsEnd - 4), (LONG)(B + oy)};
        else g_listRect = {(LONG)ox, (LONG)appsTop, (LONG)(B + ox), (LONG)(appsEnd - 4)};
        rt->PushAxisAlignedClip(Rc(appsTop, 0, appsEnd - 4, B), D2D1_ANTIALIAS_MODE_ALIASED);
        float activeY = -1, tys[256];
        for (size_t i = 0; i < g_apps.size() && i < 256; i++) {
            tys[i] = listTop + i * (item + gap) + (gi >= 0 && (int)i > gi ? extra : 0);
            if (g_apps[i].active) activeY = tys[i];
        }
        for (auto it = g_ay.begin(); it != g_ay.end();) {  // forget items that are gone
            bool live = std::any_of(g_apps.begin(), g_apps.end(), [&](const App& a) { return a.key == it->first; }) ||
                        (it->first.starts_with(L"file:") &&
                         std::find(g_files.begin(), g_files.end(), it->first.substr(5)) != g_files.end());
            if (!live) g_ayGap.erase(it->first);
            it = live ? std::next(it) : g_ay.erase(it);
        }
        if (activeY >= 0) Track(g_pillY, activeY - listTop);
        at(listTop + g_pillY.x, listTop + g_pillY.x + item + extra);
        float pillOp = std::clamp(Track(g_pillOp, activeY >= 0 ? 1.f : 0.f), 0.f, 1.f);
        // The pill is a bright version of the accent colour, easing to a new one when the accent changes
        static D2D1_COLOR_F pillCol = Bright(g_s.accent);
        D2D1_COLOR_F want = onAcc ? g_s.text : hy ? g_s.accent : Bright(g_s.accent);
        pillCol = D2D1::ColorF(pillCol.r + (want.r - pillCol.r) * 0.2f, pillCol.g + (want.g - pillCol.g) * 0.2f, pillCol.b + (want.b - pillCol.b) * 0.2f);
        if (onAcc) pillCol = want;  // on an accent island the colour is the plain dark or white, no easing between the two looks
        if (pillOp > 0.01f) {
            // One capsule holds the icon and, when shown, the app name: it grows and shrinks with the name's own spring
            float pl = item + (extra > 6 && g_fgName.size() ? extra + 2 : 0.f);
            D2D1_RECT_F pr = Rc(listTop + g_pillY.x, cx - item / 2, listTop + g_pillY.x + pl, cx + item / 2);
            Tint(rt, pr, pillCol, (onAcc || hy ? 0.22f : 0.5f) * pillOp, item / 2);
        }
        const float dotC = hz ? (side == 1 ? 3.f : B - 3) : (side == 2 ? B - 3 : 3.f);  // beside the screen edge
        for (size_t i = 0; !docked && i < g_apps.size() && i < 256; i++) {
            App& a = g_apps[i];
            // The slot (order) and the side of the name gap ease on their own springs; the island's start and the gap's width are
            // applied as they are (both already smooth), so icons never trail the island's edges when it grows or shrinks.
            const float slot = (float)i * (item + gap), after = gi >= 0 && (int)i > gi ? 1.f : 0.f;
            float y0 = listTop + Track(g_ay[a.key], slot) + Track(g_ayGap[a.key], after) * extra;
            D2D1_RECT_F rf = Rc(y0, cx - item / 2, y0 + item, cx + item / 2);
            int id = AddHit(rf, K_APP, (int)i);
            at(y0, y0 + item);
            if (!a.active && g_hover == id) Tint(rt, rf, g_s.text, 0.12f, 12);
            if (ID2D1Bitmap* bmp = IconBitmap(rt, a)) {
                float op = a.wins.empty() ? 0.75f : a.minimized ? 0.4f : 1.f;
                rt->DrawBitmap(bmp, Rc(y0 + 5, cx - isz / 2, y0 + 5 + isz, cx + isz / 2), op);
            }
            if (!a.profile.empty()) {  // a profile badge: a coloured disc with the profile's initial, at the icon's corner
                static const UINT kCols[] = {0xf38ba8, 0xfab387, 0xf9e2af, 0xa6e3a1, 0x94e2d5, 0xcba6f7};
                UINT hsh = 0;
                for (WCHAR c : a.profDir) hsh = hsh * 31 + c;
                float br = std::max(5.f, isz * 0.24f);
                D2D1_POINT_2F bc = Pt(y0 + 5 + isz - br + 1, cx + isz / 2 - br + 1);
                ID2D1SolidColorBrush *fill = nullptr, *ring = nullptr;
                rt->CreateSolidColorBrush(D2D1::ColorF(kCols[hsh % 6]), &fill);
                rt->CreateSolidColorBrush(g_s.bg, &ring);
                rt->FillEllipse(D2D1::Ellipse(bc, br + 1.2f, br + 1.2f), ring);
                rt->FillEllipse(D2D1::Ellipse(bc, br, br), fill);
                if (br >= 6.5f) {
                    WCHAR ini[2] = {(WCHAR)towupper(a.profile[0]), 0};
                    ring->SetColor(D2D1::ColorF(0x11111b));
                    Text(rt, g_smallFmt, ini, D2D1::RectF(bc.x - br, bc.y - br, bc.x + br, bc.y + br), ring);
                }
                Rel(fill);
                Rel(ring);
            }
            if (!a.wins.empty()) rt->FillEllipse(D2D1::Ellipse(Pt(y0 + item / 2, dotC), 2, 2), a.active ? ac : tx);
            if ((int)i == gi) nameY = y0;
            ay = tys[i] + item + gap + ((int)i == gi && gi == (int)std::min<size_t>(g_apps.size(), 256) - 1 ? extra : 0);
        }
        // pinned files and folders, after a divider
        if (!g_files.empty()) {
            if (!g_apps.empty() && !docked) {
                ay += 4;
                rt->DrawLine(Pt(ay, cx - 12), Pt(ay, cx + 12), tx, 1);
                ay += 10;
            }
            for (size_t i = 0; i < g_files.size(); i++) {
                App fa;
                fa.key = L"file:" + g_files[i];
                fa.exe = g_files[i];
                float y0 = listTop + Track(g_ay[fa.key], ay - listTop);  // relative to the list, like the apps
                D2D1_RECT_F rf = Rc(y0, cx - item / 2, y0 + item, cx + item / 2);
                int id = AddHit(rf, K_FILE, (int)i);
                at(y0, y0 + item);
                if (g_hover == id) Tint(rt, rf, g_s.text, 0.12f, 12);
                if (ID2D1Bitmap* bmp = IconBitmap(rt, fa))
                    rt->DrawBitmap(bmp, Rc(y0 + 5, cx - isz / 2, y0 + 5 + isz, cx + isz / 2), 0.9f);
                ay += item + gap;
            }
        }
        // The active app's name sits beside its icon (icons after it make room). When the app changes, the old name morphs
        // into the new one: both are stretched to one in-between width while one fades into the other.
        if (gi >= 0 && extra > 6 && g_nameFmt) {
            float ns = nameY + item + 2;
            at(ns, ns + extra);
            AddHit(Rc(ns, cx - 16, ns + extra - 2, cx + 16), K_APP, gi);  // the title is a target too: right-click opens the app menu
            float p = std::clamp((float)(NowMs() - g_nameT0) / g_s.nameMorphMs, 0.f, 1.f);
            g_nameSliding = p < 1;
            float e = p * p * (3 - 2 * p);
            const D2D1_COLOR_F c = pillCol;
            ID2D1SolidColorBrush* ink2 = nullptr;
            rt->CreateSolidColorBrush(c, &ink2);
            rt->PushAxisAlignedClip(Rc(ns, 0, ns + extra - 2, B), D2D1_ANTIALIAS_MODE_ALIASED);
            const bool from = p < 1 && !g_namePrev.empty();
            const float wCur = g_nameW + 14, wPrev = from ? g_namePrevW + 14 : wCur, wNow = wPrev + (wCur - wPrev) * e;
            const float squash = 1 - .3f * sinf(p * 3.14159f);  // thinnest half way, where the two shapes meet
            auto one = [&](const std::wstring& s, float w, float alpha) {
                const float mid = ns + wNow / 2;
                const D2D1_POINT_2F at2 = hz ? D2D1::Point2F(mid, cx) : D2D1::Point2F(cx, mid);
                const D2D1_RECT_F nr = D2D1::RectF(at2.x - w / 2, at2.y - 16, at2.x + w / 2, at2.y + 16);
                D2D1_MATRIX_3X2_F m = D2D1::Matrix3x2F::Scale(std::clamp(wNow / w, .4f, 2.5f), squash, at2);
                if (!hz) m = m * D2D1::Matrix3x2F::Rotation(-90, at2);  // reads bottom to top
                rt->SetTransform(m * D2D1::Matrix3x2F::Translation(ox, oy));
                ink2->SetColor(onAcc ? c : hy ? g_s.text : D2D1::ColorF(c.r * 0.35f + 0.65f, c.g * 0.35f + 0.65f, c.b * 0.35f + 0.65f));
                ink2->SetOpacity(alpha);
                Text(rt, g_nameFmt, s.c_str(), nr, ink2);
                rt->SetTransform(D2D1::Matrix3x2F::Translation(ox, oy));
            };
            one(g_nameCur, wCur, from || p >= 1 ? e : p);
            if (from) one(g_namePrev, wPrev, 1 - e);
            rt->PopAxisAlignedClip();
            Rel(ink2);
        } else {
            g_nameSliding = false;
        }
        rt->PopAxisAlignedClip();
        }

    }
    Rel(bg); Rel(tx); Rel(ac);
    rt->SetTransform(D2D1::Matrix3x2F::Identity());
    if (FAILED(rt->EndDraw())) Wh_Log(L"EndDraw failed");

    // Auto-hide slides the bar window off its edge
    int slide = bar ? (int)((1 - g_barT) * (hz ? H : W) + 0.5f) : 0;
    int dx = side == 0 ? -slide : side == 2 ? slide : 0, dy = side == 1 ? -slide : side == 3 ? slide : 0;
    POINT pos{st.rc.left + dx, st.rc.top + dy}, src{0, 0};
    SIZE sz{W, H};
    BLENDFUNCTION bf{AC_SRC_OVER, 0, g_stripA, AC_SRC_ALPHA};
    UpdateLayeredWindow(st.hwnd, nullptr, &pos, &sz, st.mdc, &src, 0, &bf, ULW_ALPHA);
}

// ---------------------------------------------------------------- the other screens
// Each has the frame and a smaller bar: the desktop dots, the windows open on that screen, and the clock. One DrawStrip draws every
// bar; what belongs to a single bar (its apps, icons, springs, targets) is swapped in while it is that bar's turn.
struct BarState {
    std::vector<Hit> hits;
    int hover = -1;
    std::vector<App> apps;
    std::vector<std::wstring> order, trayPins, files;  // the last two stay empty: no tray apps or pinned files there
    std::vector<Kind> btnOrder;                        // empty too: no quick-settings buttons
    std::map<std::wstring, ID2D1Bitmap*> bmp;
    std::map<std::wstring, Anim> ay, ayGap;
    Anim pillY, pillOp, deskA, ringA[4], nameLen;
    std::wstring nameCur, namePrev, gapKey;
    float nameW = 0, namePrevW = 0;
    double nameT0 = 0;
    bool nameSliding = false;
    RECT listRect{};
};
struct Screen2 {
    HMONITOR mon;
    RECT rc;
    Strip s[4];
    BarState b;
    bool shown = true, cover = false;  // cover: a full-screen window is in front there
};
static std::vector<std::unique_ptr<Screen2>> g_more;
static int g_away;  // another bar's state is swapped in: the main bar's messages wait
struct OnScreen {
    BarState& b;
    OnScreen(BarState& x) : b(x) { g_away++; Swap(); }
    ~OnScreen() { Swap(); g_away--; }
    void Swap() {
        std::swap(b.hits, g_hits); std::swap(b.hover, g_hover); std::swap(b.apps, g_apps); std::swap(b.order, g_order);
        std::swap(b.trayPins, g_trayPins); std::swap(b.files, g_files); std::swap(b.btnOrder, g_btnOrder); std::swap(b.bmp, g_bmp);
        std::swap(b.ay, g_ay); std::swap(b.ayGap, g_ayGap); std::swap(b.pillY, g_pillY); std::swap(b.pillOp, g_pillOp);
        std::swap(b.deskA, g_deskA); std::swap(b.ringA, g_ringA); std::swap(b.nameLen, g_nameLen);
        std::swap(b.nameCur, g_nameCur); std::swap(b.namePrev, g_namePrev); std::swap(b.gapKey, g_gapKey);
        std::swap(b.nameW, g_nameW); std::swap(b.namePrevW, g_namePrevW); std::swap(b.nameT0, g_nameT0);
        std::swap(b.nameSliding, g_nameSliding); std::swap(b.listRect, g_listRect);
    }
};
static int ScreenOf(HWND h) {  // -1 the main screen
    const HMONITOR m = MonitorFromWindow(h, MONITOR_DEFAULTTONEAREST);
    for (size_t i = 0; i < g_more.size(); i++) if (g_more[i]->mon == m) return (int)i;
    return -1;
}

static void AnimsKick() {  // targets moved: run the frame timer until every spring has settled
    if (g_animOn || !AnimsUnsettled()) return;
    g_animOn = true;
    g_animLast = NowMs();
    FrameKick();
}
static void RedrawMore() {
    if (g_away) return;
    for (auto& m : g_more) {
        if (!m->shown || !m->s[0].hwnd) continue;
        OnScreen on(m->b);
        DrawStrip(m->s[0]);
        AnimsKick();
    }
}
static void Redraw(bool more = true) {
    if (g_shown && g_strips[0].hwnd) {
        DrawStrip(g_strips[0]);  // only the sidebar changes at runtime
        AnimsKick();
    }
    if (more) RedrawMore();
}
static void FramesDraw() {  // the thin frame windows, on every screen
    for (int i = 1; i < 4; i++) if (g_shown && g_strips[i].hwnd) DrawStrip(g_strips[i]);
    for (auto& m : g_more) for (int i = 1; i < 4; i++) if (m->shown && m->s[i].hwnd) DrawStrip(m->s[i]);
}

// The icons of every bar. With one screen that is all windows; with more, each bar has those of its own screen (pinned apps stay on the main one).
static bool RefreshApps() {
    std::vector<std::pair<std::wstring, HWND>> all;
    EnumWindows(EnumProc, (LPARAM)&all);
    if (g_more.empty()) return AppsFrom(all, true);
    std::vector<std::vector<std::pair<std::wstring, HWND>>> on(g_more.size() + 1);
    for (auto& w : all) on[ScreenOf(w.second) + 1].push_back(w);
    bool ch = AppsFrom(on[0], true);
    for (size_t i = 0; i < g_more.size(); i++) {
        Screen2& m = *g_more[i];
        m.cover = false;
        for (auto& w : on[i + 1]) {  // the front one decides
            if (IsIconic(w.second)) continue;
            RECT r;
            m.cover = GetWindowRect(w.second, &r) && EqualRect(&r, &m.rc);
            break;
        }
        OnScreen o(m.b);
        ch |= AppsFrom(on[i + 1], false);
    }
    return ch;
}

// Runs the timer as fast as the bubbles need it: every frame while one opens, closes or fills up, half that for the slow movement of
// the water or a ring that goes round, not at all for a ring that stands still.
static void ActTimer() {
    static UINT cur;
    bool slow = false, fast = false;
    for (const Job& j : g_job) {
        if (!j.show && j.a == 0) continue;
        fast |= j.a != (j.show ? 1.f : 0.f) || j.st == AS_ERROR || (j.target >= 0 && fabsf(j.target - j.fill) > .004f);
        slow |= g_s.actStyle == 1 || j.target < 0 || j.st == AS_PAUSED;
    }
    const UINT iv = fast ? 10 : slow ? 33 : 0;
    if (!g_strips[0].hwnd || (g_actTimer ? iv == cur : !iv)) return;
    cur = iv;
    g_actTimer = iv != 0;
    if (iv) SetTimer(g_strips[0].hwnd, ID_ACT, iv, nullptr);
    else KillTimer(g_strips[0].hwnd, ID_ACT);
}

// Called from the refresh tick: what each job is doing now. The timer runs only while a bubble moves.
static void ActUpdate(int tick) {
    const ULONGLONG now = GetTickCount64();
    if (!g_s.actStyle) g_dlOn = g_dlPaused = g_cpOn = g_cpWin = g_busyOn = false;
    else {
        if (!g_s.actDownload) g_dlOn = g_dlPaused = false;
        if (!g_s.actBusy) g_busyOn = false;
        if (!g_s.actCopy) { g_cpOn = g_cpWin = false; g_copyPct = -1; }
        if (g_busyOn && tick % 4 == 2) TermScan();
    }
    float noPct = -1, termPct;
    if (!g_busyOn) memcpy((void*)&g_termPctBits, &noPct, sizeof(LONG));
#ifdef SIDEBAR_FAKE  // test build: a pretend copy that climbs 0..100% over 20 s, then waits 6 s and repeats
    { ULONGLONG ph = now % 26000; g_cpWin = ph < 20500; g_copyPct = g_cpWin ? std::min(1.f, ph / 20000.f) : -1; }
#endif
    { LONG b = g_termPctBits; memcpy(&termPct, &b, sizeof(termPct)); }
    const bool on[ACT_N] = {false, g_s.actStyle && g_s.actCharge && g_bat.present && g_bat.charging, g_dlOn || g_dlPaused, g_cpOn || g_cpWin, g_busyOn};
    // The real progress, where something reports it: the charge level, an Explorer copy window, the percentage on a terminal screen
    const float pcts[ACT_N] = {-1, g_bat.pct / 100.f, -1, g_copyPct, termPct};
    for (int k = 1; k < ACT_N; k++) {
        Job& j = g_job[k];
        // Anti-flicker: a detector that misses for a tick or two (Explorer busy, a CPU dip, a title without a number) must not
        // restart the fill or play the end, so the job and its percentage are held for a short grace period.
        bool is = on[k];
        if (is) j.lost = 0;
        else if (j.on && k != ACT_CHARGE && g_s.actStyle && j.st == AS_RUN && ++j.lost <= 3) is = true;
        float pct = on[k] ? pcts[k] : -1;
        if (pct >= 0) j.lostPct = 0;
        else if (is && j.on && j.last >= 0 && j.last < 1 && ++j.lostPct <= 6) pct = j.last;
        if (is) {
            if (!j.on) { j.since = now; j.last = -1; j.lostPct = 0; if (j.a < .01f) j.fill = 0; }
            if (pct >= 0) j.last = pct;
            j.st = k == ACT_DOWNLOAD && !g_dlOn ? AS_PAUSED : AS_RUN;  // a stalled download breathes yellow
        } else if (j.on && k != ACT_CHARGE && g_s.actStyle && now - j.since >= 2500) {
            // a run that lasted a while is over: finished, failed or canceled (a copy closed early, a partial download that was deleted)
            const bool canceled = (k == ACT_COPY && j.last >= 0 && j.last < .9f) || (k == ACT_DOWNLOAD && !DownloadFinished());
            j.st = k == ACT_BUSY && g_termErr ? AS_ERROR : canceled ? AS_CANCEL : AS_DONE;
            j.endT = now;
            if (j.st == AS_DONE) CharCheer();  // a download, copy or terminal job finished
        }
        const bool ending = !is && j.Ending() && now - j.endT < (j.st == AS_DONE ? 1500u : j.st == AS_ERROR ? 1800u : 900u);
        j.on = is;
        j.show = is || ending;
        if (is) j.target = pct;
        else if (ending) j.target = j.st == AS_CANCEL ? 0.f : 1.f;  // else it fades out as it is
    }
    ActTimer();
}

static void ActStep() {
    static ULONGLONG last;
    const ULONGLONG now = GetTickCount64();
    const float dt = std::min((now - last) / 1000.f, .05f);  // the first step after a pause is a short one
    last = now;
    for (Job& j : g_job) {
        const float to = j.show ? 1.f : 0.f;
        j.a += (to - j.a) * std::min(1.f, dt * 9);
        if (fabsf(to - j.a) < .01f) j.a = to;
        if (j.a == 0 && !j.show) j.st = AS_RUN;
        if (j.target >= 0) j.fill += (j.target - j.fill) * std::min(1.f, dt * (j.st == AS_CANCEL ? 5.f : 8.f));  // glides to the real value
    }
    if (g_shown && !FramesOn()) DrawStrip(g_strips[0]);
    ActTimer();
}

// ---------------------------------------------------------------- strips
static void CreateBuffers(Strip& st) {
    int W = st.rc.right - st.rc.left, H = st.rc.bottom - st.rc.top;
    HDC sdc = GetDC(nullptr);
    st.mdc = CreateCompatibleDC(sdc);
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = W;
    bi.bmiHeader.biHeight = -H;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits;
    st.dib = CreateDIBSection(sdc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    st.old = (HBITMAP)SelectObject(st.mdc, st.dib);
    ReleaseDC(nullptr, sdc);
    D2D1_RENDER_TARGET_PROPERTIES p = D2D1::RenderTargetProperties(
        D2D1_RENDER_TARGET_TYPE_SOFTWARE, D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED),
        0, 0, D2D1_RENDER_TARGET_USAGE_GDI_COMPATIBLE);
    g_d2d->CreateDCRenderTarget(&p, &st.rt);
}

static void FreeBuffers(Strip& st) {
    if (st.edge == 0) ClearIcons();  // bitmaps belong to this render target
    if (st.edge == 4) { for (auto& [k, b] : g_panelBmp) b->Release(); g_panelBmp.clear(); }
    GlassDrop(st.rt);
    Rel(st.rt);
    if (st.mdc) { SelectObject(st.mdc, st.old); DeleteDC(st.mdc); st.mdc = nullptr; }
    if (st.dib) { DeleteObject(st.dib); st.dib = nullptr; }
}


// ---------------------------------------------------------------- tray apps
// Windows 11 keeps tray icons inside its own XAML taskbar, which is not readable while that taskbar is hidden. What
// is available is Windows' own list of apps that ever put an icon in the tray (HKCU\Control Panel\NotifyIconSettings).
// Filtered to the ones running now, it is the list shown here; a click brings the app forward (or starts it).
// shortcut: no live tooltip, state or tray menu; the app's own window stands in for them.
struct TrayApp { std::wstring exe, name; };
static std::vector<TrayApp> g_tray;

static std::wstring ResolveKnownPath(const std::wstring& p) {  // "{FOLDERID}\rest" -> a real path
    if (p.empty() || p[0] != L'{') return p;
    size_t e = p.find(L'}');
    GUID g;
    PWSTR dir = nullptr;
    if (e == std::wstring::npos || FAILED(CLSIDFromString(p.substr(0, e + 1).c_str(), &g)) ||
        FAILED(SHGetKnownFolderPath(g, 0, nullptr, &dir)))
        return L"";
    std::wstring r = std::wstring(dir) + p.substr(e + 1);
    CoTaskMemFree(dir);
    return r;
}

static std::wstring FileNameLower(std::wstring p) {
    size_t s = p.find_last_of(L"\\/");
    if (s != std::wstring::npos) p = p.substr(s + 1);
    for (auto& c : p) c = towlower(c);
    return p;
}

static void ReadTray() {
    std::vector<std::wstring> running;
    if (HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0); snap != INVALID_HANDLE_VALUE) {
        PROCESSENTRY32W pe{sizeof(pe)};
        for (BOOL ok = Process32FirstW(snap, &pe); ok; ok = Process32NextW(snap, &pe)) running.push_back(FileNameLower(pe.szExeFile));
        CloseHandle(snap);
    }
    std::vector<TrayApp> out;
    HKEY key;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Control Panel\\NotifyIconSettings", 0, KEY_READ, &key) == ERROR_SUCCESS) {
        WCHAR sub[64];
        for (DWORD i = 0; RegEnumKeyW(key, i, sub, ARRAYSIZE(sub)) == ERROR_SUCCESS; i++) {
            WCHAR path[MAX_PATH] = L"";
            DWORD n = sizeof(path);
            if (RegGetValueW(key, sub, L"ExecutablePath", RRF_RT_REG_SZ, nullptr, path, &n) != ERROR_SUCCESS) continue;
            std::wstring exe = ResolveKnownPath(path), fn = FileNameLower(exe);
            if (exe.empty() || fn == L"explorer.exe" || fn == L"sidebar.exe") continue;
            if (std::find(running.begin(), running.end(), fn) == running.end()) continue;
            bool dup = false;
            for (auto& t : out) if (FileNameLower(t.exe) == fn) dup = true;  // several entries per app are normal
            if (!dup) out.push_back({exe, AppDisplayName(exe, nullptr)});
        }
        RegCloseKey(key);
    }
    std::sort(out.begin(), out.end(), [](const TrayApp& a, const TrayApp& b) { return _wcsicmp(a.name.c_str(), b.name.c_str()) < 0; });
    g_tray.swap(out);
}

// Drives that can be pulled out: removable ones (pendrive, card) and fixed disks on a USB bus (external hard disk).
struct EjDrive { WCHAR letter; std::wstring name; };
static std::vector<EjDrive> g_drv;
static int g_printers;
static std::wstring g_ejMsg;  // result of the last eject, shown as a line in the flyout

static bool IsUsbDisk(WCHAR l) {
    WCHAR path[] = {92, 92, L'.', 92, l, L':', 0};
    HANDLE h = CreateFileW(path, 0, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    STORAGE_PROPERTY_QUERY q{};
    q.PropertyId = StorageDeviceProperty;
    q.QueryType = PropertyStandardQuery;
    BYTE buf[1024];
    DWORD n = 0;
    bool usb = DeviceIoControl(h, IOCTL_STORAGE_QUERY_PROPERTY, &q, sizeof q, buf, sizeof buf, &n, nullptr) &&
               ((STORAGE_DEVICE_DESCRIPTOR*)buf)->BusType == BusTypeUsb;
    CloseHandle(h);
    return usb;
}

static void ReadDrives() {
    std::vector<EjDrive> out;
    DWORD mask = GetLogicalDrives();
    for (int i = 0; i < 26; i++) {
        if (!(mask >> i & 1)) continue;
        WCHAR l = (WCHAR)(L'A' + i), root[] = {l, L':', 92, 0};
        UINT t = GetDriveTypeW(root);
        if (t != DRIVE_REMOVABLE && !(t == DRIVE_FIXED && l != L'C' && IsUsbDisk(l))) continue;
        WCHAR vol[64] = L"";
        GetVolumeInformationW(root, vol, ARRAYSIZE(vol), nullptr, nullptr, nullptr, nullptr, 0);
        out.push_back({l, vol[0] ? vol : L"Removable disk"});
    }
    g_drv.swap(out);
    DWORD need = 0, got = 0;
    EnumPrintersW(PRINTER_ENUM_LOCAL | PRINTER_ENUM_CONNECTIONS, nullptr, 4, nullptr, 0, &need, &got);
    std::vector<BYTE> pb(need ? need : 1);
    got = 0;
    g_printers = need && EnumPrintersW(PRINTER_ENUM_LOCAL | PRINTER_ENUM_CONNECTIONS, nullptr, 4, pb.data(), need, &need, &got) ? (int)got : 0;
}

// Lock, dismount and eject the volume like Explorer's "Eject". If Windows refuses the volume handle (no rights),
// Explorer's own Eject verb, which does the same with its own rights, is run instead.
static void EjectDrive(WCHAR l) {
    WCHAR path[] = {92, 92, L'.', 92, l, L':', 0}, root[] = {l, L':', 92, 0};
    bool ok = false;
    HANDLE h = CreateFileW(path, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
    if (h != INVALID_HANDLE_VALUE) {
        DWORD n;
        bool locked = false;
        for (int i = 0; i < 4 && !locked; i++) {
            locked = DeviceIoControl(h, FSCTL_LOCK_VOLUME, nullptr, 0, nullptr, 0, &n, nullptr) != 0;
            if (!locked) Sleep(250);
        }
        if (locked) {
            DeviceIoControl(h, FSCTL_DISMOUNT_VOLUME, nullptr, 0, nullptr, 0, &n, nullptr);
            PREVENT_MEDIA_REMOVAL pm{FALSE};
            DeviceIoControl(h, IOCTL_STORAGE_MEDIA_REMOVAL, &pm, sizeof pm, nullptr, 0, &n, nullptr);
            DeviceIoControl(h, IOCTL_STORAGE_EJECT_MEDIA, nullptr, 0, nullptr, 0, &n, nullptr);
            ok = true;  // a hard disk cannot eject its media, but the volume is dismounted: safe to unplug
        }
        CloseHandle(h);
    } else {
        WCHAR a[220];
        swprintf_s(a, L"-NoProfile -WindowStyle Hidden -Command \"(New-Object -ComObject Shell.Application).Namespace(17).ParseName('%c:').InvokeVerb('Eject')\"", l);
        ok = (INT_PTR)ShellExecuteW(nullptr, L"open", L"powershell.exe", a, nullptr, SW_HIDE) > 32;
        Sleep(2000);
        if (GetFileAttributesW(root) != INVALID_FILE_ATTRIBUTES) ok = false;  // still there: in use
    }
    g_ejMsg = std::wstring(1, l) + (ok ? L": is safe to remove" : L": is in use, close its files first");
}

static void OpenTrayApp(const std::wstring& exe) {
    std::wstring fn = FileNameLower(exe);
    for (auto& a : g_apps)
        if (!a.wins.empty() && FileNameLower(a.exe) == fn) { FocusSoon(a.wins[0]); return; }
    for (auto& m : g_more) for (auto& a : m->b.apps)
        if (!a.wins.empty() && FileNameLower(a.exe) == fn) { FocusSoon(a.wins[0]); return; }
    ShellRun(L"open", exe, nullptr);  // no window: let the app show itself
}

// Right-click menu of a tray app (a tray row or its pinned icon on the bar).
// shortcut: this is the bar's own menu; the app's real tray menu cannot be reached, Windows 11 keeps tray icons inside Explorer.
static void TrayMenu(HWND owner, std::wstring exe) {  // by value: the list it came from may be rebuilt while the menu is open
    HMENU m = CreatePopupMenu();
    auto pin = std::find(g_trayPins.begin(), g_trayPins.end(), exe);
    AppendMenuW(m, MF_STRING, 1, L"Open");
    AppendMenuW(m, MF_STRING, 2, pin == g_trayPins.end() ? L"Pin to bar" : L"Unpin from bar");
    AppendMenuW(m, MF_STRING, 3, L"Open file location");
    AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(m, MF_STRING, 4, L"End task");
    POINT p;
    GetCursorPos(&p);
    SetForegroundWindow(owner);
    int c = TrackPopupMenu(m, TPM_RETURNCMD | TPM_RIGHTBUTTON, p.x, p.y, 0, owner, nullptr);
    DestroyMenu(m);
    if (c == 1) OpenTrayApp(exe);
    else if (c == 2) {
        if (pin == g_trayPins.end()) g_trayPins.push_back(exe); else g_trayPins.erase(pin);
        SaveTrayPins();
        Redraw();
    } else if (c == 3) {
        std::wstring arg = L"/select,\"" + exe + L"\"";
        ShellExecuteW(nullptr, L"open", L"explorer.exe", arg.c_str(), nullptr, SW_SHOWNORMAL);
    } else if (c == 4) {
        std::wstring arg = L"/f /im \"" + std::wstring(PathFindFileNameW(exe.c_str())) + L"\"";
        ShellExecuteW(nullptr, L"open", L"taskkill", arg.c_str(), nullptr, SW_HIDE);
    }
}

// ---------------------------------------------------------------- flyout: macOS-style control panels
// A panel is a list of rows (title, slider, switch, item, label) rebuilt from live state on every draw.
static void SendWinKey(WORD vk);

enum RowType { R_TITLE, R_SLIDER, R_TOGGLE, R_ITEM, R_LABEL, R_CAL, R_MEDIA, R_CLOCK, R_GRAPH, R_BAR, R_TILES };
enum Act { A_NONE, A_VOL, A_VOLMUTE, A_MIC, A_MICMUTE, A_BRI, A_CAFTOG, A_CAFDUR, A_WIFITOG, A_NET, A_BTQS, A_URL,
          A_LAUNCH, A_OPENFILE, A_APPPIN, A_APPNEW, A_APPADMIN, A_APPFOLDER, A_APPCLOSE, A_APPKILL, A_MEDPREV, A_MEDPLAY, A_MEDNEXT, A_POMOGO, A_POMOSKIP, A_POMORESET, A_DNDTOG, A_TRAYOPEN, A_EJECT, A_WMIN, A_WMAX, A_WTOP, A_BARSET, A_AUDDEV,
          A_OPTRATE, A_OPTUNIT, A_HIDEBTN, A_WXREFRESH, A_LAUNCHRUN, A_LAUNCHADMIN, A_LAUNCHDIR, A_SETTINGS, A_MEETJOIN, A_MEETEDIT, A_MEETSET, A_WSOPEN, A_WSSAVE, A_PANEL };
struct Row {
    RowType type = R_LABEL;
    std::wstring text, sub, url, exe;  // exe: draw this app's icon in front of the text
    PCWSTR glyph = nullptr;
    float val = 0;
    bool on = false;
    Act act = A_NONE;
    int arg = 0;
    float y = 0, h = 0;
};
struct Net { std::wstring ssid, profile; int quality; bool secured, connected, known; };
struct BtDev { std::wstring name; bool connected; };

struct QsTile { Kind k; std::wstring text; bool on, more; };  // more: an arrow opens the button's own flyout
static std::vector<QsTile> g_qs;  // two to a row
static int g_qsHot = -1;          // the tile under the pointer, twice its number, plus one on its arrow
static std::vector<Row> g_rows;
static bool g_panelDetail;  // the open flyout is the right-click details version
static std::vector<Net> g_nets;
static bool g_netsBlind;  // Windows 11 24H2 returns no network names to desktop apps while Location access is off
static std::vector<BtDev> g_btDevs;
static int g_drag = -1, g_rowHover = -1, g_bri = -1;
static int g_medHot;  // the media button under the pointer: -1 previous, 0 play, 1 next
static ULONGLONG g_cafEnd;  // when a timed caffeine ends, 0 = until turned off
static int g_cafMin;        // the duration picked, 0 = until turned off
static const float kPanelW = 300, kTrackL = 52, kTrackPad = 22;

static void SetCaffeine(bool on, int minutes) {
    g_caffeine = on;
    g_cafMin = minutes;
    g_cafEnd = on && minutes ? GetTickCount64() + (ULONGLONG)minutes * 60000 : 0;
    ApplyCaffeine();
}

static void AudioSetLevel(int i, float v) {
    g_audAt = GetTickCount64();
    if (IAudioEndpointVolume* e = Endpoint(i ? eCapture : eRender)) {
        e->SetMasterVolumeLevelScalar(std::clamp(v, 0.f, 1.f), nullptr);
        e->Release();
    }
}

static std::wstring Utf8(const UCHAR* s, ULONG n) {
    if (!n) return L"";
    int len = MultiByteToWideChar(CP_UTF8, 0, (PCSTR)s, (int)n, nullptr, 0);
    std::wstring w(len, 0);
    MultiByteToWideChar(CP_UTF8, 0, (PCSTR)s, (int)n, w.data(), len);
    return w;
}

static void ReadNetworks() {
    g_nets.clear();
    g_netsBlind = false;
    if (!g_wlan || !g_wlanGuidOk) return;
    WLAN_AVAILABLE_NETWORK_LIST* list = nullptr;
    if (WlanGetAvailableNetworkList(g_wlan, &g_wlanGuid, 0, nullptr, &list) != ERROR_SUCCESS) { g_netsBlind = g_wifiOn; return; }
    for (DWORD i = 0; i < list->dwNumberOfItems; i++) {
        const WLAN_AVAILABLE_NETWORK& n = list->Network[i];
        Net x{Utf8(n.dot11Ssid.ucSSID, n.dot11Ssid.uSSIDLength), n.strProfileName, (int)n.wlanSignalQuality,
              n.bSecurityEnabled != 0, (n.dwFlags & WLAN_AVAILABLE_NETWORK_CONNECTED) != 0,
              (n.dwFlags & WLAN_AVAILABLE_NETWORK_HAS_PROFILE) != 0};
        if (x.ssid.empty()) { g_netsBlind = true; continue; }
        if (x.ssid == g_wifiSsid) x.connected = true;  // the scan list can lag behind a reconnect
        auto dup = std::find_if(g_nets.begin(), g_nets.end(), [&](const Net& o) { return o.ssid == x.ssid; });
        if (dup == g_nets.end()) g_nets.push_back(x);
        else if (x.quality > dup->quality || x.connected) *dup = x;
    }
    if (!list->dwNumberOfItems && g_wifiOn) g_netsBlind = true;
    WlanFreeMemory(list);
    std::sort(g_nets.begin(), g_nets.end(), [](const Net& a, const Net& b) {
        return a.connected != b.connected ? a.connected : a.quality > b.quality;
    });
    if (g_nets.size() > 7) g_nets.resize(7);
}

static void ReadBtDevices() {
    g_btDevs.clear();
    BLUETOOTH_DEVICE_SEARCH_PARAMS sp{sizeof(sp)};
    sp.fReturnAuthenticated = TRUE;
    sp.fReturnConnected = TRUE;
    BLUETOOTH_DEVICE_INFO di{sizeof(di)};
    HBLUETOOTH_DEVICE_FIND f = BluetoothFindFirstDevice(&sp, &di);
    if (!f) return;
    do {
        if (di.szName[0]) g_btDevs.push_back({di.szName, di.fConnected != 0});
    } while (BluetoothFindNextDevice(f, &di));
    BluetoothFindDeviceClose(f);
    std::stable_sort(g_btDevs.begin(), g_btDevs.end(), [](const BtDev& a, const BtDev& b) { return a.connected > b.connected; });
    if (g_btDevs.size() > 7) g_btDevs.resize(7);
}

// ---- right-click menu of a running app: its processes, memory and CPU
static std::wstring g_menuKey;  // the app the menu is open for
static double g_stMb, g_stCpu = -1;
static int g_stN;
static ULONGLONG g_stPrevProc, g_stPrevWall;

static std::wstring ImageOf(DWORD pid) {
    std::wstring r;
    if (HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid)) {
        WCHAR b[MAX_PATH * 2];
        DWORD n = ARRAYSIZE(b);
        if (QueryFullProcessImageNameW(h, 0, b, &n)) r = b;
        CloseHandle(h);
    }
    return r;
}

// Every process of an app: those running its exe, plus its windows' owners (never the UWP frame host, which is shared)
static std::vector<DWORD> AppPids(const App& a) {
    std::vector<DWORD> v;
    auto add = [&](DWORD p) { if (p && std::find(v.begin(), v.end(), p) == v.end()) v.push_back(p); };
    for (HWND w : a.wins) {
        DWORD p = 0;
        GetWindowThreadProcessId(w, &p);
        std::wstring img = ImageOf(p);
        if (!img.empty() && _wcsicmp(PathFindFileNameW(img.c_str()), L"ApplicationFrameHost.exe") != 0) add(p);
    }
    if (!a.exe.empty()) {
        HANDLE s = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
        PROCESSENTRY32W e{sizeof(e)};
        std::wstring base = PathFindFileNameW(a.exe.c_str());
        if (s != INVALID_HANDLE_VALUE) {
            for (bool ok = Process32FirstW(s, &e); ok; ok = Process32NextW(s, &e))
                if (_wcsicmp(e.szExeFile, base.c_str()) == 0 && _wcsicmp(ImageOf(e.th32ProcessID).c_str(), a.exe.c_str()) == 0)
                    add(e.th32ProcessID);
            CloseHandle(s);
        }
    }
    return v;
}

static const App* MenuApp() {
    for (auto& x : g_apps) if (x.key == g_menuKey) return &x;
    return nullptr;
}

// Working set and CPU share (since the last sample) of the menu's app
static void SampleApp(bool first) {
    const App* a = MenuApp();
    if (first) { g_stCpu = -1; g_stPrevProc = 0; g_stPrevWall = 0; }
    g_stMb = 0; g_stN = 0;
    if (!a || a->wins.empty()) return;
    ULONGLONG total = 0;
    for (DWORD pid : AppPids(*a)) {
        HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
        if (!h) continue;
        PROCESS_MEMORY_COUNTERS pmc{sizeof(pmc)};
        if (GetProcessMemoryInfo(h, &pmc, sizeof(pmc))) g_stMb += pmc.WorkingSetSize / 1048576.0;
        FILETIME c, e, k, u;
        if (GetProcessTimes(h, &c, &e, &k, &u))
            total += (((ULONGLONG)k.dwHighDateTime << 32) | k.dwLowDateTime) + (((ULONGLONG)u.dwHighDateTime << 32) | u.dwLowDateTime);
        CloseHandle(h);
        g_stN++;
    }
    ULONGLONG wall = GetTickCount64();
    SYSTEM_INFO si;
    GetSystemInfo(&si);
    if (g_stPrevWall && wall > g_stPrevWall && total >= g_stPrevProc)
        g_stCpu = std::min(100.0, (total - g_stPrevProc) / 10000.0 / (wall - g_stPrevWall) / si.dwNumberOfProcessors * 100);
    g_stPrevProc = total;
    g_stPrevWall = wall;
}

static void KillApp(const App& a) {
    for (DWORD pid : AppPids(a))
        if (HANDLE h = OpenProcess(PROCESS_TERMINATE, FALSE, pid)) { TerminateProcess(h, 1); CloseHandle(h); }
}

static std::wstring QtNotesPath();
static std::wstring QtReadNotes();
// ---------------------------------------------------------------- Notes
// One file per note in %APPDATA%\FrameShell\notes (UTF-8): a few "name: value" lines, an empty line, then the text. The first
// line of the text is the title. A deleted note stays as an empty file marked deleted, so a later sync can pass that on.
static HWND g_meetDlg;
struct Note { std::wstring id, body, rem; long long upd = 0; int colour = 0; bool pin = false, del = false; };
static std::vector<Note> g_notes;
static std::vector<int> g_nView;  // the notes the list shows, as indexes into g_notes
static std::wstring g_nCur;       // the id of the note in the editor
static const WCHAR kBox = 0x2610, kTick = 0x2611;
static const D2D1_COLOR_F kNoteCol[] = {{0, 0, 0, 0}, {.95f, .45f, .45f, 1}, {.97f, .70f, .30f, 1}, {.45f, .80f, .50f, 1}, {.40f, .68f, .98f, 1}, {.72f, .55f, .98f, 1}};
static long long NoteNow() {  // unix milliseconds
    FILETIME f;
    GetSystemTimeAsFileTime(&f);
    return (long long)((((unsigned long long)f.dwHighDateTime << 32) | f.dwLowDateTime) / 10000 - 11644473600000ULL);
}
static std::wstring NoteStamp() {  // now, as reminders are written: 2026-12-25 18:00 (they compare as text)
    SYSTEMTIME s;
    GetLocalTime(&s);
    WCHAR b[24];
    swprintf_s(b, L"%04d-%02d-%02d %02d:%02d", s.wYear, s.wMonth, s.wDay, s.wHour, s.wMinute);
    return b;
}
static std::wstring NotesDir() {
    std::wstring d = QtNotesPath();
    d.resize(d.size() - 4);  // ...\notes.txt -> ...\notes
    CreateDirectoryW(d.c_str(), nullptr);
    return d;
}
static void NoteWrite(const Note& n) {
    std::wstring t = L"updated: " + std::to_wstring(n.upd) + L"\npinned: " + (n.pin ? L"1" : L"0") + L"\ncolour: " + std::to_wstring(n.colour) +
                     L"\nremind: " + n.rem + L"\ndeleted: " + (n.del ? L"1" : L"0") + L"\n\n";
    for (WCHAR c : n.body) if (c != L'\r') t += c;
    const int u = WideCharToMultiByte(CP_UTF8, 0, t.c_str(), (int)t.size(), nullptr, 0, nullptr, nullptr);
    std::string b(u, 0);
    WideCharToMultiByte(CP_UTF8, 0, t.c_str(), (int)t.size(), b.data(), u, nullptr, nullptr);
    const std::wstring path = NotesDir() + L"\\" + n.id + L".md", tmp = path + L".new";  // never a half-written note
    HANDLE h = CreateFileW(tmp.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE) return;
    DWORD w = 0;
    const bool ok = WriteFile(h, b.data(), (DWORD)b.size(), &w, nullptr) && w == b.size();
    CloseHandle(h);
    if (ok) MoveFileExW(tmp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING);
}
static Note NoteParse(const std::wstring& id, const std::wstring& t) {  // t has CR LF line ends
    Note n;
    n.id = id;
    size_t p = 0;
    while (p < t.size()) {
        size_t e = t.find(L"\r\n", p);
        if (e == std::wstring::npos) e = t.size();
        const std::wstring line = t.substr(p, e - p);
        p = std::min(t.size(), e + 2);
        if (line.empty()) break;
        const size_t c = line.find(L": ");
        const std::wstring k = line.substr(0, line.find(L':')), v = c == std::wstring::npos ? L"" : line.substr(c + 2);
        if (k == L"updated") n.upd = _wtoi64(v.c_str());
        else if (k == L"pinned") n.pin = v == L"1";
        else if (k == L"colour") n.colour = std::clamp(_wtoi(v.c_str()), 0, (int)ARRAYSIZE(kNoteCol) - 1);
        else if (k == L"remind") n.rem = v;
        else if (k == L"deleted") n.del = v == L"1";
    }
    n.body = t.substr(p);
    return n;
}
static std::wstring NoteReadFile(const std::wstring& path) {
    HANDLE h = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE) return L"";
    DWORD n = GetFileSize(h, nullptr), got = 0;
    std::string b(n, 0);
    if (n) ReadFile(h, b.data(), n, &got, nullptr);
    CloseHandle(h);
    const int w = MultiByteToWideChar(CP_UTF8, 0, b.data(), (int)got, nullptr, 0);
    std::wstring t(w, 0), r;
    MultiByteToWideChar(CP_UTF8, 0, b.data(), (int)got, t.data(), w);
    for (size_t i = 0; i < t.size(); i++) { if (t[i] == L'\n' && (i == 0 || t[i - 1] != L'\r')) r += L'\r'; r += t[i]; }
    return r;
}
static void NotesLoad() {
    g_notes.clear();
    const std::wstring dir = NotesDir();
    WIN32_FIND_DATAW f;
    HANDLE h = FindFirstFileW((dir + L"\\*.md").c_str(), &f);
    if (h != INVALID_HANDLE_VALUE) {
        do {
            std::wstring id = f.cFileName;
            id.resize(id.size() - 3);
            g_notes.push_back(NoteParse(id, NoteReadFile(dir + L"\\" + f.cFileName)));
        } while (FindNextFileW(h, &f));
        FindClose(h);
    }
    if (g_notes.empty()) {  // the notepad of earlier versions becomes the first note; notes.txt itself is left where it is
        const std::wstring old = QtReadNotes();
        if (!old.empty()) { g_notes.push_back({L"quick", old, L"", NoteNow()}); NoteWrite(g_notes.back()); }
    }
}
static std::wstring NoteTitle(const std::wstring& body) {
    size_t a = 0;
    while (a < body.size() && (iswspace(body[a]) || body[a] == kBox || body[a] == kTick)) a++;
    const std::wstring t = body.substr(a, body.find_first_of(L"\r\n", a) - a);
    return t.empty() ? L"New note" : t;
}
static int NoteFind(const std::wstring& id) {
    for (int i = 0; i < (int)g_notes.size(); i++) if (g_notes[i].id == id) return i;
    return -1;
}
static int NoteAdd(const std::wstring& body) {  // in memory only: it is written once there is something in it
    static int k;
    WCHAR id[40];
    swprintf_s(id, L"%llx-%x%x", NoteNow(), (unsigned)GetTickCount() & 0xffff, ++k);
    g_notes.push_back({id, body, L"", NoteNow()});
    return (int)g_notes.size() - 1;
}
static void NoteRemindTick() {
    static ULONGLONG last;
    if (GetTickCount64() - last < 15000) return;
    last = GetTickCount64();
    if (!g_meetDlg) NotesLoad();
    const std::wstring now = NoteStamp();
    for (auto& n : g_notes)
        if (!n.del && !n.rem.empty() && n.rem <= now) {
            n.rem.clear();
            n.upd = NoteNow();
            NoteWrite(n);
            ToastText(L"Note: " + NoteTitle(n.body));
        }
}

// ---------------------------------------------------------------- the meetings editor (opened from the meeting flyout)
// A small window of its own with a nested message loop, so the bar keeps working while it is open.
enum { MD_LIST = 101, MD_TITLE, MD_LINK, MD_DATE, MD_TIME, MD_LEAD, MD_SAVE, MD_NEW, MD_DEL, MD_JOIN, MD_CLOSE };
static int g_mdSel = -1;

static std::wstring MeetLabel(const Meet& m) {
    SYSTEMTIME ss = StOf(m.s);
    WCHAR d[40], t[24];
    GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, DATE_SHORTDATE, &ss, nullptr, d, ARRAYSIZE(d), nullptr);
    GetTimeFormatEx(LOCALE_NAME_USER_DEFAULT, TIME_NOSECONDS, &ss, nullptr, t, ARRAYSIZE(t));
    return std::wstring(d) + L"  " + t + L"  " + m.title;
}
static void MdList(int select) {
    HWND l = GetDlgItem(g_meetDlg, MD_LIST);
    SendMessageW(l, LB_RESETCONTENT, 0, 0);
    for (auto& m : g_meets) SendMessageW(l, LB_ADDSTRING, 0, (LPARAM)MeetLabel(m).c_str());
    g_mdSel = select < (int)g_meets.size() ? select : -1;
    if (g_mdSel >= 0) SendMessageW(l, LB_SETCURSEL, g_mdSel, 0);
}
static std::wstring MdFmtTime(int hh, int mi) {  // as the bar's clock shows it (24 h or 12 h)
    WCHAR tm[16];
    if (g_s.clock24h) swprintf_s(tm, L"%02d:%02d", hh, mi);
    else swprintf_s(tm, L"%d:%02d %s", hh % 12 ? hh % 12 : 12, mi, hh < 12 ? L"AM" : L"PM");
    return tm;
}
static void MdFields() {  // the fields show the selected meeting, or the next half hour for a new one
    SYSTEMTIME ss;
    std::wstring title, link;
    int lead = g_s.meetLead;
    if (g_mdSel >= 0 && g_mdSel < (int)g_meets.size()) {
        ss = StOf(g_meets[g_mdSel].s);
        title = g_meets[g_mdSel].title;
        link = g_meets[g_mdSel].link;
        lead = g_meets[g_mdSel].lead;
    } else {
        SYSTEMTIME now;
        GetLocalTime(&now);
        ss = StOf((MinOf(now) / 30 + 1) * 30);
    }
    SetDlgItemTextW(g_meetDlg, MD_TITLE, title.c_str());
    SetDlgItemTextW(g_meetDlg, MD_LINK, link.c_str());
    SetDlgItemInt(g_meetDlg, MD_LEAD, lead, FALSE);
    WCHAR dt[16];  // the date as 2026-12-09, the time as the bar's clock shows it (24 h or 12 h)
    swprintf_s(dt, L"%04d-%02d-%02d", ss.wYear, ss.wMonth, ss.wDay);
    SetDlgItemTextW(g_meetDlg, MD_DATE, dt);
    SetDlgItemTextW(g_meetDlg, MD_TIME, MdFmtTime(ss.wHour, ss.wMinute).c_str());
}
static void MdParse(int& y, int& mo, int& dy, int& hh, int& mi, bool& okD, bool& okT) {  // reads what is typed in the two fields
    WCHAR dt[40], tm[40];
    GetDlgItemTextW(g_meetDlg, MD_DATE, dt, ARRAYSIZE(dt));
    GetDlgItemTextW(g_meetDlg, MD_TIME, tm, ARRAYSIZE(tm));
    y = mo = dy = hh = mi = 0;
    for (WCHAR* c = dt; *c; c++) if (*c == L'/' || *c == L'.') *c = L'-';  // 2026/12/09 and 9.12.2026 style separators are accepted too
    okD = swscanf_s(dt, L"%d-%d-%d", &y, &mo, &dy) == 3;
    okT = swscanf_s(tm, L"%d:%d", &hh, &mi) == 2;
    if (okD && y < 100 && dy > 31) std::swap(y, dy);  // 09-12-2026 typed day first
    if (okT) {  // 3:30 PM, 12 AM and 15:30 are all fine
        const WCHAR* ap = wcspbrk(tm, L"AaPp");
        if (ap && (*ap == L'P' || *ap == L'p') && hh < 12) hh += 12;
        if (ap && (*ap == L'A' || *ap == L'a') && hh == 12) hh = 0;
    }
}
static void MdSave() {
    SYSTEMTIME d{};
    int y, mo, dy, hh, mi;
    bool okD, okT;
    MdParse(y, mo, dy, hh, mi, okD, okT);
    d.wYear = (WORD)y; d.wMonth = (WORD)mo; d.wDay = (WORD)dy; d.wHour = (WORD)hh; d.wMinute = (WORD)mi;
    FILETIME probe;
    if (!okD || !SystemTimeToFileTime(&d, &probe) || y < 2000) { MessageBeep(MB_ICONWARNING); SetFocus(GetDlgItem(g_meetDlg, MD_DATE)); return; }
    if (!okT || hh > 23 || mi > 59) { MessageBeep(MB_ICONWARNING); SetFocus(GetDlgItem(g_meetDlg, MD_TIME)); return; }
    WCHAR title[200], link[500];
    GetDlgItemTextW(g_meetDlg, MD_TITLE, title, ARRAYSIZE(title));
    GetDlgItemTextW(g_meetDlg, MD_LINK, link, ARRAYSIZE(link));
    Meet m{MinOf(d), std::clamp((int)GetDlgItemInt(g_meetDlg, MD_LEAD, nullptr, FALSE), 0, 720), MeetClean(title[0] ? title : L"Meeting"), MeetLink(MeetClean(link))};
    if (g_mdSel >= 0 && g_mdSel < (int)g_meets.size()) g_meets[g_mdSel] = m;
    else g_meets.push_back(m);
    std::sort(g_meets.begin(), g_meets.end(), [](const Meet& a, const Meet& b) { return a.s < b.s; });
    int at = 0;
    for (int i = 0; i < (int)g_meets.size(); i++) if (g_meets[i].s == m.s && g_meets[i].title == m.title) at = i;
    SaveMeets();
    MdList(at);
    Redraw();
}
// Same look as the quick-tools window (notes, clipboard): borderless, rounded, the bar's own colours, "Esc to close".
static COLORREF QtMixC(const D2D1_COLOR_F& a, const D2D1_COLOR_F& b, float t);
static COLORREF QtRgb(const D2D1_COLOR_F& c);
enum { MD_EMPTY = 112, MD_NOTES = 113, MD_GCAL = 114, MD_DPK = 115, MD_TPK = 116 };
static std::wstring QtNotesPath();
static std::wstring QtReadNotes();
static int g_mdTab;  // 0 the notes, 1 the meetings: one window for both
static bool g_mdLoading;
static HBRUSH g_mdBg, g_mdField;
static HFONT g_mdFont, g_mdFontB, g_mdFontS, g_mdFontI;
static int g_mdDpi = 96;
static int MdS(int v) { return MulDiv(v, g_mdDpi, 96); }

static void MdEnable() {  // Delete and Join need a selected meeting (Join also a link); the hint shows while the list is empty
    const bool has = g_mdSel >= 0 && g_mdSel < (int)g_meets.size();
    EnableWindow(GetDlgItem(g_meetDlg, MD_DEL), has);
    EnableWindow(GetDlgItem(g_meetDlg, MD_GCAL), has);
    EnableWindow(GetDlgItem(g_meetDlg, MD_JOIN), has && !g_meets[g_mdSel].link.empty());
    ShowWindow(GetDlgItem(g_meetDlg, MD_EMPTY), g_meets.empty() ? SW_SHOW : SW_HIDE);
}
// ---- the Notes tab: the list on the left, the open note on the right
enum { MD_NFIND = 140, MD_NLIST, MD_NNEW, MD_NDEL, MD_NPIN, MD_NCOL, MD_NCHK, MD_NLBL, MD_NDATE, MD_NTIME, MD_NSET, MD_NCLR };
static bool MdIsNote(int id) { return id == MD_NOTES || (id >= MD_NFIND && id <= MD_NCLR); }
static std::wstring MdText(int id) {
    HWND e = GetDlgItem(g_meetDlg, id);
    std::wstring t(GetWindowTextLengthW(e) + 1, 0);
    t.resize(GetWindowTextW(e, t.data(), (int)t.size()));
    return t;
}
static void NotesList() {  // pinned first, then the newest; the search box narrows it
    std::wstring q = MdText(MD_NFIND);
    CharLowerW(q.data());
    g_nView.clear();
    for (int i = 0; i < (int)g_notes.size(); i++) {
        if (g_notes[i].del) continue;
        std::wstring b = g_notes[i].body;
        CharLowerW(b.data());
        if (q.empty() || b.find(q) != std::wstring::npos) g_nView.push_back(i);
    }
    std::stable_sort(g_nView.begin(), g_nView.end(), [](int a, int b) { return g_notes[a].pin != g_notes[b].pin ? g_notes[a].pin : g_notes[a].upd > g_notes[b].upd; });
    HWND l = GetDlgItem(g_meetDlg, MD_NLIST);
    SendMessageW(l, WM_SETREDRAW, FALSE, 0);
    SendMessageW(l, LB_RESETCONTENT, 0, 0);
    for (int i : g_nView) SendMessageW(l, LB_ADDSTRING, 0, (LPARAM)NoteTitle(g_notes[i].body).c_str());
    for (int k = 0; k < (int)g_nView.size(); k++) if (g_notes[g_nView[k]].id == g_nCur) SendMessageW(l, LB_SETCURSEL, k, 0);
    SendMessageW(l, WM_SETREDRAW, TRUE, 0);
    InvalidateRect(l, nullptr, TRUE);
}
static void NoteFields() {
    const int i = NoteFind(g_nCur);
    if (i < 0) return;
    const Note& n = g_notes[i];
    SetDlgItemTextW(g_meetDlg, MD_NPIN, n.pin ? L"Unpin" : L"Pin");
    std::wstring d = n.rem.substr(0, 10), t = n.rem.size() > 11 ? n.rem.substr(11) : L"";
    if (n.rem.empty()) { d = NoteStamp().substr(0, 10); t = L"18:00"; }
    SetDlgItemTextW(g_meetDlg, MD_NDATE, d.c_str());
    SetDlgItemTextW(g_meetDlg, MD_NTIME, t.c_str());
    SetDlgItemTextW(g_meetDlg, MD_NLBL, n.rem.empty() ? L"Remind me" : L"Reminder set");
}
static void MdSaveNotes() {  // what is in the editor goes into its note
    if (!g_meetDlg || g_mdLoading) return;
    const int i = NoteFind(g_nCur);
    if (i < 0) return;
    const std::wstring t = MdText(MD_NOTES);
    if (t == g_notes[i].body) return;
    g_notes[i].body = t;
    g_notes[i].upd = NoteNow();
    NoteWrite(g_notes[i]);
    NotesList();
}
static void NoteShow(int i) {  // puts a note in the editor
    g_nCur = g_notes[i].id;
    g_mdLoading = true;
    SetDlgItemTextW(g_meetDlg, MD_NOTES, g_notes[i].body.c_str());
    g_mdLoading = false;
    NoteFields();
    NotesList();
}
static void NoteOpenFirst() {  // the top note of the list, or a fresh one
    g_nCur.clear();
    NotesList();
    NoteShow(g_nView.empty() ? NoteAdd(L"") : g_nView[0]);
}
static void NoteNew(const std::wstring& body) {
    MdSaveNotes();
    SetDlgItemTextW(g_meetDlg, MD_NFIND, L"");
    const int i = NoteAdd(body);
    if (!body.empty()) NoteWrite(g_notes[i]);
    NoteShow(i);
    HWND e = GetDlgItem(g_meetDlg, MD_NOTES);
    SetFocus(e);
    SendMessageW(e, EM_SETSEL, body.size(), body.size());
}
static void NoteChange(int id) {  // the buttons under the editor
    MdSaveNotes();
    int i = NoteFind(g_nCur);
    if (i < 0) return;
    Note& n = g_notes[i];
    if (id == MD_NDEL) {
        const bool saved = !n.body.empty() || GetFileAttributesW((NotesDir() + L"\\" + n.id + L".md").c_str()) != INVALID_FILE_ATTRIBUTES;
        if (!n.body.empty() && MessageBoxW(g_meetDlg, (L"Delete \x201C" + NoteTitle(n.body) + L"\x201D?").c_str(), L"Notes", MB_YESNO | MB_ICONQUESTION | MB_DEFBUTTON2) != IDYES) return;
        n.del = true; n.body.clear(); n.rem.clear(); n.upd = NoteNow();
        if (saved) NoteWrite(n);
        NoteOpenFirst();
        return;
    }
    if (id == MD_NPIN) n.pin = !n.pin;
    else if (id == MD_NCOL) n.colour = (n.colour + 1) % (int)ARRAYSIZE(kNoteCol);
    else if (id == MD_NCLR) n.rem.clear();
    else if (id == MD_NSET) {
        int y = 0, mo = 0, d = 0, hh = 0, mi = 0;
        const std::wstring ds = MdText(MD_NDATE), ts = MdText(MD_NTIME);
        SYSTEMTIME s{};
        FILETIME probe;
        bool ok = swscanf_s(ds.c_str(), L"%d-%d-%d", &y, &mo, &d) == 3 && swscanf_s(ts.c_str(), L"%d:%d", &hh, &mi) == 2;
        if (const WCHAR* ap = wcspbrk(ts.c_str(), L"AaPp")) { if ((*ap == L'P' || *ap == L'p') && hh < 12) hh += 12; if ((*ap == L'A' || *ap == L'a') && hh == 12) hh = 0; }
        s.wYear = (WORD)y; s.wMonth = (WORD)mo; s.wDay = (WORD)d; s.wHour = (WORD)hh; s.wMinute = (WORD)mi;
        WCHAR b[24];
        swprintf_s(b, L"%04d-%02d-%02d %02d:%02d", y, mo, d, hh, mi);
        if (!ok || y < 2000 || !SystemTimeToFileTime(&s, &probe) || std::wstring(b) <= NoteStamp() || n.body.empty()) { MessageBeep(MB_ICONWARNING); return; }  // a time still to come, on a note with something in it
        n.rem = b;
    }
    n.upd = NoteNow();
    if (!n.body.empty()) NoteWrite(n);
    NoteFields();
    NotesList();
}
// check boxes: a line that starts with one; a click on the box ticks it, Enter carries it to the next line
static size_t NoteLineStart(const std::wstring& t, size_t at) {
    const size_t p = at ? t.rfind(L'\n', at - 1) : std::wstring::npos;
    return p == std::wstring::npos ? 0 : p + 1;
}
static void NoteCheckLine() {  // the Checklist button: puts a box on the caret's line, or takes it off
    HWND e = GetDlgItem(g_meetDlg, MD_NOTES);
    DWORD a = 0;
    SendMessageW(e, EM_GETSEL, (WPARAM)&a, 0);
    const std::wstring t = MdText(MD_NOTES);
    const size_t s = NoteLineStart(t, a);
    const bool has = s < t.size() && (t[s] == kBox || t[s] == kTick);
    const std::wstring add = {kBox, L' '};
    SendMessageW(e, EM_SETSEL, s, has ? s + (s + 1 < t.size() && t[s + 1] == L' ' ? 2 : 1) : s);
    SendMessageW(e, EM_REPLACESEL, TRUE, (LPARAM)(has ? L"" : add.c_str()));
    const size_t c = has ? (a >= s + 2 ? a - 2 : s) : a + 2;
    SendMessageW(e, EM_SETSEL, c, c);
    SetFocus(e);
}
static WNDPROC g_nEditProc;
static LRESULT CALLBACK NoteEditProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == WM_LBUTTONDOWN) {
        const LRESULT r = SendMessageW(h, EM_CHARFROMPOS, 0, l);
        const size_t at = LOWORD(r);
        const std::wstring t = MdText(MD_NOTES);
        const POINTL p{(short)LOWORD(l), (short)HIWORD(l)};
        const LRESULT xy = at < t.size() ? SendMessageW(h, EM_POSFROMCHAR, at, 0) : -1;
        if (at < t.size() && (t[at] == kBox || t[at] == kTick) && at == NoteLineStart(t, at) && p.x >= (short)LOWORD(xy) - MdS(4) && p.x <= (short)LOWORD(xy) + MdS(16)) {
            const WCHAR c[2] = {t[at] == kBox ? kTick : kBox, 0};
            SendMessageW(h, EM_SETSEL, at, at + 1);
            SendMessageW(h, EM_REPLACESEL, TRUE, (LPARAM)c);
            return 0;
        }
    }
    if (m == WM_CHAR && w == L'\r') {
        DWORD a = 0, b = 0;
        SendMessageW(h, EM_GETSEL, (WPARAM)&a, (LPARAM)&b);
        const std::wstring t = MdText(MD_NOTES);
        const size_t s = NoteLineStart(t, a);
        if (a == b && s < t.size() && (t[s] == kBox || t[s] == kTick)) {
            size_t e = t.find(L'\r', s);
            if (e == std::wstring::npos) e = t.size();
            if (e - s <= 2) { SendMessageW(h, EM_SETSEL, s, e); SendMessageW(h, EM_REPLACESEL, TRUE, (LPARAM)L""); return 0; }  // Enter on an empty box ends the list
            const std::wstring add = {L'\r', L'\n', kBox, L' '};
            SendMessageW(h, EM_REPLACESEL, TRUE, (LPARAM)add.c_str());
            return 0;
        }
    }
    return CallWindowProcW(g_nEditProc, h, m, w, l);
}
static void MdPaintNote(const DRAWITEMSTRUCT* d) {
    if (d->itemID == (UINT)-1 || d->itemID >= g_nView.size()) return;
    const Note& n = g_notes[g_nView[d->itemID]];
    FillRect(d->hDC, &d->rcItem, g_mdBg);
    RECT r = d->rcItem;
    InflateRect(&r, -MdS(2), -MdS(2));
    auto plate = [&](const RECT& q, COLORREF c, int round) {
        HBRUSH b = CreateSolidBrush(c);
        HGDIOBJ op = SelectObject(d->hDC, GetStockObject(NULL_PEN)), ob = SelectObject(d->hDC, b);
        RoundRect(d->hDC, q.left, q.top, q.right, q.bottom, MdS(round), MdS(round));
        SelectObject(d->hDC, op);
        SelectObject(d->hDC, ob);
        DeleteObject(b);
    };
    const bool sel = d->itemState & ODS_SELECTED;
    if (n.colour) plate(r, QtMixC(g_s.bg, kNoteCol[n.colour], sel ? .42f : .24f), 16);
    else if (sel) plate(r, QtMixC(g_s.bg, g_s.text, .14f), 16);
    if (n.colour && sel) { RECT bar{r.left + MdS(3), r.top + MdS(9), r.left + MdS(7), r.bottom - MdS(9)}; plate(bar, QtRgb(kNoteCol[n.colour]), 4); }
    SetBkMode(d->hDC, TRANSPARENT);
    r.left += MdS(12);
    r.right -= MdS(8);
    RECT t1 = r, t2 = r;
    t1.bottom = r.top + (r.bottom - r.top) * 11 / 20;
    t2.top = t1.bottom - MdS(2);
    SelectObject(d->hDC, g_mdFont);
    SetTextColor(d->hDC, QtRgb(g_s.text));
    DrawTextW(d->hDC, NoteTitle(n.body).c_str(), -1, &t1, DT_SINGLELINE | DT_BOTTOM | DT_NOPREFIX | DT_END_ELLIPSIS);
    std::wstring sub = n.pin ? L"Pinned" : L"";
    if (!n.rem.empty()) sub += (sub.empty() ? L"" : L"  \x2022  ") + (L"Remind " + n.rem.substr(5));
    if (sub.empty()) {  // else the start of the second line
        const size_t a = n.body.find(L'\n');
        if (a != std::wstring::npos) sub = n.body.substr(a + 1, n.body.find(L'\r', a + 1) - a - 1);
    }
    SelectObject(d->hDC, g_mdFontS);
    SetTextColor(d->hDC, QtMixC(g_s.bg, g_s.text, .65f));
    DrawTextW(d->hDC, sub.c_str(), -1, &t2, DT_SINGLELINE | DT_TOP | DT_NOPREFIX | DT_END_ELLIPSIS);
}
// ---------------------------------------------------------------- Rewrite tab: offline AI writing help
// Uses llama.cpp (a small program that runs a language model on the CPU) and Qwen2.5 1.5B Instruct, both downloaded once from
// the Rewrite tab on a click. The runtime is the native build of the PC: ARM64 on a Snapdragon PC, x64 on Intel and AMD.
// Without the model the tab still does a quick rule-based polish. shortcut: CPU only, the NPU is not used (llama.cpp has no NPU
// backend for Windows on Arm); a Rewrite is one run of the program, so the model loads again each time (a second or two).
#include <atomic>
enum { MD_RWIN = 120, MD_RWOUT, MD_RWGO, MD_RWTONE, MD_RWCOPY, MD_RWUSE, MD_RWDL, MD_RWSTAT, MD_RWL1, MD_RWL2 };
static bool MdIsRw(int id) { return id >= MD_RWIN && id <= MD_RWL2; }
static const PCWSTR kRwTones[] = {L"Professional", L"Friendly", L"Concise", L"Fix grammar only"};
static const char* kRwSys[] = {
    "You are a writing assistant. Rewrite the user's text so it is clear, polished and professional, in a courteous business tone. "
    "Keep the meaning, every fact, name, number and date, and keep the same language. Do not add information, a greeting or a sign-off that is not there. "
    "Reply with the rewritten text only.",
    "You are a writing assistant. Rewrite the user's text so it is warm, friendly and natural, but still clear and well written. "
    "Keep the meaning, every fact, name, number and date, and keep the same language. Do not add information. Reply with the rewritten text only.",
    "You are a writing assistant. Rewrite the user's text so it is short and direct: remove filler and repetition, keep every fact, name, number and date, "
    "and keep the same language. Reply with the rewritten text only.",
    "You are a proofreader. Correct the spelling, grammar and punctuation of the user's text and change nothing else: keep the wording, tone and language. "
    "Reply with the corrected text only."};
static const WCHAR* kRwModelFile = L"qwen2.5-1.5b-instruct-q4_k_m.gguf";
static const long long kRwModelSize = 1117320736;
static const WCHAR* kRwModelUrl = L"https://huggingface.co/Qwen/Qwen2.5-1.5B-Instruct-GGUF/resolve/main/qwen2.5-1.5b-instruct-q4_k_m.gguf";
static int g_rwTone;
static std::atomic<int> g_rwBusy;  // 0 idle, 1 downloading, 2 rewriting
static std::atomic<long long> g_rwDone, g_rwTotal;
static std::atomic<int> g_rwPhase;  // while downloading: 0 the program, 1 the model
static std::atomic<HANDLE> g_rwProc;
static std::atomic<bool> g_rwStop;

static std::string RwU8(const std::wstring& w) {
    int n = WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), nullptr, 0, nullptr, nullptr);
    std::string s(n, 0);
    WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), s.data(), n, nullptr, nullptr);
    return s;
}
static std::wstring RwW(const std::string& s) {
    int n = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), nullptr, 0);
    std::wstring w(n, 0);
    MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), w.data(), n);
    return w;
}
static std::wstring RwDir() {
    WCHAR p[MAX_PATH];
    if (!GetEnvironmentVariableW(L"APPDATA", p, MAX_PATH)) return L"";
    std::wstring d = std::wstring(p) + L"\\FrameShell";
    CreateDirectoryW(d.c_str(), nullptr);
    d += L"\\ai";
    CreateDirectoryW(d.c_str(), nullptr);
    return d;
}
static bool RwNativeArm() {  // the machine, not this program: an x64 build on a Snapdragon PC still wants the ARM64 runtime
    typedef BOOL(WINAPI * F)(HANDLE, USHORT*, USHORT*);
    USHORT proc = 0, nat = 0;
    if (auto fn = (F)GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "IsWow64Process2"); fn && fn(GetCurrentProcess(), &proc, &nat)) return nat == IMAGE_FILE_MACHINE_ARM64;
#ifdef _M_ARM64
    return true;
#else
    return false;
#endif
}
static std::wstring RwRtDir() { return RwDir() + (RwNativeArm() ? L"\\runtime-arm64" : L"\\runtime-x64"); }
static std::wstring RwRtUrl() {
    return std::wstring(L"https://github.com/ggml-org/llama.cpp/releases/download/b13171/llama-b13171-bin-win-cpu-") + (RwNativeArm() ? L"arm64" : L"x64") + L".zip";
}
static long long RwFileSize(const std::wstring& p) {
    WIN32_FILE_ATTRIBUTE_DATA a;
    if (!GetFileAttributesExW(p.c_str(), GetFileExInfoStandard, &a)) return -1;
    return ((long long)a.nFileSizeHigh << 32) | a.nFileSizeLow;
}
static bool RwReady() { return RwFileSize(RwRtDir() + L"\\llama-completion.exe") > 0 && RwFileSize(RwDir() + L"\\" + kRwModelFile) == kRwModelSize; }

// downloads url to file (resuming a .part left by an earlier try); false on any failure or when stopped
static bool RwGet(const std::wstring& url, const std::wstring& file) {
    URL_COMPONENTS uc{};
    WCHAR host[256], path[2048];
    uc.dwStructSize = sizeof(uc);
    uc.lpszHostName = host; uc.dwHostNameLength = ARRAYSIZE(host);
    uc.lpszUrlPath = path; uc.dwUrlPathLength = ARRAYSIZE(path);
    if (!WinHttpCrackUrl(url.c_str(), 0, 0, &uc)) return false;
    std::wstring part = file + L".part";
    long long have = std::max(0LL, RwFileSize(part));
    bool ok = false;
    HINTERNET s = WinHttpOpen(L"FrameShell", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY, nullptr, nullptr, 0);
    HINTERNET c = s ? WinHttpConnect(s, host, uc.nPort, 0) : nullptr;
    HINTERNET rq = c ? WinHttpOpenRequest(c, L"GET", path, nullptr, nullptr, nullptr, uc.nScheme == INTERNET_SCHEME_HTTPS ? WINHTTP_FLAG_SECURE : 0) : nullptr;
    if (rq) {
        if (have > 0) { std::wstring r = L"Range: bytes=" + std::to_wstring(have) + L"-"; WinHttpAddRequestHeaders(rq, r.c_str(), (DWORD)-1, WINHTTP_ADDREQ_FLAG_ADD); }
        if (WinHttpSendRequest(rq, nullptr, 0, nullptr, 0, 0, 0) && WinHttpReceiveResponse(rq, nullptr)) {
            DWORD code = 0, sz = sizeof(code);
            WinHttpQueryHeaders(rq, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, nullptr, &code, &sz, nullptr);
            if (code == 200) have = 0;  // the server ignored the range: start over
            if (code == 200 || code == 206) {
                wchar_t len[32] = L"";
                DWORD ls = sizeof(len);
                long long total = 0;
                if (WinHttpQueryHeaders(rq, WINHTTP_QUERY_CONTENT_LENGTH, nullptr, len, &ls, nullptr)) total = _wtoi64(len);
                g_rwTotal = have + total;
                g_rwDone = have;
                HANDLE fh = CreateFileW(part.c_str(), GENERIC_WRITE, 0, nullptr, have ? OPEN_ALWAYS : CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
                if (fh != INVALID_HANDLE_VALUE) {
                    if (have) SetFilePointer(fh, 0, nullptr, FILE_END);
                    std::vector<char> buf(1 << 16);
                    bool fail = false;
                    for (;;) {
                        DWORD got = 0;
                        if (g_rwStop || !WinHttpReadData(rq, buf.data(), (DWORD)buf.size(), &got)) { fail = true; break; }
                        if (!got) break;
                        DWORD w = 0;
                        if (!WriteFile(fh, buf.data(), got, &w, nullptr) || w != got) { fail = true; break; }
                        g_rwDone += got;
                    }
                    CloseHandle(fh);
                    ok = !fail && (g_rwTotal == 0 || g_rwDone >= g_rwTotal);
                }
            }
        }
    }
    if (rq) WinHttpCloseHandle(rq);
    if (c) WinHttpCloseHandle(c);
    if (s) WinHttpCloseHandle(s);
    if (ok) { DeleteFileW(file.c_str()); ok = MoveFileW(part.c_str(), file.c_str()) != 0; }
    return ok;
}
static DWORD RunHidden(const std::wstring& cmd, HANDLE out, DWORD waitMs, HANDLE* procOut = nullptr) {
    STARTUPINFOW si{};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESHOWWINDOW | (out ? STARTF_USESTDHANDLES : 0);
    si.wShowWindow = SW_HIDE;
    if (out) { si.hStdOutput = out; si.hStdError = nullptr; si.hStdInput = nullptr; }
    PROCESS_INFORMATION pi{};
    std::wstring c = cmd;
    if (!CreateProcessW(nullptr, c.data(), nullptr, nullptr, TRUE, CREATE_NO_WINDOW | BELOW_NORMAL_PRIORITY_CLASS, nullptr, nullptr, &si, &pi)) return (DWORD)-1;
    if (procOut) *procOut = pi.hProcess;
    DWORD code = (DWORD)-1;
    if (WaitForSingleObject(pi.hProcess, waitMs) == WAIT_TIMEOUT) TerminateProcess(pi.hProcess, 1);
    else GetExitCodeProcess(pi.hProcess, &code);
    CloseHandle(pi.hThread);
    if (!procOut) CloseHandle(pi.hProcess);
    return code;
}
static DWORD WINAPI RwDownloadThread(LPVOID p) {
    HWND h = (HWND)p;
    bool ok = true;
    std::wstring dir = RwDir(), rt = RwRtDir();
    if (RwFileSize(rt + L"\\llama-completion.exe") <= 0) {
        g_rwPhase = 0;
        std::wstring zip = dir + L"\\runtime.zip";
        ok = RwGet(RwRtUrl(), zip);
        if (ok) {
            CreateDirectoryW(rt.c_str(), nullptr);
            WCHAR sys[MAX_PATH];
            GetSystemDirectoryW(sys, MAX_PATH);
            RunHidden(L"\"" + std::wstring(sys) + L"\\tar.exe\" -xf \"" + zip + L"\" -C \"" + rt + L"\"", nullptr, 120000);
            DeleteFileW(zip.c_str());
            ok = RwFileSize(rt + L"\\llama-completion.exe") > 0;
        }
    }
    if (ok && RwFileSize(dir + L"\\" + kRwModelFile) != kRwModelSize) {
        g_rwPhase = 1;
        ok = RwGet(kRwModelUrl, dir + L"\\" + kRwModelFile) && RwFileSize(dir + L"\\" + kRwModelFile) == kRwModelSize;
    }
    g_rwBusy = 0;
    PostMessageW(h, WM_APP + 60, ok, 0);
    return 0;
}

// the quick rule-based polish used until the model is there: spacing, capitals, "i", a few casual words, a final full stop
static std::wstring RwPolish(const std::wstring& in, int tone) {
    static const struct { PCWSTR a, b; } kSwap[] = {{L"gonna", L"going to"}, {L"wanna", L"want to"}, {L"gotta", L"have to"}, {L"thx", L"thank you"},
        {L"thanks", L"thank you"}, {L"pls", L"please"}, {L"plz", L"please"}, {L"btw", L"by the way"}, {L"u", L"you"}, {L"ur", L"your"},
        {L"cant", L"cannot"}, {L"dont", L"do not"}, {L"wont", L"will not"}, {L"im", L"I am"}, {L"ive", L"I have"}, {L"hey", L"Hello"}, {L"hi", L"Hello"},
        {L"ok", L"okay"}, {L"asap", L"as soon as possible"}, {L"lemme", L"let me"}, {L"gimme", L"give me"}, {L"kinda", L"somewhat"}, {L"info", L"information"}};
    std::wstring o;
    std::wstring w;
    auto flush = [&] {
        if (w.empty()) return;
        std::wstring lw = w;
        for (auto& ch : lw) ch = towlower(ch);
        std::wstring r = w;
        if (lw == L"i") r = L"I";
        else if (tone != 3) for (auto& s : kSwap) if (lw == s.a) { r = s.b; if (iswupper(w[0]) && !iswupper(r[0])) r[0] = towupper(r[0]); break; }
        o += r;
        w.clear();
    };
    for (wchar_t ch : in) {
        if (iswalpha(ch) || ch == L'\'') w += ch;
        else { flush(); o += ch; }
    }
    flush();
    std::wstring t;  // collapse spaces, trim line ends, capitalise after . ! ? and at the start
    bool cap = true, sp = false;
    for (wchar_t ch : o) {
        if (ch == L' ' || ch == L'\t') { sp = true; continue; }
        if (ch == L'\r') continue;
        if (ch == L'\n') { while (!t.empty() && t.back() == L' ') t.pop_back(); t += L'\n'; sp = false; cap = true; continue; }
        if (ch == L',' || ch == L'.' || ch == L'!' || ch == L'?' || ch == L';' || ch == L':') sp = false;
        if (sp && !t.empty() && t.back() != L'\n') t += L' ';
        sp = false;
        if (cap && iswalpha(ch)) { ch = towupper(ch); cap = false; }
        t += ch;
        if (ch == L'.' || ch == L'!' || ch == L'?') cap = true;
    }
    while (!t.empty() && (t.back() == L' ' || t.back() == L'\n')) t.pop_back();
    if (!t.empty() && iswalnum(t.back())) t += L'.';
    return t;
}

struct RwJob { HWND h; std::wstring text; int tone; };
static void WriteAll(const std::wstring& p, const std::string& s) {
    HANDLE f = CreateFileW(p.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE) return;
    DWORD w;
    WriteFile(f, s.data(), (DWORD)s.size(), &w, nullptr);
    CloseHandle(f);
}
static DWORD WINAPI RwRunThread(LPVOID p) {
    std::unique_ptr<RwJob> j((RwJob*)p);
    std::wstring dir = RwDir(), inf = dir + L"\\prompt.txt";
    std::wstring clean = j->text;  // the model's own chat markers must not come from the text
    for (size_t p; (p = clean.find(L"<|")) != std::wstring::npos;) clean.erase(p, 2);
    WriteAll(inf, std::string("<|im_start|>system\n") + kRwSys[j->tone] + "<|im_end|>\n<|im_start|>user\n" + RwU8(clean) + "<|im_end|>\n<|im_start|>assistant\n");
    SECURITY_ATTRIBUTES sa{sizeof(sa), nullptr, TRUE};
    HANDLE rd = nullptr, wr = nullptr;
    std::string out;
    bool ran = false;
    if (CreatePipe(&rd, &wr, &sa, 0)) {
        SetHandleInformation(rd, HANDLE_FLAG_INHERIT, 0);
        std::wstring cmd = L"\"" + RwRtDir() + L"\\llama-completion.exe\" -m \"" + dir + L"\\" + kRwModelFile + L"\" -f \"" + inf +
                           L"\" -no-cnv --simple-io --no-display-prompt --temp 0.3 -c 4096 -n 1024";
        HANDLE nul = CreateFileW(L"NUL", GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, &sa, OPEN_EXISTING, 0, nullptr);
        HANDLE nulw = CreateFileW(L"NUL", GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, &sa, OPEN_EXISTING, 0, nullptr);  // the program logs to stderr: not wanted
        HANDLE proc = nullptr;
        STARTUPINFOW si{};
        si.cb = sizeof(si);
        si.dwFlags = STARTF_USESHOWWINDOW | STARTF_USESTDHANDLES;
        si.wShowWindow = SW_HIDE;
        si.hStdOutput = wr;
        si.hStdError = nulw;
        si.hStdInput = nul;
        PROCESS_INFORMATION pi{};
        if (CreateProcessW(nullptr, cmd.data(), nullptr, nullptr, TRUE, CREATE_NO_WINDOW | BELOW_NORMAL_PRIORITY_CLASS, nullptr, nullptr, &si, &pi)) {
            proc = pi.hProcess;
            g_rwProc = proc;
            ran = true;
            CloseHandle(wr);
            wr = nullptr;
            ULONGLONG t0 = GetTickCount64();
            for (;;) {  // collect what it prints until it ends (or is stopped, or takes over four minutes)
                DWORD avail = 0, n = 0;
                char b[4096];
                bool alive = WaitForSingleObject(proc, 0) == WAIT_TIMEOUT;
                if (PeekNamedPipe(rd, nullptr, 0, nullptr, &avail, nullptr) && avail && ReadFile(rd, b, sizeof(b), &n, nullptr) && n) { out.append(b, n); continue; }
                if (!alive) break;
                if (g_rwStop || GetTickCount64() - t0 > 240000) { TerminateProcess(proc, 1); break; }
                Sleep(25);
            }
            g_rwProc = nullptr;
            CloseHandle(pi.hThread);
            CloseHandle(proc);
        }
        if (wr) CloseHandle(wr);
        if (nul != INVALID_HANDLE_VALUE) CloseHandle(nul);
        if (nulw != INVALID_HANDLE_VALUE) CloseHandle(nulw);
        CloseHandle(rd);
    }
    DeleteFileW(inf.c_str());
    if (size_t e = out.rfind("[end of text]"); e != std::string::npos) out.resize(e);
    for (size_t p = 0; (p = out.find("\x1b[", p)) != std::string::npos;) {  // colour codes the program prints
        size_t q = p + 2;
        while (q < out.size() && (isdigit((unsigned char)out[q]) || out[q] == ';')) q++;
        out.erase(p, q < out.size() ? q - p + 1 : q - p);
    }
    std::wstring res = ran && !g_rwStop ? RwW(out) : L"";
    g_rwBusy = 0;
    auto* r = new std::wstring(std::move(res));
    if (!PostMessageW(j->h, WM_APP + 61, g_rwStop ? 1 : 0, (LPARAM)r)) delete r;
    return 0;
}

// ---- the tab's own controls
static void RwSet(int id, const std::wstring& t) { if (g_meetDlg) SetDlgItemTextW(g_meetDlg, id, t.c_str()); }
static void RwRefresh() {  // status line, the download button and what the Rewrite button says
    if (!g_meetDlg) return;
    const int busy = g_rwBusy;
    const bool ready = RwReady();
    const bool arm = RwNativeArm();
    std::wstring st;
    if (busy == 1) {
        long long d = g_rwDone, t = g_rwTotal;
        WCHAR b[160];
        if (t > 0) swprintf_s(b, L"Downloading the %s... %d%%  (%lld of %lld MB)", g_rwPhase ? L"AI model" : L"AI program", (int)(d * 100 / t), d >> 20, t >> 20);
        else swprintf_s(b, L"Downloading the %s...", g_rwPhase ? L"AI model" : L"AI program");
        st = b;
    } else if (busy == 2) st = L"Rewriting on the CPU... this takes a few seconds. Press Stop to cancel.";
    else if (ready) st = std::wstring(L"Ready: Qwen2.5 1.5B on the CPU (") + (arm ? L"ARM64" : L"x64") + L" build). Nothing leaves this PC.";
    else st = L"Quick polish only. For a full rewrite, download the offline AI model (1.1 GB, one time).";
    RwSet(MD_RWSTAT, st);
    RwSet(MD_RWGO, busy == 2 ? L"Stop" : L"Rewrite");
    RwSet(MD_RWTONE, std::wstring(L"Tone: ") + kRwTones[g_rwTone]);
    EnableWindow(GetDlgItem(g_meetDlg, MD_RWGO), busy != 1);
    HWND dl = GetDlgItem(g_meetDlg, MD_RWDL);
    ShowWindow(dl, g_mdTab == 2 && !ready && busy != 2 ? SW_SHOW : SW_HIDE);
    RwSet(MD_RWDL, busy == 1 ? L"Stop download" : L"Download model (1.1 GB)");
    if (busy) SetTimer(g_meetDlg, 2, 400, nullptr); else KillTimer(g_meetDlg, 2);
    InvalidateRect(g_meetDlg, nullptr, TRUE);
}
static std::wstring RwGetText(int id) {
    HWND e = GetDlgItem(g_meetDlg, id);
    int n = GetWindowTextLengthW(e);
    std::wstring t(n + 1, 0);
    GetWindowTextW(e, t.data(), n + 1);
    t.resize(n);
    return t;
}
static void RwStart() {
    if (g_rwBusy == 2) { g_rwStop = true; if (HANDLE p = g_rwProc) TerminateProcess(p, 1); return; }
    if (g_rwBusy) return;
    std::wstring t = RwGetText(MD_RWIN);
    while (!t.empty() && iswspace(t.back())) t.pop_back();
    if (t.empty()) { MessageBeep(MB_ICONWARNING); SetFocus(GetDlgItem(g_meetDlg, MD_RWIN)); return; }
    if (t.size() > 6000) t.resize(6000);
    if (!RwReady()) { RwSet(MD_RWOUT, RwPolish(t, g_rwTone)); return; }
    g_rwStop = false;
    g_rwBusy = 2;
    RwSet(MD_RWOUT, L"");
    RwRefresh();
    HANDLE th = CreateThread(nullptr, 0, RwRunThread, new RwJob{g_meetDlg, t, g_rwTone}, 0, nullptr);
    if (th) CloseHandle(th); else { g_rwBusy = 0; RwRefresh(); }
}
static void RwDownload() {
    if (g_rwBusy == 1) { g_rwStop = true; return; }
    if (g_rwBusy) return;
    g_rwStop = false;
    g_rwBusy = 1;
    g_rwDone = g_rwTotal = 0;
    RwRefresh();
    HANDLE th = CreateThread(nullptr, 0, RwDownloadThread, g_meetDlg, 0, nullptr);
    if (th) CloseHandle(th); else { g_rwBusy = 0; RwRefresh(); }
}
static void RwCopy() {
    std::wstring t = RwGetText(MD_RWOUT);
    if (t.empty() || !OpenClipboard(g_meetDlg)) return;
    EmptyClipboard();
    HGLOBAL g = GlobalAlloc(GMEM_MOVEABLE, (t.size() + 1) * sizeof(WCHAR));
    if (g) { memcpy(GlobalLock(g), t.c_str(), (t.size() + 1) * sizeof(WCHAR)); GlobalUnlock(g); SetClipboardData(CF_UNICODETEXT, g); }
    CloseClipboard();
}
static void MdTab(int t) {
    if (g_mdTab == 0 && t != 0) MdSaveNotes();
    g_mdTab = t;
    for (HWND c = GetWindow(g_meetDlg, GW_CHILD); c; c = GetWindow(c, GW_HWNDNEXT))
        { int id = GetDlgCtrlID(c); ShowWindow(c, (MdIsNote(id) ? 0 : MdIsRw(id) ? 2 : 1) == t ? SW_SHOW : SW_HIDE); }
    if (t == 1) MdEnable();
    if (t == 2) RwRefresh();  // the empty-list hint follows the list
    InvalidateRect(g_meetDlg, nullptr, TRUE);
    HWND f = GetDlgItem(g_meetDlg, t == 0 ? MD_NOTES : t == 2 ? MD_RWIN : MD_TITLE);
    SetFocus(f);
    if (t == 0) { int n = GetWindowTextLengthW(f); SendMessageW(f, EM_SETSEL, n, n); }
}
static void MdStamp(PCWSTR what) {  // Meeting mode and Research mode: a new note with a dated title
    NoteNew(std::wstring(what) + L" " + NoteStamp() + L"\r\n");
}
static bool g_mdXHot;
static RECT MdCloseRect(int right) { return {right - MdS(36), MdS(6), right - MdS(8), MdS(34)}; }
static RECT MdTabRect(int i) { return {MdS(i == 0 ? 20 : i == 1 ? 100 : 204), MdS(8), MdS(i == 0 ? 92 : i == 1 ? 196 : 280), MdS(34)}; }
static void MdPaintButton(const DRAWITEMSTRUCT* d) {
    const bool primary = d->CtlID == MD_SAVE || d->CtlID == MD_RWGO, off = d->itemState & ODS_DISABLED, down = d->itemState & ODS_SELECTED;
    FillRect(d->hDC, &d->rcItem, g_mdBg);
    COLORREF fill = primary ? QtRgb(g_s.accent) : QtMixC(g_s.bg, D2D1::ColorF(1, 1, 1), down ? .20f : .10f);
    if (primary && down) fill = QtMixC(g_s.accent, g_s.bg, .25f);
    if (off) fill = QtMixC(g_s.bg, D2D1::ColorF(1, 1, 1), .05f);
    HBRUSH b = CreateSolidBrush(fill);
    HPEN pen = (d->itemState & ODS_FOCUS) ? CreatePen(PS_SOLID, 2, QtRgb(g_s.accent)) : (HPEN)GetStockObject(NULL_PEN);
    HGDIOBJ ob = SelectObject(d->hDC, b), op = SelectObject(d->hDC, pen);
    RECT r = d->rcItem;
    InflateRect(&r, -1, -1);
    RoundRect(d->hDC, r.left, r.top, r.right, r.bottom, MdS(18), MdS(18));
    SelectObject(d->hDC, ob);
    SelectObject(d->hDC, op);
    DeleteObject(b);
    if (d->itemState & ODS_FOCUS) DeleteObject(pen);
    WCHAR t[40];
    GetWindowTextW(d->hwndItem, t, ARRAYSIZE(t));
    SetBkMode(d->hDC, TRANSPARENT);
    SelectObject(d->hDC, d->CtlID == MD_DPK || d->CtlID == MD_TPK ? g_mdFontI : g_mdFont);
    SetTextColor(d->hDC, off ? QtMixC(g_s.bg, g_s.text, .35f) : primary ? QtRgb(g_s.bg) : QtRgb(g_s.text));
    DrawTextW(d->hDC, t, -1, &r, DT_SINGLELINE | DT_VCENTER | DT_CENTER | DT_NOPREFIX);
}
static void MdPaintItem(const DRAWITEMSTRUCT* d) {
    if (d->itemID == (UINT)-1 || d->itemID >= g_meets.size()) return;
    FillRect(d->hDC, &d->rcItem, g_mdBg);
    RECT r = d->rcItem;
    InflateRect(&r, -MdS(2), -MdS(2));
    if (d->itemState & ODS_SELECTED) {  // the flyouts' soft highlight
        HBRUSH sb = CreateSolidBrush(QtMixC(g_s.bg, g_s.text, .12f));
        HGDIOBJ op = SelectObject(d->hDC, GetStockObject(NULL_PEN)), ob = SelectObject(d->hDC, sb);
        RoundRect(d->hDC, r.left, r.top, r.right, r.bottom, MdS(16), MdS(16));
        SelectObject(d->hDC, op);
        SelectObject(d->hDC, ob);
        DeleteObject(sb);
    }
    const Meet& m = g_meets[d->itemID];
    SYSTEMTIME ss = StOf(m.s);
    WCHAR dt[40], tm[24], when[80];
    GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, DATE_SHORTDATE, &ss, nullptr, dt, ARRAYSIZE(dt), nullptr);
    GetTimeFormatEx(LOCALE_NAME_USER_DEFAULT, TIME_NOSECONDS, &ss, nullptr, tm, ARRAYSIZE(tm));
    swprintf_s(when, L"%s  %s", dt, tm);
    SetBkMode(d->hDC, TRANSPARENT);
    r.left += MdS(12);
    r.right -= MdS(8);
    RECT t1 = r, t2 = r;
    t1.bottom = r.top + (r.bottom - r.top) * 11 / 20;
    t2.top = t1.bottom - MdS(2);
    SelectObject(d->hDC, g_mdFont);
    SetTextColor(d->hDC, QtRgb(g_s.text));
    DrawTextW(d->hDC, m.title.c_str(), -1, &t1, DT_SINGLELINE | DT_BOTTOM | DT_NOPREFIX | DT_END_ELLIPSIS);
    SelectObject(d->hDC, g_mdFontS);
    SetTextColor(d->hDC, QtMixC(g_s.bg, g_s.text, .6f));
    DrawTextW(d->hDC, when, -1, &t2, DT_SINGLELINE | DT_TOP | DT_NOPREFIX);
}
static void MdTracks(HDC dc) {  // a lighter rounded track behind each text field, like the clipboard search box
    HGDIOBJ op = SelectObject(dc, GetStockObject(NULL_PEN)), ob = SelectObject(dc, g_mdField);
    std::vector<int> ids = g_mdTab == 0 ? std::vector<int>{MD_NOTES, MD_NFIND, MD_NDATE, MD_NTIME} : g_mdTab == 2 ? std::vector<int>{MD_RWIN, MD_RWOUT} : std::vector<int>{MD_TITLE, MD_LINK, MD_DATE, MD_TIME, MD_LEAD};
    for (int id : ids) {
        RECT r;
        GetWindowRect(GetDlgItem(g_meetDlg, id), &r);
        MapWindowPoints(nullptr, g_meetDlg, (POINT*)&r, 2);
        InflateRect(&r, MdS(12), MdS(id == MD_NOTES || id == MD_RWIN || id == MD_RWOUT ? 10 : 6));
        RoundRect(dc, r.left, r.top, r.right, r.bottom, MdS(18), MdS(18));
    }
    SelectObject(dc, op);
    SelectObject(dc, ob);
}
// ---- date and time pickers: dark popups that fill the two fields (typing still works)
static HWND g_pk;
static int g_pkKind, g_pkY, g_pkM, g_pkSY, g_pkSM, g_pkSD, g_pkSel = -1, g_pkTop, g_pkHot = -1;  // g_pkSel = minute of day
static DWORD g_pkClosed;
static const int kPkRows = 8, kPkSteps = 96;  // the time list: a row every 15 minutes
static int PkDays(int y, int m) {
    static const int d[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    return m == 2 && (y % 4 == 0 && (y % 100 || y % 400 == 0)) ? 29 : d[m - 1];
}
static int PkFirstDay() {  // 0 = Monday ... 6 = Sunday, from the user's regional settings
    int f = 0;
    GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, LOCALE_IFIRSTDAYOFWEEK | LOCALE_RETURN_NUMBER, (LPWSTR)&f, 2);
    return f;
}
static int PkLead(int y, int m) {  // empty cells before the 1st of the month
    SYSTEMTIME s{};
    s.wYear = (WORD)y; s.wMonth = (WORD)m; s.wDay = 1;
    FILETIME f;
    SystemTimeToFileTime(&s, &f);
    FileTimeToSystemTime(&f, &s);
    return ((s.wDayOfWeek + 6) % 7 - PkFirstDay() + 7) % 7;
}
static RECT PkCell(int d) {
    int i = PkLead(g_pkY, g_pkM) + d - 1;
    int x = MdS(14) + i % 7 * MdS(32), y = MdS(66) + i / 7 * MdS(32);
    return {x, y, x + MdS(32), y + MdS(32)};
}
static RECT PkBtn(int k) {  // 0 previous month, 1 next month, 2 today
    return k == 0 ? RECT{MdS(8), MdS(8), MdS(40), MdS(40)} : k == 1 ? RECT{MdS(212), MdS(8), MdS(244), MdS(40)} : RECT{MdS(76), MdS(264), MdS(176), MdS(292)};
}
static int PkHit(int x, int y) {  // date: 1-31 a day, 100-102 the buttons; time: the list index; -1 nothing
    POINT p{x, y};
    if (g_pkKind == 1) {
        int k = (y - MdS(4)) / MdS(30), i = g_pkTop + k;
        return y >= MdS(4) && k >= 0 && k < kPkRows && i < kPkSteps ? i : -1;
    }
    for (int k = 0; k < 3; k++) { RECT r = PkBtn(k); if (PtInRect(&r, p)) return 100 + k; }
    for (int d = 1; d <= PkDays(g_pkY, g_pkM); d++) { RECT r = PkCell(d); if (PtInRect(&r, p)) return d; }
    return -1;
}
static void PkPick(int hit) {
    WCHAR b[24];
    if (g_pkKind == 1) {
        if (hit >= 0) SetDlgItemTextW(g_meetDlg, MD_TIME, MdFmtTime(hit * 15 / 60, hit * 15 % 60).c_str());
    } else if (hit == 100 || hit == 101) {
        g_pkM += hit == 100 ? -1 : 1;
        if (g_pkM < 1) { g_pkM = 12; g_pkY--; } else if (g_pkM > 12) { g_pkM = 1; g_pkY++; }
        InvalidateRect(g_pk, nullptr, FALSE);
        return;
    } else if (hit == 102 || hit >= 1) {
        SYSTEMTIME t;
        GetLocalTime(&t);
        if (hit != 102) { t.wYear = (WORD)g_pkY; t.wMonth = (WORD)g_pkM; t.wDay = (WORD)hit; }
        swprintf_s(b, L"%04d-%02d-%02d", t.wYear, t.wMonth, t.wDay);
        SetDlgItemTextW(g_meetDlg, MD_DATE, b);
    } else return;
    DestroyWindow(g_pk);
}
static LRESULT CALLBACK PkProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC wdc = BeginPaint(h, &ps);
            RECT rc;
            GetClientRect(h, &rc);
            HDC dc = CreateCompatibleDC(wdc);
            HBITMAP bmp = CreateCompatibleBitmap(wdc, rc.right, rc.bottom);
            HGDIOBJ obmp = SelectObject(dc, bmp);
            FillRect(dc, &rc, g_mdBg);
            auto pill = [&](RECT r, COLORREF c, int rad) {
                HBRUSH b = CreateSolidBrush(c);
                HGDIOBJ op = SelectObject(dc, GetStockObject(NULL_PEN)), ob = SelectObject(dc, b);
                RoundRect(dc, r.left, r.top, r.right, r.bottom, rad, rad);
                SelectObject(dc, op); SelectObject(dc, ob); DeleteObject(b);
            };
            const COLORREF dim = QtMixC(g_s.bg, g_s.text, .6f), soft = QtMixC(g_s.bg, g_s.text, .14f);
            SetBkMode(dc, TRANSPARENT);
            if (g_pkKind == 1) {
                SelectObject(dc, g_mdFont);
                for (int k = 0; k < kPkRows && g_pkTop + k < kPkSteps; k++) {
                    int i = g_pkTop + k, mins = i * 15;
                    RECT r{MdS(4), MdS(4) + k * MdS(30), rc.right - MdS(4), MdS(4) + (k + 1) * MdS(30)};
                    const bool sel = mins == g_pkSel;
                    if (sel) pill(r, QtRgb(g_s.accent), MdS(14));
                    else if (i == g_pkHot) pill(r, soft, MdS(14));
                    SetTextColor(dc, sel ? QtRgb(g_s.bg) : QtRgb(g_s.text));
                    r.left += MdS(14);
                    DrawTextW(dc, MdFmtTime(mins / 60, mins % 60).c_str(), -1, &r, DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX);
                }
            } else {
                static const WCHAR* wd[] = {L"M", L"T", L"W", L"T", L"F", L"S", L"S"};
                SYSTEMTIME now;
                GetLocalTime(&now);
                SelectObject(dc, g_mdFontB);
                SetTextColor(dc, QtRgb(g_s.text));
                SYSTEMTIME mm{};
                mm.wYear = (WORD)g_pkY; mm.wMonth = (WORD)g_pkM; mm.wDay = 1;
                WCHAR title[40];
                GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &mm, L"MMMM yyyy", title, ARRAYSIZE(title), nullptr);
                RECT tr{MdS(44), MdS(8), MdS(208), MdS(40)};
                DrawTextW(dc, title, -1, &tr, DT_SINGLELINE | DT_VCENTER | DT_CENTER | DT_NOPREFIX);
                for (int k = 0; k < 2; k++) {
                    RECT r = PkBtn(k);
                    if (g_pkHot == 100 + k) pill(r, soft, MdS(18));
                    SelectObject(dc, g_mdFontI);
                    DrawTextW(dc, k ? L"\xE76C" : L"\xE76B", -1, &r, DT_SINGLELINE | DT_VCENTER | DT_CENTER | DT_NOPREFIX);
                }
                SelectObject(dc, g_mdFontS);
                SetTextColor(dc, dim);
                for (int c = 0; c < 7; c++) {
                    RECT r{MdS(14) + c * MdS(32), MdS(44), MdS(14) + (c + 1) * MdS(32), MdS(64)};
                    DrawTextW(dc, wd[(PkFirstDay() + c) % 7], -1, &r, DT_SINGLELINE | DT_VCENTER | DT_CENTER | DT_NOPREFIX);
                }
                SelectObject(dc, g_mdFont);
                for (int d = 1; d <= PkDays(g_pkY, g_pkM); d++) {
                    RECT r = PkCell(d), pr = r;
                    InflateRect(&pr, -MdS(2), -MdS(2));
                    const bool sel = g_pkY == g_pkSY && g_pkM == g_pkSM && d == g_pkSD;
                    const bool today = g_pkY == now.wYear && g_pkM == now.wMonth && d == now.wDay;
                    if (sel) pill(pr, QtRgb(g_s.accent), MdS(32));
                    else if (d == g_pkHot) pill(pr, soft, MdS(32));
                    else if (today) { pill(pr, QtRgb(g_s.accent), MdS(32)); InflateRect(&pr, -MdS(2), -MdS(2)); pill(pr, QtRgb(g_s.bg), MdS(28)); }
                    SetTextColor(dc, sel ? QtRgb(g_s.bg) : QtRgb(g_s.text));
                    WCHAR n[4];
                    swprintf_s(n, L"%d", d);
                    DrawTextW(dc, n, -1, &r, DT_SINGLELINE | DT_VCENTER | DT_CENTER | DT_NOPREFIX);
                }
                RECT tb = PkBtn(2);
                if (g_pkHot == 102) pill(tb, soft, MdS(18));
                SelectObject(dc, g_mdFont);
                SetTextColor(dc, QtRgb(g_s.accent));
                DrawTextW(dc, L"Today", -1, &tb, DT_SINGLELINE | DT_VCENTER | DT_CENTER | DT_NOPREFIX);
            }
            HPEN edge = CreatePen(PS_SOLID, 1, QtMixC(g_s.bg, D2D1::ColorF(1, 1, 1), .16f));
            HGDIOBJ op = SelectObject(dc, edge), ob = SelectObject(dc, GetStockObject(NULL_BRUSH));
            RoundRect(dc, 0, 0, rc.right, rc.bottom, MdS(24), MdS(24));
            SelectObject(dc, op); SelectObject(dc, ob); DeleteObject(edge);
            BitBlt(wdc, 0, 0, rc.right, rc.bottom, dc, 0, 0, SRCCOPY);
            SelectObject(dc, obmp); DeleteObject(bmp); DeleteDC(dc);
            EndPaint(h, &ps);
            return 0;
        }
        case WM_ERASEBKGND: return 1;
        case WM_MOUSEMOVE: {
            int i = PkHit((short)LOWORD(l), (short)HIWORD(l));
            if (i != g_pkHot) { g_pkHot = i; InvalidateRect(h, nullptr, FALSE); }
            return 0;
        }
        case WM_LBUTTONDOWN: PkPick(PkHit((short)LOWORD(l), (short)HIWORD(l))); return 0;
        case WM_MOUSEWHEEL: {
            const bool up = GET_WHEEL_DELTA_WPARAM(w) > 0;
            if (g_pkKind == 1) g_pkTop = std::clamp(g_pkTop + (up ? -3 : 3), 0, kPkSteps - kPkRows);
            else PkPick(up ? 100 : 101);
            InvalidateRect(h, nullptr, FALSE);
            return 0;
        }
        case WM_KEYDOWN: if (w == VK_ESCAPE) DestroyWindow(h); return 0;
        case WM_ACTIVATE: if (LOWORD(w) == WA_INACTIVE) DestroyWindow(h); return 0;
        case WM_DESTROY: g_pk = nullptr; g_pkClosed = GetTickCount(); return 0;
    }
    return DefWindowProcW(h, m, w, l);
}
static void PkOpen(int kind) {  // kind 0 the date, 1 the time
    if (GetTickCount() - g_pkClosed < 250 && g_pkKind == kind) return;  // the click that just closed it
    if (g_pk) DestroyWindow(g_pk);
    int y, mo, dy, hh, mi;
    bool okD, okT;
    MdParse(y, mo, dy, hh, mi, okD, okT);
    SYSTEMTIME now;
    GetLocalTime(&now);
    g_pkKind = kind;
    g_pkHot = -1;
    const bool dv = okD && mo >= 1 && mo <= 12 && dy >= 1;
    g_pkSY = dv ? y : now.wYear;
    g_pkSM = dv ? mo : now.wMonth;
    g_pkSD = dv ? dy : now.wDay;
    g_pkY = g_pkSY; g_pkM = g_pkSM;
    g_pkSel = okT && hh >= 0 && hh < 24 && mi >= 0 && mi < 60 ? hh * 60 + mi : -1;
    g_pkTop = std::clamp((g_pkSel >= 0 ? g_pkSel : 9 * 60) / 15 - kPkRows / 2, 0, kPkSteps - kPkRows);
    static bool reg;
    if (!reg) {
        WNDCLASSW wc{};
        wc.lpfnWndProc = PkProc;
        wc.hInstance = GetModuleHandle(nullptr);
        wc.lpszClassName = L"FsPicker";
        wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
        RegisterClassW(&wc);
        reg = true;
    }
    RECT b;
    GetWindowRect(GetDlgItem(g_meetDlg, kind ? MD_TPK : MD_DPK), &b);
    const int W = kind ? MdS(150) : MdS(252), H = kind ? kPkRows * MdS(30) + MdS(8) : MdS(300);
    MONITORINFO mon{sizeof mon};
    GetMonitorInfoW(MonitorFromWindow(g_meetDlg, MONITOR_DEFAULTTONEAREST), &mon);
    int x = std::clamp((int)b.right - W, (int)mon.rcWork.left, (int)mon.rcWork.right - W), y0 = b.bottom + MdS(6);
    if (y0 + H > mon.rcWork.bottom) y0 = std::max((int)mon.rcWork.top, (int)b.top - MdS(6) - H);  // flips above when it would run off the screen
    g_pk = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST, L"FsPicker", L"", WS_POPUP, x, y0, W, H, g_meetDlg, nullptr, GetModuleHandle(nullptr), nullptr);
    if (!g_pk) return;
    SetWindowRgn(g_pk, CreateRoundRectRgn(0, 0, W + 1, H + 1, MdS(24), MdS(24)), TRUE);
    ShowWindow(g_pk, SW_SHOW);
    SetForegroundWindow(g_pk);
    SetFocus(g_pk);
}
static LRESULT CALLBACK MeetProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_ERASEBKGND: return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC dc = BeginPaint(h, &ps);
            RECT rc;
            GetClientRect(h, &rc);
            FillRect(dc, &rc, g_mdBg);
            HPEN edge = CreatePen(PS_SOLID, 1, QtMixC(g_s.bg, D2D1::ColorF(1, 1, 1), .16f));
            HGDIOBJ op = SelectObject(dc, edge), ob = SelectObject(dc, GetStockObject(NULL_BRUSH));
            RoundRect(dc, 0, 0, rc.right, rc.bottom, MdS(40), MdS(40));
            SelectObject(dc, op);
            SelectObject(dc, ob);
            DeleteObject(edge);
            MdTracks(dc);
            SetBkMode(dc, TRANSPARENT);
            for (int i = 0; i < 3; i++) {  // the three tabs, the chosen one on a soft pill
                RECT t = MdTabRect(i);
                if (i == g_mdTab) {
                    HBRUSH pb = CreateSolidBrush(QtMixC(g_s.bg, g_s.text, .14f));
                    HGDIOBJ op2 = SelectObject(dc, GetStockObject(NULL_PEN)), ob2 = SelectObject(dc, pb);
                    RoundRect(dc, t.left, t.top, t.right, t.bottom, MdS(26), MdS(26));
                    SelectObject(dc, op2);
                    SelectObject(dc, ob2);
                    DeleteObject(pb);
                }
                SelectObject(dc, i == g_mdTab ? g_mdFontB : g_mdFont);
                SetTextColor(dc, i == g_mdTab ? QtRgb(g_s.text) : QtMixC(g_s.bg, g_s.text, .6f));
                DrawTextW(dc, i == 0 ? L"Notes" : i == 1 ? L"Meetings" : L"Rewrite", -1, &t, DT_SINGLELINE | DT_VCENTER | DT_CENTER | DT_NOPREFIX);
            }
            SelectObject(dc, g_mdFontS);
            SetTextColor(dc, QtMixC(g_s.bg, g_s.text, .6f));
            RECT xr = MdCloseRect(rc.right);
            if (g_mdXHot) {  // the close button: a soft round plate under the cross while the pointer is on it
                HBRUSH hb = CreateSolidBrush(QtMixC(g_s.bg, D2D1::ColorF(1, 1, 1), .14f));
                HGDIOBJ ob3 = SelectObject(dc, hb), op3 = SelectObject(dc, GetStockObject(NULL_PEN));
                RoundRect(dc, xr.left, xr.top, xr.right, xr.bottom, MdS(10), MdS(10));
                SelectObject(dc, op3);
                SelectObject(dc, ob3);
                DeleteObject(hb);
            }
            {
                HPEN xp = CreatePen(PS_SOLID, std::max(1, MdS(2)), g_mdXHot ? QtRgb(g_s.text) : QtMixC(g_s.bg, g_s.text, .6f));
                HGDIOBJ op4 = SelectObject(dc, xp);
                const int cx = (xr.left + xr.right) / 2, cy = (xr.top + xr.bottom) / 2, a = MdS(5);
                MoveToEx(dc, cx - a, cy - a, nullptr); LineTo(dc, cx + a + 1, cy + a + 1);
                MoveToEx(dc, cx + a, cy - a, nullptr); LineTo(dc, cx - a - 1, cy + a + 1);
                SelectObject(dc, op4);
                DeleteObject(xp);
            }
            RECT e{0, MdS(14), rc.right - MdS(20) - MdS(34), MdS(38)};
            DrawTextW(dc, L"Esc to close", -1, &e, DT_SINGLELINE | DT_RIGHT);
            EndPaint(h, &ps);
            return 0;
        }
        case WM_MEASUREITEM: ((MEASUREITEMSTRUCT*)l)->itemHeight = MdS(46); return TRUE;
        case WM_DRAWITEM: {
            auto* d = (DRAWITEMSTRUCT*)l;
            if (d->CtlType == ODT_BUTTON) MdPaintButton(d);
            else if (d->CtlID == MD_NLIST) MdPaintNote(d);
            else MdPaintItem(d);
            return TRUE;
        }
        case WM_NCHITTEST: {
            POINT p{(short)LOWORD(l), (short)HIWORD(l)};
            ScreenToClient(h, &p);
            if (p.y >= 0 && p.y < MdS(38) && p.x > MdS(290) && p.x < MdS(480)) return HTCAPTION;
            break;
        }
        case WM_MOUSEMOVE: {
            RECT rc; GetClientRect(h, &rc);
            RECT xr = MdCloseRect(rc.right);
            POINT p{(short)LOWORD(l), (short)HIWORD(l)};
            const bool hot = PtInRect(&xr, p) != 0;
            if (hot != g_mdXHot) {
                g_mdXHot = hot;
                InvalidateRect(h, &xr, FALSE);
                if (hot) { TRACKMOUSEEVENT te{sizeof(te), TME_LEAVE, h, 0}; TrackMouseEvent(&te); }
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            if (g_mdXHot) { g_mdXHot = false; InvalidateRect(h, nullptr, FALSE); }
            return 0;
        case WM_LBUTTONDOWN:
            {
                RECT rc; GetClientRect(h, &rc);
                RECT xr = MdCloseRect(rc.right);
                POINT p{(short)LOWORD(l), (short)HIWORD(l)};
                if (PtInRect(&xr, p)) { DestroyWindow(h); return 0; }
            }
            for (int i = 0; i < 3; i++) {
                RECT t = MdTabRect(i);
                POINT p{(short)LOWORD(l), (short)HIWORD(l)};
                if (PtInRect(&t, p) && i != g_mdTab) {
                    if (i == 0 && g_s.notesKeep) { ShellExecuteW(nullptr, L"open", L"https://keep.google.com", nullptr, nullptr, SW_SHOWNORMAL); DestroyWindow(h); return 0; }
                    MdTab(i);
                }
            }
            return 0;
        case WM_TIMER:
            if (w == 2) { RwRefresh(); return 0; }
            KillTimer(h, 1);
            MdSaveNotes();
            return 0;
        case WM_APP + 60:  // the downloads ended
            RwRefresh();
            if (!w) RwSet(MD_RWSTAT, g_rwStop ? L"Download stopped. Press Download again to continue where it left off." : L"The download failed. Check the connection and press Download again to continue.");
            return 0;
        case WM_APP + 61: {  // a rewrite ended: l is a new std::wstring
            std::unique_ptr<std::wstring> r((std::wstring*)l);
            std::wstring t = *r;
            while (!t.empty() && iswspace(t.back())) t.pop_back();
            while (!t.empty() && iswspace(t.front())) t.erase(t.begin());
            for (size_t p = 0; (p = t.find(L"\n", p)) != std::wstring::npos;) { if (p && t[p - 1] == L'\r') { p++; continue; } t.replace(p, 1, L"\r\n"); p += 2; }
            if (w) t = L"";
            else if (t.empty()) t = L"The AI could not run on this PC. Try again, or check the model in the folder %APPDATA%\\FrameShell\\ai.";
            RwSet(MD_RWOUT, t);
            RwRefresh();
            return 0;
        }
        case WM_CTLCOLOREDIT: case WM_CTLCOLORLISTBOX: case WM_CTLCOLORSTATIC: {
            const bool edit = m == WM_CTLCOLOREDIT || (m == WM_CTLCOLORSTATIC && (HWND)l == GetDlgItem(h, MD_RWOUT));  // the read-only result looks like a field
            const bool label = m == WM_CTLCOLORSTATIC && !edit;
            SetTextColor((HDC)w, label ? QtMixC(g_s.bg, g_s.text, .6f) : QtRgb(g_s.text));
            SetBkColor((HDC)w, edit ? QtMixC(g_s.bg, D2D1::ColorF(1, 1, 1), .10f) : QtRgb(g_s.bg));
            return (LRESULT)(edit ? g_mdField : g_mdBg);
        }
        case WM_COMMAND:
            switch (LOWORD(w)) {
                case MD_NOTES: if (HIWORD(w) == EN_CHANGE && !g_mdLoading) SetTimer(h, 1, 800, nullptr); break;  // saved a moment after typing stops
                case MD_NFIND: if (HIWORD(w) == EN_CHANGE) NotesList(); break;
                case MD_NLIST:
                    if (HIWORD(w) == LBN_SELCHANGE) {
                        const int k = (int)SendDlgItemMessageW(h, MD_NLIST, LB_GETCURSEL, 0, 0);
                        if (k >= 0 && k < (int)g_nView.size()) { const std::wstring id = g_notes[g_nView[k]].id; MdSaveNotes(); NoteShow(NoteFind(id)); }
                    }
                    break;
                case MD_NNEW: NoteNew(L""); break;
                case MD_NCHK: NoteCheckLine(); break;
                case MD_NDEL: case MD_NPIN: case MD_NCOL: case MD_NSET: case MD_NCLR: NoteChange(LOWORD(w)); break;
                case MD_LIST:
                    if (HIWORD(w) == LBN_SELCHANGE) { g_mdSel = (int)SendDlgItemMessageW(h, MD_LIST, LB_GETCURSEL, 0, 0); if (g_mdSel == LB_ERR) g_mdSel = -1; MdFields(); MdEnable(); }
                    break;
                case MD_NEW: g_mdSel = -1; SendDlgItemMessageW(h, MD_LIST, LB_SETCURSEL, (WPARAM)-1, 0); MdFields(); MdEnable(); SetFocus(GetDlgItem(h, MD_TITLE)); break;
                case MD_SAVE: MdSave(); MdEnable(); break;
                case MD_RWGO: RwStart(); break;
                case MD_RWTONE: g_rwTone = (g_rwTone + 1) % 4; RwRefresh(); break;
                case MD_RWCOPY: RwCopy(); break;
                case MD_RWUSE: { std::wstring t = RwGetText(MD_RWOUT); if (!t.empty()) { SetDlgItemTextW(h, MD_RWIN, t.c_str()); SetDlgItemTextW(h, MD_RWOUT, L""); SetFocus(GetDlgItem(h, MD_RWIN)); } break; }
                case MD_RWDL: RwDownload(); break;
                case MD_DPK: PkOpen(0); break;
                case MD_TPK: PkOpen(1); break;
                case MD_DEL:
                    if (g_mdSel >= 0 && g_mdSel < (int)g_meets.size()) { g_meets.erase(g_meets.begin() + g_mdSel); SaveMeets(); MdList(-1); MdFields(); MdEnable(); Redraw(); }
                    break;
                case MD_GCAL:  // Google's own "new event" page, filled in; the browser asks you to press Save there
                    if (g_mdSel >= 0 && g_mdSel < (int)g_meets.size()) {
                        const Meet& mm = g_meets[g_mdSel];
                        auto stamp = [](long long min) {
                            SYSTEMTIME s = StOf(min);
                            WCHAR b[24];
                            swprintf_s(b, L"%04d%02d%02dT%02d%02d00", s.wYear, s.wMonth, s.wDay, s.wHour, s.wMinute);
                            return std::wstring(b);
                        };
                        // shortcut: a half-hour event, the time in your calendar's own time zone; edit the length in Google
                        std::string u = "https://calendar.google.com/calendar/render?action=TEMPLATE&text=" + UrlEnc(mm.title) + "&dates=" + UrlEnc(stamp(mm.s) + L"/" + stamp(mm.s + 30));
                        if (!mm.link.empty()) u += "&details=" + UrlEnc(mm.link) + "&location=" + UrlEnc(mm.link);
                        ShellExecuteW(nullptr, L"open", std::wstring(u.begin(), u.end()).c_str(), nullptr, nullptr, SW_SHOWNORMAL);
                    }
                    break;
                case MD_JOIN:
                    if (g_mdSel >= 0 && g_mdSel < (int)g_meets.size() && !g_meets[g_mdSel].link.empty())
                        ShellExecuteW(nullptr, L"open", g_meets[g_mdSel].link.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
                    break;
            }
            return 0;
        case WM_CLOSE: DestroyWindow(h); return 0;
        case WM_DESTROY:
            KillTimer(h, 1);
            KillTimer(h, 2);
            MdSaveNotes();
            g_rwStop = true;  // a running rewrite or download ends with the window
            if (HANDLE p = g_rwProc) TerminateProcess(p, 1);
            g_meetDlg = nullptr;
            return 0;
    }
    return DefWindowProcW(h, m, w, l);
}
// tab 0 = notes, 1 = meetings, 2 = rewrite; stamp adds a dated heading to the notes (Meeting mode, Research mode).
// Asking for the tab that is already showing closes the window, the way the clipboard window toggles.
static void KeepOpen() { ShellExecuteW(nullptr, L"open", L"https://keep.google.com", nullptr, nullptr, SW_SHOWNORMAL); }
static void MeetDialog(int tab, PCWSTR stamp) {
    if (tab == 0 && g_s.notesKeep) {  // Google Keep chosen: its website is the notes
        if (g_meetDlg) DestroyWindow(g_meetDlg);
        KeepOpen();
        return;
    }
    if (g_meetDlg) {
        if (!stamp && g_mdTab == tab) { DestroyWindow(g_meetDlg); return; }
        if (g_mdTab != tab) MdTab(tab);
        if (stamp) MdStamp(stamp);
        SetForegroundWindow(g_meetDlg);
        return;
    }
    INITCOMMONCONTROLSEX ic{sizeof(ic), ICC_DATE_CLASSES};
    InitCommonControlsEx(&ic);
    static bool reg;
    if (!reg) {
        WNDCLASSW wc{};
        wc.lpfnWndProc = MeetProc;
        wc.hInstance = GetModuleHandle(nullptr);
        wc.lpszClassName = L"FsMeetings";
        wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
        RegisterClassW(&wc);
        reg = true;
    }
    LoadMeets();
    g_mdDpi = (int)GetDpiForSystem();
    auto font = [&](int pt, int weight) { return CreateFontW(-MulDiv(pt, g_mdDpi, 72), 0, 0, 0, weight, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI"); };
    g_mdFont = font(9, FW_NORMAL);
    g_mdFontB = font(11, FW_SEMIBOLD);
    g_mdFontS = font(8, FW_NORMAL);
    g_mdFontI = CreateFontW(-MulDiv(10, g_mdDpi, 72), 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe MDL2 Assets");
    g_mdBg = CreateSolidBrush(QtRgb(g_s.bg));
    g_mdField = CreateSolidBrush(QtMixC(g_s.bg, D2D1::ColorF(1, 1, 1), .10f));
    const int W = MdS(600), H = MdS(380);
    g_meetDlg = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW, L"FsMeetings", L"Meetings", WS_POPUP, 0, 0, W, H, nullptr, nullptr, GetModuleHandle(nullptr), nullptr);
    if (!g_meetDlg) { DeleteObject(g_mdFont); DeleteObject(g_mdFontB); DeleteObject(g_mdFontS); DeleteObject(g_mdFontI); DeleteObject(g_mdBg); DeleteObject(g_mdField); return; }
    int dark = 1, round = 2;
    DwmSetWindowAttribute(g_meetDlg, 20, &dark, sizeof(dark));
    DwmSetWindowAttribute(g_meetDlg, 33, &round, sizeof(round));
    SetWindowRgn(g_meetDlg, CreateRoundRectRgn(0, 0, W + 1, H + 1, MdS(40), MdS(40)), TRUE);  // the flyouts' 20 px corners
    auto mk = [&](PCWSTR cls, PCWSTR text, DWORD style, int x, int y, int w, int h, int id, HFONT f = nullptr) {
        HWND c = CreateWindowExW(0, cls, text, WS_CHILD | WS_VISIBLE | style, MdS(x), MdS(y), MdS(w), MdS(h), g_meetDlg, (HMENU)(INT_PTR)id, GetModuleHandle(nullptr), nullptr);
        SendMessageW(c, WM_SETFONT, (WPARAM)(f ? f : g_mdFont), TRUE);
        return c;
    };
    mk(L"LISTBOX", L"", WS_TABSTOP | WS_VSCROLL | LBS_NOTIFY | LBS_NOINTEGRALHEIGHT | LBS_OWNERDRAWFIXED | LBS_HASSTRINGS, 10, 48, 224, 272, MD_LIST);
    mk(L"STATIC", L"No meetings yet.\nChoose New to add one.", SS_CENTER, 20, 150, 204, 40, MD_EMPTY);
    mk(L"STATIC", L"Title", 0, 258, 48, 330, 16, 0, g_mdFontS);
    mk(L"EDIT", L"", WS_TABSTOP | ES_AUTOHSCROLL, 270, 76, 306, 20, MD_TITLE);
    mk(L"STATIC", L"Meeting link (Zoom, Meet, Teams\x2026)", 0, 258, 112, 330, 16, 0, g_mdFontS);
    mk(L"EDIT", L"", WS_TABSTOP | ES_AUTOHSCROLL, 270, 140, 306, 20, MD_LINK);
    mk(L"STATIC", L"Date (year-month-day)", 0, 258, 176, 160, 16, 0, g_mdFontS);
    mk(L"STATIC", L"Time", 0, 430, 176, 150, 16, 0, g_mdFontS);
    mk(L"EDIT", L"", WS_TABSTOP | ES_AUTOHSCROLL, 270, 204, 100, 20, MD_DATE);
    mk(L"BUTTON", L"\xE787", WS_TABSTOP | BS_OWNERDRAW, 390, 198, 28, 32, MD_DPK);
    mk(L"EDIT", L"", WS_TABSTOP | ES_AUTOHSCROLL, 442, 204, 90, 20, MD_TIME);
    mk(L"BUTTON", L"\xE121", WS_TABSTOP | BS_OWNERDRAW, 552, 198, 28, 32, MD_TPK);
    mk(L"STATIC", L"Remind me this many minutes before", 0, 258, 240, 330, 16, 0, g_mdFontS);
    mk(L"EDIT", L"", WS_TABSTOP | ES_NUMBER | ES_AUTOHSCROLL, 270, 268, 56, 20, MD_LEAD);
    mk(L"BUTTON", L"New", WS_TABSTOP | BS_OWNERDRAW, 10, 332, 100, 34, MD_NEW);
    mk(L"BUTTON", L"Delete", WS_TABSTOP | BS_OWNERDRAW, 118, 332, 100, 34, MD_DEL);
    mk(L"BUTTON", L"Google Calendar", WS_TABSTOP | BS_OWNERDRAW, 226, 332, 132, 34, MD_GCAL);
    mk(L"BUTTON", L"Join", WS_TABSTOP | BS_OWNERDRAW, 366, 332, 108, 34, MD_JOIN);
    mk(L"BUTTON", L"Save", WS_TABSTOP | BS_OWNERDRAW, 482, 332, 108, 34, MD_SAVE);
    // the Rewrite tab: your text, a tone, the rewritten text, and the model's status
    mk(L"STATIC", L"Your text", 0, 30, 40, 200, 16, MD_RWL1, g_mdFontS);
    mk(L"EDIT", L"", WS_TABSTOP | WS_VSCROLL | ES_MULTILINE | ES_AUTOVSCROLL | ES_WANTRETURN, 30, 66, 540, 76, MD_RWIN);
    mk(L"BUTTON", L"Tone: Professional", WS_TABSTOP | BS_OWNERDRAW, 24, 152, 200, 32, MD_RWTONE);
    mk(L"BUTTON", L"Rewrite", WS_TABSTOP | BS_OWNERDRAW, 232, 152, 110, 32, MD_RWGO);
    mk(L"STATIC", L"Rewritten (Ctrl+Enter rewrites)", 0, 30, 192, 300, 16, MD_RWL2, g_mdFontS);
    mk(L"EDIT", L"", WS_TABSTOP | WS_VSCROLL | ES_MULTILINE | ES_AUTOVSCROLL | ES_READONLY, 30, 218, 540, 76, MD_RWOUT);
    mk(L"STATIC", L"", 0, 30, 304, 540, 18, MD_RWSTAT, g_mdFontS);
    mk(L"BUTTON", L"Copy", WS_TABSTOP | BS_OWNERDRAW, 24, 332, 100, 34, MD_RWCOPY);
    mk(L"BUTTON", L"Use as input", WS_TABSTOP | BS_OWNERDRAW, 132, 332, 130, 34, MD_RWUSE);
    mk(L"BUTTON", L"Download model (1.1 GB)", WS_TABSTOP | BS_OWNERDRAW, 392, 332, 184, 34, MD_RWDL);
    mk(L"EDIT", L"", WS_TABSTOP | ES_AUTOHSCROLL, 22, 52, 164, 20, MD_NFIND);
    SendDlgItemMessageW(g_meetDlg, MD_NFIND, 0x1501 /*EM_SETCUEBANNER*/, TRUE, (LPARAM)L"Search notes");
    mk(L"LISTBOX", L"", WS_TABSTOP | WS_VSCROLL | LBS_NOTIFY | LBS_NOINTEGRALHEIGHT | LBS_OWNERDRAWFIXED | LBS_HASSTRINGS, 10, 84, 188, 236, MD_NLIST);
    HWND notes = mk(L"EDIT", L"", WS_TABSTOP | WS_VSCROLL | ES_MULTILINE | ES_AUTOVSCROLL | ES_WANTRETURN, 218, 56, 358, 224, MD_NOTES);
    g_nEditProc = (WNDPROC)SetWindowLongPtrW(notes, GWLP_WNDPROC, (LONG_PTR)NoteEditProc);
    mk(L"STATIC", L"Remind me", 0, 208, 298, 84, 18, MD_NLBL, g_mdFontS);
    mk(L"EDIT", L"", WS_TABSTOP | ES_AUTOHSCROLL, 304, 297, 84, 20, MD_NDATE);
    mk(L"EDIT", L"", WS_TABSTOP | ES_AUTOHSCROLL, 414, 297, 52, 20, MD_NTIME);
    mk(L"BUTTON", L"Set", WS_TABSTOP | BS_OWNERDRAW, 484, 290, 50, 34, MD_NSET);
    mk(L"BUTTON", L"Clear", WS_TABSTOP | BS_OWNERDRAW, 538, 290, 52, 34, MD_NCLR);
    mk(L"BUTTON", L"New note", WS_TABSTOP | BS_OWNERDRAW, 10, 332, 100, 34, MD_NNEW);
    mk(L"BUTTON", L"Delete", WS_TABSTOP | BS_OWNERDRAW, 118, 332, 80, 34, MD_NDEL);
    mk(L"BUTTON", L"Pin", WS_TABSTOP | BS_OWNERDRAW, 208, 332, 90, 34, MD_NPIN);
    mk(L"BUTTON", L"Colour", WS_TABSTOP | BS_OWNERDRAW, 306, 332, 90, 34, MD_NCOL);
    mk(L"BUTTON", L"Checklist", WS_TABSTOP | BS_OWNERDRAW, 404, 332, 110, 34, MD_NCHK);
    NotesLoad();
    if (auto st = (HRESULT(WINAPI*)(HWND, PCWSTR, PCWSTR))GetProcAddress(LoadLibraryW(L"uxtheme.dll"), "SetWindowTheme"))
        for (HWND c : {GetDlgItem(g_meetDlg, MD_LIST), GetDlgItem(g_meetDlg, MD_NLIST), notes, GetDlgItem(g_meetDlg, MD_RWIN), GetDlgItem(g_meetDlg, MD_RWOUT)}) st(c, L"DarkMode_Explorer", nullptr);  // dark scroll bars
    MdList(g_meets.empty() ? -1 : 0);
    MdFields();
    NoteOpenFirst();
    g_mdTab = -1;
    MdTab(tab);
    if (stamp) MdStamp(stamp);
    RECT wa{};
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &wa, 0);
    SetWindowPos(g_meetDlg, HWND_TOPMOST, wa.left + (wa.right - wa.left - W) / 2, wa.top + (wa.bottom - wa.top - H) / 2 - MdS(40), 0, 0, SWP_NOSIZE);
    ShowWindow(g_meetDlg, SW_SHOW);
    SetForegroundWindow(g_meetDlg);
    MSG msg;
    while (g_meetDlg && GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (msg.message == WM_KEYDOWN && IsChild(g_meetDlg, msg.hwnd) && (msg.wParam == VK_ESCAPE || msg.wParam == VK_RETURN || msg.wParam == 'A')) {
            WCHAR cls[24] = L"";
            GetClassNameW(msg.hwnd, cls, ARRAYSIZE(cls));
            const bool edit = !_wcsicmp(cls, L"Edit");
            if (msg.wParam == 'A') { if (edit && (GetKeyState(VK_CONTROL) & 0x8000)) { SendMessageW(msg.hwnd, EM_SETSEL, 0, -1); continue; } }
            else if (msg.wParam == VK_ESCAPE) { DestroyWindow(g_meetDlg); continue; }
            else if (edit && GetDlgCtrlID(msg.hwnd) == MD_RWIN) { if (GetKeyState(VK_CONTROL) & 0x8000) { RwStart(); continue; } }  // Ctrl+Enter rewrites; Enter is a new line
            else if (edit && (GetDlgCtrlID(msg.hwnd) == MD_NDATE || GetDlgCtrlID(msg.hwnd) == MD_NTIME)) { NoteChange(MD_NSET); continue; }
            else if (edit && !MdIsNote(GetDlgCtrlID(msg.hwnd)) && !MdIsRw(GetDlgCtrlID(msg.hwnd))) { MdSave(); MdEnable(); continue; }  // Enter in a meeting field saves; in the notes it is a new line
        }
        if (IsDialogMessageW(g_meetDlg, &msg)) continue;
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    if (g_meetDlg) PostQuitMessage(0);  // the host is quitting: pass it on
    for (HGDIOBJ o : {(HGDIOBJ)g_mdFont, (HGDIOBJ)g_mdFontB, (HGDIOBJ)g_mdFontS, (HGDIOBJ)g_mdFontI, (HGDIOBJ)g_mdBg, (HGDIOBJ)g_mdField}) DeleteObject(o);
}

static BOOL CALLBACK EnumAllProc(HWND, LPARAM);
static void HidePanel();
static void DrawPanel();
static void WsSaveBox();
// ---------------------------------------------------------------- Workspaces
// A workspace is a named set of windows: the program of each, where it was and whether it was maximised or minimised. Opening one moves
// the windows that are there, starts what is missing, and minimises the rest (nothing is ever closed).
// Kept in %APPDATA%\FrameShell\workspaces.txt (UTF-8): "W <tab> name", then a "A" line for each window, top window first.
// shortcut: windows of the current virtual desktop only, and what an app had open inside (folders, pages) is not remembered.
struct WsWin { std::wstring exe, args, title; int show = 0; RECT r{}; };  // show: 0 normal, 1 maximised, 2 minimised
struct Workspace { std::wstring name; std::vector<WsWin> wins; };
static std::vector<Workspace> g_ws;
static std::atomic<int> g_wsGen;  // a newer pick stops the worker of the one before it
static const WCHAR kWsStore[] = L"shell:AppsFolder\\";

static std::wstring WsPath() {
    WCHAR p[MAX_PATH];
    if (!GetEnvironmentVariableW(L"APPDATA", p, MAX_PATH)) return L"";
    std::wstring d = std::wstring(p) + L"\\FrameShell";
    CreateDirectoryW(d.c_str(), nullptr);
    return d + L"\\workspaces.txt";
}
static std::vector<Workspace> WsParse(const std::wstring& t) {  // a line that makes no sense is skipped
    std::vector<Workspace> out;
    for (size_t p = 0; p < t.size();) {
        size_t e = std::min(t.find(L'\n', p), t.size());
        std::vector<std::wstring> f(1);
        for (size_t i = p; i < e; i++) if (t[i] == L'\t') f.emplace_back(); else if (t[i] != L'\r') f.back() += t[i];
        p = e + 1;
        if (f[0] == L"W" && f.size() >= 2 && !f[1].empty()) out.push_back({f[1], {}});
        else if (f[0] == L"A" && f.size() >= 9 && !out.empty() && !f[6].empty()) {
            WsWin w;
            w.show = std::clamp(_wtoi(f[1].c_str()), 0, 2);
            w.r = {_wtoi(f[2].c_str()), _wtoi(f[3].c_str()), _wtoi(f[4].c_str()), _wtoi(f[5].c_str())};
            w.exe = f[6]; w.args = f[7]; w.title = f[8];
            out.back().wins.push_back(w);
        }
    }
    return out;
}
static std::wstring WsText(const std::vector<Workspace>& all) {
    std::wstring t;
    auto clean = [](std::wstring s) { for (auto& c : s) if (c < 32) c = L' '; return s; };
    for (auto& ws : all) {
        t += L"W\t" + clean(ws.name) + L"\n";
        for (auto& w : ws.wins)
            t += L"A\t" + std::to_wstring(w.show) + L"\t" + std::to_wstring(w.r.left) + L"\t" + std::to_wstring(w.r.top) + L"\t" + std::to_wstring(w.r.right) + L"\t" +
                 std::to_wstring(w.r.bottom) + L"\t" + clean(w.exe) + L"\t" + clean(w.args) + L"\t" + clean(w.title) + L"\n";
    }
    return t;
}
static void WsLoad() {
    g_ws.clear();
    HANDLE h = CreateFileW(WsPath().c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE) return;
    DWORD n = GetFileSize(h, nullptr), got = 0;
    std::string b(n < (4u << 20) ? n : 0, 0);
    if (!b.empty()) ReadFile(h, b.data(), (DWORD)b.size(), &got, nullptr);
    CloseHandle(h);
    g_ws = WsParse(Utf8((const UCHAR*)b.data(), got));
}
static bool WsStore() {  // written beside the old file and swapped in, so a crash half way cannot lose the list
    std::wstring t = WsText(g_ws), path = WsPath(), tmp = path + L".new";
    std::string b(WideCharToMultiByte(CP_UTF8, 0, t.c_str(), (int)t.size(), nullptr, 0, nullptr, nullptr), 0);
    WideCharToMultiByte(CP_UTF8, 0, t.c_str(), (int)t.size(), b.data(), (int)b.size(), nullptr, nullptr);
    HANDLE h = CreateFileW(tmp.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    DWORD w = 0;
    const bool ok = WriteFile(h, b.data(), (DWORD)b.size(), &w, nullptr) && w == b.size();
    CloseHandle(h);
    return ok && MoveFileExW(tmp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING);
}

static std::wstring WsArgs(const std::wstring& rl) {  // the profile, or the installed web app, out of a browser window's relaunch command
    std::wstring out;
    for (PCWSTR k : {L"--profile-directory=", L"--app-id="}) {
        size_t p = rl.find(k);
        if (p == std::wstring::npos) continue;
        const bool q = p && rl[p - 1] == L'"';  // "--key=a b", or --key="a b"
        bool in = q;
        size_t e = p;
        for (; e < rl.size() && (in || rl[e] != L' '); e++) if (rl[e] == L'"') { if (q) break; in = !in; }
        out += (out.empty() ? L"" : L" ") + (q ? L"\"" + rl.substr(p, e - p) + L"\"" : rl.substr(p, e - p));
    }
    return out;
}
// Which program a window belongs to, in a form that can be started again. False for a window that cannot be (no path, or our own).
static bool WsIdentify(HWND h, WsWin& w) {
    DWORD pid = 0;
    GetWindowThreadProcessId(h, &pid);
    if (pid == GetCurrentProcessId()) return false;
    w.exe = ExeOf(h);
    w.args.clear();
    if (w.exe.empty()) return false;
    if (Lower(w.exe).ends_with(L"\\applicationframehost.exe")) {  // a Store app in Windows' shared frame: its app id is on the window
        static const PROPERTYKEY kId = {{0x9F4C2855, 0x9F79, 0x4B39, {0xA8, 0xD0, 0xE1, 0xD4, 0x2D, 0xE1, 0xD5, 0xF3}}, 5};
        std::wstring id;
        IPropertyStore* ps = nullptr;
        if (SUCCEEDED(SHGetPropertyStoreForWindow(h, IID_PPV_ARGS(&ps)))) {
            PROPVARIANT v;
            PropVariantInit(&v);
            if (SUCCEEDED(ps->GetValue(kId, &v)) && v.vt == VT_LPWSTR) id = v.pwszVal;
            PropVariantClear(&v);
            ps->Release();
        }
        if (id.empty()) return false;
        w.exe = kWsStore + id;
    } else if (BrowserOf(w.exe)) {  // the profile, or the installed web app, a browser window belongs to
        w.args = WsArgs(RelaunchOf(h));
    }
    return true;
}
static std::vector<WsWin> WsCapture() {
    std::vector<HWND> all;
    std::vector<WsWin> out;
    EnumWindows(EnumAllProc, (LPARAM)&all);
    for (HWND h : all) {
        WsWin w;
        if (!WsIdentify(h, w)) continue;
        WCHAR t[200] = L"";
        WinText(h, t, ARRAYSIZE(t));
        w.title = t;
        WINDOWPLACEMENT wp{sizeof(wp)};
        GetWindowPlacement(h, &wp);
        w.show = IsIconic(h) ? 2 : IsZoomed(h) ? 1 : 0;
        if (w.show) w.r = wp.rcNormalPosition; else GetWindowRect(h, &w.r);  // a snapped window's real place is only in its rectangle
        out.push_back(w);
    }
    return out;
}
static bool WsSame(const WsWin& a, const WsWin& b) {  // a: saved, b: open now
    if (a.args != b.args && !(a.args.empty() && b.args.find(L"--app-id=") == std::wstring::npos)) return false;  // saved without a profile: any plain window of the browser
    return a.exe.starts_with(kWsStore) || b.exe.starts_with(kWsStore) ? !_wcsicmp(a.exe.c_str(), b.exe.c_str()) : SameExe(a.exe, b.exe, 1);
}
// Every call is posted to the window's own thread, so a program that hangs cannot hold the others up
static void WsPlace(HWND h, const WsWin& w) {
    if (IsHungAppWindow(h)) return;
    if (w.show == 2) { if (!IsIconic(h)) ShowWindowAsync(h, SW_SHOWMINNOACTIVE); return; }
    RECT r = w.r;
    if (r.right - r.left < 40 || r.bottom - r.top < 20) return;
    if (!MonitorFromRect(&r, MONITOR_DEFAULTTONULL)) {  // saved on a screen that is not there now: centred on the main one
        RECT wa{};
        SystemParametersInfoW(SPI_GETWORKAREA, 0, &wa, 0);
        const LONG W = std::min(r.right - r.left, wa.right - wa.left), H = std::min(r.bottom - r.top, wa.bottom - wa.top);
        r.left = wa.left + (wa.right - wa.left - W) / 2; r.top = wa.top + (wa.bottom - wa.top - H) / 2;
        r.right = r.left + W; r.bottom = r.top + H;
    }
    const bool mn = IsIconic(h), mx = !mn && IsZoomed(h);
    if (w.show == 1) {
        if (mx && MonitorFromWindow(h, MONITOR_DEFAULTTONEAREST) == MonitorFromRect(&r, MONITOR_DEFAULTTONEAREST)) return;
        WINDOWPLACEMENT wp{sizeof(wp), WPF_ASYNCWINDOWPLACEMENT, SW_SHOWMAXIMIZED, {}, {-1, -1}, r};
        SetWindowPlacement(h, &wp);
        return;
    }
    RECT now{};
    GetWindowRect(h, &now);
    if (!mn && !mx && EqualRect(&now, &r)) return;
    if (mn || mx) {
        WINDOWPLACEMENT wp{sizeof(wp), WPF_ASYNCWINDOWPLACEMENT, SW_SHOWNOACTIVATE, {}, {-1, -1}, r};
        SetWindowPlacement(h, &wp);
    }
    SetWindowPos(h, nullptr, r.left, r.top, r.right - r.left, r.bottom - r.top, SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS);
}
static bool WsStart(const WsWin& w) {
    if (!w.exe.starts_with(kWsStore) && Lower(w.exe).find(L"\\windowsapps\\") == std::wstring::npos &&
        GetFileAttributesW(w.exe.c_str()) == INVALID_FILE_ATTRIBUTES) return false;  // uninstalled: Windows would show an error box
    std::wstring a = w.args;
    if (BrowserOf(w.exe) && a.find(L"--app-id=") == std::wstring::npos) a += L" --new-window";
    ShellRun(L"open", w.exe, a.empty() ? nullptr : a.c_str());
    return true;
}
struct WsJob { Workspace ws; int gen; };
static DWORD WINAPI WsThread(LPVOID p) {
    std::unique_ptr<WsJob> j((WsJob*)p);
    const HRESULT co = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    auto& W = j->ws.wins;
    const size_t n = W.size();
    struct Slot { HWND h = nullptr; ULONGLONG at = 0; bool skip = false; };
    std::vector<Slot> s(n);
    auto list = [] {
        std::vector<HWND> v;
        EnumWindows(EnumAllProc, (LPARAM)&v);
        return v;
    };
    auto taken = [&](HWND h) { for (auto& x : s) if (x.h == h) return true; return false; };
    const std::vector<HWND> before = list();
    std::vector<std::pair<HWND, WsWin>> have;
    for (HWND h : before) {
        WsWin w;
        if (!WsIdentify(h, w)) continue;
        WCHAR t[200] = L"";
        WinText(h, t, ARRAYSIZE(t));
        w.title = t;
        have.push_back({h, w});
    }
    for (int pass = 0; pass < 2; pass++)  // the window with the same title first, then any window of the same program
        for (size_t i = 0; i < n; i++)
            for (auto& [h, w] : have)
                if (!s[i].h && !taken(h) && WsSame(W[i], w) && (pass || W[i].title == w.title)) s[i] = {h, GetTickCount64()};
    for (size_t i = 0; i < n; i++) if (s[i].h) WsPlace(s[i].h, W[i]);
    for (auto& [h, w] : have) if (!taken(h) && !IsIconic(h) && !IsHungAppWindow(h)) ShowWindowAsync(h, SW_SHOWMINNOACTIVE);
    for (size_t i = n; i-- > 0;)  // the saved stacking, bottom window first
        if (s[i].h && W[i].show != 2) SetWindowPos(s[i].h, HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS);
    for (size_t i = 0; i < n; i++) if (s[i].h && W[i].show != 2) { if (!IsHungAppWindow(s[i].h)) Focus(s[i].h); break; }
    std::wstring gone;
    for (size_t i = 0; i < n && g_wsGen == j->gen; i++) if (!s[i].h && !WsStart(W[i])) { s[i].skip = true; gone += (gone.empty() ? L"" : L", ") + std::wstring(PathFindFileNameW(W[i].exe.c_str())); }
    if (!gone.empty()) ToastText(L"Workspace " + j->ws.name + L": could not find " + gone);
    // New windows are put in place as they appear, and once more a moment later: many programs restore their own last place first
    for (const ULONGLONG end = GetTickCount64() + 25000; GetTickCount64() < end && g_wsGen == j->gen; Sleep(80)) {
        bool busy = false;
        std::vector<HWND> now;
        for (size_t i = 0; i < n; i++) {
            if (s[i].h && s[i].at && !IsWindow(s[i].h)) s[i] = {};  // that was only a splash screen
            if (s[i].skip) continue;
            if (!s[i].h) {
                busy = true;
                if (now.empty()) now = list();
                for (HWND h : now) {
                    WsWin w;
                    if (taken(h) || std::find(before.begin(), before.end(), h) != before.end() || !WsIdentify(h, w) || !WsSame(W[i], w)) continue;
                    s[i] = {h, GetTickCount64()};
                    WsPlace(h, W[i]);
                    break;
                }
            } else if (s[i].at) {
                busy = true;
                if (GetTickCount64() - s[i].at > 700) { WsPlace(s[i].h, W[i]); s[i].at = 0; }
            }
        }
        if (!busy) break;
    }
    if (SUCCEEDED(co)) CoUninitialize();
    return 0;
}
static void WsOpen(const Workspace& ws) {
    auto* j = new WsJob{ws, ++g_wsGen};
    if (HANDLE t = CreateThread(nullptr, 0, WsThread, j, 0, nullptr)) CloseHandle(t); else delete j;
}
static int WsFind(const std::wstring& name) {
    for (size_t i = 0; i < g_ws.size(); i++) if (!_wcsicmp(g_ws[i].name.c_str(), name.c_str())) return (int)i;
    return -1;
}
static void WsMenu(HWND owner, std::wstring name) {  // right-click on a workspace; by value: the list may be read again while the menu is open
    HMENU m = CreatePopupMenu();
    AppendMenuW(m, MF_STRING, 1, L"Open");
    AppendMenuW(m, MF_STRING, 2, L"Update with the windows open now");
    AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(m, MF_STRING, 3, L"Delete");
    POINT p;
    GetCursorPos(&p);
    SetForegroundWindow(owner);
    int c = TrackPopupMenu(m, TPM_RETURNCMD | TPM_RIGHTBUTTON, p.x, p.y, 0, owner, nullptr);
    DestroyMenu(m);
    WsLoad();
    const int i = WsFind(name);
    if (!c || i < 0) return;
    if (c == 1) { HidePanel(); WsOpen(g_ws[i]); return; }
    if (c == 2) { auto now = WsCapture(); if (now.empty()) return; g_ws[i].wins = now; }
    else g_ws.erase(g_ws.begin() + i);
    WsStore();
    DrawPanel();
}

static std::vector<Row> BuildRows() {
    std::vector<Row> R;
    auto add = [&](RowType t, std::wstring text, std::wstring sub = L"") -> Row& {
        R.emplace_back();
        Row& r = R.back();
        r.type = t; r.text = std::move(text); r.sub = std::move(sub);
        return r;
    };
    auto link = [&](PCWSTR text, PCWSTR url) {
        Row& r = add(R_ITEM, text);
        r.act = A_URL; r.url = url;
    };
    // the device picker, as in the macOS sound menu: the current device is ticked, a click makes another the default
    auto devs = [&](int flow) {
        if (g_aud[flow].empty()) return;
        add(R_LABEL, flow ? L"Input" : L"Output");
        for (size_t i = 0; i < g_aud[flow].size(); i++) {
            const std::wstring& nm = g_aud[flow][i].name;
            Row& r = add(R_ITEM, nm.size() > 34 ? nm.substr(0, 33) + L"\x2026" : nm);
            r.on = g_aud[flow][i].def; r.act = A_AUDDEV; r.arg = flow * 100 + (int)i;
        }
    };
    auto mediaCard = [&] {
        EnterCriticalSection(&g_mCs);
        std::wstring t = g_mTitle, a = g_mArtist;
        bool playing = g_mPlaying;
        LeaveCriticalSection(&g_mCs);
        auto cut = [](std::wstring s) { return s.size() > 34 ? s.substr(0, 33) + L"\x2026" : s; };
        Row& card = add(R_MEDIA, cut(!g_mHas ? L"No player is listed by Windows" : t.empty() ? L"Unknown title" : t), cut(a));
        card.on = playing;
        card.act = A_MEDPLAY;
    };
    WCHAR b[96];
    switch (g_panelKind) {
        case K_QS: {
            add(R_TITLE, L"Quick settings");
            g_qs.clear();
            auto tile = [&](bool show, Kind k, std::wstring t, bool on, bool more = true) { if (show && InOrder(k)) g_qs.push_back({k, std::move(t), on, more}); };
            tile(g_wifiHas && g_s.showWifi, K_WIFI, g_wifiOn && !g_wifiSsid.empty() ? g_wifiSsid : L"Wi-Fi", g_wifiRadio);
            tile(g_btSeen && g_s.showBt, K_BT, L"Bluetooth", g_btOn);
            tile(g_s.showDnd, K_DND, L"Do Not Disturb", g_dnd, false);
            tile(g_s.showCaf, K_CAF, L"Caffeine", g_caffeine);
            tile(g_s.showMic, K_MIC, L"Microphone", g_vol[1] >= 0 && !g_mute[1]);
            tile(g_s.showPomo, K_POMO, L"Timer", g_phase != PH_IDLE && g_pRun);
            tile(g_s.showGame, K_GAME, L"Gaming mode", g_game, false);
            tile(g_s.showWall, K_WALL, L"Wallpapers", false, false);
            if (g_s.showWeather) {
                const Wx w = WxGet();
                swprintf_s(b, w.ok ? L"%d\xB0 outside" : L"Weather", (int)lroundf(WxTemp(w.t)));
                tile(true, K_WEATHER, b, false);
            }
            tile(g_s.showLaunch, K_LAUNCH, L"Quick launch", false);
            for (size_t i = 0; i < g_qs.size(); i += 2) add(R_TILES, L"").arg = (int)i;
            if (g_s.showVol) { Row& s = add(R_SLIDER, L""); s.glyph = g_mute[0] ? L"\xE74F" : L"\xE767"; s.val = std::max(g_vol[0], 0.f); s.act = A_VOL; }
            if (g_briOk && g_s.showBri) { Row& s = add(R_SLIDER, L""); s.glyph = L"\xE706"; s.val = std::max(g_bri, 0) / 100.f; s.act = A_BRI; }
            if (g_mHas && g_s.showMedia) mediaCard();
            if (g_s.showVol) {
                std::wstring dev = L"None";
                for (auto& a : g_aud[0]) if (a.def) dev = a.name.size() > 18 ? a.name.substr(0, 17) + L"\x2026" : a.name;
                Row& r = add(R_ITEM, L"Sound output", dev);
                r.act = A_PANEL; r.arg = K_VOL;
            }
            if (g_bat.present && g_s.showBat) {
                swprintf_s(b, L"%d%%  %s", g_bat.pct, g_bat.charging ? L"charging" : g_bat.ac ? L"plugged in" : L"on battery");
                Row& r = add(R_ITEM, L"Battery", b);
                r.act = A_PANEL; r.arg = K_BAT;
            }
            break;
        }
        case K_VOL: {
            swprintf_s(b, L"%d%%", (int)(std::max(g_vol[0], 0.f) * 100 + .5f));
            add(R_TITLE, L"Sound", g_vol[0] < 0 ? L"No output device" : b);
            Row& s = add(R_SLIDER, L"");
            s.glyph = g_mute[0] ? L"\xE74F" : L"\xE767"; s.val = std::max(g_vol[0], 0.f); s.act = A_VOL;
            Row& m = add(R_TOGGLE, L"Mute");
            m.on = g_mute[0]; m.act = A_VOLMUTE;
            devs(0);
            link(L"Sound settings\x2026", L"ms-settings:sound");
            break;
        }
        case K_MIC: {
            swprintf_s(b, L"%d%%", (int)(std::max(g_vol[1], 0.f) * 100 + .5f));
            add(R_TITLE, L"Microphone", g_vol[1] < 0 ? L"No input device" : b);
            Row& s = add(R_SLIDER, L"");
            s.glyph = L"\xE720"; s.val = std::max(g_vol[1], 0.f); s.act = A_MIC;
            Row& m = add(R_TOGGLE, L"Mute");
            m.on = g_mute[1]; m.act = A_MICMUTE;
            devs(1);
            link(L"Sound input settings\x2026", L"ms-settings:sound");
            break;
        }
        case K_BRI: {
            swprintf_s(b, L"%d%%", std::max(g_bri, 0));
            add(R_TITLE, L"Display", b);
            Row& s = add(R_SLIDER, L"");
            s.glyph = L"\xE706"; s.val = std::max(g_bri, 0) / 100.f; s.act = A_BRI;
            link(L"Display settings\x2026", L"ms-settings:display");
            break;
        }
        case K_POMO: {
            add(R_CLOCK, L"");
            break;
        }
        case K_DND: {
            add(R_TITLE, L"Do Not Disturb", g_dnd ? L"On" : L"Off");
            Row& t = add(R_TOGGLE, L"Silence notification banners");
            t.on = g_dnd; t.act = A_DNDTOG;
            link(L"Notification settings\x2026", L"ms-settings:notifications");
            break;
        }
        case K_TRAY: {
            swprintf_s(b, L"%d", (int)g_tray.size());
            add(R_TITLE, L"Tray apps", b);
            if (g_tray.empty()) add(R_LABEL, L"No tray apps are running");
            for (size_t i = 0; i < g_tray.size() && i < 14; i++) {
                Row& r = add(R_ITEM, g_tray[i].name);
                r.act = A_TRAYOPEN; r.arg = (int)i; r.exe = g_tray[i].exe;
            }
            for (size_t i = 0; i < g_drv.size(); i++) {
                Row& r = add(R_ITEM, L"Eject " + g_drv[i].name + L" (" + g_drv[i].letter + L":)");
                r.act = A_EJECT; r.arg = (int)i;
            }
            if (!g_ejMsg.empty()) add(R_LABEL, g_ejMsg);
            if (g_printers) {
                swprintf_s(b, L"%d", g_printers);
                Row& r = add(R_ITEM, L"Printers", b);
                r.act = A_URL; r.url = L"ms-settings:printers";
            }
            break;
        }
        case K_MEET: {
            auto items = MeetUpcoming(7, 6);
            SYSTEMTIME nw;
            GetLocalTime(&nw);
            const long long mn = MinOf(nw);
            auto when = [&](long long d) {  // "now", "in 25 min", "in 3 h", "in 2 d"
                if (d <= 0) return std::wstring(L"now");
                swprintf_s(b, d < 120 ? L"in %d min" : d < 2880 ? L"in %d h" : L"in %d d", d < 120 ? (int)d : d < 2880 ? (int)(d / 60) : (int)(d / 1440));
                return std::wstring(b);
            };
            add(R_TITLE, L"Meetings", items.empty() ? L"Nothing soon" : when(items[0].s - mn));
            int lastDay = -1;
            for (auto& it : items) {  // grouped under Today / Tomorrow / the weekday, like the section labels of the other flyouts
                SYSTEMTIME ss = StOf(it.s);
                const int day = (int)(MinOf(SYSTEMTIME{ss.wYear, ss.wMonth, 0, ss.wDay, 0, 0, 0, 0}) / 1440);
                if (day != lastDay) {
                    lastDay = day;
                    const int dn = (int)(MinOf(SYSTEMTIME{nw.wYear, nw.wMonth, 0, nw.wDay, 0, 0, 0, 0}) / 1440);
                    WCHAR dy[40];
                    if (day <= dn) wcscpy_s(dy, L"Today");
                    else if (day == dn + 1) wcscpy_s(dy, L"Tomorrow");
                    else GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &ss, L"dddd d MMM", dy, ARRAYSIZE(dy), nullptr);
                    add(R_LABEL, dy);
                }
                WCHAR tm[24], line[160];
                GetTimeFormatEx(LOCALE_NAME_USER_DEFAULT, TIME_NOSECONDS, &ss, nullptr, tm, ARRAYSIZE(tm));
                swprintf_s(line, L"%s  %.40s", tm, it.title.c_str());
                Row& r = add(R_ITEM, line);
                if (!it.link.empty()) { r.sub = L"Join"; r.act = A_MEETJOIN; r.url = it.link; }
                else r.sub = when(it.s - mn);
            }
            if (items.empty()) add(R_LABEL, L"Nothing in the next 7 days");
            add(R_ITEM, L"Add or edit meetings\x2026").act = A_MEETEDIT;
            add(R_ITEM, L"Meeting settings\x2026").act = A_MEETSET;
            break;
        }
        case K_MEDIA: {
            add(R_TITLE, L"Now playing", !g_mHas ? L"" : g_mPlaying ? L"Playing" : L"Paused");
            mediaCard();
            break;
        }
        case K_CPU: case K_DISK: case K_TEMP: case K_WATT: case K_NET: case K_WEATHER: case K_LAUNCH: {
            // "Button options" rows shared by the details flyouts of the live buttons
            auto options = [&](bool rate, int unit /*0 none, 1 network, 2 temperature*/, Kind hide) {
                add(R_LABEL, L"Button options");
                if (unit == 1) { Row& u = add(R_ITEM, L"Speed units"); u.sub = g_s.netBits ? L"Mbps" : L"MB/s"; u.act = A_OPTUNIT; u.arg = 0; }
                if (unit == 2) { Row& u = add(R_ITEM, L"Temperature unit"); u.sub = g_s.wxF ? L"\xB0" L"F" : L"\xB0" L"C"; u.act = A_OPTUNIT; u.arg = 1; }
                if (rate) { Row& rr = add(R_ITEM, L"Refresh every"); swprintf_s(b, L"%d s", g_s.liveRate); rr.sub = b; rr.act = A_OPTRATE; }
                auto hideRow = [&](PCWSTR t, Kind k) { Row& hd = add(R_ITEM, t); hd.act = A_HIDEBTN; hd.arg = (int)k; };
                if (hide == K_CPU && g_s.hypr) {  // two gauges share this flyout
                    if (g_s.hyprCpu) hideRow(L"Hide the CPU gauge", K_CPU);
                    if (g_s.hyprRam) hideRow(L"Hide the memory gauge", K_RAM);
                } else if (hide == K_CPU) {
                    if (g_s.showCpu) hideRow(L"Hide the CPU button", K_CPU);
                    if (g_s.showRam) hideRow(L"Hide the memory button", K_RAM);
                } else hideRow(L"Hide this button", hide);
            };
            auto gb = [](ULONGLONG v) {
                WCHAR t[32];
                if (v >= (1ull << 30)) swprintf_s(t, L"%.2f GB", v / 1073741824.0);
                else swprintf_s(t, L"%.1f MB", v / 1048576.0);
                return std::wstring(t);
            };
            if (g_panelKind == K_CPU) {
                swprintf_s(b, L"%d%%  \xB7  %d%%", (int)(g_cpu + .5f), (int)(g_ram + .5f));
                add(R_TITLE, L"CPU and memory", b);
                swprintf_s(b, L"CPU  %d%%", (int)(g_cpu + .5f));
                add(R_GRAPH, b).arg = 0;
                swprintf_s(b, L"Memory  %d%%   (%.1f of %.1f GB)", (int)(g_ram + .5f), g_ramUsed / 1073741824.0, g_ramTotal / 1073741824.0);
                add(R_GRAPH, b).arg = 1;
                if (!g_panelDetail) { link(L"Open Task Manager\x2026", L"taskmgr.exe"); break; }
                add(R_LABEL, L"Busiest by CPU");
                for (auto& p : g_topCpu) { Row& r = add(R_ITEM, p.name); swprintf_s(b, L"%.1f%%", p.cpu); r.sub = b; }
                add(R_LABEL, L"Busiest by memory");
                for (auto& p : g_topRam) { Row& r = add(R_ITEM, p.name); r.sub = gb((ULONGLONG)(p.mb * 1048576.0)); }
                ULONGLONG up = GetTickCount64() / 1000;
                swprintf_s(b, L"%d programs  \xB7  up %llud %lluh %llum", g_procCount, up / 86400, up / 3600 % 24, up / 60 % 60);
                add(R_LABEL, b);
                link(L"Open Task Manager\x2026", L"taskmgr.exe");
                link(L"Resource Monitor\x2026", L"resmon.exe");
                options(true, 0, K_CPU);
            } else if (g_panelKind == K_DISK) {
                swprintf_s(b, L"%d%% full", DiskPct());
                add(R_TITLE, L"Disk", b);
                for (int i = 0; i < 26; i++) {
                    const WCHAR root[] = {(WCHAR)(L'A' + i), L':', L'\\', 0};
                    ULARGE_INTEGER fr, tot;
                    if (!(GetLogicalDrives() >> i & 1) || GetDriveTypeW(root) != DRIVE_FIXED || !GetDiskFreeSpaceExW(root, nullptr, &tot, &fr) || !tot.QuadPart) continue;
                    const float f = 1 - (float)((double)fr.QuadPart / tot.QuadPart);
                    swprintf_s(b, L"%d%% used", (int)(f * 100 + .5f));
                    Row& r = add(R_BAR, std::wstring(L"Drive ") + root[0], b);
                    r.val = f;
                    r.arg = f >= .95f ? 2 : f >= .85f ? 1 : 0;
                    r.url = gb(fr.QuadPart) + L" free of " + gb(tot.QuadPart);
                }
                link(L"Storage settings\x2026", L"ms-settings:storagesense");
                if (g_panelDetail) options(false, 0, K_DISK);
            } else if (g_panelKind == K_TEMP || g_panelKind == K_WATT) {
                const bool tmp = g_panelKind == K_TEMP;
                const float v = tmp ? g_tempC : g_watt;
                if (v < 0) wcscpy_s(b, L"n/a");
                else if (tmp) swprintf_s(b, L"%d \xB0%s", (int)lroundf(WxTemp(v)), g_s.wxF ? L"F" : L"C");
                else swprintf_s(b, L"%.1f W", v);
                add(R_TITLE, tmp ? L"Temperature" : L"Power", b);
                if (v < 0) add(R_LABEL, tmp ? L"This PC does not tell Windows its temperature" : L"This PC does not tell Windows its power use");
                else add(R_GRAPH, tmp ? L"The hottest sensor, last minute" : g_wattOf.load() + std::wstring(L", last minute")).arg = tmp ? 3 : 4;
                link(tmp ? L"Open Task Manager\x2026" : L"Power settings\x2026", tmp ? L"taskmgr.exe" : L"ms-settings:powersleep");
                if (g_panelDetail) options(true, tmp ? 2 : 0, tmp ? K_TEMP : K_WATT);
            } else if (g_panelKind == K_NET) {
                WCHAR d[32], u[32];
                FmtSpeed(g_netDn, d, 32, false);
                FmtSpeed(g_netUp, u, 32, false);
                add(R_TITLE, L"Network", std::wstring(L"\x2193 ") + d);
                swprintf_s(b, L"\x2193 %s     \x2191 %s", d, u);
                add(R_GRAPH, b).arg = 2;
                if (g_wifiUse.id) {
                    add(R_ITEM, L"Wi-Fi session download").sub = gb(g_wifiUse.in);
                    add(R_ITEM, L"Wi-Fi session upload").sub = gb(g_wifiUse.out);
                }
                if (!g_panelDetail) { link(L"Network settings\x2026", L"ms-settings:network"); break; }
                std::wstring nm(g_netName.begin(), g_netName.end());
                if (nm.size() > 36) nm = nm.substr(0, 35) + L"\x2026";
                add(R_LABEL, nm.empty() ? L"No active connection" : L"Adapter  " + nm);
                if (!g_netIp.empty()) add(R_LABEL, L"IP address  " + g_netIp);
                add(R_LABEL, L"Downloaded since start  " + gb(g_netTotIn));
                add(R_LABEL, L"Uploaded since start  " + gb(g_netTotOut));
                link(L"Network settings\x2026", L"ms-settings:network");
                link(L"Network connections\x2026", L"ncpa.cpl");
                options(true, 1, K_NET);
            } else if (g_panelKind == K_WEATHER) {
                Wx w = WxGet();
                add(R_TITLE, L"Weather", w.place);
                if (!w.ok) add(R_LABEL, g_wxBusy || !w.failed ? L"Loading\x2026" : L"Could not load the weather (offline?)");
                else {
                    swprintf_s(b, L"%d\xB0%s   %s", (int)lroundf(WxTemp(w.t)), g_s.wxF ? L"F" : L"C", WxName(w.code));
                    add(R_LABEL, b);
                    swprintf_s(b, L"Feels %d\xB0  \xB7  Humidity %d%%  \xB7  Wind %.0f %s", (int)lroundf(WxTemp(w.feels)), w.hum, g_s.wxF ? w.wind * 0.621f : w.wind, g_s.wxF ? L"mph" : L"km/h");
                    add(R_LABEL, b);
                    if (!g_panelDetail) {
                        swprintf_s(b, L"Today  %d\xB0 / %d\xB0", (int)lroundf(WxTemp(w.dmax[0])), (int)lroundf(WxTemp(w.dmin[0])));
                        add(R_LABEL, b);
                    }
                }
                if (!g_panelDetail) { add(R_ITEM, L"Refresh now").act = A_WXREFRESH; break; }
                if (w.ok) {
                    add(R_LABEL, L"Forecast");
                    const PCWSTR days[] = {L"Today", L"Tomorrow", L"In 2 days"};
                    for (int i = 0; i < 3; i++) {
                        Row& r = add(R_ITEM, std::wstring(days[i]) + L"  \xB7  " + WxName(w.dcode[i]));
                        swprintf_s(b, L"%d\xB0 / %d\xB0", (int)lroundf(WxTemp(w.dmax[i])), (int)lroundf(WxTemp(w.dmin[i])));
                        r.sub = b;
                    }
                }
                add(R_ITEM, L"Refresh now").act = A_WXREFRESH;
                add(R_ITEM, L"Change city\x2026").act = A_SETTINGS;
                options(false, 2, K_WEATHER);
            } else {  // quick launch
                const std::wstring& p = g_s.launchPath;
                size_t sl = p.find_last_of(L"\\/");
                std::wstring nm = sl == std::wstring::npos ? p : p.substr(sl + 1);
                add(R_TITLE, L"Quick launch", nm.size() > 24 ? nm.substr(0, 23) + L"\x2026" : nm);
                add(R_ITEM, L"Open").act = A_LAUNCHRUN;
                add(R_ITEM, L"Run as administrator").act = A_LAUNCHADMIN;
                add(R_ITEM, L"Show in folder").act = A_LAUNCHDIR;
                add(R_ITEM, L"Choose another app\x2026").act = A_SETTINGS;
                options(false, 0, K_LAUNCH);
            }
            break;
        }
        case K_CAF: {
            if (!g_caffeine) wcscpy_s(b, L"Off");
            else if (g_cafEnd) swprintf_s(b, L"%llu min left", (g_cafEnd - GetTickCount64()) / 60000 + 1);
            else wcscpy_s(b, L"On");
            add(R_TITLE, L"Caffeine", b);
            Row& t = add(R_TOGGLE, g_bat.present ? L"Stay awake, lid closed too" : L"Keep this PC awake");
            t.on = g_caffeine; t.act = A_CAFTOG;
            add(R_LABEL, L"Stay awake for");
            const std::pair<PCWSTR, int> durs[] = {{L"30 minutes", 30}, {L"1 hour", 60}, {L"2 hours", 120}, {L"Until turned off", 0}};
            for (auto& [name, mins] : durs) {
                Row& d = add(R_ITEM, name);
                d.act = A_CAFDUR; d.arg = mins;
                d.on = g_caffeine && g_cafMin == mins;
            }
            break;
        }
        case K_WIFI: {
            std::wstring ssid;
            ssid = g_wifiSsid;
            for (auto& n : g_nets) if (ssid.empty() && n.connected) ssid = n.ssid;
            add(R_TITLE, L"Wi-Fi", !g_wifiRadio ? L"Off" : ssid.empty() ? (g_wifiOn ? L"Connected" : L"Not connected") : ssid);
            Row& t = add(R_TOGGLE, L"Wi-Fi");
            t.on = g_wifiRadio; t.act = A_WIFITOG;
            if (g_wifiRadio) {
                add(R_LABEL, L"Networks");
                for (size_t i = 0; i < g_nets.size(); i++) {
                    const Net& n = g_nets[i];
                    swprintf_s(b, L"%s  %d%%", n.secured ? L"Secured" : L"Open", n.quality);
                    Row& r = add(R_ITEM, n.ssid, b);
                    r.on = n.connected; r.act = A_NET; r.arg = (int)i;
                }
                if (g_nets.empty() && g_netsBlind) link(L"Names hidden: turn on Location access", L"ms-settings:privacy-location");
            }
            link(L"Wi-Fi settings\x2026", L"ms-settings:network-wifi");
            break;
        }
        case K_BT: {
            add(R_TITLE, L"Bluetooth", g_btOn ? L"On" : L"Off");
            Row& t = add(R_TOGGLE, L"Bluetooth");
            t.on = g_btOn; t.act = A_BTQS;
            if (!g_btDevs.empty()) add(R_LABEL, L"Devices");
            for (auto& d : g_btDevs) {
                Row& r = add(R_ITEM, d.name, d.connected ? L"Connected" : L"");
                r.act = A_URL; r.url = L"ms-settings:bluetooth";
            }
            link(L"Bluetooth settings\x2026", L"ms-settings:bluetooth");
            break;
        }
        case K_BAT: {
            const Bat& s = g_bat;
            swprintf_s(b, L"%d%%  %s", s.pct, s.charging ? L"charging" : s.ac ? L"plugged in" : L"on battery");
            add(R_TITLE, L"Battery", b);
            if (s.detail && s.rateW != 0) swprintf_s(b, L"%.1f W  %s", fabs(s.rateW), s.rateW > 0 ? L"in" : L"out");
            else wcscpy_s(b, L"n/a");
            add(R_ITEM, L"Power draw", b);
            if (s.detail && s.designWh > 0)
                swprintf_s(b, L"%.0f%%  (%.1f / %.1f Wh)", s.fullWh * 100 / s.designWh, s.fullWh, s.designWh);
            else wcscpy_s(b, L"n/a");
            add(R_ITEM, L"Health", b);
            if (s.detail && s.cycles) swprintf_s(b, L"%lu", s.cycles); else wcscpy_s(b, L"n/a");
            add(R_ITEM, L"Cycle count", b);
            if (s.mins >= 0) swprintf_s(b, L"%d h %02d min", s.mins / 60, s.mins % 60); else wcscpy_s(b, L"n/a");
            add(R_ITEM, L"Time left", b);
            link(L"Battery settings\x2026", L"ms-settings:batterysaver");
            break;
        }
        case K_APP: {
            const App* a = MenuApp();
            if (!a) { add(R_TITLE, L"App", L"Closed"); break; }
            bool run = !a->wins.empty(), hasExe = !a->exe.empty();
            if (!run) wcscpy_s(b, L"Not running");
            else if (g_stMb >= 1024) swprintf_s(b, L"%.2f GB", g_stMb / 1024);
            else swprintf_s(b, L"%.0f MB", g_stMb);
            add(R_TITLE, AppDisplayName(a->exe, run ? a->wins[0] : nullptr), b);
            if (run) {
                if (g_stCpu < 0) wcscpy_s(b, L"\x2026"); else swprintf_s(b, L"%.1f%%", g_stCpu);
                swprintf_s(b + 16, 40, L"%d", g_stN);
                add(R_ITEM, L"CPU", b);
                add(R_ITEM, L"Processes", b + 16);
            }
            if (hasExe) {
                if (!a->pwa) add(R_ITEM, FindPath(g_s.pinned, PinEntry(a->exe, a->profDir)) >= 0 ? L"Unpin from sidebar" : a->profile.empty() ? L"Pin to sidebar" : (L"Pin profile " + a->profile).c_str()).act = A_APPPIN;
                add(R_ITEM, L"New window").act = A_APPNEW;
                add(R_ITEM, L"Run as administrator").act = A_APPADMIN;
                add(R_ITEM, L"Open file location").act = A_APPFOLDER;
            }
            if (run) {
                HWND w0 = a->wins[0];
                add(R_ITEM, L"Minimize").act = A_WMIN;
                add(R_ITEM, IsZoomed(w0) ? L"Restore" : L"Maximize").act = A_WMAX;
                Row& top = add(R_TOGGLE, L"Always on top");
                top.act = A_WTOP; top.on = (GetWindowLongW(w0, GWL_EXSTYLE) & WS_EX_TOPMOST) != 0;
                add(R_ITEM, L"Close window").act = A_APPCLOSE;
                add(R_ITEM, L"End task").act = A_APPKILL;
            }
#ifdef STANDALONE
            add(R_ITEM, L"Bar settings\x2026").act = A_BARSET;
#endif
            break;
        }
        case K_WORK: {
            swprintf_s(b, L"%d", (int)g_ws.size());
            add(R_TITLE, L"Workspaces", b);
            if (g_ws.empty()) add(R_LABEL, L"Save the windows you have open as a set");
            for (size_t i = 0; i < g_ws.size() && i < 14; i++) {
                const size_t n = g_ws[i].wins.size();
                Row& r = add(R_ITEM, g_ws[i].name, std::to_wstring(n) + (n == 1 ? L" window" : L" windows"));
                r.act = A_WSOPEN; r.arg = (int)i;
                if (n) r.exe = g_ws[i].wins[0].exe;
            }
            add(R_ITEM, L"Save open windows\x2026").act = A_WSSAVE;
            if (!g_ws.empty()) add(R_LABEL, L"Right-click one to update or delete it");
            break;
        }
        case K_PINAPPS: {
            swprintf_s(b, L"%d", (int)g_s.pinned.size());
            add(R_TITLE, L"Pinned apps", b);
            if (g_s.pinned.empty()) add(R_LABEL, L"Drop a program or shortcut on the bar to pin it");
            for (size_t i = 0; i < g_s.pinned.size(); i++) {
                std::wstring pe, pd;
                SplitPin(g_s.pinned[i], pe, pd);
                std::wstring name = PathFindFileNameW(pe.c_str());
                if (name.size() > 4 && _wcsicmp(name.c_str() + name.size() - 4, L".exe") == 0) name.resize(name.size() - 4);
                bool run = i < g_apps.size() && !g_apps[i].wins.empty();
                if (!pd.empty()) name += L" (" + pd + L")";
                Row& r = add(R_ITEM, name, run ? L"Running" : L"");
                r.act = A_LAUNCH; r.arg = (int)i;
            }
            if (g_pinBoth) {
                swprintf_s(b, L"%d", (int)g_files.size());
                add(R_TITLE, L"Pinned files and folders", b);
                if (g_files.empty()) add(R_LABEL, L"Drop a file or folder on the bar to pin it");
                for (size_t i = 0; i < g_files.size(); i++) {
                    Row& r = add(R_ITEM, PathFindFileNameW(g_files[i].c_str()),
                                 (GetFileAttributesW(g_files[i].c_str()) & FILE_ATTRIBUTE_DIRECTORY) ? L"Folder" : L"");
                    r.act = A_OPENFILE; r.arg = (int)i;
                }
            }
            break;
        }
        case K_PINFILES: {
            swprintf_s(b, L"%d", (int)g_files.size());
            add(R_TITLE, L"Pinned files", b);
            if (g_files.empty()) add(R_LABEL, L"Drop a file or folder on the sidebar to pin it");
            for (size_t i = 0; i < g_files.size(); i++) {
                Row& r = add(R_ITEM, PathFindFileNameW(g_files[i].c_str()),
                             (GetFileAttributesW(g_files[i].c_str()) & FILE_ATTRIBUTE_DIRECTORY) ? L"Folder" : L"");
                r.act = A_OPENFILE; r.arg = (int)i;
            }
            break;
        }
        default: {  // K_CLOCK: the date, a month grid, and the selected day's events
            SYSTEMTIME t;
            GetLocalTime(&t);
            GetTimeFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &t, nullptr, b, ARRAYSIZE(b));
            add(R_TITLE, L"Calendar", b);
            add(R_CAL, L"");
            if (g_s.calFeeds.empty()) {
                add(R_LABEL, L"Add calendar links in settings to see events");
            } else {
                long long a = DayMin(g_calY, g_calM, std::max(g_calSel, 1));
                SYSTEMTIME sd = StOf(a);
                WCHAR day[48];
                GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &sd, L"dddd d MMMM", day, ARRAYSIZE(day), nullptr);
                add(R_LABEL, day);
                int shown = 0, more = 0;
                EnterCriticalSection(&g_calCs);
                for (auto& e : g_evs) {
                    if (e.s >= a + 1440) break;
                    if (std::max(e.e, e.s + 1) <= a) continue;
                    if (shown >= 5) { more++; continue; }
                    shown++;
                    WCHAR line[96];
                    if (e.allDay) swprintf_s(line, L"All day  %.40s", e.title.c_str());
                    else {
                        SYSTEMTIME st = StOf(e.s);
                        swprintf_s(line, L"%02d:%02d  %.40s", st.wHour, st.wMinute, e.title.c_str());
                    }
                    add(R_ITEM, line);
                }
                LeaveCriticalSection(&g_calCs);
                if (more) { swprintf_s(day, L"+%d more", more); add(R_LABEL, day); }
                if (!shown) add(R_LABEL, g_calBusy && !g_calLoaded ? L"Loading calendars\x2026" : L"No events");
                if (g_calFail) { swprintf_s(day, L"%d calendar link(s) could not be loaded", g_calFail); add(R_LABEL, day); }
            }
            link(L"Date & time settings\x2026", L"ms-settings:dateandtime");
        }
    }
    return R;
}

// ---------------------------------------------------------------- clock flyout: Timer, Stopwatch, Pomodoro
// One custom-drawn card (like the Windows Clock app): tabs on top; Timer and Pomodoro show hour / minute / second
// columns to set (wheel over a column, or click the dim number above / below the current one), then round Cancel and
// Start buttons; once running, a progress ring with Cancel and Pause. shortcut: no laps, no alarms, and Pomodoro has
// no "skip" any more (Cancel + Start do the same job).
static int g_ckTab = 2;  // 0 timer, 1 stopwatch, 2 pomodoro
static const float kCkGroupH = 118, kCkBtnR = 30;
static void HidePanel();
static bool CkRunning() { return (g_ckTab == 2 && g_phase != PH_IDLE) || (g_ckTab == 0 && g_tmState != 0); }
static float ClockH() {
    if (g_ckTab == 1) return 250;
    if (CkRunning()) return 322;
    return g_ckTab == 0 ? 252 : 376;
}
static float CkGroupY(int g) { return 52.f + g * 124; }
static float CkBtnY() {
    if (g_ckTab == 1) return 190;
    if (CkRunning()) return 288;
    return g_ckTab == 0 ? 52 + kCkGroupH + 42 : CkGroupY(1) + kCkGroupH + 42;
}

static void CkStep(int pick, int col, int d) {
    int sec = Pick(pick), hms[3] = {sec / 3600, sec / 60 % 60, sec % 60}, mod[3] = {24, 60, 60};
    hms[col] = (hms[col] + d + mod[col]) % mod[col];
    sec = hms[0] * 3600 + hms[1] * 60 + hms[2];
    Pick(pick) = std::max(sec, 1);
    SavePicks();
}

static void ClockDraw(ID2D1RenderTarget* rt, float y0, float W, ID2D1Brush* tx, ID2D1Brush* dim, ID2D1Brush* ac,
                      ID2D1Brush* track, ID2D1Brush* hov) {
    IDWriteTextFormat *&fTab = g_ckFmt[0], *&fMid = g_ckFmt[1], *&fBig = g_ckFmt[2];
    if (!fTab) {
        auto mk = [](float size, DWRITE_FONT_WEIGHT wt, IDWriteTextFormat** out) {
            g_dw->CreateTextFormat(g_font, g_fontCol, wt, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, size, L"", out);
            (*out)->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            (*out)->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        };
        mk(13, DWRITE_FONT_WEIGHT_SEMI_BOLD, &fTab);
        mk(22, DWRITE_FONT_WEIGHT_SEMI_BOLD, &fMid);
        mk(38, DWRITE_FONT_WEIGHT_SEMI_BOLD, &fBig);
    }
    const D2D1_COLOR_F green = D2D1::ColorF(0xa6e3a1), orange = D2D1::ColorF(1.f, 0.62f, 0.04f);
    ID2D1SolidColorBrush* cb = nullptr;
    rt->CreateSolidColorBrush(green, &cb);
    // tabs
    static const WCHAR* tabs[3] = {L"Timer", L"Stopwatch", L"Pomodoro"};
    float tw = (W - 24) / 3;
    rt->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(12, y0 + 8, W - 12, y0 + 40), 16, 16), hov);
    for (int i = 0; i < 3; i++) {
        if (i == g_ckTab)
            rt->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(12 + i * tw + 2, y0 + 10, 12 + (i + 1) * tw - 2, y0 + 38), 14, 14), track);
        Text(rt, fTab, tabs[i], D2D1::RectF(12 + i * tw, y0 + 8, 12 + (i + 1) * tw, y0 + 40), i == g_ckTab ? tx : dim);
    }
    auto circ = [&](float cx, float cy, const WCHAR* label, D2D1_COLOR_F c, float fillA) {
        cb->SetColor(D2D1::ColorF(c.r, c.g, c.b, fillA));
        rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), kCkBtnR, kCkBtnR), cb);
        cb->SetColor(D2D1::ColorF(c.r, c.g, c.b, 0.5f));
        rt->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), kCkBtnR - 0.5f, kCkBtnR - 0.5f), cb, 1);
        cb->SetColor(c);
        Text(rt, fTab, label, D2D1::RectF(cx - kCkBtnR, cy - kCkBtnR, cx + kCkBtnR, cy + kCkBtnR), cb);
    };
    const D2D1_COLOR_F grey = g_s.text;
    float by = y0 + CkBtnY(), lx = 62, rx = W - 62;
    auto group = [&](float gy, const WCHAR* label, int pick) {
        if (label[0]) Text(rt, g_smallFmt, label, D2D1::RectF(0, gy, W, gy + 16), dim);
        int sec = Pick(pick), v[3] = {sec / 3600, sec / 60 % 60, sec % 60}, mod[3] = {24, 60, 60};
        static const WCHAR* unit[3] = {L"hours", L"min", L"sec"};
        for (int c = 0; c < 3; c++) {
            float l = 45.f + c * 70;
            WCHAR b[8];
            swprintf_s(b, L"%02d", (v[c] + mod[c] - 1) % mod[c]);
            Text(rt, fTab, b, D2D1::RectF(l, gy + 18, l + 70, gy + 42), dim);
            rt->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(l + 4, gy + 44, l + 66, gy + 76), 8, 8), hov);
            swprintf_s(b, L"%02d", v[c]);
            Text(rt, fMid, b, D2D1::RectF(l, gy + 44, l + 70, gy + 76), tx);
            swprintf_s(b, L"%02d", (v[c] + 1) % mod[c]);
            Text(rt, fTab, b, D2D1::RectF(l, gy + 78, l + 70, gy + 102), dim);
            Text(rt, g_smallFmt, unit[c], D2D1::RectF(l, gy + 102, l + 70, gy + 118), dim);
        }
    };
    auto clockText = [](ULONGLONG ms, WCHAR* out, size_t n) {
        ULONGLONG s = ms / 1000;
        if (s >= 3600) swprintf_s(out, n, L"%llu:%02llu:%02llu", s / 3600, s / 60 % 60, s % 60);
        else swprintf_s(out, n, L"%02llu:%02llu", s / 60, s % 60);
    };
    if (g_ckTab == 1) {  // stopwatch
        WCHAR t[24];
        clockText(StopwatchMs(), t, ARRAYSIZE(t));
        Text(rt, fBig, t, D2D1::RectF(0, y0 + 80, W, y0 + 130), tx);
        Text(rt, g_smallFmt, L"Stopwatch", D2D1::RectF(0, y0 + 130, W, y0 + 150), dim);
        circ(lx, by, L"Reset", grey, 0.1f);
        circ(rx, by, g_swRun ? L"Stop" : L"Start", g_swRun ? orange : green, 0.2f);
    } else if (!CkRunning()) {  // set the length
        if (g_ckTab == 2) {
            group(y0 + CkGroupY(0), L"Focus", 0);
            group(y0 + CkGroupY(1), L"Break", 1);
        } else {
            group(y0 + CkGroupY(0), L"", 2);
        }
        circ(lx, by, L"Cancel", grey, 0.1f);
        circ(rx, by, L"Start", green, 0.2f);
    } else {  // running or paused: a ring of what is left
        bool pomo = g_ckTab == 2, run = pomo ? g_pRun : g_tmState == 1;
        ULONGLONG left = pomo ? PomoLeft() : TimerLeft(), len = pomo ? PomoLen(g_phase) : g_tmLen;
        float frac = len ? std::min(1.f, (float)left / (float)len) : 0.f;
        D2D1_COLOR_F rc = pomo ? (g_phase == PH_BREAK ? green : orange) : g_s.accent;
        const float cx = W / 2, cy = y0 + 152, R = 88;
        cb->SetColor(D2D1::ColorF(rc.r, rc.g, rc.b, 0.2f));
        rt->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), R, R), cb, 8);
        cb->SetColor(rc);
        if (frac >= 0.999f) {
            rt->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), R, R), cb, 8);
        } else if (frac > 0.002f) {
            ID2D1PathGeometry* g = nullptr;
            ID2D1GeometrySink* sk = nullptr;
            ID2D1StrokeStyle* ss = nullptr;
            D2D1_STROKE_STYLE_PROPERTIES sp = D2D1::StrokeStyleProperties(D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND);
            g_d2d->CreateStrokeStyle(sp, nullptr, 0, &ss);
            if (SUCCEEDED(g_d2d->CreatePathGeometry(&g)) && SUCCEEDED(g->Open(&sk))) {
                float a = -1.5707963f + 6.2831853f * frac;
                sk->BeginFigure(D2D1::Point2F(cx, cy - R), D2D1_FIGURE_BEGIN_HOLLOW);
                sk->AddArc(D2D1::ArcSegment(D2D1::Point2F(cx + R * cosf(a), cy + R * sinf(a)), D2D1::SizeF(R, R), 0,
                                            D2D1_SWEEP_DIRECTION_CLOCKWISE, frac > 0.5f ? D2D1_ARC_SIZE_LARGE : D2D1_ARC_SIZE_SMALL));
                sk->EndFigure(D2D1_FIGURE_END_OPEN);
                sk->Close();
                rt->DrawGeometry(g, cb, 8, ss);
            }
            Rel(sk);
            Rel(g);
            Rel(ss);
        }
        WCHAR t[24];
        clockText(left + 999, t, ARRAYSIZE(t));  // shows 00:01 until the very end, like a clock
        Text(rt, fBig, t, D2D1::RectF(cx - R, cy - 34, cx + R, cy + 10), tx);
        Text(rt, g_smallFmt, pomo ? (g_phase == PH_BREAK ? L"Break" : L"Focus") : L"Timer", D2D1::RectF(cx - R, cy + 18, cx + R, cy + 38), dim);
        circ(lx, by, L"Cancel", grey, 0.1f);
        circ(rx, by, run ? L"Pause" : L"Resume", run ? orange : green, 0.2f);
    }
    Rel(cb);
}

static void ClockClick(float x, float y, float W) {
    if (y >= 8 && y <= 40 && x >= 12 && x <= W - 12) { g_ckTab = std::clamp((int)((x - 12) / ((W - 24) / 3)), 0, 2); return; }
    float by = CkBtnY();
    int btn = hypotf(x - 62, y - by) <= kCkBtnR ? 0 : hypotf(x - (W - 62), y - by) <= kCkBtnR ? 1 : -1;
    if (btn >= 0) {
        if (g_ckTab == 2) {
            if (btn == 0) { if (g_phase == PH_IDLE) HidePanel(); else PomoEnter(PH_IDLE); }
            else PomoToggle();
        } else if (g_ckTab == 0) {
            if (btn == 0) { if (g_tmState == 0) HidePanel(); else TimerAction(1); }
            else TimerAction(0);
        } else if (btn == 0) { g_swRun = false; g_swAcc = 0; }
        else if (g_swRun) { g_swAcc = StopwatchMs(); g_swRun = false; }
        else { g_swStart = GetTickCount64(); g_swRun = true; }
        return;
    }
    if (CkRunning() || g_ckTab == 1) return;
    for (int g = 0; g < (g_ckTab == 2 ? 2 : 1); g++) {
        float gy = CkGroupY(g);
        for (int c = 0; c < 3; c++) {
            float l = 45.f + c * 70;
            if (x < l || x >= l + 70) continue;
            if (y >= gy + 18 && y < gy + 42) CkStep(g_ckTab == 2 ? g : 2, c, -1);
            else if (y >= gy + 78 && y < gy + 102) CkStep(g_ckTab == 2 ? g : 2, c, 1);
        }
    }
}

static void ClockWheel(float x, float y, int dir) {  // y relative to the card
    if (CkRunning() || g_ckTab == 1) return;
    for (int g = 0; g < (g_ckTab == 2 ? 2 : 1); g++) {
        float gy = CkGroupY(g);
        for (int c = 0; c < 3; c++) {
            float l = 45.f + c * 70;
            if (x >= l && x < l + 70 && y >= gy + 16 && y < gy + kCkGroupH) CkStep(g_ckTab == 2 ? g : 2, c, dir);
        }
    }
}

static float RowHeight(RowType t) {
    switch (t) {
        case R_TITLE: return 38;
        case R_SLIDER: return 44;
        case R_TOGGLE: return 42;
        case R_ITEM: return 34;
        case R_CAL: return kCalH;
        case R_MEDIA: return 118;
        case R_CLOCK: return ClockH();
        case R_GRAPH: return 82;
        case R_BAR: return 66;
        case R_TILES: return 48;
        default: return 26;
    }
}

static void ResizePanel(int h) {
    POINT anchor{g_panel.rc.left, g_panel.rc.top};
    int mid = anchor.y + (g_panel.rc.bottom - g_panel.rc.top) / 2;
    int y = g_s.barHz ? (g_panel.rc.top > (g_mon.top + g_mon.bottom) / 2 - 1 ? g_panel.rc.bottom - h : g_panel.rc.top)  // horizontal bar: grow away from the bar
                      : std::clamp(mid - h / 2, (int)g_mon.top + g_s.frameWidth, (int)g_mon.bottom - g_s.frameWidth - h);
    FreeBuffers(g_panel);
    g_panel.rc = {anchor.x, y, anchor.x + (int)kPanelW, y + h};
    SetWindowPos(g_panel.hwnd, HWND_TOPMOST, anchor.x, y, (int)kPanelW, h, SWP_NOACTIVATE);
    CreateBuffers(g_panel);
}

static D2D1_COLOR_F Alpha(D2D1_COLOR_F c, float a) { c.a = a; return c; }

static void DrawPanel() {
    if (!g_panel.hwnd) return;
    std::vector<Row> rows = BuildRows();
    float y = 10;
    for (auto& r : rows) { r.y = y; r.h = RowHeight(r.type); y += r.h; }
    int H = (int)(y + 10);
    if (H != g_panel.rc.bottom - g_panel.rc.top) ResizePanel(H);
    g_rows = rows;

    ID2D1DCRenderTarget* rt = g_panel.rt;
    const float W = kPanelW;
    RECT rc{0, 0, (int)W, H};
    rt->BindDC(g_panel.mdc, &rc);
    rt->BeginDraw();
    rt->Clear(D2D1::ColorF(0, 0));
    ID2D1SolidColorBrush *bg = nullptr, *tx = nullptr, *dim = nullptr, *ac = nullptr, *white = nullptr, *track = nullptr,
                         *edge = nullptr, *hov = nullptr;
    rt->CreateSolidColorBrush(Alpha(g_s.bg, 0.96f), &bg);
    rt->CreateSolidColorBrush(g_s.text, &tx);
    rt->CreateSolidColorBrush(Alpha(g_s.text, 0.75f), &dim);
    rt->CreateSolidColorBrush(g_s.accent, &ac);
    rt->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1), &white);
    rt->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 0.16f), &track);
    rt->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 0.12f), &edge);
    rt->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 0.08f), &hov);

    D2D1_ROUNDED_RECT card = D2D1::RoundedRect(D2D1::RectF(0.5f, 0.5f, W - 0.5f, (float)H - 0.5f), 20, 20);
    ID2D1Brush* glass = GlassBrush(g_panel, rt, 1.f);
    if (glass) {
        if (ID2D1Brush* old = GlassPrev(rt)) rt->FillRoundedRectangle(card, old);
        rt->FillRoundedRectangle(card, glass);
    } else rt->FillRoundedRectangle(card, bg);
    rt->DrawRoundedRectangle(card, edge, 1);
    if (glass) GlassRim(rt, card);

    for (size_t i = 0; i < g_rows.size(); i++) {
        const Row& r = g_rows[i];
        D2D1_RECT_F line = D2D1::RectF(16, r.y, W - 16, r.y + r.h);
        switch (r.type) {
            case R_TITLE:
                Text(rt, g_panelTitleFmt, r.text.c_str(), line, tx);
                Text(rt, g_panelRightFmt, r.sub.c_str(), D2D1::RectF(W / 2 - 20, r.y, W - 16, r.y + r.h), dim);
                rt->DrawLine(D2D1::Point2F(16, r.y + r.h - 1), D2D1::Point2F(W - 16, r.y + r.h - 1), edge, 1);
                break;
            case R_LABEL: {
                std::wstring cap = r.text;
                for (auto& c : cap) c = towupper(c);
                Text(rt, g_panelSmallFmt, cap.c_str(), line, dim);
                break;
            }
            case R_TILES:
                for (int n = r.arg; n < r.arg + 2 && n < (int)g_qs.size(); n++) {
                    const QsTile& q = g_qs[n];
                    const float x = n % 2 ? W / 2 + 3 : 10, x1 = x + W / 2 - 13;
                    const D2D1_ROUNDED_RECT box = D2D1::RoundedRect(D2D1::RectF(x, r.y + 3, x1, r.y + r.h - 3), 21, 21);
                    rt->FillRoundedRectangle(box, q.on ? ac : track);
                    if (g_qsHot / 2 == n && g_qsHot >= 0) rt->FillRoundedRectangle(box, hov);
                    ID2D1SolidColorBrush* col = q.on ? bg : tx;
                    MacIcon(rt, q.k, D2D1::RectF(x + 6, r.y + 6, x + 38, r.y + r.h - 6), col, q.k == K_MIC && g_mute[1], 0, false);
                    const D2D1_RECT_F tr = D2D1::RectF(x + 38, r.y, x1 - (q.more ? 22 : 6), r.y + r.h);
                    rt->PushAxisAlignedClip(tr, D2D1_ANTIALIAS_MODE_ALIASED);
                    Text(rt, g_panelSmallFmt, q.text.c_str(), tr, col);
                    rt->PopAxisAlignedClip();
                    if (q.more) {
                        const float ax = x1 - 15, ay = r.y + r.h / 2, aw = g_qsHot == n * 2 + 1 ? 2.4f : 1.5f;
                        rt->DrawLine(D2D1::Point2F(ax - 2, ay - 4), D2D1::Point2F(ax + 2, ay), col, aw);
                        rt->DrawLine(D2D1::Point2F(ax + 2, ay), D2D1::Point2F(ax - 2, ay + 4), col, aw);
                    }
                }
                break;
            case R_SLIDER: {
                float cy = r.y + r.h / 2, tl = kTrackL, tr = W - kTrackPad;
                if (g_s.macIcons && (r.act == A_VOL || r.act == A_MIC || r.act == A_BRI))
                    MacIcon(rt, r.act == A_VOL ? K_VOL : r.act == A_MIC ? K_MIC : K_BRI, D2D1::RectF(10, r.y, 46, r.y + r.h), dim,
                            r.act == A_VOL ? g_mute[0] : r.act == A_MIC ? g_mute[1] : false, 0, false);
                else Text(rt, g_glyphFmt, r.glyph, D2D1::RectF(10, r.y, 46, r.y + r.h), dim);
                rt->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(tl, cy - 4, tr, cy + 4), 4, 4), track);
                float x = tl + (tr - tl) * std::clamp(r.val, 0.f, 1.f);
                rt->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(tl, cy - 4, x, cy + 4), 4, 4), ac);
                rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(x, cy), 10, 10), white);
                break;
            }
            case R_TOGGLE: {
                rt->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(8, r.y + 1, W - 8, r.y + r.h - 1), 12, 12), hov);
                Text(rt, g_panelFmt, r.text.c_str(), D2D1::RectF(24, r.y, W - 16, r.y + r.h), tx);
                float cy = r.y + r.h / 2, sr = W - 20, sl = sr - 46;
                rt->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(sl, cy - 13, sr, cy + 13), 13, 13),
                                         r.on ? ac : track);
                rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(r.on ? sr - 13 : sl + 13, cy), 10, 10), white);
                break;
            }
            case R_CAL: {
                SYSTEMTIME t;
                GetLocalTime(&t);
                WCHAR head[48];
                SYSTEMTIME first{};
                first.wYear = (WORD)g_calY; first.wMonth = (WORD)g_calM; first.wDay = 1;
                GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &first, L"MMMM yyyy", head, ARRAYSIZE(head), nullptr);
                Text(rt, g_panelTitleFmt, head, D2D1::RectF(16, r.y, W - 80, r.y + kCalHead), tx);
                Text(rt, g_glyphFmt, L"\xE76B", D2D1::RectF(W - 16 - 62, r.y, W - 16 - 32, r.y + kCalHead), dim);
                Text(rt, g_glyphFmt, L"\xE76C", D2D1::RectF(W - 16 - 30, r.y, W - 16, r.y + kCalHead), dim);
                static const WCHAR* wk[7] = {L"Mo", L"Tu", L"We", L"Th", L"Fr", L"Sa", L"Su"};
                int fd = CalFirstDay();
                float cw = (W - 32) / 7;
                for (int c = 0; c < 7; c++)
                    Text(rt, g_smallFmt, wk[(c + fd) % 7], D2D1::RectF(16 + c * cw, r.y + kCalHead, 16 + (c + 1) * cw, r.y + kCalHead + kCalWk), dim);
                bool has[32];
                CalDays(has);
                int lead = (int)((DayMin(g_calY, g_calM, 1) / 1440 % 7 - fd + 7) % 7);
                for (int d = 1; d <= 31 && DayMin(g_calY, g_calM, d) >= 0; d++) {
                    int idx = lead + d - 1, row = idx / 7, col = idx % 7;
                    float x0 = 16 + col * cw, y0 = r.y + kCalHead + kCalWk + row * kCalRow;
                    D2D1_RECT_F cell = D2D1::RectF(x0, y0, x0 + cw, y0 + kCalRow);
                    bool today = d == t.wDay && g_calM == t.wMonth && g_calY == t.wYear;
                    float cx = x0 + cw / 2, cy = y0 + kCalRow / 2 - 1;
                    if (today) rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), 13, 13), ac);
                    else if (d == g_calSel) rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), 13, 13), track);
                    WCHAR n[4];
                    swprintf_s(n, L"%d", d);
                    IDWriteTextFormat*& dayFmt = g_dayFmt;
                    if (!dayFmt && SUCCEEDED(g_dw->CreateTextFormat(g_font, g_fontCol, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 14, L"", &dayFmt))) {
                        dayFmt->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                        dayFmt->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
                    }
                    Text(rt, dayFmt ? dayFmt : g_panelFmt, n, cell, today ? bg : tx);
                    if (has[d]) rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx, y0 + kCalRow - 3), 2, 2), today ? bg : ac);
                }
                break;
            }
            case R_CLOCK: ClockDraw(rt, r.y, W, tx, dim, ac, track, hov); break;
            case R_BAR: {  // a limit: name and "42% used", the bar, then when it resets
                Text(rt, g_panelFmt, r.text.c_str(), D2D1::RectF(16, r.y + 2, W - 16, r.y + 26), tx);
                Text(rt, g_panelRightFmt, r.sub.c_str(), D2D1::RectF(W / 2 - 20, r.y + 2, W - 16, r.y + 26), tx);
                const float by = r.y + 30;
                rt->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(16, by, W - 16, by + 8), 4, 4), track);
                ID2D1SolidColorBrush* fb = nullptr;
                rt->CreateSolidColorBrush(r.arg == 2 ? D2D1::ColorF(1.f, 0.42f, 0.42f) : r.arg == 1 ? D2D1::ColorF(1.f, 0.78f, 0.28f) : g_s.accent, &fb);
                if (fb && r.val > 0.005f) rt->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(16, by, 16 + (W - 32) * std::clamp(r.val, 0.f, 1.f), by + 8), 4, 4), fb);
                Rel(fb);
                Text(rt, g_panelSmallFmt, r.url.c_str(), D2D1::RectF(16, by + 12, W - 16, by + 34), dim);
                break;
            }
            case R_GRAPH: {  // the last minute of CPU, memory or network traffic
                D2D1_RECT_F box = D2D1::RectF(16, r.y + 4, W - 16, r.y + r.h - 4);
                rt->FillRoundedRectangle(D2D1::RoundedRect(box, 10, 10), track);
                Text(rt, g_panelSmallFmt, r.text.c_str(), D2D1::RectF(26, r.y + 8, W - 26, r.y + 28), tx);
                const float gl = box.left + 10, gr = box.right - 10, gt = r.y + 34, gb = box.bottom - 8;
                auto series = [&](const float* h, float top, ID2D1Brush* b, float wd) {
                    ID2D1PathGeometry* g = nullptr;
                    ID2D1GeometrySink* sk = nullptr;
                    if (FAILED(g_d2d->CreatePathGeometry(&g))) return;
                    g->Open(&sk);
                    for (int i = 0; i < kHist; i++) {
                        int idx = g_hN - kHist + i;
                        float v = idx < 0 ? 0.f : h[idx % kHist];
                        D2D1_POINT_2F p = D2D1::Point2F(gl + (gr - gl) * i / (kHist - 1), gb - (gb - gt) * std::clamp(v / top, 0.f, 1.f));
                        if (i == 0) sk->BeginFigure(p, D2D1_FIGURE_BEGIN_HOLLOW); else sk->AddLine(p);
                    }
                    sk->EndFigure(D2D1_FIGURE_END_OPEN);
                    sk->Close();
                    rt->DrawGeometry(g, b, wd);
                    Rel(sk);
                    Rel(g);
                };
                if (r.arg == 2) {
                    float top = 10240;  // at least 10 KB/s tall, so idle noise does not look like traffic
                    for (int i = 0; i < kHist; i++) top = std::max(top, std::max(g_hDn[i], g_hUp[i]));
                    series(g_hUp, top, dim, 1.5f);
                    series(g_hDn, top, ac, 2.f);
                } else if (r.arg == 4) {
                    float top = 20;  // watts
                    for (float v : g_hW) top = std::max(top, v * 1.1f);
                    series(g_hW, top, ac, 2.f);
                } else series(r.arg == 3 ? g_hTmp : r.arg ? g_hRam : g_hCpu, 100, ac, 2.f);
                break;
            }
            case R_MEDIA: {  // title and artist, then round transport buttons (previous, play/pause, next)
                Text(rt, g_panelTitleFmt, r.text.c_str(), D2D1::RectF(16, r.y + 4, W - 16, r.y + 30), tx);
                if (!r.sub.empty()) Text(rt, g_panelFmt, r.sub.c_str(), D2D1::RectF(16, r.y + 30, W - 16, r.y + 52), dim);
                float cy = r.y + 84, mx = W / 2;
                rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(mx, cy), 26, 26), ac);
                if (g_s.macIcons) MacIcon(rt, K_MEDIA, D2D1::RectF(mx - 26, cy - 26, mx + 26, cy + 26), bg, false, 0, false);  // reads the play state itself
                else Text(rt, g_glyphFmt, r.on ? L"\xE769" : L"\xE768", D2D1::RectF(mx - 26, cy - 26, mx + 26, cy + 26), bg);
                for (int s = -1; s <= 1; s += 2) {
                    D2D1_RECT_F br = D2D1::RectF(mx + s * 76 - 22, cy - 22, mx + s * 76 + 22, cy + 22);
                    if (g_rowHover == (int)i && g_medHot == s) rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(mx + s * 76, cy), 22, 22), hov);
                    if (g_s.macIcons) MacIcon(rt, s < 0 ? K_MEDPREV : K_MEDNEXT, br, tx, false, 0, false);
                    else Text(rt, g_glyphFmt, s < 0 ? L"\xE892" : L"\xE893", br, tx);
                }
                break;
            }
            case R_ITEM: {
                bool live = r.act != A_NONE;
                if (live && (int)i == g_rowHover)
                    rt->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(8, r.y, W - 8, r.y + r.h), 10, 10), hov);
                float right = W - 16;
                if (r.on && live) {
                    Text(rt, g_glyphFmt, L"\xE73E", D2D1::RectF(W - 44, r.y, W - 12, r.y + r.h), ac);
                    right = W - 44;
                }
                float tl = 16;
                if (!r.exe.empty()) {
                    App ia;
                    ia.key = ia.exe = r.exe;
                    if (ID2D1Bitmap* ib = IconBitmap(rt, ia, g_panelBmp)) rt->DrawBitmap(ib, D2D1::RectF(16, r.y + r.h / 2 - 10, 36, r.y + r.h / 2 + 10));
                    tl = 46;
                }
                Text(rt, g_panelFmt, r.text.c_str(), D2D1::RectF(tl, r.y, right - 80, r.y + r.h), tx);
                Text(rt, g_panelRightFmt, r.sub.c_str(), D2D1::RectF(right - 150, r.y, right, r.y + r.h), dim);
                break;
            }
        }
    }
    Rel(bg); Rel(tx); Rel(dim); Rel(ac); Rel(white); Rel(track); Rel(edge); Rel(hov);
    rt->EndDraw();
    POINT pos{g_panel.rc.left, g_panel.rc.top}, src{0, 0};
    SIZE sz{(LONG)W, H};
    BLENDFUNCTION bf{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(g_panel.hwnd, nullptr, &pos, &sz, g_panel.mdc, &src, 0, &bf, ULW_ALPHA);
}

static void HidePanel() {
    if (g_strips[0].hwnd) KillTimer(g_strips[0].hwnd, ID_PANELCLICK);
    g_panelKind = -1;
    g_panelKeep = false;
    g_drag = -1;
    g_rowHover = -1;
    if (!g_panel.hwnd) return;
    if (GetCapture() == g_panel.hwnd) ReleaseCapture();
    FreeBuffers(g_panel);
    DestroyWindow(g_panel.hwnd);
    g_panel.hwnd = nullptr;
}

// Data a panel shows that is not read on every tick
static void RefreshPanelData(bool opening) {
    switch (g_panelKind) {
        case K_APP: SampleApp(opening); break;
        case K_BAT: ReadBattery(true); if (opening) CharShuffle(); break;
        case K_BRI: g_bri = Brightness(0); break;
        case K_QS: if (opening) { g_qsHot = -1; if (g_briOk && g_s.showBri) g_bri = Brightness(0); ReadAudioDevs(0); } break;
        case K_VOL: ReadAudioDevs(0); break;
        case K_MIC: ReadAudioDevs(1); break;
        case K_WIFI:
            if (opening) {  // after that the background check keeps it fresh
                ReadWifi();
                if (g_wlan && g_wlanGuidOk) WlanScan(g_wlan, &g_wlanGuid, nullptr, nullptr, nullptr);
            }
            ReadNetworks();
            break;
        case K_BT: ReadBluetooth(); ReadBtDevices(); break;
        case K_TRAY: ReadTray(); ReadDrives(); break;
        case K_WORK: if (opening) WsLoad(); break;
        case K_CPU: if (g_panelDetail && (opening || g_tick % 4 == 0)) ProcSample(); break;
        case K_WEATHER: if (opening) WxTick(); break;
        case K_CLOCK:
            if (opening) { CalReset(); CharShuffle(); }
            CalRefresh();
            break;
    }
}

// Click on a sidebar button: opens its panel level with the button, or closes it
static int HitAnchor(const RECT& r) {  // where along the bar a button is: the y of a vertical bar, the screen x of a horizontal one
    return g_s.barHz ? (r.left + r.right) / 2 + g_strips[0].rc.left : (r.top + r.bottom) / 2;
}

// edgeY: 0 beside the bar, 1 / 2 against the top / bottom screen edge (horizontal bars only)
static RECT g_panelFrom;  // set just before TogglePanel: open the flyout beside this screen rectangle (the widget's button)
static void TogglePanel(int kind, int anchor, int xOverride = -1, int edgeY = 0) {
    bool same = g_panelKind == kind;
    HidePanel();
    if (same) return;
    g_panelKind = kind;
    RefreshPanelData(true);
    int h = 20;
    for (auto& r : BuildRows()) h += (int)RowHeight(r.type);
    int F = g_s.frameWidth, x, y;
    if (g_s.barHz) {
        x = xOverride >= 0 ? xOverride : std::clamp(anchor - (int)kPanelW / 2, (int)g_mon.left + F, (int)g_mon.right - F - (int)kPanelW);
        y = edgeY == 1 ? g_mon.top + F + 8 : edgeY == 2 ? g_mon.bottom - F - 8 - h
          : g_s.barSide == 1 ? g_mon.top + g_s.barWidth + 6 : g_mon.bottom - g_s.barWidth - 6 - h;
    } else {
        x = xOverride >= 0 ? xOverride
          : g_s.barRight ? g_mon.right - g_s.barWidth - g_s.cornerRadius - 6 - (int)kPanelW
                         : g_mon.left + g_s.barWidth + g_s.cornerRadius + 6;
        y = std::clamp(anchor - h / 2, (int)g_mon.top + F, (int)g_mon.bottom - F - h);
    }
    if (g_panelFrom.right > g_panelFrom.left) {  // from the desktop widget: above its button, or below when there is no room
        RECT b = g_panelFrom;
        g_panelFrom = {};
        x = std::clamp((int)((b.left + b.right) / 2 - kPanelW / 2), (int)g_mon.left + F, (int)g_mon.right - F - (int)kPanelW);
        y = b.top - 8 - h >= g_mon.top + F ? b.top - 8 - h : b.bottom + 8;
        y = std::clamp(y, (int)g_mon.top + F, (int)g_mon.bottom - F - h);
    }
    g_panel.edge = 4;
    g_panel.rc = {x, y, x + (int)kPanelW, y + h};
    g_panel.hwnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE,
                                   L"WhSidebarFrame", L"", WS_POPUP, x, y, (int)kPanelW, h, nullptr, nullptr,
                                   GetModuleHandle(nullptr), &g_panel);
    CreateBuffers(g_panel);
    ShowWindow(g_panel.hwnd, SW_SHOWNOACTIVATE);
    g_panelAway = 0;
    SetTimer(g_strips[0].hwnd, ID_PANELCLICK, 30, nullptr);  // a click outside dismisses the flyout
    DrawPanel();
}

// left click: the quick flyout; right click: the details flyout of the live buttons
static void TogglePanelD(int kind, int anchor, bool detail) {
    if (g_panelKind == kind && g_panelDetail != detail) HidePanel();
    g_panelDetail = detail;
    TogglePanel(kind, anchor);
}

// The quick-launch button's app: a bare name is looked up on the PATH, so "show in folder" can select the real file
static void LaunchRun(bool admin) {
    ShellExecuteW(nullptr, admin ? L"runas" : L"open", g_s.launchPath.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
}
static void LaunchShowDir() {
    WCHAR full[MAX_PATH] = L"";
    if (!SearchPathW(nullptr, g_s.launchPath.c_str(), L".exe", MAX_PATH, full, nullptr)) wcsncpy_s(full, g_s.launchPath.c_str(), _TRUNCATE);
    std::wstring arg = std::wstring(L"/select,\"") + full + L"\"";
    ShellExecuteW(nullptr, L"open", L"explorer.exe", arg.c_str(), nullptr, SW_SHOWNORMAL);
}

// Meeting reminders: a toast once per meeting, `lead` minutes before it starts: your own list (its own lead) and the calendar links
// (g_s.meetLead). The links are fetched on their own thread at most every 10 minutes (CalRefresh). shortcut: remembered in memory
// only, a restart inside the lead time notifies again; all-day events never notify.
// ---------------------------------------------------------------- the shelf: files held on the bar, sent to the phone with LocalSend
// Only paths are kept; nothing is copied or moved. LocalSend does the transfer: its app takes files on its command line, and
// notes what it receives in %APPDATA%\LocalSend\settings.json.
static HFONT g_shelfFont;
static HBRUSH g_shelfBg;
static HANDLE g_shelfZip;  // the running zip, if any
static std::wstring g_shelfZipPath;
enum { SH_LIST = 1, SH_SEND, SH_ZIP, SH_OPEN, SH_FOLDER, SH_REMOVE, SH_CLOSE, SH_HINT };

static std::wstring ShelfPath() {  // its own UTF-8 file: the settings file would lose names in other scripts
    std::wstring p = QtNotesPath();
    return p.empty() ? p : p.substr(0, p.size() - 9) + L"shelf.txt";  // beside notes.txt
}
static void ShelfSave() {
    std::wstring all;
    for (auto& f : g_shelf) all += f + L"\n";
    std::string u(WideCharToMultiByte(CP_UTF8, 0, all.c_str(), (int)all.size(), nullptr, 0, nullptr, nullptr), 0);
    WideCharToMultiByte(CP_UTF8, 0, all.c_str(), (int)all.size(), u.data(), (int)u.size(), nullptr, nullptr);
    HANDLE h = CreateFileW(ShelfPath().c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE) return;
    DWORD put = 0;
    WriteFile(h, u.data(), (DWORD)u.size(), &put, nullptr);
    CloseHandle(h);
}
static void ShelfLoad() {
    g_shelf.clear();
    std::wstring line;
    for (WCHAR c : NoteReadFile(ShelfPath()) + L"\n") {
        if (c == L'\r') continue;
        if (c != L'\n') { line += c; continue; }
        if (!line.empty() && GetFileAttributesW(line.c_str()) != INVALID_FILE_ATTRIBUTES) g_shelf.push_back(line);  // gone files drop off
        line.clear();
    }
}
static std::vector<std::wstring> g_dl;  // the newest downloads, read when the popup opens
static std::vector<std::wstring>& ShelfList() { return g_shelfDl ? g_dl : g_shelf; }
static std::wstring DownloadsDir() {
    PWSTR p = nullptr;
    std::wstring r;
    if (SUCCEEDED(SHGetKnownFolderPath(FOLDERID_Downloads, 0, nullptr, &p))) r = p;
    CoTaskMemFree(p);
    return r;
}
// Files only, newest first; half-finished ones are left out. depth: into the month and website folders when downloads are sorted.
static void DownloadsScan(const std::wstring& dir, int depth, std::vector<std::pair<ULONGLONG, std::wstring>>& out, int& left) {
    WIN32_FIND_DATAW f;
    HANDLE h = FindFirstFileW((dir + L"\\*").c_str(), &f);
    if (h == INVALID_HANDLE_VALUE) return;
    do {
        if (f.cFileName[0] == L'.' || (f.dwFileAttributes & (FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM | FILE_ATTRIBUTE_REPARSE_POINT))) continue;
        const std::wstring p = dir + L"\\" + f.cFileName;
        if (f.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) { if (depth > 0) DownloadsScan(p, depth - 1, out, left); continue; }
        PCWSTR e = PathFindExtensionW(f.cFileName);
        if (!_wcsicmp(e, L".crdownload") || !_wcsicmp(e, L".part") || !_wcsicmp(e, L".partial") || !_wcsicmp(e, L".tmp")) continue;
        auto t = [](FILETIME x) { return ((ULONGLONG)x.dwHighDateTime << 32) | x.dwLowDateTime; };
        out.push_back({std::max(t(f.ftCreationTime), t(f.ftLastWriteTime)), p});
    } while (--left > 0 && FindNextFileW(h, &f));  // shortcut: looks at 5000 entries at most, so a huge folder cannot stall the bar
    FindClose(h);
}
static void DownloadsLoad(const std::wstring& dir) {
    std::vector<std::pair<ULONGLONG, std::wstring>> all;
    int left = 5000;
    DownloadsScan(dir, g_s.dlOrg ? 2 : 0, all, left);
    std::sort(all.begin(), all.end(), [](auto& a, auto& b) { return a.first > b.first; });
    g_dl.clear();
    for (size_t i = 0; i < all.size() && i < 20; i++) g_dl.push_back(all[i].second);
}
static void ShelfButton() {  // the last button: take off the shelf, or (on Downloads) put on it
    const bool none = ListView_GetNextItem(GetDlgItem(g_shelfWnd, SH_LIST), -1, LVNI_SELECTED) < 0;
    SetDlgItemTextW(g_shelfWnd, SH_REMOVE, g_shelfDl ? L"To shelf" : none ? L"Clear" : L"Remove");
    EnableWindow(GetDlgItem(g_shelfWnd, SH_REMOVE), !g_shelfDl || (!none && g_s.showShelf));
}
static void ShelfFill() {  // the list in the popup follows the shelf
    if (!g_shelfWnd) return;
    HWND l = GetDlgItem(g_shelfWnd, SH_LIST);
    ListView_DeleteAllItems(l);
    const std::vector<std::wstring>& v = ShelfList();
    for (int i = 0; i < (int)v.size(); i++) {
        SHFILEINFOW fi{};
        SHGetFileInfoW(v[i].c_str(), 0, &fi, sizeof(fi), SHGFI_SYSICONINDEX | SHGFI_SMALLICON);
        LVITEMW it{};
        it.mask = LVIF_TEXT | LVIF_IMAGE;
        it.iItem = i;
        it.iImage = fi.iIcon;
        it.pszText = (LPWSTR)PathFindFileNameW(v[i].c_str());
        SendMessageW(l, LVM_INSERTITEMW, 0, (LPARAM)&it);
    }
    ShowWindow(GetDlgItem(g_shelfWnd, SH_HINT), v.empty() ? SW_SHOW : SW_HIDE);
    ShelfButton();
}
static void ShelfAdd(const std::wstring& path) {
    if (path.empty() || GetFileAttributesW(path.c_str()) == INVALID_FILE_ATTRIBUTES) return;
    auto it = std::find(g_shelf.begin(), g_shelf.end(), path);
    if (it != g_shelf.end()) g_shelf.erase(it);
    g_shelf.insert(g_shelf.begin(), path);  // newest first
    if (g_shelf.size() > 100) g_shelf.resize(100);
}
static void ShelfChanged() {
    ShelfSave();
    ShelfFill();
    Redraw();
    if (g_spot.hwnd) DrawSpot();  // its tab shows the count
}
static std::vector<int> ShelfSelected(bool allIfNone) {
    std::vector<int> v;
    HWND l = GetDlgItem(g_shelfWnd, SH_LIST);
    for (int i = -1; (i = ListView_GetNextItem(l, i, LVNI_SELECTED)) >= 0;) if (i < (int)ShelfList().size()) v.push_back(i);
    if (v.empty() && allIfNone && !g_shelfDl) for (int i = 0; i < (int)ShelfList().size(); i++) v.push_back(i);  // never all of Downloads at once
    return v;
}
static std::wstring LocalSendExe() {
    auto there = [](const std::wstring& p) { return !p.empty() && GetFileAttributesW(p.c_str()) != INVALID_FILE_ATTRIBUTES; };
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);  // the one that is running, wherever it lives
    if (snap != INVALID_HANDLE_VALUE) {
        PROCESSENTRY32W e{sizeof(e)};
        std::wstring found;
        for (BOOL ok = Process32FirstW(snap, &e); ok && found.empty(); ok = Process32NextW(snap, &e)) {
            if (_wcsicmp(e.szExeFile, L"localsend_app.exe")) continue;
            if (HANDLE p = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, e.th32ProcessID)) {
                WCHAR path[MAX_PATH];
                DWORD n = ARRAYSIZE(path);
                if (QueryFullProcessImageNameW(p, 0, path, &n)) found = path;
                CloseHandle(p);
            }
        }
        CloseHandle(snap);
        if (there(found)) return found;
    }
    for (HKEY root : {HKEY_CURRENT_USER, HKEY_LOCAL_MACHINE}) {  // where its installer says it is
        HKEY k;
        if (RegOpenKeyExW(root, L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Uninstall", 0, KEY_READ, &k)) continue;
        WCHAR sub[256];
        std::wstring found;
        for (DWORD i = 0, n = 256; found.empty() && !RegEnumKeyExW(k, i, sub, &n, nullptr, nullptr, nullptr, nullptr); i++, n = 256) {
            WCHAR name[256] = L"", dir[MAX_PATH] = L"";
            DWORD a = sizeof(name), b = sizeof(dir);
            if (RegGetValueW(k, sub, L"DisplayName", RRF_RT_REG_SZ, nullptr, name, &a) || _wcsnicmp(name, L"LocalSend", 9)) continue;
            if (!RegGetValueW(k, sub, L"InstallLocation", RRF_RT_REG_SZ, nullptr, dir, &b) && *dir) {
                std::wstring p = dir;
                if (p.back() != L'\\') p += L'\\';
                p += L"localsend_app.exe";
                if (there(p)) found = p;
            }
        }
        RegCloseKey(k);
        if (!found.empty()) return found;
    }
    for (PCWSTR g : {L"%ProgramFiles%\\LocalSend\\localsend_app.exe", L"%LOCALAPPDATA%\\Programs\\LocalSend\\localsend_app.exe"}) {
        WCHAR p[MAX_PATH];
        if (ExpandEnvironmentStringsW(g, p, ARRAYSIZE(p)) && there(p)) return p;
    }
    return L"";
}
static bool ShelfRun(std::wstring cmd, HANDLE* proc = nullptr, DWORD flags = 0) {
    STARTUPINFOW si{sizeof(si)};
    PROCESS_INFORMATION pi{};
    if (!CreateProcessW(nullptr, cmd.data(), nullptr, nullptr, FALSE, flags, nullptr, nullptr, &si, &pi)) return false;
    CloseHandle(pi.hThread);
    if (proc) *proc = pi.hProcess;
    else CloseHandle(pi.hProcess);
    return true;
}
// LocalSend ready for quick sharing: started hidden in its tray with FrameShell, its window brought up by the bar button
// (starting a running LocalSend again only shows it). LocalSend itself is not part of FrameShell.
static bool LocalSendRunning() {
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) return true;  // cannot tell: start nothing
    PROCESSENTRY32W e{sizeof(e)};
    bool found = false;
    for (BOOL ok = Process32FirstW(snap, &e); ok && !found; ok = Process32NextW(snap, &e)) found = !_wcsicmp(e.szExeFile, L"localsend_app.exe");
    CloseHandle(snap);
    return found;
}
static void LocalSendOpen() {
    const std::wstring exe = LocalSendExe();
    if (exe.empty()) { ToastText(L"LocalSend is not installed. Click to get it.", L"https://localsend.org/download"); return; }
    ShellExecuteW(nullptr, L"open", exe.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
}
static void LocalSendLoad() {  // with the settings: is it installed, and once a run, start it
    const std::wstring exe = LocalSendExe();
    g_s.showSend = !exe.empty() && Wh_GetIntSetting(L"localSendButton") != 0;
    static bool started;
    if (started || exe.empty() || !Wh_GetIntSetting(L"localSendStart")) return;
    started = true;
    if (!LocalSendRunning()) ShellExecuteW(nullptr, L"open", exe.c_str(), L"--hidden", nullptr, SW_SHOWNORMAL);
}
static void ShelfSend(const std::vector<int>& v) {
    if (v.empty()) return;
    const std::wstring exe = LocalSendExe();
    if (exe.empty()) { ToastText(L"LocalSend is not installed. Click to get it.", L"https://localsend.org/download"); return; }
    std::wstring cmd = L"\"" + exe + L"\"";
    for (int i : v) cmd += L" \"" + ShelfList()[i] + (ShelfList()[i].back() == L'\\' ? L"\\\"" : L"\"");  // a drive's trailing \ must not eat the quote
    if (!ShelfRun(cmd)) ToastText(L"LocalSend could not be started. Too many files? Try zipping them.");
}
static std::wstring PsQuote(const std::wstring& s) {  // a PowerShell 'literal'; curly single quotes end it too
    std::wstring o = L"'";
    for (WCHAR c : s) { o += c; if (c == L'\'' || (c >= 0x2018 && c <= 0x201B)) o += c; }
    return o + L"'";
}
static void ShelfZip(const std::vector<int>& v) {
    if (v.empty() || g_shelfZip) return;
    WCHAR dir[MAX_PATH];
    ExpandEnvironmentStringsW(L"%USERPROFILE%\\Downloads", dir, ARRAYSIZE(dir));
    SYSTEMTIME t;
    GetLocalTime(&t);
    WCHAR name[64];
    swprintf_s(name, L"\\Shelf-%04d%02d%02d-%02d%02d%02d.zip", t.wYear, t.wMonth, t.wDay, t.wHour, t.wMinute, t.wSecond);
    g_shelfZipPath = std::wstring(dir) + name;
    std::wstring cmd = L"powershell.exe -NoProfile -WindowStyle Hidden -Command \"Compress-Archive -DestinationPath " + PsQuote(g_shelfZipPath) + L" -LiteralPath ";
    for (size_t i = 0; i < v.size(); i++) cmd += (i ? L"," : L"") + PsQuote(ShelfList()[v[i]]);
    cmd += L"\"";
    if (!ShelfRun(cmd, &g_shelfZip, CREATE_NO_WINDOW)) ToastText(L"The zip could not be made. Try fewer files.");
}
static void ShelfDragOut() {  // to Explorer, an email, anywhere: always a copy, the originals stay
    std::vector<PIDLIST_ABSOLUTE> ids;
    for (int i : ShelfSelected(false)) {
        PIDLIST_ABSOLUTE id = nullptr;
        if (SUCCEEDED(SHParseDisplayName(ShelfList()[i].c_str(), nullptr, &id, 0, nullptr))) ids.push_back(id);
    }
    IShellItemArray* arr = nullptr;
    IDataObject* data = nullptr;
    if (!ids.empty() && SUCCEEDED(SHCreateShellItemArrayFromIDLists((UINT)ids.size(), (PCIDLIST_ABSOLUTE_ARRAY)ids.data(), &arr)) &&
        SUCCEEDED(arr->BindToHandler(nullptr, BHID_DataObject, IID_PPV_ARGS(&data)))) {
        DWORD effect = 0;
        g_shelfDragging = true;
        SHDoDragDrop(g_shelfWnd, data, nullptr, DROPEFFECT_COPY | DROPEFFECT_LINK, &effect);
        g_shelfDragging = false;
    }
    if (data) data->Release();
    if (arr) arr->Release();
    for (auto id : ids) CoTaskMemFree(id);
}
static void ShelfAct(int id) {
    if (id == SH_SEND) ShelfSend(ShelfSelected(true));
    else if (id == SH_ZIP) ShelfZip(ShelfSelected(true));
    else if (id == SH_OPEN || id == SH_FOLDER) {
        const std::vector<int> v = ShelfSelected(true);
        if (id == SH_FOLDER && g_shelfDl && ShelfSelected(false).empty()) { ShellExecuteW(nullptr, L"open", DownloadsDir().c_str(), nullptr, nullptr, SW_SHOWNORMAL); return; }
        if (v.empty()) return;
        const std::wstring f = ShelfList()[v[0]], arg = L"/select,\"" + f + L"\"";
        if (id == SH_OPEN) ShellExecuteW(nullptr, L"open", f.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
        else ShellExecuteW(nullptr, L"open", L"explorer.exe", arg.c_str(), nullptr, SW_SHOWNORMAL);
    } else if (id == SH_REMOVE && g_shelfDl) {  // onto the shelf
        const std::vector<int> v = ShelfSelected(false);
        for (int k = (int)v.size() - 1; k >= 0; k--) ShelfAdd(g_dl[v[k]]);
        ShelfSave();
        Redraw();
    } else if (id == SH_REMOVE) {  // off the shelf only: the files themselves are not touched
        const std::vector<int> v = ShelfSelected(true);
        for (int k = (int)v.size() - 1; k >= 0; k--) g_shelf.erase(g_shelf.begin() + v[k]);
        ShelfChanged();
    }
}
// Typing while a list has the focus goes to the search box; Tab moves to the next tab.
static LRESULT CALLBACK ShelfKeys(HWND h, UINT m, WPARAM w, LPARAM l, UINT_PTR, DWORD_PTR) {
    if (g_spot.hwnd && m == WM_CHAR && (w == 8 || (w >= 32 && w != 127))) {
        const HWND box = g_spot.hwnd;
        SetForegroundWindow(box);
        PostMessageW(box, WM_CHAR, w, l);
        return 0;
    }
    if (g_spot.hwnd && m == WM_KEYDOWN && w == VK_TAB) { PostMessageW(g_spot.hwnd, WM_KEYDOWN, VK_TAB, l); return 0; }
    return DefSubclassProc(h, m, w, l);
}
static LRESULT CALLBACK ShelfProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_ERASEBKGND: {
            RECT rc;
            GetClientRect(h, &rc);
            FillRect((HDC)w, &rc, g_shelfBg);
            return 1;
        }
        case WM_CTLCOLORSTATIC:
            SetTextColor((HDC)w, QtRgb(g_s.text));
            SetBkMode((HDC)w, TRANSPARENT);
            return (LRESULT)g_shelfBg;
        case WM_DRAWITEM: {
            auto* d = (DRAWITEMSTRUCT*)l;
            const bool main = d->CtlID == SH_SEND, down = d->itemState & ODS_SELECTED;
            FillRect(d->hDC, &d->rcItem, g_shelfBg);
            HBRUSH b = CreateSolidBrush(main ? QtRgb(g_s.accent) : QtMixC(g_s.bg, g_s.text, down ? .24f : .12f));
            HGDIOBJ ob = SelectObject(d->hDC, b), op = SelectObject(d->hDC, GetStockObject(NULL_PEN));
            RoundRect(d->hDC, d->rcItem.left, d->rcItem.top, d->rcItem.right, d->rcItem.bottom, MdS(14), MdS(14));
            SelectObject(d->hDC, ob);
            SelectObject(d->hDC, op);
            DeleteObject(b);
            WCHAR t[40];
            GetWindowTextW(d->hwndItem, t, 40);
            SetBkMode(d->hDC, TRANSPARENT);
            const float lum = .3f * g_s.accent.r + .59f * g_s.accent.g + .11f * g_s.accent.b;
            SetTextColor(d->hDC, main ? (lum > .55f ? RGB(17, 17, 27) : RGB(255, 255, 255)) : QtRgb(g_s.text));
            SelectObject(d->hDC, g_shelfFont);
            DrawTextW(d->hDC, t, -1, &d->rcItem, DT_SINGLELINE | DT_VCENTER | DT_CENTER | DT_NOPREFIX);
            return TRUE;
        }
        case WM_COMMAND:
            if (HIWORD(w) == BN_CLICKED) ShelfAct(LOWORD(w));
            return 0;
        case WM_NOTIFY: {
            const NMHDR* n = (const NMHDR*)l;
            if (n->idFrom != SH_LIST) return 0;
            if (n->code == LVN_BEGINDRAG) ShelfDragOut();
            else if (n->code == NM_DBLCLK) { if (!ShelfSelected(false).empty()) ShelfAct(SH_OPEN); }
            else if (n->code == LVN_ITEMCHANGED) ShelfButton();
            else if (n->code == LVN_KEYDOWN) {
                const WORD key = ((const NMLVKEYDOWN*)l)->wVKey;
                if (key == VK_ESCAPE) PostMessageW(h, WM_CLOSE, 0, 0);
                else if (key == VK_DELETE && !g_shelfDl && !ShelfSelected(false).empty()) ShelfAct(SH_REMOVE);  // never on Downloads
            }
            return 0;
        }
        case WM_DROPFILES: {
            HDROP d = (HDROP)w;
            for (UINT i = 0, n = DragQueryFileW(d, 0xFFFFFFFF, nullptr, 0); i < n; i++) {
                WCHAR p[MAX_PATH];
                if (DragQueryFileW(d, i, p, ARRAYSIZE(p))) ShelfAdd(p);
            }
            DragFinish(d);
            ShelfChanged();
            return 0;
        }
        case WM_ACTIVATE:  // clicking away closes the whole panel
            if (LOWORD(w) == WA_INACTIVE && g_spot.hwnd && (HWND)l != g_spot.hwnd && !g_shelfDragging) PostMessageW(h, WM_CLOSE, 0, 0);
            return 0;
        case WM_CLOSE:
            HideSpot();
            if (g_shelfWnd) DestroyWindow(g_shelfWnd);
            return 0;
        case WM_DESTROY:
            g_shelfWnd = nullptr;
            DeleteObject(g_shelfFont);
            DeleteObject(g_shelfBg);
            Redraw();
            return 0;
    }
    return DefWindowProcW(h, m, w, l);
}
static void ShelfShow(bool downloads) {  // the list under the search box
    if (g_shelfWnd) DestroyWindow(g_shelfWnd);
    if (!g_spot.hwnd) return;
    g_shelfDl = downloads;
    OleInitialize(nullptr);  // drag-out needs it
    INITCOMMONCONTROLSEX ic{sizeof(ic), ICC_LISTVIEW_CLASSES};
    InitCommonControlsEx(&ic);
    static bool reg;
    if (!reg) {
        WNDCLASSW wc{};
        wc.lpfnWndProc = ShelfProc;
        wc.hInstance = GetModuleHandle(nullptr);
        wc.lpszClassName = L"FsShelf";
        wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
        RegisterClassW(&wc);
        reg = true;
    }
    ShelfLoad();
    if (downloads) DownloadsLoad(DownloadsDir());
    g_mdDpi = (int)GetDpiForSystem();
    g_shelfFont = CreateFontW(-MulDiv(10, g_mdDpi, 72), 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
    g_shelfBg = CreateSolidBrush(QtRgb(g_s.bg));
    const int W = g_spot.rc.right - g_spot.rc.left, H = MdS(256), lw = MulDiv(W, 96, g_mdDpi);  // as wide as the box above
    g_shelfWnd = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_ACCEPTFILES, L"FsShelf", downloads ? L"Downloads" : L"Shelf", WS_POPUP,
                                 g_spot.rc.left, g_spot.rc.bottom + 8, W, H, g_spot.hwnd, nullptr, GetModuleHandle(nullptr), nullptr);
    if (!g_shelfWnd) return;
    int dark = 1, round = 2;
    DwmSetWindowAttribute(g_shelfWnd, 20, &dark, sizeof(dark));
    DwmSetWindowAttribute(g_shelfWnd, 33, &round, sizeof(round));
    auto mk = [&](PCWSTR cls, PCWSTR text, DWORD style, int cx, int cy, int cw, int ch, int id) {
        HWND c = CreateWindowExW(0, cls, text, WS_CHILD | WS_VISIBLE | style, MdS(cx), MdS(cy), MdS(cw), MdS(ch), g_shelfWnd, (HMENU)(INT_PTR)id, GetModuleHandle(nullptr), nullptr);
        SendMessageW(c, WM_SETFONT, (WPARAM)g_shelfFont, TRUE);
        return c;
    };
    mk(L"STATIC", downloads ? L"Nothing in Downloads yet." : L"Drop files on the search button to keep them here.", SS_CENTER, 30, 110, lw - 60, 40, SH_HINT);
    HWND list = mk(WC_LISTVIEWW, L"", WS_TABSTOP | LVS_REPORT | LVS_NOCOLUMNHEADER | LVS_SHOWSELALWAYS | LVS_SHAREIMAGELISTS, 10, 10, lw - 20, 196, SH_LIST);
    SetWindowSubclass(list, ShelfKeys, 1, 0);
    SHFILEINFOW fi{};
    ListView_SetImageList(list, (HIMAGELIST)SHGetFileInfoW(L"C:\\", 0, &fi, sizeof(fi), SHGFI_SYSICONINDEX | SHGFI_SMALLICON), LVSIL_SMALL);
    ListView_SetBkColor(list, QtRgb(g_s.bg));
    ListView_SetTextBkColor(list, QtRgb(g_s.bg));
    ListView_SetTextColor(list, QtRgb(g_s.text));
    ListView_SetExtendedListViewStyle(list, LVS_EX_FULLROWSELECT | LVS_EX_DOUBLEBUFFER);
    SetWindowTheme(list, L"DarkMode_Explorer", nullptr);
    LVCOLUMNW col{};
    col.mask = LVCF_WIDTH;
    col.cx = MdS(lw - 42);
    SendMessageW(list, LVM_INSERTCOLUMNW, 0, (LPARAM)&col);
    SetWindowPos(GetDlgItem(g_shelfWnd, SH_HINT), HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
    const int bw = (lw - 20 - 180 - 4 * 6) / 4;
    mk(L"BUTTON", L"Send to phone", WS_TABSTOP | BS_OWNERDRAW, 10, 212, 180, 34, SH_SEND);
    mk(L"BUTTON", L"Zip", WS_TABSTOP | BS_OWNERDRAW, 196, 212, bw, 34, SH_ZIP);
    mk(L"BUTTON", L"Open", WS_TABSTOP | BS_OWNERDRAW, 196 + (bw + 6), 212, bw, 34, SH_OPEN);
    mk(L"BUTTON", L"Folder", WS_TABSTOP | BS_OWNERDRAW, 196 + 2 * (bw + 6), 212, bw, 34, SH_FOLDER);
    mk(L"BUTTON", L"Clear", WS_TABSTOP | BS_OWNERDRAW, 196 + 3 * (bw + 6), 212, bw, 34, SH_REMOVE);
    ShelfFill();
    ShowWindow(g_shelfWnd, SW_SHOW);
    SetForegroundWindow(g_shelfWnd);
    SetFocus(list);
}
// What LocalSend says it has received: its history is a list of JSON texts inside its settings file.
static void ShelfIncoming() {
    static FILETIME was;
    WCHAR path[MAX_PATH];
    ExpandEnvironmentStringsW(L"%APPDATA%\\LocalSend\\settings.json", path, ARRAYSIZE(path));
    std::vector<WCHAR> buf(64);
    Wh_GetStringValue(L"shelfSeen", buf.data(), buf.size());
    std::wstring seen = buf.data();  // the time of the newest file already handled
    WIN32_FILE_ATTRIBUTE_DATA fa{};
    if (!GetFileAttributesExW(path, GetFileExInfoStandard, &fa)) { if (seen.empty()) Wh_SetStringValue(L"shelfSeen", L"0"); return; }
    if (!CompareFileTime(&fa.ftLastWriteTime, &was) || fa.nFileSizeHigh || fa.nFileSizeLow > 8u << 20) return;
    HANDLE f = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING, 0, nullptr);
    if (f == INVALID_HANDLE_VALUE) return;
    std::string raw(fa.nFileSizeLow, 0);
    DWORD got = 0;
    ReadFile(f, raw.data(), (DWORD)raw.size(), &got, nullptr);
    CloseHandle(f);
    raw.resize(got);
    try {
        using namespace winrt::Windows::Data::Json;
        JsonObject all = JsonObject::Parse(winrt::to_hstring(raw));
        PCWSTR key = all.HasKey(L"flutter.ls_receive_history") ? L"flutter.ls_receive_history" : L"ls_receive_history";
        std::wstring newest = seen.empty() ? L"0" : seen, from;
        std::vector<std::wstring> fresh;
        if (all.HasKey(key)) for (auto v : all.GetNamedArray(key)) {
            JsonObject e = JsonObject::Parse(v.GetString());
            const std::wstring when = e.GetNamedString(L"timestamp", L"").c_str();
            if (!seen.empty() && when <= seen) continue;
            if (when > newest) newest = when;
            if (seen.empty()) continue;  // first look: what came before the shelf stays where it is
            if (!e.HasKey(L"path") || e.GetNamedValue(L"path").ValueType() != JsonValueType::String) continue;  // a text message
            fresh.push_back(e.GetNamedString(L"path").c_str());
            from = e.GetNamedString(L"senderAlias", L"your phone").c_str();
        }
        was = fa.ftLastWriteTime;
        if (newest != seen) Wh_SetStringValue(L"shelfSeen", newest.c_str());
        if (fresh.empty()) return;
        for (auto it = fresh.rbegin(); it != fresh.rend(); ++it) ShelfAdd(*it);
        ShelfChanged();
        ToastText(fresh.size() == 1 ? std::wstring(PathFindFileNameW(fresh[0].c_str())) + L" from " + from + L" is in your shelf"
                                    : std::to_wstring(fresh.size()) + L" files from " + from + L" are in your shelf");
    } catch (...) {}  // half written: the next look reads it again
}
static void ShelfTick() {
    if (g_shelfZip && WaitForSingleObject(g_shelfZip, 0) == WAIT_OBJECT_0) {
        DWORD code = 1;
        GetExitCodeProcess(g_shelfZip, &code);
        CloseHandle(g_shelfZip);
        g_shelfZip = nullptr;
        if (g_shelfWnd && g_shelfDl) DownloadsLoad(DownloadsDir());
        if (!code && GetFileAttributesW(g_shelfZipPath.c_str()) != INVALID_FILE_ATTRIBUTES) { ShelfAdd(g_shelfZipPath); ShelfChanged(); }
        else ToastText(L"The zip could not be made.");
    }
    static ULONGLONG last;
    if (!g_s.showShelf || GetTickCount64() - last < 2000) return;
    last = GetTickCount64();
    ShelfIncoming();
}

// ---------------------------------------------------------------- Quick Look: Space on a selected file shows it
// Its own thread, with its own keyboard hook and window: a slow previewer must never make typing or the bar stutter.
// The window never takes focus, so Explorer keeps the arrow keys and the preview follows the selection.
namespace ql {
enum Kind { PICTURE, PDF, TEXT, MEDIA, HANDLER, OTHER };
enum { MSG_OPEN = WM_APP + 1, MSG_CLOSE };
static DWORD tid;
static std::atomic<HWND> wnd{nullptr}, src{nullptr};  // the preview, and the Explorer it came from
static HHOOK hook;
static HWND child;  // the text box, or the host of a previewer or a video
static std::wstring path;
static Kind kind;
static HBITMAP picture;
static SIZE pictureSize;
static IPreviewHandler* handler;
static IMFPMediaPlayer* player;
static HFONT font, fontB, mono;
static HBRUSH bg;
static int dpi = 96, scroll;
static winrt::Windows::Data::Pdf::PdfDocument doc{nullptr};
struct Page { HBITMAP bmp; int w, h; };
static std::vector<Page> pages;
static int S(int v) { return MulDiv(v, dpi, 96); }

static std::wstring ClassOf(HWND h) {
    WCHAR c[64]{};
    GetClassNameW(h, c, 64);
    return c;
}
// Only when the focus is on the files themselves: not while renaming, searching or typing an address.
static bool FileView(HWND fg) {
    const std::wstring top = ClassOf(fg);
    if (top != L"CabinetWClass" && top != L"Progman" && top != L"WorkerW") return false;
    GUITHREADINFO gi{sizeof(gi)};
    if (!GetGUIThreadInfo(GetWindowThreadProcessId(fg, nullptr), &gi) || !gi.hwndFocus || (gi.flags & GUI_INMENUMODE)) return false;
    const std::wstring f = ClassOf(gi.hwndFocus);
    return (f == L"DirectUIHWND" || f == L"SysListView32") && ClassOf(GetParent(gi.hwndFocus)) == L"SHELLDLL_DefView";
}
static std::wstring ItemPath(IShellBrowser* b) {
    std::wstring r;
    IShellView* view = nullptr;
    IFolderView2* fv = nullptr;
    IShellItemArray* arr = nullptr;
    IShellItem* item = nullptr;
    PWSTR p = nullptr;
    if (SUCCEEDED(b->QueryActiveShellView(&view)) && SUCCEEDED(view->QueryInterface(IID_PPV_ARGS(&fv))) && SUCCEEDED(fv->GetSelection(FALSE, &arr)) && arr &&
        SUCCEEDED(arr->GetItemAt(0, &item)) && SUCCEEDED(item->GetDisplayName(SIGDN_FILESYSPATH, &p)))
        r = p;
    if (p) CoTaskMemFree(p);
    if (item) item->Release();
    if (arr) arr->Release();
    if (fv) fv->Release();
    if (view) view->Release();
    return r;
}
// The selected file of that Explorer window (its front tab) or of the desktop.
static std::wstring Selected(HWND from) {
    std::wstring r;
    IShellWindows* all = nullptr;
    if (FAILED(CoCreateInstance(CLSID_ShellWindows, nullptr, CLSCTX_ALL, IID_PPV_ARGS(&all)))) return r;
    auto use = [&](IDispatch* d, HWND tab) {
        IServiceProvider* sp = nullptr;
        IShellBrowser* b = nullptr;
        if (SUCCEEDED(d->QueryInterface(IID_PPV_ARGS(&sp))) && SUCCEEDED(sp->QueryService(SID_STopLevelBrowser, IID_PPV_ARGS(&b)))) {
            HWND own = nullptr;
            b->GetWindow(&own);
            if (!tab || own == tab) r = ItemPath(b);
        }
        if (b) b->Release();
        if (sp) sp->Release();
    };
    if (ClassOf(from) != L"CabinetWClass") {
        VARIANT where{}, none{};
        where.vt = VT_I4;
        where.lVal = CSIDL_DESKTOP;
        long h = 0;
        IDispatch* d = nullptr;
        if (all->FindWindowSW(&where, &none, SWC_DESKTOP, &h, SWFO_NEEDDISPATCH, &d) == S_OK && d) use(d, nullptr);
        if (d) d->Release();
    } else {
        const HWND tab = FindWindowExW(from, nullptr, L"ShellTabWindowClass", nullptr);  // Windows 11 tabs: the first is the one showing
        long n = 0;
        all->get_Count(&n);
        for (long i = 0; i < n && r.empty(); i++) {
            VARIANT v{};
            v.vt = VT_I4;
            v.lVal = i;
            IDispatch* d = nullptr;
            if (all->Item(v, &d) != S_OK || !d) continue;
            IWebBrowserApp* app = nullptr;
            SHANDLE_PTR h = 0;
            if (SUCCEEDED(d->QueryInterface(IID_PPV_ARGS(&app))) && SUCCEEDED(app->get_HWND(&h)) && (HWND)h == from) use(d, tab);
            if (app) app->Release();
            d->Release();
        }
    }
    all->Release();
    return r;
}

static std::wstring Ext(const std::wstring& p) {
    std::wstring e = PathFindExtensionW(p.c_str());
    CharLowerW(e.data());
    return e;
}
static bool In(const std::wstring& e, PCWSTR list) { return !e.empty() && (L" " + std::wstring(list) + L" ").find(L" " + e + L" ") != std::wstring::npos; }
static bool HandlerFor(const std::wstring& ext, CLSID* id) {
    WCHAR g[64];
    DWORD n = ARRAYSIZE(g);
    return SUCCEEDED(AssocQueryStringW(ASSOCF_INIT_DEFAULTTOSTAR, ASSOCSTR_SHELLEXTENSION, ext.c_str(), L"{8895b1c6-b41f-4c1c-a562-0d564250836f}", g, &n)) && SUCCEEDED(CLSIDFromString(g, id));
}
static Kind KindOf(const std::wstring& p) {
    const DWORD a = GetFileAttributesW(p.c_str());
    if (a == INVALID_FILE_ATTRIBUTES || (a & FILE_ATTRIBUTE_DIRECTORY)) return OTHER;
    const std::wstring e = Ext(p);
    CLSID id;
    if (In(e, L".jpg .jpeg .png .webp .gif .bmp .heic .heif .tif .tiff .ico .avif")) return PICTURE;
    if (e == L".pdf") return PDF;
    if (In(e, L".txt .md .log .csv .json .xml .yaml .yml .ini .cfg .toml .c .cpp .h .hpp .cs .js .mjs .ts .tsx .jsx .py .rs .go .java .kt .html .css .sh .ps1 .bat .cmd .sql .rc .gitignore")) return TEXT;
    if (In(e, L".mp4 .mkv .mov .avi .wmv .webm .m4v .mp3 .m4a .wav .flac .aac .wma .ogg")) return MEDIA;
    if (HandlerFor(e, &id)) return HANDLER;
    return OTHER;
}

static HBITMAP Dib(int w, int h, void** bits) {
    BITMAPINFO bi{};
    bi.bmiHeader = {sizeof(BITMAPINFOHEADER), w, -h, 1, 32, BI_RGB};
    return CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS, bits, nullptr, 0);
}
// A picture decoded by Windows (WIC) and scaled to fit maxW x maxH (never enlarged), ready to blend.
static HBITMAP Decode(IWICImagingFactory* f, IWICBitmapDecoder* dec, int maxW, int maxH, SIZE* out) {
    IWICBitmapFrameDecode* frame = nullptr;
    IWICBitmapScaler* sc = nullptr;
    IWICFormatConverter* cv = nullptr;
    HBITMAP bmp = nullptr;
    UINT w = 0, h = 0;
    if (SUCCEEDED(dec->GetFrame(0, &frame)) && SUCCEEDED(frame->GetSize(&w, &h)) && w && h) {
        const double k = std::min({1.0, (double)maxW / w, (double)maxH / h});
        const UINT nw = std::max(1u, (UINT)(w * k + .5)), nh = std::max(1u, (UINT)(h * k + .5));
        void* bits = nullptr;
        if (SUCCEEDED(f->CreateBitmapScaler(&sc)) && SUCCEEDED(sc->Initialize(frame, nw, nh, WICBitmapInterpolationModeFant)) && SUCCEEDED(f->CreateFormatConverter(&cv)) &&
            SUCCEEDED(cv->Initialize(sc, GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone, nullptr, 0, WICBitmapPaletteTypeCustom)) && (bmp = Dib(nw, nh, &bits))) {
            if (FAILED(cv->CopyPixels(nullptr, nw * 4, nw * 4 * nh, (BYTE*)bits))) { DeleteObject(bmp); bmp = nullptr; }
            else *out = {(LONG)nw, (LONG)nh};
        }
    }
    if (cv) cv->Release();
    if (sc) sc->Release();
    if (frame) frame->Release();
    return bmp;
}
static HBITMAP Picture(const std::wstring& p, int maxW, int maxH, SIZE* out) {
    IWICImagingFactory* f = nullptr;
    IWICBitmapDecoder* dec = nullptr;
    HBITMAP bmp = nullptr;
    if (SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&f))) &&
        SUCCEEDED(f->CreateDecoderFromFilename(p.c_str(), nullptr, GENERIC_READ, WICDecodeMetadataCacheOnDemand, &dec)))
        bmp = Decode(f, dec, maxW, maxH, out);
    if (dec) dec->Release();
    if (f) f->Release();
    return bmp;
}
static Page PdfPage(int i, int width) {  // Windows draws the page itself (Windows.Data.Pdf)
    Page r{nullptr, 0, 0};
    try {
        using namespace winrt::Windows::Storage::Streams;
        auto page = doc.GetPage(i);
        InMemoryRandomAccessStream mem;
        winrt::Windows::Data::Pdf::PdfPageRenderOptions o;
        o.DestinationWidth(width);
        page.RenderToStreamAsync(mem, o).get();
        std::vector<BYTE> bytes((size_t)mem.Size());
        DataReader rd(mem.GetInputStreamAt(0));
        rd.LoadAsync((uint32_t)bytes.size()).get();
        rd.ReadBytes(bytes);
        IWICImagingFactory* f = nullptr;
        IWICStream* st = nullptr;
        IWICBitmapDecoder* dec = nullptr;
        SIZE s{};
        if (SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&f))) && SUCCEEDED(f->CreateStream(&st)) &&
            SUCCEEDED(st->InitializeFromMemory(bytes.data(), (DWORD)bytes.size())) && SUCCEEDED(f->CreateDecoderFromStream(st, nullptr, WICDecodeMetadataCacheOnDemand, &dec)))
            r.bmp = Decode(f, dec, width, 20000, &s);
        r.w = s.cx;
        r.h = s.cy;
        if (dec) dec->Release();
        if (st) st->Release();
        if (f) f->Release();
    } catch (...) {}
    return r;
}
static std::wstring ReadText(const std::wstring& p) {  // the first 256 KB, as UTF-8 or UTF-16
    HANDLE h = CreateFileW(p.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE) return L"This file cannot be read.";
    std::string b(256 * 1024, 0);
    DWORD got = 0;
    ReadFile(h, b.data(), (DWORD)b.size(), &got, nullptr);
    CloseHandle(h);
    b.resize(got);
    std::wstring w;
    if (b.size() > 1 && (BYTE)b[0] == 0xFF && (BYTE)b[1] == 0xFE) w.assign((const wchar_t*)(b.data() + 2), (b.size() - 2) / 2);
    else {
        const int skip = b.size() > 2 && !b.compare(0, 3, "\xEF\xBB\xBF") ? 3 : 0;
        w.resize(MultiByteToWideChar(CP_UTF8, 0, b.data() + skip, (int)b.size() - skip, nullptr, 0));
        MultiByteToWideChar(CP_UTF8, 0, b.data() + skip, (int)b.size() - skip, w.data(), (int)w.size());
    }
    std::wstring r;
    for (size_t i = 0; i < w.size(); i++) { if (w[i] == L'\n' && (i == 0 || w[i - 1] != L'\r')) r += L'\r'; if (w[i]) r += w[i]; }
    return r;
}

static void Unload() {
    if (handler) { handler->Unload(); handler->Release(); handler = nullptr; }
    if (player) { player->Shutdown(); player->Release(); player = nullptr; }
    if (child) { DestroyWindow(child); child = nullptr; }
    if (picture) { DeleteObject(picture); picture = nullptr; }
    for (auto& p : pages) if (p.bmp) DeleteObject(p.bmp);
    pages.clear();
    doc = nullptr;
    scroll = 0;
}
static RECT Body() {  // under the header, above the media controls
    RECT r;
    GetClientRect(wnd, &r);
    r.top += S(44);
    if (kind == MEDIA) r.bottom -= S(48);
    return r;
}
static RECT CloseRect() { return {S(8), S(8), S(36), S(36)}; }
static RECT OpenRect() { RECT r; GetClientRect(wnd, &r); return {r.right - S(84), S(8), r.right - S(8), S(36)}; }
static std::wstring SizeText(const std::wstring& p) {
    WIN32_FILE_ATTRIBUTE_DATA a{};
    WCHAR b[32] = L"";
    if (GetFileAttributesExW(p.c_str(), GetFileExInfoStandard, &a) && !(a.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) StrFormatByteSizeW(((LONGLONG)a.nFileSizeHigh << 32) | a.nFileSizeLow, b, 32);
    else wcscpy_s(b, L"Folder");
    return b;
}
static std::wstring Clock(double sec) {
    const int s = (int)std::max(0.0, sec);
    WCHAR b[16];
    swprintf_s(b, L"%d:%02d", s / 60, s % 60);
    return b;
}
static double Seconds(bool length) {
    if (!player) return 0;
    PROPVARIANT v;
    PropVariantInit(&v);
    const HRESULT hr = length ? player->GetDuration(MFP_POSITIONTYPE_100NS, &v) : player->GetPosition(MFP_POSITIONTYPE_100NS, &v);
    const double r = SUCCEEDED(hr) && (v.vt == VT_I8 || v.vt == VT_UI8) ? v.hVal.QuadPart / 1e7 : 0;  // the length comes unsigned
    PropVariantClear(&v);
    return r;
}
static RECT SeekRect() { RECT r; GetClientRect(wnd, &r); return {S(96), r.bottom - S(27), r.right - S(64), r.bottom - S(21)}; }
static void Paint(HDC out) {
    RECT all;
    GetClientRect(wnd, &all);
    HDC dc = CreateCompatibleDC(out);
    HBITMAP back = CreateCompatibleBitmap(out, all.right, all.bottom);
    HGDIOBJ was = SelectObject(dc, back);
    FillRect(dc, &all, bg);
    SetBkMode(dc, TRANSPARENT);
    const RECT body = Body();
    auto plate = [&](RECT r, COLORREF c) {
        HBRUSH b = CreateSolidBrush(c);
        HGDIOBJ ob = SelectObject(dc, b), op = SelectObject(dc, GetStockObject(NULL_PEN));
        RoundRect(dc, r.left, r.top, r.right, r.bottom, S(10), S(10));
        SelectObject(dc, ob);
        SelectObject(dc, op);
        DeleteObject(b);
    };
    auto blend = [&](HBITMAP bmp, int x, int y, int w, int h) {
        HDC m = CreateCompatibleDC(dc);
        HGDIOBJ o = SelectObject(m, bmp);
        AlphaBlend(dc, x, y, w, h, m, 0, 0, w, h, {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA});
        SelectObject(m, o);
        DeleteDC(m);
    };
    if (kind == PDF && doc) {
        IntersectClipRect(dc, body.left, body.top, body.right, body.bottom);
        const int width = body.right - body.left - S(24);
        int y = body.top + S(8) - scroll;
        for (int i = 0; i < (int)doc.PageCount() && y < body.bottom; i++) {
            if (i == (int)pages.size()) pages.push_back(PdfPage(i, width));  // drawn when first scrolled to
            const Page& p = pages[i];
            if (p.bmp && y + p.h > body.top) blend(p.bmp, body.left + (body.right - body.left - p.w) / 2, y, p.w, p.h);
            y += (p.h ? p.h : width) + S(10);
        }
        SelectClipRgn(dc, nullptr);
    } else if (picture) {
        const int extra = kind == OTHER ? S(30) : 0;
        const int y = body.top + (body.bottom - body.top - extra - pictureSize.cy) / 2;
        blend(picture, body.left + (body.right - body.left - pictureSize.cx) / 2, y, pictureSize.cx, pictureSize.cy);
        if (kind == OTHER) {
            RECT t{body.left, body.bottom - S(40), body.right, body.bottom - S(12)};
            SelectObject(dc, font);
            SetTextColor(dc, QtMixC(g_s.bg, g_s.text, .65f));
            const std::wstring s = SizeText(path);
            DrawTextW(dc, s.c_str(), -1, &t, DT_SINGLELINE | DT_CENTER | DT_VCENTER);
        }
    } else if (!child) {
        RECT t = body;
        SelectObject(dc, font);
        SetTextColor(dc, QtMixC(g_s.bg, g_s.text, .65f));
        DrawTextW(dc, L"No preview for this file.", -1, &t, DT_SINGLELINE | DT_CENTER | DT_VCENTER);
    }
    // the header: close, the name, open
    SelectObject(dc, fontB);
    SetTextColor(dc, QtRgb(g_s.text));
    RECT name{S(44), 0, all.right - S(92), S(44)};
    DrawTextW(dc, PathFindFileNameW(path.c_str()), -1, &name, DT_SINGLELINE | DT_CENTER | DT_VCENTER | DT_END_ELLIPSIS | DT_NOPREFIX);
    plate(CloseRect(), QtMixC(g_s.bg, g_s.text, .12f));
    plate(OpenRect(), QtMixC(g_s.bg, g_s.text, .12f));
    SelectObject(dc, font);
    RECT c = CloseRect(), o = OpenRect();
    DrawTextW(dc, L"\x2715", -1, &c, DT_SINGLELINE | DT_CENTER | DT_VCENTER);
    DrawTextW(dc, L"Open", -1, &o, DT_SINGLELINE | DT_CENTER | DT_VCENTER);
    if (kind == MEDIA) {  // play or pause, where we are, the bar to click, the length
        MFP_MEDIAPLAYER_STATE st = MFP_MEDIAPLAYER_STATE_EMPTY;
        if (player) player->GetState(&st);
        const double at = Seconds(false), len = Seconds(true);
        RECT btn{S(10), all.bottom - S(40), S(46), all.bottom - S(8)}, a{S(50), btn.top, S(92), btn.bottom}, z{all.right - S(60), btn.top, all.right - S(8), btn.bottom};
        plate(btn, QtMixC(g_s.bg, g_s.text, .12f));
        DrawTextW(dc, st == MFP_MEDIAPLAYER_STATE_PLAYING ? L"\x2759\x2759" : L"\x25B6", -1, &btn, DT_SINGLELINE | DT_CENTER | DT_VCENTER);
        const std::wstring sa = Clock(at), sz = Clock(len);
        DrawTextW(dc, sa.c_str(), -1, &a, DT_SINGLELINE | DT_CENTER | DT_VCENTER);
        DrawTextW(dc, sz.c_str(), -1, &z, DT_SINGLELINE | DT_CENTER | DT_VCENTER);
        RECT bar = SeekRect();
        plate(bar, QtMixC(g_s.bg, g_s.text, .2f));
        if (len > 0) { bar.right = bar.left + (LONG)((bar.right - bar.left) * std::min(1.0, at / len)); plate(bar, QtRgb(g_s.accent)); }
    }
    BitBlt(out, 0, 0, all.right, all.bottom, dc, 0, 0, SRCCOPY);
    SelectObject(dc, was);
    DeleteObject(back);
    DeleteDC(dc);
}
static void Hide() {
    if (!wnd) return;
    const HWND h = wnd;
    KillTimer(h, 1);
    Unload();
    wnd = nullptr;
    DestroyWindow(h);
}
static void Show(const std::wstring& p);
static LRESULT CALLBACK Proc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_MOUSEACTIVATE: return MA_NOACTIVATE;
        case WM_ERASEBKGND: return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC dc = BeginPaint(h, &ps);
            if (wnd) Paint(dc);
            EndPaint(h, &ps);
            return 0;
        }
        case WM_PRINTCLIENT: if (wnd) Paint((HDC)w); return 0;
        case WM_CTLCOLORSTATIC:
        case WM_CTLCOLOREDIT:
            SetTextColor((HDC)w, QtRgb(g_s.text));
            SetBkColor((HDC)w, QtRgb(g_s.bg));
            return (LRESULT)bg;
        case WM_MOUSEWHEEL:
            if (kind == PDF && doc) {
                int total = S(16);
                for (auto& p : pages) total += p.h + S(10);
                if ((int)pages.size() < (int)doc.PageCount()) total += S(2000);  // more below, not drawn yet
                const RECT b = Body();
                scroll = std::clamp(scroll - GET_WHEEL_DELTA_WPARAM(w) * S(90) / WHEEL_DELTA, 0, std::max(0, total - (int)(b.bottom - b.top)));
                InvalidateRect(h, nullptr, FALSE);
            }
            return 0;
        case WM_LBUTTONUP: {
            const POINT p{(short)LOWORD(l), (short)HIWORD(l)};
            const RECT c = CloseRect(), o = OpenRect(), seek = SeekRect();
            RECT all;
            GetClientRect(h, &all);
            if (PtInRect(&c, p)) Hide();
            else if (PtInRect(&o, p)) {
                ShellExecuteW(nullptr, L"open", path.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
                Hide();
            } else if (kind == MEDIA && player && p.y > all.bottom - S(48)) {
                if (p.x < S(48)) {
                    MFP_MEDIAPLAYER_STATE st = MFP_MEDIAPLAYER_STATE_EMPTY;
                    player->GetState(&st);
                    if (st == MFP_MEDIAPLAYER_STATE_PLAYING) player->Pause();
                    else player->Play();
                } else if (p.x >= seek.left && p.x <= seek.right) {
                    PROPVARIANT v;
                    PropVariantInit(&v);
                    v.vt = VT_I8;
                    v.hVal.QuadPart = (LONGLONG)(Seconds(true) * 1e7 * (p.x - seek.left) / std::max(1L, seek.right - seek.left));
                    player->SetPosition(MFP_POSITIONTYPE_100NS, &v);
                }
                InvalidateRect(h, nullptr, FALSE);
            }
            return 0;
        }
        case WM_TIMER: {
            const HWND fg = GetForegroundWindow(), from = src;
            if (from && fg != from && fg != h && !IsChild(h, fg)) { Hide(); return 0; }  // moved on to something else
            if (from && fg == from) {
                const std::wstring s = Selected(from);
                if (!s.empty() && s != path) { Show(s); return 0; }  // the arrows moved the selection
            }
            if (kind == MEDIA) { RECT r; GetClientRect(h, &r); r.top = r.bottom - S(48); InvalidateRect(h, &r, FALSE); }
            return 0;
        }
    }
    return DefWindowProcW(h, m, w, l);
}
static void Show(const std::wstring& p) {
    const HWND from = src;
    MONITORINFO mon{sizeof mon};
    POINT pt{};
    GetCursorPos(&pt);
    GetMonitorInfoW(from ? MonitorFromWindow(from, MONITOR_DEFAULTTONEAREST) : MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST), &mon);
    dpi = from ? (int)GetDpiForWindow(from) : (int)GetDpiForSystem();
    const int ww = mon.rcWork.right - mon.rcWork.left, wh = mon.rcWork.bottom - mon.rcWork.top;
    const bool fresh = !wnd;
    if (!fresh) Unload();
    path = p;
    kind = KindOf(p);
    if (font) { DeleteObject(font); DeleteObject(fontB); DeleteObject(mono); DeleteObject(bg); }
    auto mk = [&](int pt10, int weight, PCWSTR face) { return CreateFontW(-MulDiv(pt10, dpi, 72), 0, 0, 0, weight, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, face); };
    font = mk(10, FW_NORMAL, L"Segoe UI");
    fontB = mk(10, FW_SEMIBOLD, L"Segoe UI");
    mono = mk(10, FW_NORMAL, L"Consolas");
    bg = CreateSolidBrush(QtRgb(g_s.bg));
    // the card is sized to what it holds
    int w = std::min(S(760), ww * 7 / 10), h = wh * 3 / 4;
    if (kind == PICTURE) {
        picture = Picture(p, ww * 7 / 10, wh * 3 / 4 - S(44), &pictureSize);
        if (picture) { w = std::max((int)pictureSize.cx, S(360)); h = std::max((int)pictureSize.cy, S(220)) + S(44); }
    } else if (kind == MEDIA) {
        const bool audio = In(Ext(p), L".mp3 .m4a .wav .flac .aac .wma .ogg");
        w = audio ? S(460) : std::min(S(860), ww * 7 / 10);
        h = audio ? S(200) : w * 9 / 16 + S(92);
    } else if (kind == OTHER) {
        w = S(420);
        h = S(360);
    }
    const int x = mon.rcWork.left + (ww - w) / 2, y = mon.rcWork.top + (wh - h) / 2;
    if (fresh) {
        static bool reg;
        if (!reg) {
            WNDCLASSW wc{};
            wc.lpfnWndProc = Proc;
            wc.hInstance = GetModuleHandle(nullptr);
            wc.lpszClassName = L"FsQuickLook";
            wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
            RegisterClassW(&wc);
            reg = true;
        }
        const HWND made = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, L"FsQuickLook", L"Quick Look", WS_POPUP | WS_CLIPCHILDREN, x, y, w, h, nullptr, nullptr, GetModuleHandle(nullptr), nullptr);
        if (!made) return;
        wnd = made;
        int dark = 1, round = 2;
        DwmSetWindowAttribute(made, 20, &dark, sizeof(dark));
        DwmSetWindowAttribute(made, 33, &round, sizeof(round));
        const HBITMAP keep = picture;
        picture = nullptr;
        const Kind real = kind;
        kind = OTHER;
        for (int i = 1; i <= 8; i++) {  // the card grows from the middle, then fills
            const float e = 1 - powf(1 - i / 8.f, 3), k = .9f + .1f * e;
            SetWindowPos(made, HWND_TOPMOST, x + (int)(w * (1 - k) / 2), y + (int)(h * (1 - k) / 2), (int)(w * k), (int)(h * k), SWP_NOACTIVATE | SWP_SHOWWINDOW);
            HDC dc = GetDC(made);
            RECT rc;
            GetClientRect(made, &rc);
            FillRect(dc, &rc, bg);
            ReleaseDC(made, dc);
            DwmFlush();
        }
        kind = real;
        picture = keep;
    } else SetWindowPos(wnd, HWND_TOPMOST, x, y, w, h, SWP_NOACTIVATE);
    const RECT b = Body();
    auto host = [&](PCWSTR cls, DWORD style) {
        child = CreateWindowExW(0, cls, L"", WS_CHILD | WS_VISIBLE | style, b.left, b.top, b.right - b.left, b.bottom - b.top, wnd, nullptr, GetModuleHandle(nullptr), nullptr);
    };
    if (kind == TEXT) {
        host(L"EDIT", WS_VSCROLL | ES_MULTILINE | ES_READONLY);
        SendMessageW(child, WM_SETFONT, (WPARAM)mono, TRUE);
        SendMessageW(child, EM_SETMARGINS, EC_LEFTMARGIN | EC_RIGHTMARGIN, MAKELPARAM(S(12), S(12)));
        SetWindowTheme(child, L"DarkMode_Explorer", nullptr);
        SetWindowTextW(child, ReadText(p).c_str());
    } else if (kind == PDF) {
        try {
            auto file = winrt::Windows::Storage::StorageFile::GetFileFromPathAsync(p).get();
            doc = winrt::Windows::Data::Pdf::PdfDocument::LoadFromFileAsync(file).get();
        } catch (...) { kind = OTHER; }  // locked with a password, or damaged
    } else if (kind == MEDIA) {
        const bool audio = In(Ext(p), L".mp3 .m4a .wav .flac .aac .wma .ogg");
        if (!audio) host(L"STATIC", 0);
        if (FAILED(MFPCreateMediaPlayer(p.c_str(), TRUE, MFP_OPTION_NONE, nullptr, audio ? nullptr : child, &player))) player = nullptr;
        if (audio) picture = nullptr;
    } else if (kind == HANDLER) {
        CLSID id;
        IUnknown* u = nullptr;
        if (HandlerFor(Ext(p), &id) && SUCCEEDED(CoCreateInstance(id, nullptr, CLSCTX_LOCAL_SERVER, IID_PPV_ARGS(&u))) && SUCCEEDED(u->QueryInterface(IID_PPV_ARGS(&handler)))) {
            IInitializeWithFile* f = nullptr;
            IInitializeWithStream* s = nullptr;
            bool ok = false;
            if (SUCCEEDED(u->QueryInterface(IID_PPV_ARGS(&s)))) {
                IStream* st = nullptr;
                ok = SUCCEEDED(SHCreateStreamOnFileEx(p.c_str(), STGM_READ | STGM_SHARE_DENY_NONE, 0, FALSE, nullptr, &st)) && SUCCEEDED(s->Initialize(st, STGM_READ));
                if (st) st->Release();
                s->Release();
            } else if (SUCCEEDED(u->QueryInterface(IID_PPV_ARGS(&f)))) {
                ok = SUCCEEDED(f->Initialize(p.c_str(), STGM_READ));
                f->Release();
            }
            if (ok) {
                host(L"STATIC", WS_CLIPCHILDREN);
                RECT in{0, 0, b.right - b.left, b.bottom - b.top};
                if (FAILED(handler->SetWindow(child, &in)) || FAILED(handler->DoPreview())) ok = false;
            }
            if (!ok) { handler->Unload(); handler->Release(); handler = nullptr; if (child) { DestroyWindow(child); child = nullptr; } kind = OTHER; }
        } else kind = OTHER;
        if (u) u->Release();
    }
    if (kind == OTHER || (kind == PICTURE && !picture) || (kind == MEDIA && !child)) {  // the file's own icon or thumbnail
        IShellItemImageFactory* f = nullptr;
        HBITMAP hb = nullptr;
        const int side = kind == MEDIA ? S(72) : S(200);
        if (SUCCEEDED(SHCreateItemFromParsingName(p.c_str(), nullptr, IID_PPV_ARGS(&f)))) f->GetImage({side, side}, SIIGBF_RESIZETOFIT, &hb);
        if (f) f->Release();
        BITMAP bm{};
        if (hb && GetObjectW(hb, sizeof(bm), &bm)) { picture = hb; pictureSize = {bm.bmWidth, bm.bmHeight}; }
    }
    SetTimer(wnd, 1, 200, nullptr);
    RedrawWindow(wnd, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW | RDW_ALLCHILDREN);
}
static LRESULT CALLBACK Keys(int n, WPARAM w, LPARAM l) {
    static bool held;
    static DWORD typed;
    const auto* k = (const KBDLLHOOKSTRUCT*)l;
    if (n == HC_ACTION && g_s.quickLook) {
        const bool down = w == WM_KEYDOWN || w == WM_SYSKEYDOWN;
        const DWORD vk = k->vkCode;
        if (!down) { if (vk == VK_SPACE) held = false; }
        else if (vk == VK_SPACE || vk == VK_ESCAPE) {
            auto is = [](int key) { return (GetAsyncKeyState(key) & 0x8000) != 0; };
            if (!is(VK_CONTROL) && !is(VK_SHIFT) && !is(VK_MENU) && !is(VK_LWIN) && !is(VK_RWIN)) {
                const HWND fg = GetForegroundWindow(), open = wnd;
                const bool ours = open && (fg == src || fg == open || IsChild(open, fg));
                if (ours) {
                    if (vk != VK_SPACE || !held) PostThreadMessageW(tid, MSG_CLOSE, 0, 0);
                    if (vk == VK_SPACE) held = true;
                    return 1;
                }
                // a space in the middle of typing a name to jump to it stays a space
                if (vk == VK_SPACE && k->time - typed > 1000 && FileView(fg)) {
                    if (!held) PostThreadMessageW(tid, MSG_OPEN, (WPARAM)fg, 0);
                    held = true;
                    return 1;
                }
            }
        } else if ((vk >= '0' && vk <= 'Z') || (vk >= VK_NUMPAD0 && vk <= VK_DIVIDE) || (vk >= VK_OEM_1 && vk <= VK_OEM_8)) typed = k->time;
    }
    return CallNextHookEx(nullptr, n, w, l);
}
static DWORD WINAPI Thread(void*) {
    OleInitialize(nullptr);
    MSG msg;
    PeekMessageW(&msg, nullptr, 0, 0, PM_NOREMOVE);
    hook = SetWindowsHookExW(WH_KEYBOARD_LL, Keys, GetModuleHandleW(nullptr), 0);
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (!msg.hwnd && msg.message == MSG_OPEN) {
            src = (HWND)msg.wParam;
            const std::wstring p = Selected(src);
            if (!p.empty()) Show(p);
        } else if (!msg.hwnd && msg.message == MSG_CLOSE) Hide();
        else { TranslateMessage(&msg); DispatchMessageW(&msg); }
    }
    Hide();
    UnhookWindowsHookEx(hook);
    OleUninitialize();
    return 0;
}
static void Start() {  // once; the setting is read by the hook itself
    static bool done;
    if (done || !g_s.quickLook) return;
    done = true;
    if (HANDLE t = CreateThread(nullptr, 0, Thread, nullptr, 0, &tid)) CloseHandle(t);
}
}  // namespace ql

static void MeetingTick() {
    NoteRemindTick();
    static ULONGLONG last;
    static std::vector<size_t> done;
    if (!g_s.meetNotify) return;
    ULONGLONG now = GetTickCount64();
    if (last && now - last < 20000) return;
    last = now;
    const bool feeds = !g_s.calFeeds.empty();
    if (feeds) CalRefresh();
    SYSTEMTIME st;
    GetLocalTime(&st);
    const long long m = MinOf(st);
    struct T { std::wstring text, url; };
    std::vector<T> toasts;
    auto consider = [&](const std::wstring& title, long long s, int lead, const std::wstring& link) {
        if (s > m + lead || s < m - 2) return;
        size_t key = std::hash<std::wstring>()(title) ^ (size_t)(s * 1000003LL);
        if (std::find(done.begin(), done.end(), key) != done.end()) return;
        done.push_back(key);
        if (s < m && g_wakeAt && GetTickCount64() - g_wakeAt < 120000) return;  // just woke: a meeting that already started is not a reminder
        SYSTEMTIME ss = StOf(s);
        WCHAR tm[32], line[240];
        GetTimeFormatEx(LOCALE_NAME_USER_DEFAULT, TIME_NOSECONDS, &ss, nullptr, tm, ARRAYSIZE(tm));
        long long left = s - m;
        if (left <= 0) swprintf_s(line, L"Meeting now: %.80s (%s)", title.c_str(), tm);
        else swprintf_s(line, L"Meeting in %d min: %.80s (%s)", (int)left, title.c_str(), tm);
        std::wstring text = line;
        if (!link.empty()) text += L" - click to join";
        toasts.push_back({text, link});
    };
    for (auto& x : g_meets) consider(x.title, x.s, x.lead, x.link);
    if (feeds) {
        EnterCriticalSection(&g_calCs);
        for (auto& e : g_evs) {
            if (e.s > m + g_s.meetLead) break;  // sorted by start
            if (!e.allDay) consider(e.title, e.s, g_s.meetLead, MeetLink(e.link));
        }
        LeaveCriticalSection(&g_calCs);
    }
    if (done.size() > 200) done.erase(done.begin(), done.begin() + 100);
    for (auto& t : toasts) ToastText(t.text, t.url);
}

// Every refresh tick (500 ms): sample the live buttons at their own rate, only while one is shown or its flyout is open
static void LiveTick() {
    static int n;
    const bool panel = g_panelKind == K_CPU || g_panelKind == K_NET || g_panelKind == K_TEMP || g_panelKind == K_WATT;
    if ((g_s.showCpu || g_s.showRam || g_s.showNet || SensUsed() || g_s.hypr || panel) && n++ % (panel ? 2 : g_s.liveRate * 2) == 0) LiveSample();
    WxTick();
    MeetingTick();
    ShelfTick();
}

static int PanelRowAt(float y) {
    for (size_t i = 0; i < g_rows.size(); i++) if (y >= g_rows[i].y && y < g_rows[i].y + g_rows[i].h) return (int)i;
    return -1;
}

static void SliderTo(const Row& r, float x) {
    float f = std::clamp((x - kTrackL) / (kPanelW - kTrackPad - kTrackL), 0.f, 1.f);
    if (r.act == A_VOL) { AudioSetLevel(0, f); g_vol[0] = f; }
    else if (r.act == A_MIC) { AudioSetLevel(1, f); g_vol[1] = f; }
    else if (r.act == A_BRI) {
        int pct = (int)(f * 100 + .5f);
        if (pct == g_bri) return;  // DDC/CI is slow: only write real changes
        Brightness(0, pct);
        g_bri = pct;
    }
    DrawPanel();
}

static void MeetDialog(int tab, PCWSTR stamp);
static void SubPanel(int kind);
static void RowClick(Row r) {  // by value: some actions close the panel
    switch (r.act) {
        case A_VOLMUTE: AudioAct(0, 0); ReadAudio(); break;
        case A_MICMUTE: AudioAct(1, 0); ReadAudio(); break;
        case A_OPTRATE: {
            g_s.liveRate = g_s.liveRate == 1 ? 2 : g_s.liveRate == 2 ? 5 : 1;
            OvrSave(L"liveRate", StrSetting(L"liveRate"), std::to_wstring(g_s.liveRate));
            break;
        }
        case A_OPTUNIT:
            if (r.arg == 0) { g_s.netBits = !g_s.netBits; OvrSave(L"netUnit", StrSetting(L"netUnit"), g_s.netBits ? L"bits" : L"bytes"); }
            else { g_s.wxF = !g_s.wxF; OvrSave(L"weatherUnit", StrSetting(L"weatherUnit"), g_s.wxF ? L"f" : L"c"); }
            Redraw();
            break;
        case A_HIDEBTN: {
            Kind k = (Kind)r.arg;
            const bool g = g_s.hypr;
            const struct { Kind k; PCWSTR key; bool* on; } all[] = {
                {K_CPU, g ? L"hyprCpu" : L"showCpu", g ? &g_s.hyprCpu : &g_s.showCpu}, {K_RAM, g ? L"hyprRam" : L"showRam", g ? &g_s.hyprRam : &g_s.showRam},
                {K_DISK, g ? L"hyprDisk" : L"showDisk", g ? &g_s.hyprDisk : &g_s.showDisk}, {K_TEMP, L"showTemp", &g_s.showTemp}, {K_WATT, L"showWatt", &g_s.showWatt},
                {K_NET, L"showNet", &g_s.showNet}, {K_WEATHER, L"showWeather", &g_s.showWeather}, {K_LAUNCH, L"showLaunch", &g_s.showLaunch}};
            auto it = std::find_if(std::begin(all), std::end(all), [&](auto& x) { return x.k == k; });
            if (it == std::end(all)) return;
            PCWSTR key = it->key;
            OvrSave(key, std::to_wstring(Wh_GetIntSetting(key) != 0), L"0");
            *it->on = false;
            HidePanel();
            Redraw();
            return;
        }
        case A_WXREFRESH: WxTick(true); break;
        case A_MEETJOIN: ShellExecuteW(nullptr, L"open", r.url.c_str(), nullptr, nullptr, SW_SHOWNORMAL); HidePanel(); return;
        case A_MEETEDIT: HidePanel(); MeetDialog(1, nullptr); return;
        case A_WSOPEN: {
            if (r.arg >= (int)g_ws.size()) break;
            const Workspace ws = g_ws[r.arg];
            HidePanel();
            WsOpen(ws);
            return;
        }
        case A_WSSAVE: HidePanel(); WsSaveBox(); return;
        case A_MEETSET:
            HidePanel();
#ifdef STANDALONE
            StandaloneMeetingSettings();
#endif
            return;
        case A_LAUNCHRUN: LaunchRun(false); HidePanel(); return;
        case A_LAUNCHADMIN: LaunchRun(true); HidePanel(); return;
        case A_LAUNCHDIR: LaunchShowDir(); HidePanel(); return;
        case A_SETTINGS:
            HidePanel();
#ifdef STANDALONE
            StandaloneSettings();
#endif
            return;
        case A_CAFTOG: SetCaffeine(!g_caffeine, 0); break;
        case A_CAFDUR: SetCaffeine(true, r.arg); break;
        case A_WIFITOG: ToggleWifi(); break;
        case A_NET:
            if (r.arg < (int)g_nets.size()) {
                const Net& n = g_nets[r.arg];
                if (n.known && !n.connected && g_wlan && g_wlanGuidOk) {
                    WLAN_CONNECTION_PARAMETERS p{};
                    p.wlanConnectionMode = wlan_connection_mode_profile;
                    p.strProfile = n.profile.c_str();
                    p.dot11BssType = dot11_BSS_type_any;
                    WlanConnect(g_wlan, &g_wlanGuid, &p, nullptr);
                } else if (!n.known) {
                    ShellExecuteW(nullptr, L"open", L"ms-settings:network-wifi", nullptr, nullptr, SW_SHOWNORMAL);
                    HidePanel();
                    return;
                }
            }
            break;
        case A_APPPIN: case A_APPNEW: case A_APPADMIN: case A_APPFOLDER: case A_APPCLOSE: case A_APPKILL:
        case A_WMIN: case A_WMAX: case A_WTOP: case A_BARSET: {
            const App* a = MenuApp();
            if (!a) { HidePanel(); return; }
            App app = *a;  // the panel closing below must not leave this dangling
            if (r.act == A_APPPIN) { TogglePin(PinEntry(app.exe, app.profDir)); RefreshApps(); Redraw(); DrawPanel(); return; }
            HidePanel();
            if (r.act == A_BARSET) {
#ifdef STANDALONE
                StandaloneSettings();
#endif
                return;
            }
            if (!app.wins.empty() && (r.act == A_WMIN || r.act == A_WMAX || r.act == A_WTOP)) {
                HWND w0 = app.wins[0];
                if (r.act == A_WMIN) ShowWindowAsync(w0, SW_MINIMIZE);
                else if (r.act == A_WMAX) ShowWindowAsync(w0, IsZoomed(w0) ? SW_RESTORE : SW_MAXIMIZE);
                else SetWindowPos(w0, (GetWindowLongW(w0, GWL_EXSTYLE) & WS_EX_TOPMOST) ? HWND_NOTOPMOST : HWND_TOPMOST, 0, 0, 0, 0,
                                  SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS);
                return;
            }
            if (r.act == A_APPNEW) ShellRun(L"open", app.exe, nullptr);
            else if (r.act == A_APPADMIN) ShellRun(L"runas", app.exe, nullptr);
            else if (r.act == A_APPFOLDER) {
                std::wstring arg = L"/select,\"" + app.exe + L"\"";
                ShellExecuteW(nullptr, L"open", L"explorer.exe", arg.c_str(), nullptr, SW_SHOWNORMAL);
            } else if (r.act == A_APPCLOSE && !app.wins.empty()) PostMessage(app.wins[0], WM_CLOSE, 0, 0);
            else if (r.act == A_APPKILL) KillApp(app);
            return;
        }
        case A_BTQS: HidePanel(); SendWinKey('A'); return;
        case A_AUDDEV: {
            int fl = r.arg / 100, ix = r.arg % 100;
            if (fl < 2 && ix < (int)g_aud[fl].size()) { SetDefaultDevice(g_aud[fl][ix].id); ReadAudio(); ReadAudioDevs(fl); }
            break;
        }
        case A_MEDPREV: MediaCmd(1); break;
        case A_MEDPLAY: MediaCmd(2); break;
        case A_MEDNEXT: MediaCmd(3); break;
        case A_TRAYOPEN: {
            if (r.arg >= (int)g_tray.size()) break;
            std::wstring exe = g_tray[r.arg].exe;
            HidePanel();
            OpenTrayApp(exe);
            return;
        }
        case A_EJECT:
            if (r.arg < (int)g_drv.size()) { EjectDrive(g_drv[r.arg].letter); ReadDrives(); }
            break;
        case A_POMOGO: PomoToggle(); break;
        case A_POMOSKIP: PomoSkip(); break;
        case A_POMORESET: PomoEnter(PH_IDLE); break;
        case A_DNDTOG: SetDnd(!g_dnd); break;
        case A_PANEL: SubPanel(r.arg); return;
        case A_URL:
            ShellExecuteW(nullptr, L"open", r.url.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
            HidePanel();
            return;
        case A_LAUNCH:
            if (r.arg < (int)g_apps.size()) ClickApp(g_apps[r.arg], false);
            HidePanel();
            return;
        case A_OPENFILE:
            if (r.arg < (int)g_files.size())
                ShellExecuteW(nullptr, L"open", g_files[r.arg].c_str(), nullptr, nullptr, SW_SHOWNORMAL);
            HidePanel();
            return;
        default: return;
    }
    DrawPanel();
}

// Which media button (-1 previous, 0 play/pause, 1 next) is at x, y within the card; 9 for none
static int MediaBtnAt(float x, float yIn) {
    float mx = kPanelW / 2;
    if (yIn < 56 || yIn > 112) return 9;
    if (fabsf(x - mx) <= 28) return 0;
    if (fabsf(x - (mx - 76)) <= 22) return -1;
    if (fabsf(x - (mx + 76)) <= 22) return 1;
    return 9;
}

static int QsAt(const Row& r, float x) {  // the tile at x, as g_qsHot counts; -1 for none
    const int n = r.arg + (x >= kPanelW / 2);
    if (x < 10 || x > kPanelW - 10 || n >= (int)g_qs.size()) return -1;
    return n * 2 + (g_qs[n].more && x > (n % 2 ? kPanelW - 10 : kPanelW / 2 - 3) - 32);
}
static void WpkToggle();
static void SubPanel(int kind) {  // a flyout opened from the quick settings: under the pointer, which would close it from outside
    POINT p;
    GetCursorPos(&p);
    TogglePanelD(kind, p.y, false);
}
static void QsClick(int hot) {
    const QsTile q = g_qs[hot / 2];
    if (hot % 2 || q.k == K_WEATHER) { SubPanel(q.k); return; }
    switch (q.k) {
        case K_WIFI: ToggleWifi(); break;
        case K_BT: ToggleBluetooth(); break;
        case K_DND: SetDnd(!g_dnd); break;
        case K_CAF: SetCaffeine(!g_caffeine, 0); break;
        case K_MIC: AudioAct(1, 0); ReadAudio(); break;
        case K_POMO: PomoToggle(); break;
        case K_GAME: GameToggle(); break;
        case K_WALL: HidePanel(); WpkToggle(); break;
        case K_LAUNCH: HidePanel(); LaunchRun(false); break;
        default: break;
    }
    Redraw();
    DrawPanel();
}

// Mouse input of the flyout window; x, y in its client area
static void PanelMouse(HWND h, UINT m, float x, float y) {
    int i = PanelRowAt(y);
    if (m == WM_LBUTTONDOWN && i >= 0) {
        if (g_rows[i].type == R_CLOCK) {
            ClockClick(x, y - g_rows[i].y, kPanelW);
            DrawPanel();
        } else if (g_rows[i].type == R_MEDIA) {
            int b = MediaBtnAt(x, y - g_rows[i].y);
            if (b != 9) { Row r = g_rows[i]; r.act = b < 0 ? A_MEDPREV : b > 0 ? A_MEDNEXT : A_MEDPLAY; RowClick(r); }
        } else if (g_rows[i].type == R_CAL) {
            CalClick(x, y - g_rows[i].y, kPanelW);
            DrawPanel();
        } else if (g_rows[i].type == R_TILES) {
            if (const int t = QsAt(g_rows[i], x); t >= 0) QsClick(t);
        } else if (g_rows[i].type == R_SLIDER) {
            g_drag = i;
            SetCapture(h);
            SliderTo(g_rows[i], x);
        } else {
            RowClick(g_rows[i]);
        }
    } else if (m == WM_MOUSEMOVE) {
        if (g_drag >= 0) { SliderTo(g_rows[g_drag], x); return; }
        if (const int t = i >= 0 && g_rows[i].type == R_TILES ? QsAt(g_rows[i], x) : -1; t != g_qsHot) { g_qsHot = t; DrawPanel(); }
        int hv = i >= 0 && g_rows[i].act != A_NONE ? i : -1;
        int mb = i >= 0 && g_rows[i].type == R_MEDIA ? MediaBtnAt(x, y - g_rows[i].y) : 9;
        if (mb == 9 && i >= 0 && g_rows[i].type == R_MEDIA) hv = -1;
        if (mb != 9 && mb != g_medHot) { g_medHot = mb; hv = i; g_rowHover = -2; }
        if (hv != g_rowHover) { g_rowHover = hv; DrawPanel(); }
    } else if (m == WM_LBUTTONUP && g_drag >= 0) {
        g_drag = -1;
        ReleaseCapture();
    }
}

// Runs every refresh: keeps the flyout current and closes it once the pointer has left it and the sidebar
static void PanelTick() {
    if (g_caffeine && g_cafEnd && GetTickCount64() >= g_cafEnd) SetCaffeine(false, 0);  // a timed stay-awake ended
    if (!g_panel.hwnd) return;
    POINT p;
    GetCursorPos(&p);
    bool inPanel = PtInRect(&g_panel.rc, p) != 0;
    bool inside = inPanel || PtInRect(&g_strips[0].rc, p) || g_drag >= 0;
    if (inside) g_panelKeep = false;
    if (inside || g_panelKeep) g_panelAway = 0;
    else if (!g_panelAway) g_panelAway = GetTickCount();
    else if (GetTickCount() - g_panelAway > 2000) { HidePanel(); return; }
    if (!inPanel) g_rowHover = g_qsHot = -1;
    if (g_drag >= 0) return;  // do not fight the slider being dragged
    // Slow reads (network list, Bluetooth devices) every few ticks, cheap ones each tick
    if (g_panelKind == K_WIFI || g_panelKind == K_BT) { if (g_tick % 4 == 0) RefreshPanelData(false); }
    else RefreshPanelData(false);
    DrawPanel();
}

// ---------------------------------------------------------------- Activities overview
// Every window as a live DWM thumbnail gliding from where it is to a grid; type to filter, click or Enter to
// zoom one back out. Positions ease toward their targets each frame, so a changed target (search, close)
// redirects the motion smoothly instead of restarting it.
struct Tile {
    HWND win = nullptr;
    HTHUMBNAIL thumb = nullptr;
    std::wstring title, exe;
    float x = 0, y = 0, w = 100, h = 100, op = 1;        // now, in overlay pixels
    float tx = 0, ty = 0, tw = 100, tH = 100, tOp = 1;   // where it is heading
    float vx = 0, vy = 0, vw = 0, vh = 0, vo = 0;        // spring velocities
    float sx = 0, sy = 0, sw = 0, sh = 0, so = 1;         // where the closing glide started
    RECT from{};                                          // where the real window is, in overlay pixels
    float srcW = 16, srcH = 10;
    bool match = true;
    bool iconic = false;                                  // minimized when the overview opened: not on the desktop to go back to
};

static std::vector<Tile> g_tiles;
static int g_sel = -1, g_cols = 1;
static std::wstring g_query;
static bool g_ovClosing;
static HWND g_ovFocus;
static ULONGLONG g_ovLast, g_ovOpened, g_ovClosedAt, g_ovCloseUs;
static const float kOvCloseMs = 280.f;  // the closing glide: a fixed ease-out, like macOS, instead of a spring's long tail
static HFONT g_ovFont, g_ovBold;

static COLORREF Cr(D2D1_COLOR_F c) { return RGB((int)(c.r * 255), (int)(c.g * 255), (int)(c.b * 255)); }

static BOOL CALLBACK EnumAllProc(HWND h, LPARAM lp) {
    if (IsTaskbarWindow(h)) ((std::vector<HWND>*)lp)->push_back(h);
    return TRUE;
}

static std::vector<int> VisibleTiles() {
    std::vector<int> v;
    for (size_t i = 0; i < g_tiles.size(); i++) if (g_tiles[i].match) v.push_back((int)i);
    return v;
}

static void LayoutTiles() {
    std::vector<int> v = VisibleTiles();
    int n = (int)v.size();
    for (auto& t : g_tiles) if (!t.match) { t.tOp = 0; t.tw = t.w * 0.9f; t.tH = t.h * 0.9f; t.tx = t.x + t.w * 0.05f; t.ty = t.y + t.h * 0.05f; }
    if (!n) return;
    float W = (float)(g_mon.right - g_mon.left), H = (float)(g_mon.bottom - g_mon.top);
    float ax = 60, ay = 140, aw = W - 120, ah = H - ay - 40;
    int bestC = 1;
    float best = 0;
    for (int c = 1; c <= n; c++) {  // the column count that gives the biggest tiles
        int rows = (n + c - 1) / c;
        float sc = std::min((aw / c - 40) / 320.f, (ah / rows - 60) / 200.f);
        if (sc > best) { best = sc; bestC = c; }
    }
    g_cols = bestC;
    int rows = (n + bestC - 1) / bestC;
    float cw = aw / bestC, ch = ah / rows;
    for (int i = 0; i < n; i++) {
        Tile& t = g_tiles[v[i]];
        int col = i % bestC, row = i / bestC;
        int inRow = row == rows - 1 ? n - row * bestC : bestC;
        float off = (bestC - inRow) * cw / 2;
        float asp = t.srcW / std::max(t.srcH, 1.f);
        float w = std::min(cw - 40, (ch - 60) * asp), h = w / asp;
        t.tw = w; t.tH = h; t.tOp = 1;
        t.tx = ax + off + col * cw + (cw - w) / 2;
        t.ty = ay + row * ch + (ch - 60 - h) / 2 + 6;
    }
}

static void PushThumb(const Tile& t) {
    if (!t.thumb) return;
    DWM_THUMBNAIL_PROPERTIES p{};
    p.dwFlags = DWM_TNP_RECTDESTINATION | DWM_TNP_OPACITY | DWM_TNP_VISIBLE;
    p.rcDestination = {(LONG)t.x, (LONG)t.y, (LONG)(t.x + t.w), (LONG)(t.y + t.h)};
    p.opacity = (BYTE)std::clamp(t.op * 255.f, 0.f, 255.f);
    p.fVisible = t.op > 0.01f;
    DwmUpdateThumbnailProperties(t.thumb, &p);
}

// The overview's backdrop: the wallpaper cover-fitted to the screen, and a blurred, darkened copy. The overview opens
// on the sharp one and cross-fades to the blurred one as the windows glide, so it reads as the desktop falling away.
// The blur is made small (a tenth of the size), box-blurred and scaled back up: cheap, and smooth by construction.
static HBITMAP g_bgSharp, g_bgBlur, g_ovMemBmp;
static HDC g_dcSharp, g_dcBlur, g_ovMem;
static std::wstring g_bgKey;
static float g_ovBg;  // 0 = sharp wallpaper, 1 = blurred
static bool g_ovDirty, g_timerRaised;

static HBITMAP MakeDib(int w, int h, void** bits) {
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    HDC dc = GetDC(nullptr);
    HBITMAP b = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, bits, nullptr, 0);
    ReleaseDC(nullptr, dc);
    return b;
}

static std::wstring WallpaperPath() {
    if (g_s.wallOn && !g_wPath.empty()) return g_wPath;  // the engine's picture, not the one Windows holds
    WCHAR p[MAX_PATH] = L"";
    SystemParametersInfoW(SPI_GETDESKWALLPAPER, MAX_PATH, p, 0);
    if (p[0]) return p;
    WCHAR t[MAX_PATH];  // a slideshow keeps no single path: Windows writes the current picture here
    ExpandEnvironmentStringsW(L"%APPDATA%\\Microsoft\\Windows\\Themes\\TranscodedWallpaper", t, MAX_PATH);
    return t;
}

static void BoxBlur(std::vector<DWORD>& px, int w, int h, int r) {
    for (int pass = 0; pass < 2; pass++) {  // horizontal, then vertical
        std::vector<DWORD> out(px);
        int len = pass == 0 ? w : h, lines = pass == 0 ? h : w;
        auto at = [&](int line, int i) { return pass == 0 ? (size_t)line * w + i : (size_t)i * w + line; };
        for (int line = 0; line < lines; line++)
            for (int ch = 0; ch < 3; ch++) {
                int s = ch * 8, sum = 0;
                for (int i = -r; i <= r; i++) sum += (px[at(line, std::clamp(i, 0, len - 1))] >> s) & 255;
                for (int i = 0; i < len; i++) {
                    out[at(line, i)] = (out[at(line, i)] & ~(255u << s)) | ((DWORD)(sum / (2 * r + 1)) << s);
                    sum += (int)((px[at(line, std::min(i + r + 1, len - 1))] >> s) & 255) -
                           (int)((px[at(line, std::max(i - r, 0))] >> s) & 255);
                }
            }
        px = std::move(out);
    }
}

static void FreeBackgrounds() {
    if (g_dcSharp) { DeleteDC(g_dcSharp); g_dcSharp = nullptr; }
    if (g_dcBlur) { DeleteDC(g_dcBlur); g_dcBlur = nullptr; }
    if (g_bgSharp) { DeleteObject(g_bgSharp); g_bgSharp = nullptr; }
    if (g_bgBlur) { DeleteObject(g_bgBlur); g_bgBlur = nullptr; }
    g_bgKey.clear();
}

// what the pictures are made of: they are made again only when this changes
static std::wstring BgKey(std::wstring& path) {
    path = WallpaperPath();
    WIN32_FILE_ATTRIBUTE_DATA fa{};
    GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &fa);
    WCHAR key[MAX_PATH + 64];
    swprintf_s(key, L"%s|%lu|%lu|%dx%d|%06lx", path.c_str(), fa.ftLastWriteTime.dwHighDateTime, fa.ftLastWriteTime.dwLowDateTime,
               (int)(g_mon.right - g_mon.left), (int)(g_mon.bottom - g_mon.top), (unsigned long)Cr(g_s.bg));
    return key;
}
static bool BgMake(IWICImagingFactory* wic, const std::wstring& path, int W, int H, COLORREF vc, HBITMAP& sharp, HBITMAP& blur) {  // any thread
    auto scaled = [wic](IWICBitmapSource* src, UINT w, UINT h) -> IWICFormatConverter* {
        IWICBitmapScaler* sc = nullptr;
        IWICFormatConverter* cv = nullptr;
        if (FAILED(wic->CreateBitmapScaler(&sc))) return nullptr;
        if (SUCCEEDED(sc->Initialize(src, w, h, WICBitmapInterpolationModeFant)) && SUCCEEDED(wic->CreateFormatConverter(&cv)) &&
            FAILED(cv->Initialize(sc, GUID_WICPixelFormat32bppBGR, WICBitmapDitherTypeNone, nullptr, 0,
                                  WICBitmapPaletteTypeCustom)))
            Rel(cv);
        sc->Release();
        return cv;
    };

    IWICBitmapDecoder* dec = nullptr;
    IWICBitmapFrameDecode* fr = nullptr;
    bool ok = false;
    if (SUCCEEDED(wic->CreateDecoderFromFilename(path.c_str(), nullptr, GENERIC_READ, WICDecodeMetadataCacheOnDemand,
                                                    &dec)) &&
        SUCCEEDED(dec->GetFrame(0, &fr))) {
        UINT iw = 0, ih = 0;
        fr->GetSize(&iw, &ih);
        if (iw && ih) {
            float s = std::max((float)W / iw, (float)H / ih);
            UINT sw = (UINT)ceilf(iw * s), sh = (UINT)ceilf(ih * s);
            void *bitsA = nullptr, *bitsB = nullptr;
            sharp = MakeDib(W, H, &bitsA);
            blur = MakeDib(W, H, &bitsB);
            IWICFormatConverter* big = scaled(fr, sw, sh);
            if (sharp && blur && big) {
                WICRect crop{(INT)(sw - W) / 2, (INT)(sh - H) / 2, W, H};
                big->CopyPixels(&crop, W * 4, W * 4 * H, (BYTE*)bitsA);

                int bw = std::max(W / 10, 1), bh = std::max(H / 10, 1);
                IWICBitmap* full = nullptr;
                if (SUCCEEDED(wic->CreateBitmapFromMemory(W, H, GUID_WICPixelFormat32bppBGR, W * 4, W * 4 * H,
                                                            (BYTE*)bitsA, &full))) {
                    if (IWICFormatConverter* small = scaled(full, bw, bh)) {
                        std::vector<DWORD> px((size_t)bw * bh);
                        small->CopyPixels(nullptr, bw * 4, bw * 4 * bh, (BYTE*)px.data());
                        for (int i = 0; i < 3; i++) BoxBlur(px, bw, bh, 3);
                        IWICBitmap* blurred = nullptr;
                        if (SUCCEEDED(wic->CreateBitmapFromMemory(bw, bh, GUID_WICPixelFormat32bppBGR, bw * 4,
                                                                    bw * 4 * bh, (BYTE*)px.data(), &blurred))) {
                            if (IWICFormatConverter* up = scaled(blurred, W, H)) {
                                up->CopyPixels(nullptr, W * 4, W * 4 * H, (BYTE*)bitsB);
                                DWORD* p = (DWORD*)bitsB;
                                // darken to 56 %, then lay the theme veil (45 %) on it once here, not over the whole screen every frame
                                const DWORD vr = GetRValue(vc) * 115, vg = GetGValue(vc) * 115, vb = GetBValue(vc) * 115;
                                for (size_t i = 0, n = (size_t)W * H; i < n; i++)
                                    p[i] = (((((p[i] >> 16 & 255) * 9 >> 4) * 141 + vr) >> 8) << 16) |
                                           (((((p[i] >> 8 & 255) * 9 >> 4) * 141 + vg) >> 8) << 8) |
                                           ((((p[i] & 255) * 9 >> 4) * 141 + vb) >> 8);
                                ok = true;
                                up->Release();
                            }
                            blurred->Release();
                        }
                        small->Release();
                    }
                    full->Release();
                }
            }
            Rel(big);
        }
    }
    Rel(fr);
    Rel(dec);
    if (!ok) {
        if (sharp) DeleteObject(sharp);
        if (blur) DeleteObject(blur);
        sharp = blur = nullptr;
    }
    return ok;
}
static void BgUse(HBITMAP sharp, HBITMAP blur, const std::wstring& key) {
    FreeBackgrounds();
    g_bgSharp = sharp;
    g_bgBlur = blur;
    HDC dc = GetDC(nullptr);
    g_dcSharp = CreateCompatibleDC(dc);
    g_dcBlur = CreateCompatibleDC(dc);
    ReleaseDC(nullptr, dc);
    SelectObject(g_dcSharp, g_bgSharp);
    SelectObject(g_dcBlur, g_bgBlur);
    g_bgKey = key;
}
static bool BuildBackgrounds() {
    std::wstring path;
    const std::wstring key = BgKey(path);
    if (g_bgSharp && g_bgKey == key) return true;
    HBITMAP a = nullptr, b = nullptr;
    if (!BgMake(g_wic, path, g_mon.right - g_mon.left, g_mon.bottom - g_mon.top, Cr(g_s.bg), a, b)) { FreeBackgrounds(); return false; }
    BgUse(a, b, key);
    return true;
}
// Made ahead of time on a thread of its own when the wallpaper or theme changes: 200 ms that the overview and the switcher would open late
struct BgJob { std::wstring path, key; int w, h; COLORREF vc; HBITMAP a = nullptr, b = nullptr; };
static BgJob g_bgJob;
static volatile LONG g_bgJobSt;  // 0 idle, 1 working, 2 ready
static DWORD WINAPI BgThread(LPVOID) {
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    IWICImagingFactory* wic = nullptr;
    if (SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&wic))))
        BgMake(wic, g_bgJob.path, g_bgJob.w, g_bgJob.h, g_bgJob.vc, g_bgJob.a, g_bgJob.b);
    Rel(wic);
    CoUninitialize();
    InterlockedExchange(&g_bgJobSt, 2);
    return 0;
}
static void BgPrepare() {  // from the 500 ms refresh, never while the pictures are on screen
    static std::wstring last, failed;
    if (g_bgJobSt == 1) return;
    std::wstring path;
    const std::wstring key = BgKey(path);
    if (g_bgJobSt == 2) {
        if (g_bgJob.a && g_bgJob.key == key && g_bgKey != key) BgUse(g_bgJob.a, g_bgJob.b, key);
        else {
            if (!g_bgJob.a) failed = g_bgJob.key;
            if (g_bgJob.a) DeleteObject(g_bgJob.a);
            if (g_bgJob.b) DeleteObject(g_bgJob.b);
        }
        g_bgJob = BgJob();
        g_bgJobSt = 0;
        return;
    }
    if (key == g_bgKey || key == failed) return;
    if (key != last) { last = key; return; }  // still changing (the colours glide after a new wallpaper)
    g_bgJob = {path, key, (int)(g_mon.right - g_mon.left), (int)(g_mon.bottom - g_mon.top), Cr(g_s.bg)};
    g_bgJobSt = 1;
    if (HANDLE t = CreateThread(nullptr, 0, BgThread, nullptr, 0, nullptr)) CloseHandle(t); else g_bgJobSt = 0;
}

// ---- glass: the wallpaper, blurred and tinted, drawn instead of the flat bar colour. Kept at half size (it is smooth anyway);
// each window gets its own cropped bitmap brush. While the wallpaper changes, the old and new pictures cross-fade with the transition.
// shortcut: shows the wallpaper, not the windows behind the bar.
static std::vector<DWORD> g_glassPx, g_glassPrev;  // the picture now, and (during a fade) the one leaving
static int g_glassW, g_glassH, g_glassBuilt = -1, g_glassSeq;  // seq: bumped when the pixels change, so per-window bitmaps are rebuilt
static float g_glassMix = 1;                                  // 0 old picture .. 1 new picture
static bool g_glassFade;
struct GlassEnt { ID2D1Bitmap *bmp, *bmp2; ID2D1BitmapBrush *br, *br2; int seq, x, y; };
static std::map<ID2D1RenderTarget*, GlassEnt> g_glassEnt;

static void GlassDrop(ID2D1RenderTarget* rt) {
    auto it = g_glassEnt.find(rt);
    if (it == g_glassEnt.end()) return;
    Rel(it->second.br); Rel(it->second.bmp); Rel(it->second.br2); Rel(it->second.bmp2);
    g_glassEnt.erase(it);
}

static IWICBitmap* WallDecode(IWICImagingFactory* wic, const std::wstring& path, UINT W, UINT H, IWICBitmapSource* from = nullptr);
struct GlassLook {  // everything the glass picture is made from, besides the wallpaper
    int fx = 0, blur = 0, tint = 0;
    bool autoCol = false;
    D2D1_COLOR_F bg{}, accent{};
    bool operator==(const GlassLook& o) const {
        return fx == o.fx && blur == o.blur && tint == o.tint && autoCol == o.autoCol && (autoCol || (Cr(bg) == Cr(o.bg) && Cr(accent) == Cr(o.accent)));
    }
};
static GlassLook GlassNow() { return {g_s.glassFx, g_s.glassBlur, g_s.glassTint, g_s.autoCol, g_s.bg, g_s.accent}; }

// The picture (from the file, or one already decoded) cover-fitted to w x h, blurred and tinted for the chosen effect; any thread
static std::vector<DWORD> GlassMake(IWICImagingFactory* wic, const std::wstring& path, IWICBitmapSource* from, int w, int h, const GlassLook& look) {
    std::vector<DWORD> px;
    if (w < 2 || h < 2 || !wic) return px;
    IWICBitmap* pic = WallDecode(wic, path, w, h, from);
    if (!pic) return px;
    px.resize((size_t)w * h);
    if (FAILED(pic->CopyPixels(nullptr, w * 4, w * h * 4, (BYTE*)px.data()))) px.clear();
    Rel(pic);
    if (px.empty()) return px;
    const int fx = look.fx;
    float bl = (float)look.blur;
    if (fx == 2) bl *= 0.4f;       // clear glass stays sharp-ish
    if (fx == 4) bl = std::max(bl, 80.f);  // mica is always soft
    int r = (int)(bl * 0.4f);
    if (r > 0) for (int i = 0; i < 3; i++) BoxBlur(px, w, h, r);
    const float a = look.tint / 100.f;
    float ta = fx == 1 ? 0.15f + 0.7f * a : fx == 2 ? 0.05f + 0.45f * a : fx == 3 ? 0.10f + 0.45f * a : 0.45f + 0.5f * a;
    D2D1_COLOR_F t = look.bg;
    const D2D1_COLOR_F ac = look.accent;
    if (fx == 4) { t.r += (ac.r - t.r) * 0.12f; t.g += (ac.g - t.g) * 0.12f; t.b += (ac.b - t.b) * 0.12f; }
    const float tc[3] = {t.b * 255, t.g * 255, t.r * 255};  // in B, G, R order like the pixels
    DWORD seed = 12345;
    for (auto& p : px) {
        float c[3] = {(float)(p & 255), (float)(p >> 8 & 255), (float)(p >> 16 & 255)};
        if (fx == 3) {  // liquid: a livelier picture under the glass
            float gr = (c[0] * 29 + c[1] * 150 + c[2] * 77) / 256;
            for (float& v : c) v = (gr + (v - gr) * 1.5f) * 1.08f;
        }
        float n = 0;
        if (fx == 1) { seed = seed * 1664525u + 1013904223u; n = ((int)(seed >> 28) - 8) * 0.5f; }  // acrylic grain
        DWORD o = 0xFF000000u;
        for (int k = 0; k < 3; k++) o |= (DWORD)std::clamp(c[k] * (1 - ta) + tc[k] * ta + n, 0.f, 255.f) << (8 * k);
        p = o;
    }
    return px;
}

static bool GlassSync() {
    if (g_glassFade) return !g_glassPx.empty();  // mid-change the pictures are already set
    if (g_glassBuilt == g_glassGen && !g_glassPx.empty()) return true;
    g_glassW = (g_mon.right - g_mon.left) / 2;
    g_glassH = (g_mon.bottom - g_mon.top) / 2;
    g_glassPx = GlassMake(g_wic, WallpaperPath(), nullptr, g_glassW, g_glassH, GlassNow());
    g_glassPrev.clear();
    g_glassBuilt = g_glassGen;
    g_glassSeq++;
    return !g_glassPx.empty();
}

// Called as a wallpaper change starts, with the new glass picture already made; the old one stays to fade out
static void GlassFadeStart(std::vector<DWORD>&& n) {
    if (!g_s.glassFx || g_glassPx.empty()) return;  // nothing shown yet: the first draw builds the new one
    if (n.size() != g_glassPx.size()) { g_glassGen++; return; }
    g_glassPrev = std::move(g_glassPx);
    g_glassPx = std::move(n);
    g_glassMix = 0;
    g_glassFade = true;
    g_glassSeq++;
}

static void GlassFadeEnd() {
    g_glassFade = false;
    g_glassMix = 1;
    g_glassPrev.clear();
    g_glassPrev.shrink_to_fit();
    for (auto& [rt, e] : g_glassEnt) { Rel(e.br2); Rel(e.bmp2); }  // the leaving picture's bitmaps; the new ones stay
}

// Other screens show the main one's glass picture, fitted to their own shape; for the main screen itself this changes nothing
struct GlassFit { float k = 1, ox = 0, oy = 0; };
static GlassFit GlassFitOf(const Strip& st) {
    if (!st.mon) return {};
    const float w = (st.mon->right - st.mon->left) / 2.f, h = (st.mon->bottom - st.mon->top) / 2.f, k = std::min(g_glassW / w, g_glassH / h);
    return {k, (g_glassW - w * k) / 2, (g_glassH - h * k) / 2};
}
static bool GlassBitmap(ID2D1RenderTarget* rt, const std::vector<DWORD>& src, GlassFit f, int x, int y, int w, int h, ID2D1Bitmap*& bmp, ID2D1BitmapBrush*& br) {
    std::vector<DWORD> c((size_t)w * h);
    for (int j = 0; j < h; j++)
        for (int i = 0; i < w; i++)
            c[(size_t)j * w + i] = src[(size_t)std::clamp((int)((y + j) * f.k + f.oy), 0, g_glassH - 1) * g_glassW + std::clamp((int)((x + i) * f.k + f.ox), 0, g_glassW - 1)];
    rt->CreateBitmap(D2D1::SizeU(w, h), c.data(), w * 4, D2D1::BitmapProperties(D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED)), &bmp);
    if (!bmp) return false;
    rt->CreateBitmapBrush(bmp, D2D1::BitmapBrushProperties(D2D1_EXTEND_MODE_CLAMP, D2D1_EXTEND_MODE_CLAMP, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR), &br);
    if (!br) { Rel(bmp); return false; }
    br->SetTransform(D2D1::Matrix3x2F::Scale(2, 2));
    return true;
}

static ID2D1Brush* GlassBrush(Strip& st, ID2D1RenderTarget* rt, float op) {
    if (!g_s.glassFx || !GlassSync()) return nullptr;
    const RECT& mon = st.mon ? *st.mon : g_mon;
    const int x = (st.rc.left - mon.left) / 2, y = (st.rc.top - mon.top) / 2;
    const int w = (st.rc.right - st.rc.left) / 2 + 2, h = (st.rc.bottom - st.rc.top) / 2 + 2;
    auto it = g_glassEnt.find(rt);
    if (it == g_glassEnt.end() || it->second.seq != g_glassSeq || it->second.x != x || it->second.y != y) {
        GlassDrop(rt);
        GlassEnt e{};
        e.seq = g_glassSeq; e.x = x; e.y = y;
        if (!GlassBitmap(rt, g_glassPx, GlassFitOf(st), x, y, w, h, e.bmp, e.br)) return nullptr;
        if (g_glassFade && !g_glassPrev.empty()) GlassBitmap(rt, g_glassPrev, GlassFitOf(st), x, y, w, h, e.bmp2, e.br2);
        it = g_glassEnt.emplace(rt, e).first;
    }
    it->second.br->SetOpacity(g_glassFade && it->second.br2 ? op * g_glassMix : op);  // the new picture fades in over the old one
    if (it->second.br2) it->second.br2->SetOpacity(op);
    return it->second.br;
}

// The picture that is leaving, to paint first while a change is fading (else null)
static ID2D1Brush* GlassPrev(ID2D1RenderTarget* rt) {
    auto it = g_glassEnt.find(rt);
    return g_glassFade && it != g_glassEnt.end() ? it->second.br2 : nullptr;
}

// The average colour of the glass behind a stretch of the bar, for the leaving and the present picture; returns how far the change has come
static float GlassUnder(const Strip& st, bool hz, float m0, float m1, D2D1_COLOR_F out[2]) {
    const RECT& mon = st.mon ? *st.mon : g_mon;
    const GlassFit f = GlassFitOf(st);
    const int l = st.rc.left - mon.left, t = st.rc.top - mon.top, r = st.rc.right - mon.left, b = st.rc.bottom - mon.top;
    auto gx = [&](int v) { return (int)(v / 2 * f.k + f.ox); };
    auto gy = [&](int v) { return (int)(v / 2 * f.k + f.oy); };
    const int x0 = std::clamp(gx(hz ? l + (int)m0 : l), 0, g_glassW - 1), x1 = std::clamp(gx(hz ? l + (int)m1 : r), x0 + 1, g_glassW);
    const int y0 = std::clamp(gy(hz ? t : t + (int)m0), 0, g_glassH - 1), y1 = std::clamp(gy(hz ? b : t + (int)m1), y0 + 1, g_glassH);
    auto avg = [&](const std::vector<DWORD>& px) {
        unsigned long long c[3] = {}, n = 0;
        for (int y = y0; y < y1; y += 2) for (int x = x0; x < x1; x += 2, n++) {
            const DWORD p = px[(size_t)y * g_glassW + x];
            c[0] += p >> 16 & 255; c[1] += p >> 8 & 255; c[2] += p & 255;
        }
        return D2D1::ColorF(c[0] / (255.f * n), c[1] / (255.f * n), c[2] / (255.f * n));
    };
    const size_t want = (size_t)g_glassW * g_glassH;
    out[1] = avg(g_glassPx);
    const bool fade = g_glassFade && g_glassPrev.size() == want;
    out[0] = fade ? avg(g_glassPrev) : out[1];
    return fade ? g_glassMix : 1.f;
}

static void GlassRim(ID2D1RenderTarget* rt, D2D1_ROUNDED_RECT rr) {
    if (g_s.glassEdge <= 0) return;
    ID2D1SolidColorBrush* wb = nullptr;
    rt->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 0.55f * g_s.glassEdge / 100.f), &wb);
    if (!wb) return;
    rt->DrawRoundedRectangle(rr, wb, 1.2f);
    if (g_s.glassFx == 3) {  // liquid: soft glow just inside the rim
        wb->SetOpacity(0.35f);
        rr.rect = D2D1::RectF(rr.rect.left + 2.5f, rr.rect.top + 2.5f, rr.rect.right - 2.5f, rr.rect.bottom - 2.5f);
        rr.radiusX = rr.radiusY = std::max(rr.radiusX - 2.5f, 0.f);
        rt->DrawRoundedRectangle(rr, wb, 3);
    }
    wb->Release();
}

// Frosted glass of the live desktop, from the window manager (experimental: the system decides how it looks)
static void ApplyAcrylic(HWND h) {
    struct Accent { int state, flags; DWORD color; int anim; } accent{4, 0, 0x99000000u | Cr(g_s.bg), 0};
    struct Attr { int attr; PVOID data; ULONG size; } a{19, &accent, sizeof(accent)};
    auto fn = (BOOL(WINAPI*)(HWND, Attr*))GetProcAddress(GetModuleHandleW(L"user32.dll"), "SetWindowCompositionAttribute");
    if (fn) fn(h, &a);
}

static bool g_ovNoMinAnim;  // the system's restore zoom is off while the overview hands a minimized window back
static void OvMinAnim(bool on) {
    ANIMATIONINFO ai{sizeof(ai), on ? 1 : 0};
    SystemParametersInfoW(SPI_SETANIMATION, sizeof(ai), &ai, 0);  // not saved: only this session, and put back at once
}

static void FinishOverlay() {
    if (!g_ov) return;
    KillTimer(g_ov, 1);
    if (g_timerRaised) { timeEndPeriod(1); g_timerRaised = false; }
    if (g_ovNoMinAnim) { OvMinAnim(true); g_ovNoMinAnim = false; }
    if (g_ovMem) { DeleteDC(g_ovMem); g_ovMem = nullptr; }
    if (g_ovMemBmp) { DeleteObject(g_ovMemBmp); g_ovMemBmp = nullptr; }
    for (auto& t : g_tiles) if (t.thumb) DwmUnregisterThumbnail(t.thumb);
    g_tiles.clear();
    HWND focus = g_ovFocus;
    DestroyWindow(g_ov);
    g_ov = nullptr;
    g_ovFocus = nullptr;
    g_ovClosing = false;
    if (g_ovFont) { DeleteObject(g_ovFont); g_ovFont = nullptr; }
    if (g_ovBold) { DeleteObject(g_ovBold); g_ovBold = nullptr; }
    if (focus && IsWindow(focus) && GetForegroundWindow() != focus) FocusSoon(focus);
}

// What the eye sees of a window. GetWindowRect also counts the invisible resize border (about 9 px a side at 125%), but a DWM
// thumbnail shows only the visible part: aiming the tile at the full rectangle stretches and shifts it by that border, so the
// tile landed a few pixels off the real window and the picture jumped when the overview closed.
static RECT VisibleRect(HWND w) {
    RECT r{};
    if (SUCCEEDED(DwmGetWindowAttribute(w, DWMWA_EXTENDED_FRAME_BOUNDS, &r, sizeof(r))) && r.right > r.left && r.bottom > r.top) return r;
    GetWindowRect(w, &r);
    return r;
}

// Where a minimized window will appear when restored, in screen pixels and without the invisible resize border:
// the work area if it comes back maximized, else its normal rectangle (kept in work-area coordinates)
static RECT RestoredRect(HWND w) {
    WINDOWPLACEMENT wp{sizeof(wp)};
    GetWindowPlacement(w, &wp);
    RECT r = wp.rcNormalPosition;
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(MonitorFromRect(&r, MONITOR_DEFAULTTONEAREST), &mi);
    if (wp.flags & WPF_RESTORETOMAXIMIZED) return mi.rcWork;
    if (!(GetWindowLongPtrW(w, GWL_EXSTYLE) & WS_EX_TOOLWINDOW)) OffsetRect(&r, mi.rcWork.left - mi.rcMonitor.left, mi.rcWork.top - mi.rcMonitor.top);
    if (GetWindowLongPtrW(w, GWL_STYLE) & WS_THICKFRAME) {
        const UINT dpi = GetDpiForWindow(w);
        const int b = GetSystemMetricsForDpi(SM_CXSIZEFRAME, dpi) + GetSystemMetricsForDpi(SM_CXPADDEDBORDER, dpi);
        r.left += b; r.right -= b; r.bottom -= b;
    }
    return r;
}

// focus = the window to zoom back to, or null to just close
static void CloseActivities(HWND focus) {
    Sound(SND_CLOSE);
    if (!g_ov || g_ovClosing) return;
    g_ovClosing = true;
    g_ovFocus = focus;
    if (!focus) g_focusWant = nullptr;
    g_ovClosedAt = GetTickCount64();
    {
        LARGE_INTEGER qc, qf;
        QueryPerformanceCounter(&qc);
        QueryPerformanceFrequency(&qf);
        g_ovCloseUs = (ULONGLONG)(qc.QuadPart * 1000000.0 / qf.QuadPart);
    }
    // Bring the chosen window forward now, under the overlay, so it is already in front and painted when the tile
    // lands on it: raising it only after the overlay was gone is the bump at the hand-off. A minimized one is restored
    // without the system's zoom (the tile's glide is the animation), so it is in place before the tile lands.
    if (focus && IsWindow(focus)) {
        ANIMATIONINFO ai{sizeof(ai)};
        if (IsIconic(focus) && SystemParametersInfoW(SPI_GETANIMATION, sizeof(ai), &ai, 0) && ai.iMinAnimate) { OvMinAnim(false); g_ovNoMinAnim = true; }
        FocusSoon(focus);
    }
    for (auto& t : g_tiles) {
        bool me = !focus || t.win == focus;
        // Like Mission Control: every window glides back to where it really is, so when the overlay goes the desktop under it
        // already looks the same (fading the others where they stood left only the wallpaper, and the real windows popped in
        // at the end). The chosen one is re-registered on top below; a minimized one that was not chosen fades at its spot.
        t.tx = (float)t.from.left; t.ty = (float)t.from.top;
        t.tw = (float)(t.from.right - t.from.left); t.tH = (float)(t.from.bottom - t.from.top);
        t.tOp = me || !t.iconic ? 1.f : 0.f;
        if (!t.match && !me) t.tOp = 0;  // filtered out: it was not on show, do not bring it back into view
        t.sx = t.x; t.sy = t.y; t.sw = t.w; t.sh = t.h; t.so = t.op;
        if (focus && me && t.thumb) {  // thumbnails stack in registration order: re-register the chosen one so it is on top
            DwmUnregisterThumbnail(t.thumb);
            t.thumb = nullptr;
            if (SUCCEEDED(DwmRegisterThumbnail(g_ov, t.win, &t.thumb))) PushThumb(t);
        }
    }
}

static void OverlayTick() {
    ULONGLONG now = GetTickCount64();
    // The frame time comes from the performance counter: GetTickCount64 moves in ~15 ms steps, which made the springs stutter
    LARGE_INTEGER qc, qf;
    QueryPerformanceCounter(&qc);
    QueryPerformanceFrequency(&qf);
    ULONGLONG us = (ULONGLONG)(qc.QuadPart * 1000000.0 / qf.QuadPart);
    if (!g_ovLast) g_ovLast = us;
    float dt = std::min((us - g_ovLast) / 1e6f, 0.05f);
    g_ovLast = us;
    // Damped springs, integrated in 4 ms steps so a slow frame cannot make them jump: a quick start, a soft landing
    // and a hair of overshoot, like the system's own window animations
    int n = std::max(1, (int)ceilf(dt / 0.004f));
    float h = dt / n;
    auto spring = [&](float& x, float& v, float target, float zeta, float k = 650.f) {  // ~0.3 s to land, close to the system's own window animations
        const float c = 2 * sqrtf(k) * zeta;
        for (int i = 0; i < n; i++) { v += (-k * (x - target) - c * v) * h; x += v * h; }
    };
    if (g_ovClosing) {  // a timed ease-out to the end: every frame is a known step, and it ends exactly on time
        const float p = std::clamp((us - g_ovCloseUs) / 1000.f / kOvCloseMs, 0.f, 1.f), q = 1 - p, e = 1 - q * q * q;
        const float fo = std::min(1.f, e * 1.7f);  // the windows not chosen are gone well before the chosen one lands
        for (auto& t : g_tiles) {
            t.x = t.sx + (t.tx - t.sx) * e; t.y = t.sy + (t.ty - t.sy) * e;
            t.w = t.sw + (t.tw - t.sw) * e; t.h = t.sh + (t.tH - t.sh) * e;
            t.op = t.so + (t.tOp - t.so) * (t.tOp > 0.5f ? e : fo);
            PushThumb(t);
        }
        g_ovBg = 1 - e;
        // the last 30%: the overlay itself fades, so what is under it (desktop icons, windows the overview does not show) comes up softly
        const int la = p < .7f ? 254 : std::max(1, (int)(254 * (1 - (p - .7f) / .3f)));
        SetLayeredWindowAttributes(g_ov, 0, (BYTE)la, LWA_ALPHA);
        InvalidateRect(g_ov, nullptr, FALSE);
        UpdateWindow(g_ov);
        if (p >= 1) { FinishOverlay(); return; }
        g_ovPump = true;
        FrameKick();
        return;
    }
    bool moving = false;
    for (auto& t : g_tiles) {
        const float z = g_ovClosing ? 1.f : 0.9f;  // going back to the window: no overshoot past its real edges
        spring(t.x, t.vx, t.tx, z); spring(t.y, t.vy, t.ty, z);
        spring(t.w, t.vw, t.tw, z); spring(t.h, t.vh, t.tH, z);
        spring(t.op, t.vo, t.tOp, 1.0f, g_ovClosing ? 1100.f : 420.f);  // the unchosen windows leave quickly
        t.op = std::clamp(t.op, 0.f, 1.f);
        bool still = fabsf(t.x - t.tx) < 0.3f && fabsf(t.y - t.ty) < 0.3f && fabsf(t.w - t.tw) < 0.3f &&
                     fabsf(t.h - t.tH) < 0.3f && fabsf(t.op - t.tOp) < 0.004f && fabsf(t.vx) + fabsf(t.vy) < 4.f;
        if (still) {  // settled: snap, and push the final position once
            bool moved = t.x != t.tx || t.y != t.ty || t.w != t.tw || t.h != t.tH || t.op != t.tOp;
            t.x = t.tx; t.y = t.ty; t.w = t.tw; t.h = t.tH; t.op = t.tOp;
            t.vx = t.vy = t.vw = t.vh = t.vo = 0;
            if (moved) PushThumb(t);
        } else {
            moving = true;
            PushThumb(t);
        }
    }
    float bt = g_ovClosing ? 0.f : 1.f;  // backdrop: sharp wallpaper to blurred and back
    bool fading = fabsf(bt - g_ovBg) > (g_ovClosing ? 0.02f : 0.01f);  // the last 1% of the blur is invisible: waiting for it kept the frames running  // closing: the last 2% of the fade is invisible, and the wait after the tile landed was the lag
    g_ovBg = fading ? g_ovBg + (bt - g_ovBg) * (1 - expf(-dt * (g_ovClosing ? 15.f : 12.f))) : bt;  // closing: done with the tile's glide, not half a second after it
    if (moving || fading || g_ovDirty) { g_ovDirty = false; InvalidateRect(g_ov, nullptr, FALSE); UpdateWindow(g_ov); }  // paint now, in the frame the thumbnails moved: painting after DwmFlush put the plates a frame behind them
    if (g_ovClosing && ((!moving && !fading) || now - g_ovClosedAt > 900)) { FinishOverlay(); return; }
    if (moving || fading) {  // one frame per screen refresh, from the frame pump
        g_ovPump = true;
        FrameKick();
    }
}

static POINT g_ovMouse;  // where the pointer last was, in the overview
static void OpenActivities() {
    Sound(SND_OPEN);
    if (g_ov) { CloseActivities(nullptr); return; }
    std::vector<HWND> wins;
    EnumWindows(EnumAllProc, (LPARAM)&wins);
    if (wins.empty()) return;
    g_ov = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_LAYERED, L"WhSidebarOverlay", L"", WS_POPUP, g_mon.left,
                           g_mon.top, g_mon.right - g_mon.left, g_mon.bottom - g_mon.top, nullptr, nullptr,
                           GetModuleHandle(nullptr), nullptr);
    if (!g_ov) return;
    // 254/255 opaque: browsers treat a fully opaque full-screen window as covering them and stop painting (blank tiles, and a
    // stale frame at the hand-off); one step of transparency keeps them rendering and is invisible
    SetLayeredWindowAttributes(g_ov, 0, 254, LWA_ALPHA);
    g_ovFont = CreateFontW(-15, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, g_font);
    g_ovBold = CreateFontW(-20, 0, 0, 0, FW_SEMIBOLD, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, g_font);
    g_query.clear();
    g_ovClosing = false;
    g_ovFocus = nullptr;
    g_ovBg = 0;
    g_ovDirty = true;
    g_ovPump = false;
    if (g_s.ovMode == 0 && !BuildBackgrounds()) Wh_Log(L"Wallpaper blur unavailable, using a flat backdrop");
    if (g_s.ovMode == 1) ApplyAcrylic(g_ov);
    {  // one off-screen buffer for the whole life of the overview, not one per frame
        HDC dc = GetDC(g_ov);
        g_ovMem = CreateCompatibleDC(dc);
        g_ovMemBmp = CreateCompatibleBitmap(dc, g_mon.right - g_mon.left, g_mon.bottom - g_mon.top);
        SelectObject(g_ovMem, g_ovMemBmp);
        ReleaseDC(g_ov, dc);
    }
    timeBeginPeriod(1);  // an exact 10 ms timer instead of the default ~15 ms, for even frames
    g_timerRaised = true;
    HWND fg = GetForegroundWindow();
    g_sel = 0;
    for (HWND w : wins) {
        Tile t;
        t.win = w;
        WCHAR b[256];
        WinText(w, b, ARRAYSIZE(b));
        t.title = b;
        t.exe = Lower(ExeOf(w));
        const bool iconic = IsIconic(w);
        RECT r = iconic ? RestoredRect(w) : VisibleRect(w);  // a minimized window rises from, and goes back to, where it will reappear
        OffsetRect(&r, -g_mon.left, -g_mon.top);
        t.from = r;
        t.x = (float)r.left; t.y = (float)r.top; t.w = (float)(r.right - r.left); t.h = (float)(r.bottom - r.top);
        t.iconic = iconic;
        if (iconic) {  // it is not on screen: start a little smaller and invisible, so it fades up out of its spot
            t.x += t.w * 0.075f; t.y += t.h * 0.075f; t.w *= 0.85f; t.h *= 0.85f;
            t.op = 0;
        }
        if (w == fg) g_sel = (int)g_tiles.size();
        g_tiles.push_back(t);
    }
    // DWM stacks thumbnails in registration order, so register from the bottom window up: the first frame then matches
    // the real desktop (registering top-first put the lowest window in front for one frame, a flash before the glide)
    for (size_t i = g_tiles.size(); i-- > 0;) {
        Tile& t = g_tiles[i];
        if (SUCCEEDED(DwmRegisterThumbnail(g_ov, t.win, &t.thumb))) {
            SIZE sz{};
            if (SUCCEEDED(DwmQueryThumbnailSourceSize(t.thumb, &sz)) && sz.cx > 0 && sz.cy > 0) {
                t.srcW = (float)sz.cx; t.srcH = (float)sz.cy;
            } else {
                t.srcW = std::max(t.w, 1.f); t.srcH = std::max(t.h, 1.f);
            }
        }
    }
    LayoutTiles();
    g_ovLast = 0;  // set from the performance counter on the first tick
    g_ovOpened = GetTickCount64();
    for (auto& t : g_tiles) PushThumb(t);  // in place before the overlay appears, so it never shows an empty backdrop
    GetCursorPos(&g_ovMouse);
    ScreenToClient(g_ov, &g_ovMouse);
    ShowWindow(g_ov, SW_SHOW);
    FocusSoon(g_ov);
    SetTimer(g_ov, 1, 10, nullptr);
    // The overview covers the whole screen, bar and frame included: lift them back above it
    for (auto& s : g_strips)
        if (s.hwnd) SetWindowPos(s.hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
}

static void Refilter() {
    std::wstring q = Lower(g_query);
    for (auto& t : g_tiles)
        t.match = q.empty() || Lower(t.title).find(q) != std::wstring::npos || t.exe.find(q) != std::wstring::npos;
    g_sel = -1;
    for (size_t i = 0; i < g_tiles.size(); i++) if (g_tiles[i].match) { g_sel = (int)i; break; }
    LayoutTiles();
}

static void MoveSel(int delta) {
    std::vector<int> v = VisibleTiles();
    if (v.empty()) return;
    int pos = (int)(std::find(v.begin(), v.end(), g_sel) - v.begin());
    if (pos >= (int)v.size()) pos = 0;
    g_sel = v[std::clamp(pos + delta, 0, (int)v.size() - 1)];
}

// the close button (X) sits on the corner of the selected card, just outside the live thumbnail
static void PickTile(int i);
static POINT XCenter(const Tile& t) { return {(LONG)(t.x + t.w + 12), (LONG)(t.y - 12)}; }
static bool OnClose(POINT p) {
    if (g_sel < 0 || g_sel >= (int)g_tiles.size() || !g_tiles[g_sel].match) return false;
    POINT c = XCenter(g_tiles[g_sel]);
    return (p.x - c.x) * (p.x - c.x) + (p.y - c.y) * (p.y - c.y) <= 12 * 12;
}

static int TileAt(POINT p) {
    for (size_t i = 0; i < g_tiles.size(); i++) {
        const Tile& t = g_tiles[i];
        if (t.match && p.x >= t.x && p.x < t.x + t.w && p.y >= t.y && p.y < t.y + t.h) return (int)i;
    }
    return -1;
}

// The look both full-screen overlays share, all from the theme: a veil over the wallpaper, a plate behind each card,
// an accent ring on the selected one and a pill for its name
static COLORREF MixC(COLORREF a, COLORREF b, float t) {
    t = std::clamp(t, 0.f, 1.f);
    return RGB((int)(GetRValue(a) + (GetRValue(b) - GetRValue(a)) * t), (int)(GetGValue(a) + (GetGValue(b) - GetGValue(a)) * t),
               (int)(GetBValue(a) + (GetBValue(b) - GetBValue(a)) * t));
}
static void UiBox(HDC m, RECT r, COLORREF fill, COLORREF line, int lw, int rad) {
    HBRUSH br = fill == CLR_NONE ? (HBRUSH)GetStockObject(NULL_BRUSH) : CreateSolidBrush(fill);
    HPEN pen = line == CLR_NONE ? (HPEN)GetStockObject(NULL_PEN) : CreatePen(PS_SOLID, lw, line);
    HGDIOBJ ob = SelectObject(m, br), op = SelectObject(m, pen);
    RoundRect(m, r.left, r.top, r.right, r.bottom, rad, rad);
    SelectObject(m, ob); SelectObject(m, op);
    if (fill != CLR_NONE) DeleteObject(br);
    if (line != CLR_NONE) DeleteObject(pen);
}
// A plate that frames a card (the live thumbnail is laid over it by DWM); sel adds the accent ring and a soft halo
static void UiPlate(HDC m, RECT r, bool sel, float op) {
    COLORREF bg = Cr(g_s.bg), tx = Cr(g_s.text), ac = Cr(g_s.accent);
    if (sel) {
        RECT h{r.left - 5, r.top - 5, r.right + 5, r.bottom + 5};
        UiBox(m, h, CLR_NONE, MixC(bg, ac, .35f * op), 1, 26);
        UiBox(m, r, MixC(bg, ac, .2f * op), MixC(bg, ac, op), 2, 20);
    } else UiBox(m, r, MixC(bg, tx, .07f * op), MixC(bg, tx, .16f * op), 1, 20);
}
static void UiPill(HDC m, RECT r, const std::wstring& txt, bool sel) {  // a name on a rounded chip
    COLORREF bg = Cr(g_s.bg), tx = Cr(g_s.text);
    UiBox(m, r, MixC(bg, tx, .1f), MixC(bg, tx, .2f), 1, r.bottom - r.top);
    SetTextColor(m, sel ? tx : MixC(bg, tx, .82f));
    RECT t{r.left + 14, r.top, r.right - 14, r.bottom};
    DrawTextW(m, txt.c_str(), -1, &t, DT_CENTER | DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX | DT_END_ELLIPSIS);
}

static void PaintOverlay(HWND h) {
    PAINTSTRUCT ps;
    HDC dc = BeginPaint(h, &ps);
    RECT rc;
    GetClientRect(h, &rc);
    HDC m = g_ovMem;
    if (!m) { EndPaint(h, &ps); return; }
    if (g_s.ovMode == 0 && g_bgSharp) {
        if (g_ovBg >= 0.995f) BitBlt(m, 0, 0, rc.right, rc.bottom, g_dcBlur, 0, 0, SRCCOPY);
        else {
            BitBlt(m, 0, 0, rc.right, rc.bottom, g_dcSharp, 0, 0, SRCCOPY);
            if (g_ovBg > 0.004f) {
                BLENDFUNCTION bf{AC_SRC_OVER, 0, (BYTE)(g_ovBg * 255), 0};
                AlphaBlend(m, 0, 0, rc.right, rc.bottom, g_dcBlur, 0, 0, rc.right, rc.bottom, bf);
            }
        }
    } else {  // acrylic shows the window manager's blur through black; otherwise a flat colour
        HBRUSH bg = CreateSolidBrush(g_s.ovMode == 1 ? RGB(0, 0, 0) : Cr(g_s.bg));
        FillRect(m, &rc, bg);
        DeleteObject(bg);
    }
    SetBkMode(m, TRANSPARENT);
    HGDIOBJ oldFont = SelectObject(m, g_ovFont);

    if (!g_ovClosing) {  // search box
        RECT sb{rc.right / 2 - 260, 48, rc.right / 2 + 260, 100};
        bool empty = g_query.empty();
        COLORREF bg = Cr(g_s.bg), tx = Cr(g_s.text);
        UiBox(m, sb, MixC(bg, tx, .1f), empty ? MixC(bg, tx, .2f) : Cr(g_s.accent), empty ? 1 : 2, 52);
        SelectObject(m, g_ovBold);
        RECT tr{sb.left + 24, sb.top, sb.right - 24, sb.bottom};
        SetTextColor(m, empty ? MixC(bg, tx, .55f) : tx);
        DrawTextW(m, empty ? L"Type to filter windows" : g_query.c_str(), -1, &tr,
                  DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX | DT_END_ELLIPSIS);
        SelectObject(m, g_ovFont);
    }
    for (size_t i = 0; i < g_tiles.size(); i++) {
        const Tile& t = g_tiles[i];
        if (!t.match || t.op < 0.3f) continue;
        bool sel = (int)i == g_sel && !g_ovClosing;
        UiPlate(m, {(int)t.x - 6, (int)t.y - 6, (int)(t.x + t.w) + 6, (int)(t.y + t.h) + 6}, sel, std::min(t.op, 1.f));
        if (sel) SelectObject(m, g_ovBold);
        COLORREF bgc = Cr(g_s.bg), txc = Cr(g_s.text);
        SetTextColor(m, sel ? txc : MixC(bgc, txc, .82f));
        RECT tr{(int)t.x - 6, (int)(t.y + t.h) + 14, (int)(t.x + t.w) + 6, (int)(t.y + t.h) + 38};
        DrawTextW(m, t.title.c_str(), -1, &tr, DT_CENTER | DT_SINGLELINE | DT_NOPREFIX | DT_END_ELLIPSIS);
        if (sel) SelectObject(m, g_ovFont);
        if (sel && t.op > 0.95f && !t.iconic) {  // the X: close this window
            POINT c = XCenter(t);
            POINT mp; GetCursorPos(&mp); ScreenToClient(h, &mp);
            const bool hot = OnClose(mp);
            COLORREF bgx = Cr(g_s.bg), txx = Cr(g_s.text);
            UiBox(m, {c.x - 12, c.y - 12, c.x + 12, c.y + 12}, hot ? RGB(232, 72, 62) : MixC(bgx, txx, .16f), hot ? RGB(232, 72, 62) : MixC(bgx, txx, .3f), 1, 24);
            HPEN xp = CreatePen(PS_SOLID, 2, hot ? RGB(255, 255, 255) : txx);
            HGDIOBJ oxp = SelectObject(m, xp);
            MoveToEx(m, c.x - 4, c.y - 4, nullptr); LineTo(m, c.x + 5, c.y + 5);
            MoveToEx(m, c.x + 4, c.y - 4, nullptr); LineTo(m, c.x - 5, c.y + 5);
            SelectObject(m, oxp); DeleteObject(xp);
        }
    }
    SelectObject(m, oldFont);
    BitBlt(dc, 0, 0, rc.right, rc.bottom, m, 0, 0, SRCCOPY);
    EndPaint(h, &ps);
}

// choose a card: a browser tab card also selects its tab once the window is in front
static void PickTile(int i) {
    if (g_ovClosing) return;
    HWND w = i >= 0 && i < (int)g_tiles.size() ? g_tiles[i].win : nullptr;
    CloseActivities(w);
}

static LRESULT CALLBACK OverlayProc(HWND h, UINT msg, WPARAM w, LPARAM l) {
    switch (msg) {
        case WM_ERASEBKGND: return 1;
        case WM_PAINT: PaintOverlay(h); return 0;
        case WM_TIMER: {  // wakes it while nothing moves, and steps in when a frame got lost: it must never stay on the screen
            LARGE_INTEGER c, q;
            QueryPerformanceCounter(&c);
            QueryPerformanceFrequency(&q);
            if (w == 1 && (!g_ovPump || c.QuadPart * 1000000.0 / q.QuadPart - g_ovLast > 100000)) OverlayTick();
            return 0;
        }
        case WM_ACTIVATE:
            // Alt+Tab or a click elsewhere closes it, but not while it is still taking focus
            if (LOWORD(w) == WA_INACTIVE && GetTickCount64() - g_ovOpened > 400) CloseActivities(nullptr);
            return 0;
        case WM_KEYDOWN:
            if (g_ovClosing) return 0;
            switch (w) {
                case VK_ESCAPE: CloseActivities(nullptr); break;
                case VK_RETURN: if (g_sel >= 0) PickTile(g_sel); break;
                case VK_LEFT: MoveSel(-1); break;
                case VK_RIGHT: MoveSel(1); break;
                case VK_UP: MoveSel(-g_cols); break;
                case VK_DOWN: MoveSel(g_cols); break;
            }
            g_ovDirty = true;
            return 0;
        case WM_CHAR:
            if (g_ovClosing) return 0;
            if (w == 8) { if (!g_query.empty()) g_query.pop_back(); }
            else if (w >= 32 && w != 127) g_query += (WCHAR)w;
            else return 0;
            Refilter();
            g_ovDirty = true;
            return 0;
        case WM_MOUSEMOVE: {
            // Windows also sends this when a window appears under a resting pointer: that must not change the selection
            const POINT mp{(short)LOWORD(l), (short)HIWORD(l)};
            if (mp.x == g_ovMouse.x && mp.y == g_ovMouse.y) return 0;
            g_ovMouse = mp;
            int i = TileAt(mp);
            if (OnClose({(short)LOWORD(l), (short)HIWORD(l)})) { g_ovDirty = true; return 0; }
            if (i >= 0 && !g_ovClosing && i != g_sel) { g_sel = i; g_ovDirty = true; }
            return 0;
        }
        case WM_LBUTTONUP: {
            if (g_ovClosing) return 0;
            if (OnClose({(short)LOWORD(l), (short)HIWORD(l)})) {  // the X: close that window and let the others fill the space
                const HWND dead = g_tiles[g_sel].win;
                PostMessageW(dead, WM_CLOSE, 0, 0);
                for (auto& t : g_tiles) if (t.win == dead && t.thumb) DwmUnregisterThumbnail(t.thumb);
                std::erase_if(g_tiles, [&](const Tile& t) { return t.win == dead; });
                if (g_tiles.empty()) { CloseActivities(nullptr); return 0; }
                const std::vector<int> v = VisibleTiles();
                const auto nx = std::lower_bound(v.begin(), v.end(), g_sel);
                g_sel = v.empty() ? -1 : nx == v.end() ? v.back() : *nx;
                LayoutTiles();
                g_ovDirty = true;
                return 0;
            }
            int i = TileAt({(short)LOWORD(l), (short)HIWORD(l)});
            PickTile(i);
            return 0;
        }
    }
    return DefWindowProcW(h, msg, w, l);
}

// ---------------------------------------------------------------- Spotlight
struct Entry { std::wstring name, sub, path; int kind = 0; HWND win = nullptr; std::wstring meta; };  // 0 app, 1 window, 2 file, 3 maths, 4 note

static std::vector<Entry> g_appIndex;
static bool g_appIndexed;
static std::wstring g_spotQ;
static std::vector<Entry> g_spotRes;
static int g_spotSel, g_spotTop;  // the selected row and the first row shown
static ULONGLONG g_spotOpened;
static std::map<std::wstring, ID2D1Bitmap*> g_spotBmp;
static const int kSpotW = 640, kSpotRow = 54, kSpotVis = 7, kSpotMax = 10;

static void ScanLnk(const std::wstring& dir) {
    WIN32_FIND_DATAW fd;
    HANDLE h = FindFirstFileW((dir + L"\\*").c_str(), &fd);
    if (h == INVALID_HANDLE_VALUE) return;
    do {
        std::wstring n = fd.cFileName, p = dir + L"\\" + n;
        if (n == L"." || n == L"..") continue;
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) { ScanLnk(p); continue; }
        if (n.size() < 5 || _wcsicmp(n.c_str() + n.size() - 4, L".lnk")) continue;
        std::wstring stem = n.substr(0, n.size() - 4);
        if (Lower(stem).find(L"uninstall") != std::wstring::npos) continue;
        bool dup = std::any_of(g_appIndex.begin(), g_appIndex.end(),
                               [&](const Entry& e) { return _wcsicmp(e.name.c_str(), stem.c_str()) == 0; });
        if (!dup) g_appIndex.push_back({stem, L"Application", p, 0});
    } while (FindNextFileW(h, &fd));
    FindClose(h);
}

static void IndexApps() {
    if (g_appIndexed) return;
    g_appIndexed = true;
    for (const KNOWNFOLDERID* id : {&FOLDERID_CommonPrograms, &FOLDERID_Programs}) {
        PWSTR p = nullptr;
        if (SUCCEEDED(SHGetKnownFolderPath(*id, 0, nullptr, &p))) { ScanLnk(p); CoTaskMemFree(p); }
    }
}

// A small calculator: + - * / % ^ and parentheses
struct Calc {
    const wchar_t* s;
    bool ok = true;
    void ws() { while (*s == L' ') s++; }
    double num() {
        ws();
        if (*s == L'(') { s++; double v = expr(); ws(); if (*s == L')') s++; else ok = false; return v; }
        if (*s == L'-') { s++; return -num(); }
        wchar_t* end;
        double v = wcstod(s, &end);
        if (end == s) ok = false;
        s = end;
        return v;
    }
    double pw() { double b = num(); ws(); if (*s == L'^') { s++; return pow(b, pw()); } return b; }
    double term() {
        double v = pw();
        for (ws(); *s == L'*' || *s == L'/' || *s == L'%'; ws()) {
            wchar_t o = *s++;
            double r = pw();
            if (o == L'*') v *= r;
            else if (r == 0) ok = false;
            else v = o == L'/' ? v / r : fmod(v, r);
        }
        return v;
    }
    double expr() {
        double v = term();
        for (ws(); *s == L'+' || *s == L'-'; ws()) { wchar_t o = *s++; double r = term(); v = o == L'+' ? v + r : v - r; }
        return v;
    }
};

static bool Evaluate(const std::wstring& q, std::wstring& out) {
    std::wstring e = q[0] == L'=' ? q.substr(1) : q;
    bool digit = false, op = q[0] == L'=';
    for (wchar_t c : e) {
        if (iswdigit(c)) digit = true;
        else if (wcschr(L"+-*/%^", c)) op = true;
        else if (!wcschr(L".() ", c)) return false;
    }
    if (!digit || !op) return false;
    Calc c{e.c_str()};
    double v = c.expr();
    c.ws();
    if (!c.ok || *c.s || !std::isfinite(v)) return false;
    WCHAR b[64];
    swprintf_s(b, L"%.10g", v);
    out = b;
    return true;
}

static int Rank(const std::wstring& name, const std::wstring& q) {  // lower is better, -1 no match
    std::wstring n = Lower(name);
    size_t p = n.find(q);
    if (p == std::wstring::npos) return -1;
    return p == 0 ? 0 : n[p - 1] == L' ' ? 1 : 2;
}

// Paths found by the built-in index for the current Spotlight query
static std::vector<std::wstring> g_evPaths;

// The built-in file index: fsindex.exe (an administrator helper started at logon by a scheduled task) answers over a private pipe.
// shortcut: the helper is started with the task the Settings button creates; without it file search finds nothing.
static void IdxEnsure() {
    static ULONGLONG last;
    if (GetTickCount64() - last < 30000) return;
    last = GetTickCount64();
    if (!WaitNamedPipeW(L"\\\\.\\pipe\\FrameShellIndex", 1) && GetLastError() == ERROR_FILE_NOT_FOUND)
        ShellExecuteW(nullptr, L"open", L"schtasks.exe", L"/run /tn FrameShellIndex", nullptr, SW_HIDE);
}

static void IdxQuery(const std::wstring& q, int max) {
    g_evPaths.clear();
    std::wstring req = std::to_wstring(max) + L"\t" + q;
    static WCHAR out[16384];
    DWORD got = 0;
    if (!CallNamedPipeW(L"\\\\.\\pipe\\FrameShellIndex", (void*)req.c_str(), (DWORD)(req.size() * sizeof(WCHAR)), out, sizeof out - 2, &got, 250)) {
        IdxEnsure();
        return;
    }
    out[got / 2] = 0;
    for (WCHAR* a = out; *a;) {
        WCHAR* e = wcschr(a, L'\n');
        if (e) *e = 0;
        if (*a) g_evPaths.push_back(a);
        if (!e) break;
        a = e + 1;
    }
}

static bool SearchHidden(const std::wstring& path) {
    std::wstring lp = path;
    for (auto& c : lp) c = towlower(c);
    for (auto& e : g_s.hide) {
        if (e.find_first_of(L"\\:") != std::wstring::npos) {  // a path: that item or anything inside it
            if (lp == e || (lp.size() > e.size() && lp.starts_with(e) && lp[e.size()] == L'\\')) return true;
        } else if (lp.find(L"\\" + e + L"\\") != std::wstring::npos || lp.ends_with(L"\\" + e)) return true;  // a name anywhere in the path
    }
    return false;
}

// Folders full of files nobody searches for: Windows itself, Store app packages, program data, the recycle bin
static bool SystemNoise(const std::wstring& path) {
    std::wstring lp = path;
    for (auto& c : lp) c = towlower(c);
    if (lp.size() > 3 && lp[1] == L':') {
        std::wstring r = lp.substr(2);
        for (PCWSTR p : {L"\\windows\\", L"\\programdata\\", L"\\$recycle.bin\\", L"\\system volume information\\"})
            if (r.starts_with(p)) return true;
    }
    return lp.find(L"\\windowsapps\\") != std::wstring::npos || lp.find(L"\\winsxs\\") != std::wstring::npos;
}

// "12.3 MB  \x00B7  3 Dec 2026" for the right end of a file row
static std::wstring FileMeta(const std::wstring& path) {
    WIN32_FILE_ATTRIBUTE_DATA d;
    if (!GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &d)) return L"";
    FILETIME lf;
    SYSTEMTIME st;
    FileTimeToLocalFileTime(&d.ftLastWriteTime, &lf);
    FileTimeToSystemTime(&lf, &st);
    static const PCWSTR mon[] = {L"Jan", L"Feb", L"Mar", L"Apr", L"May", L"Jun", L"Jul", L"Aug", L"Sep", L"Oct", L"Nov", L"Dec"};
    WCHAR b[64], sz[32] = L"Folder";
    if (!(d.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
        double n = (double)(((ULONGLONG)d.nFileSizeHigh << 32) | d.nFileSizeLow);
        if (n < 1024) swprintf_s(sz, L"%d B", (int)n);
        else if (n < 1048576) swprintf_s(sz, L"%.0f KB", n / 1024);
        else if (n < 1073741824.0) swprintf_s(sz, L"%.1f MB", n / 1048576);
        else swprintf_s(sz, L"%.1f GB", n / 1073741824.0);
    }
    swprintf_s(b, L"%s  \x00B7  %d %s %d", sz, st.wDay, mon[(st.wMonth + 11) % 12], st.wYear);
    return b;
}

static void SpotSearch() {
    g_spotRes.clear();
    g_spotSel = g_spotTop = 0;
    if (g_spotQ.empty()) return;
    if (_wcsnicmp(g_spotQ.c_str(), L"note ", 5) == 0) {  // "note buy toner": one row that saves it to the quick notes
        std::wstring t = g_spotQ.substr(5);
        t.erase(0, t.find_first_not_of(L" "));
        if (!t.empty()) g_spotRes.push_back({t, L"Add to quick notes", t, 4});
        return;
    }
    std::wstring calc;
    if (Evaluate(g_spotQ, calc)) g_spotRes.push_back({L"= " + calc, L"Press Enter to copy", calc, 3});
    std::wstring q = Lower(g_spotQ);
    struct Scored { int rank; Entry e; };
    std::vector<Scored> all;
    for (auto& e : g_appIndex) if (int r = Rank(e.name, q); r >= 0) all.push_back({r, e});
    std::vector<HWND> wins;
    EnumWindows(EnumAllProc, (LPARAM)&wins);
    for (HWND w : wins) {
        WCHAR b[256];
        WinText(w, b, ARRAYSIZE(b));
        if (int r = Rank(b, q); r >= 0) all.push_back({r + 1, {b, L"Switch to window", L"", 1, w}});
    }
    for (auto& f : g_files) {
        std::wstring name = PathFindFileNameW(f.c_str());
        if (int r = Rank(name, q); r >= 0) all.push_back({r + 1, {name, f, f, 2}});
    }
    if (g_s.spotFiles && q.size() >= 2) {
        int want = g_s.hide.empty() && !g_s.spotQuiet ? kSpotMax : 40;  // ask for more when some results will be dropped
        IdxQuery(g_spotQ, want);
        if (!g_s.hide.empty()) g_evPaths.erase(std::remove_if(g_evPaths.begin(), g_evPaths.end(), SearchHidden), g_evPaths.end());
        if (g_s.spotQuiet) g_evPaths.erase(std::remove_if(g_evPaths.begin(), g_evPaths.end(), SystemNoise), g_evPaths.end());
        if (g_evPaths.size() > kSpotMax) g_evPaths.resize(kSpotMax);
        for (auto& f : g_evPaths) all.push_back({9, {PathFindFileNameW(f.c_str()), f, f, 2}});
    }
    std::stable_sort(all.begin(), all.end(), [](const Scored& a, const Scored& b) {
        return a.rank != b.rank ? a.rank < b.rank : a.e.name.size() < b.e.name.size();
    });
    for (auto& s : all) if (g_spotRes.size() < kSpotMax) g_spotRes.push_back(s.e);
    for (auto& e : g_spotRes) if (e.kind == 2) e.meta = FileMeta(e.path);
}

static void SpotClamp() {  // keep the selected row inside the visible part of the list
    if (g_spotSel < g_spotTop) g_spotTop = g_spotSel;
    if (g_spotSel >= g_spotTop + kSpotVis) g_spotTop = g_spotSel - kSpotVis + 1;
}

static void ClearSpotIcons() {
    for (auto& [k, b] : g_spotBmp) b->Release();
    g_spotBmp.clear();
}

static std::vector<int> SpotTabs() {
    std::vector<int> v{0};
    if (g_s.showShelf) v.push_back(1);
    if (g_s.showDownloads) v.push_back(2);
    return v;
}

static void DrawSpot(float anim) {
    if (!g_spot.hwnd) return;
    int total = (int)g_spotRes.size();
    int rows = std::min(total, kSpotVis);
    const int top = g_spotHub && g_spotQ.empty() ? 110 : 66;  // the tabs show until you type
    int H = top + (rows ? rows * kSpotRow + 10 : 0);
    if (H != g_spot.rc.bottom - g_spot.rc.top) {
        ClearSpotIcons();
        FreeBuffers(g_spot);
        g_spot.rc.bottom = g_spot.rc.top + H;
        SetWindowPos(g_spot.hwnd, HWND_TOPMOST, g_spot.rc.left, g_spot.rc.top, kSpotW, H, SWP_NOACTIVATE);
        CreateBuffers(g_spot);
    }
    ID2D1DCRenderTarget* rt = g_spot.rt;
    RECT rc{0, 0, kSpotW, H};
    rt->BindDC(g_spot.mdc, &rc);
    rt->BeginDraw();
    rt->Clear(D2D1::ColorF(0, 0));
    ID2D1SolidColorBrush *bg = nullptr, *tx = nullptr, *dim = nullptr, *ac = nullptr, *edge = nullptr, *sel = nullptr;
    rt->CreateSolidColorBrush(Alpha(g_s.bg, 0.97f), &bg);
    rt->CreateSolidColorBrush(g_s.text, &tx);
    rt->CreateSolidColorBrush(Alpha(g_s.text, 0.72f), &dim);
    rt->CreateSolidColorBrush(g_s.accent, &ac);
    rt->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 0.12f), &edge);
    rt->CreateSolidColorBrush(Alpha(g_s.accent, 0.28f), &sel);
    D2D1_ROUNDED_RECT card = D2D1::RoundedRect(D2D1::RectF(0.5f, 0.5f, kSpotW - 0.5f, (float)H - 0.5f), 20, 20);
    ID2D1Brush* glass = GlassBrush(g_spot, rt, 1.f);
    if (glass) {
        if (ID2D1Brush* old = GlassPrev(rt)) rt->FillRoundedRectangle(card, old);
        rt->FillRoundedRectangle(card, glass);
    } else rt->FillRoundedRectangle(card, bg);
    rt->DrawRoundedRectangle(card, edge, 1);
    if (glass) GlassRim(rt, card);

    Text(rt, g_glyphFmt, L"\xE721", D2D1::RectF(14, 0, 54, 66), dim);
    bool empty = g_spotQ.empty();
    Text(rt, g_spotFmt, empty ? L"Search apps, windows, files or type a sum" : g_spotQ.c_str(),
         D2D1::RectF(62, 0, kSpotW - 20, 66), empty ? dim : tx);
    if (!empty && (GetTickCount64() / 500) % 2 == 0) {  // caret
        IDWriteTextLayout* lay = nullptr;
        g_dw->CreateTextLayout(g_spotQ.c_str(), (UINT32)g_spotQ.size(), g_spotFmt, 2000, 60, &lay);
        DWRITE_TEXT_METRICS tm{};
        if (lay) { lay->GetMetrics(&tm); lay->Release(); }
        float cx = std::min(62 + tm.widthIncludingTrailingWhitespace + 2, (float)kSpotW - 24);
        rt->DrawLine(D2D1::Point2F(cx, 21), D2D1::Point2F(cx, 45), ac, 2);
    }
    if (top > 66) {
        int n = 0;
        for (int t : SpotTabs()) {
            const float x = 16.f + 128.f * n++;
            const D2D1_RECT_F r = D2D1::RectF(x, 68, x + 120, 100);
            if (t == g_spotTab) rt->FillRoundedRectangle(D2D1::RoundedRect(r, 10, 10), sel);
            std::wstring name = t == 0 ? L"Search" : t == 1 ? L"Shelf" : L"Downloads";
            if (t == 1 && !g_shelf.empty()) name += L"  " + std::to_wstring(g_shelf.size());
            Text(rt, g_panelFmt, name.c_str(), D2D1::RectF(x + 16, 68, x + 120, 100), t == g_spotTab ? tx : dim);
        }
    }
    if (rows) rt->DrawLine(D2D1::Point2F(16, 66), D2D1::Point2F(kSpotW - 16, 66), edge, 1);
    for (int i = 0; i < rows; i++) {
        const Entry& e = g_spotRes[g_spotTop + i];
        float y = 72 + i * kSpotRow;
        if (g_spotTop + i == g_spotSel)
            rt->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(8, y, kSpotW - 8, y + kSpotRow - 4), 12, 12), sel);
        D2D1_RECT_F ir = D2D1::RectF(20, y + 9, 52, y + 9 + 32);
        if (e.kind == 3 || e.kind == 4) {
            Text(rt, g_glyphFmt, e.kind == 3 ? L"\xE8EF" : L"\xE70B", ir, ac);
        } else {
            App a;
            a.key = e.kind == 1 ? L"hwnd:" + std::to_wstring((UINT_PTR)e.win) : e.path;
            if (e.kind == 1) a.winIcon = WindowIcon(e.win); else a.exe = e.path;
            if (ID2D1Bitmap* b = IconBitmap(rt, a, g_spotBmp)) rt->DrawBitmap(b, ir);
        }
        Text(rt, g_panelFmt, e.name.c_str(), D2D1::RectF(64, y + 2, kSpotW - 24, y + 28), tx);
        // the path goes under the name, shortened in the middle to fit (about 6.5 px a character)
        float room = kSpotW - 64 - 24 - (e.meta.empty() ? 0 : 150);
        WCHAR line[MAX_PATH];
        PathCompactPathExW(line, e.sub.c_str(), (UINT)(room / 6.5f), 0);
        Text(rt, g_spotSubFmt, line, D2D1::RectF(64, y + 26, 64 + room, y + kSpotRow - 6), dim);
        if (!e.meta.empty()) Text(rt, g_panelRightFmt, e.meta.c_str(), D2D1::RectF(kSpotW - 190, y + 26, kSpotW - 24, y + kSpotRow - 6), dim);
        if (g_spotTop + i == g_spotSel) Text(rt, g_panelRightFmt, e.kind == 1 ? L"Switch \x21B5" : e.kind == 3 ? L"Copy \x21B5" : e.kind == 4 ? L"Save \x21B5" : L"Open \x21B5", D2D1::RectF(kSpotW - 190, y + 2, kSpotW - 24, y + 28), ac);
    }
    if (total > rows) {  // a thin scroll bar when more results wait below or above
        float th = rows * kSpotRow, top = 72 + th * g_spotTop / total, len = th * rows / total;
        rt->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(kSpotW - 9, top, kSpotW - 6, top + len), 1.5f, 1.5f), dim);
    }
    Rel(bg); Rel(tx); Rel(dim); Rel(ac); Rel(edge); Rel(sel);
    rt->EndDraw();
    // Opening: fade in while sliding down a few pixels
    POINT pos{g_spot.rc.left, g_spot.rc.top + (int)((1 - anim) * 14)}, src{0, 0};
    SIZE sz{kSpotW, H};
    BLENDFUNCTION bf{AC_SRC_OVER, 0, (BYTE)(255 * anim), AC_SRC_ALPHA};
    UpdateLayeredWindow(g_spot.hwnd, nullptr, &pos, &sz, g_spot.mdc, &src, 0, &bf, ULW_ALPHA);
}

static void HideSpot() {
    if (!g_spot.hwnd) return;
    if (g_shelfWnd) DestroyWindow(g_shelfWnd);
    KillTimer(g_spot.hwnd, 3);
    ClearSpotIcons();
    FreeBuffers(g_spot);
    DestroyWindow(g_spot.hwnd);
    g_spot.hwnd = nullptr;
}

// Shows the list that goes with the tab; none while you are typing.
static void SpotList() {
    if (g_spotHub && g_spotQ.empty() && g_spotTab) ShelfShow(g_spotTab == 2);
    else if (g_shelfWnd) { SetForegroundWindow(g_spot.hwnd); DestroyWindow(g_shelfWnd); }
}

static void OpenSpot(bool hub) {
    if (!hub && g_s.spotEverything && !g_spot.hwnd) { SendWinKey('S'); return; }  // the Start-menu search mod answers Win+S
    if (g_spot.hwnd) { HideSpot(); return; }
    g_spotHub = hub;
    g_spotTab = 0;
    IndexApps();
    g_spotQ.clear();
    g_spotRes.clear();
    g_spot.edge = 5;
    int x = (g_mon.left + g_mon.right - kSpotW) / 2, y = g_mon.top + (g_mon.bottom - g_mon.top) / 5;
    g_spot.rc = {x, y, x + kSpotW, y + 66};
    g_spot.hwnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST, L"WhSidebarFrame", L"", WS_POPUP,
                                  x, y, kSpotW, 66, nullptr, nullptr, GetModuleHandle(nullptr), &g_spot);
    CreateBuffers(g_spot);
    g_spotOpened = GetTickCount64();
    DrawSpot(0);
    ShowWindow(g_spot.hwnd, SW_SHOW);
    FocusSoon(g_spot.hwnd);
    SetTimer(g_spot.hwnd, 3, 15, nullptr);
}

static void NoteAppend(const std::wstring& line);
static void SpotRun(bool reveal = false) {
    if (g_spotRes.empty()) return;
    Entry e = g_spotRes[g_spotSel];
    HideSpot();
    if (e.kind == 1) { FocusSoon(e.win); return; }
    if (e.kind == 4) { NoteAppend(e.path); return; }
    if (e.kind == 3) {
        if (OpenClipboard(nullptr)) {
            EmptyClipboard();
            size_t bytes = (e.path.size() + 1) * sizeof(WCHAR);
            if (HGLOBAL g = GlobalAlloc(GMEM_MOVEABLE, bytes)) {
                memcpy(GlobalLock(g), e.path.c_str(), bytes);
                GlobalUnlock(g);
                if (!SetClipboardData(CF_UNICODETEXT, g)) GlobalFree(g);
            }
            CloseClipboard();
        }
        return;
    }
    if (reveal) ShellExecuteW(nullptr, L"open", L"explorer.exe", (L"/select,\"" + e.path + L"\"").c_str(), nullptr, SW_SHOWNORMAL);
    else ShellExecuteW(nullptr, L"open", e.path.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
}

// Key and timer messages of the Spotlight window
static LRESULT SpotMessage(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_TIMER: {
            float t = std::min((GetTickCount64() - g_spotOpened) / 160.f, 1.f);
            DrawSpot(1 - (1 - t) * (1 - t) * (1 - t));  // ease out
            return 0;
        }
        case WM_ACTIVATE:
            if (LOWORD(w) == WA_INACTIVE && GetTickCount64() - g_spotOpened > 400 && !(g_shelfWnd && (HWND)l == g_shelfWnd) && !g_shelfDragging) HideSpot();
            return 0;
        case WM_KEYDOWN:
            if (w == VK_ESCAPE) HideSpot();
            else if (w == VK_TAB && g_spotHub && g_spotQ.empty()) {
                const std::vector<int> t = SpotTabs();
                g_spotTab = t[(std::find(t.begin(), t.end(), g_spotTab) - t.begin() + 1) % t.size()];
                DrawSpot();
                SpotList();
            }
            else if (w == VK_DOWN && !g_spotRes.empty()) { g_spotSel = (g_spotSel + 1) % (int)g_spotRes.size(); SpotClamp(); DrawSpot(); }
            else if (w == VK_UP && !g_spotRes.empty()) { g_spotSel = (g_spotSel + (int)g_spotRes.size() - 1) % (int)g_spotRes.size(); SpotClamp(); DrawSpot(); }
            return 0;
        case WM_MOUSEWHEEL:
            if (!g_spotRes.empty()) {
                g_spotSel = std::clamp(g_spotSel + ((short)HIWORD(w) > 0 ? -1 : 1), 0, (int)g_spotRes.size() - 1);
                SpotClamp();
                DrawSpot();
            }
            return 0;
        case WM_CHAR:
            if (w == 13) { SpotRun(); return 0; }
            if (w == 10) { SpotRun(true); return 0; }  // Ctrl+Enter
            if (w == 8) { if (!g_spotQ.empty()) g_spotQ.pop_back(); }
            else if (w >= 32 && w != 127) g_spotQ += (WCHAR)w;
            else return 0;
            SpotSearch();
            DrawSpot();
            SpotList();
            return 0;
        case WM_LBUTTONDOWN: {
            if (g_spotHub && g_spotQ.empty() && (short)HIWORD(l) >= 66 && (short)HIWORD(l) < 110) {  // a tab
                const std::vector<int> t = SpotTabs();
                const int n = ((short)LOWORD(l) - 16) / 128;
                if ((short)LOWORD(l) >= 16 && n < (int)t.size()) { g_spotTab = t[n]; DrawSpot(); SpotList(); }
                return 0;
            }
            int row = ((short)HIWORD(l) - 72) / kSpotRow + g_spotTop;
            if ((short)HIWORD(l) >= 72 && row >= 0 && row < (int)g_spotRes.size()) { g_spotSel = row; SpotRun(); }
            return 0;
        }
    }
    return DefWindowProcW(h, m, w, l);
}

// ---------------------------------------------------------------- previous app
static void PrevApp() {
    std::vector<HWND> wins;
    EnumWindows(EnumAllProc, (LPARAM)&wins);
    DWORD cur = 0;
    GetWindowThreadProcessId(GetForegroundWindow(), &cur);
    for (HWND w : wins) {  // top of the z-order first: the most recently used other app
        DWORD pid = 0;
        GetWindowThreadProcessId(w, &pid);
        if (pid != cur) { FocusSoon(w); return; }
    }
}

static void RegisterBar(Strip& st, UINT edge, int thick) {
    APPBARDATA ab{sizeof(ab)};
    ab.hWnd = st.hwnd;
    ab.uCallbackMessage = WM_USER + 1;
    SHAppBarMessage(ABM_NEW, &ab);
    ab.uEdge = edge;
    ab.rc = st.mon ? *st.mon : g_mon;
    auto fit = [&] {
        switch (edge) {
            case ABE_LEFT: ab.rc.right = ab.rc.left + thick; break;
            case ABE_TOP: ab.rc.bottom = ab.rc.top + thick; break;
            case ABE_RIGHT: ab.rc.left = ab.rc.right - thick; break;
            case ABE_BOTTOM: ab.rc.top = ab.rc.bottom - thick; break;
        }
    };
    fit();
    SHAppBarMessage(ABM_SETPOS, &ab);
}

static void UnregisterBar(Strip& st) {
    APPBARDATA ab{sizeof(ab)};
    ab.hWnd = st.hwnd;
    SHAppBarMessage(ABM_REMOVE, &ab);
}

static void LayoutStrips(Strip* st, const RECT& m) {
    int B = g_s.barWidth, F = std::max(1, g_s.frameWidth), R = g_s.cornerRadius;
    int th[4] = {F, F, F, F};
    th[g_s.barSide] = B;
    // The left and right windows reach R pixels past their edge to carry the rounded corners; the top and bottom are plain
    auto rect = [&](int s) -> RECT {
        switch (s) {
            case 0: return {m.left, m.top, m.left + th[0] + R, m.bottom};
            case 1: return {m.left, m.top, m.right, m.top + th[1]};
            case 2: return {m.right - th[2] - R, m.top, m.right, m.bottom};
            default: return {m.left, m.bottom - th[3], m.right, m.bottom};
        }
    };
    int order[4] = {g_s.barSide}, n = 1;  // strip 0 is always the bar
    for (int s = 0; s < 4; s++) if (s != g_s.barSide) order[n++] = s;
    for (int i = 0; i < 4; i++) {
        st[i].side = order[i];
        st[i].rc = rect(order[i]);
    }
}
static std::vector<std::pair<HMONITOR, RECT>> OtherScreens() {
    std::vector<std::pair<HMONITOR, RECT>> v;
    EnumDisplayMonitors(nullptr, nullptr, [](HMONITOR h, HDC, LPRECT, LPARAM p) CALLBACK -> BOOL {
        MONITORINFO mi{sizeof(mi)};
        if (GetMonitorInfoW(h, &mi) && !(mi.dwFlags & MONITORINFOF_PRIMARY)) ((std::vector<std::pair<HMONITOR, RECT>>*)p)->push_back({h, mi.rcMonitor});
        return TRUE;
    }, (LPARAM)&v);
    return v;
}
static void Layout() {
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY), &mi);
    g_mon = mi.rcMonitor;
    LayoutStrips(g_strips, g_mon);
    if (!g_s.otherScreens) return;
    for (auto& [h, rc] : OtherScreens()) {
        g_more.push_back(std::make_unique<Screen2>());
        Screen2& m = *g_more.back();
        m.mon = h;
        m.rc = rc;
        LayoutStrips(m.s, m.rc);
        for (auto& st : m.s) st.mon = &m.rc;
    }
}

static void ShowAll(bool show) {
    if (show == g_shown) return;
    g_shown = show;
    if (!show) HidePanel();
    for (auto& s : g_strips) ShowWindow(s.hwnd, show && StripOn(s) ? SW_SHOWNOACTIVATE : SW_HIDE);
    if (show) Redraw();
}
static void ShowMore(int full) {  // full: the other screen Windows reports a full-screen program on, or -1
    for (int i = 0; i < (int)g_more.size(); i++) {
        Screen2& m = *g_more[i];
        const bool show = !m.cover && i != full;
        if (show == m.shown) continue;
        m.shown = show;
        for (auto& s : m.s) ShowWindow(s.hwnd, show && StripOn(s) ? SW_SHOWNOACTIVATE : SW_HIDE);
        if (show) RedrawMore();
    }
}

static void BuildStrips();
static void DestroyStrips(bool keep = false, bool noTaskbar = false);

// ---------------------------------------------------------------- wallpaper engine
// Draws pictures into a window behind the desktop icons (the way Wallpaper Engine does), so a change can play a
// transition: fade, wipe, grow from the pointer or slide. The next picture is made ready ahead of time, and nothing is
// repainted while idle. shortcut: primary monitor only; the Windows wallpaper stays underneath and shows if the window
// cannot attach to the desktop.
static HWND g_wHwnd;
// The whole transition is handed to Windows' compositor: both pictures sit on the graphics card and the movement is a curve it
// follows at every screen refresh, so nothing the bar does can make it stutter. Bar thread only.
static ID3D11Device* g_wD3d;
static ID3D11DeviceContext* g_wCtx;
static IDCompositionDevice* g_wDc;
static IDCompositionTarget* g_wTgt;
static IDCompositionVisual* g_wRoot;
static int g_wW, g_wH;
static IDCompositionSurface *g_wCur, *g_wNext, *g_wPre;  // on screen, arriving, ready for the next change
static std::vector<std::wstring> g_wFiles;
static int g_wIdx = -1, g_wStyle;
static ULONGLONG g_wT0, g_wLast;
static std::wstring g_wScanned;
static POINT g_wOrigin;  // where a "grow" starts, in window pixels
static const UINT_PTR kWallTimer = 1;
// The other screens play the same change in a window of their own, with the picture cut to their size. One graphics device serves all.
struct WallScr {
    HWND hwnd = nullptr;
    RECT rc{};
    int w = 0, h = 0;
    IDCompositionTarget* tgt = nullptr;
    IDCompositionVisual* root = nullptr;
    IDCompositionSurface *cur = nullptr, *next = nullptr, *pre = nullptr;
    POINT org{};
};
static std::vector<WallScr> g_wMore;
struct WallOn {  // while it lives, the wallpaper functions work on that screen
    WallScr& s;
    WallOn(WallScr& x) : s(x) { Swap(); }
    ~WallOn() { Swap(); }
    void Swap() {
        std::swap(s.hwnd, g_wHwnd); std::swap(s.w, g_wW); std::swap(s.h, g_wH); std::swap(s.tgt, g_wTgt); std::swap(s.root, g_wRoot);
        std::swap(s.cur, g_wCur); std::swap(s.next, g_wNext); std::swap(s.pre, g_wPre); std::swap(s.org, g_wOrigin);
    }
};
static std::vector<SIZE> WallSizes() {
    std::vector<SIZE> v;
    for (auto& s : g_wMore) v.push_back({s.w, s.h});
    return v;
}

// ---- colours from the wallpaper: a 48x27 thumbnail gives a dark background in its hue, its most vivid colour as the accent, and a soft white text
static D2D1_COLOR_F HsvColor(float h, float s, float v) {
    h = fmodf(h, 360.f);
    if (h < 0) h += 360;
    float c = v * s, x = c * (1 - fabsf(fmodf(h / 60, 2) - 1)), m = v - c, r = c, g = 0, b = x;
    switch ((int)(h / 60)) {
        case 0: r = c; g = x; b = 0; break;
        case 1: r = x; g = c; b = 0; break;
        case 2: r = 0; g = c; b = x; break;
        case 3: r = 0; g = x; b = c; break;
        case 4: r = x; g = 0; b = c; break;
    }
    return D2D1::ColorF(r + m, g + m, b + m, 1);
}

static const UINT kThW = 96, kThH = 54;
static std::vector<DWORD> ThumbOf(IWICImagingFactory* wic, const std::wstring& path) {  // the whole picture squeezed to 96x54, enough to read its colours; empty when unreadable
    std::vector<DWORD> px(kThW * kThH);
    IWICBitmapDecoder* dec = nullptr;
    IWICBitmapFrameDecode* fr = nullptr;
    IWICBitmapScaler* sc = nullptr;
    IWICFormatConverter* cv = nullptr;
    bool ok = wic && SUCCEEDED(wic->CreateDecoderFromFilename(path.c_str(), nullptr, GENERIC_READ, WICDecodeMetadataCacheOnDemand, &dec)) &&
              SUCCEEDED(dec->GetFrame(0, &fr)) && SUCCEEDED(wic->CreateBitmapScaler(&sc)) &&
              SUCCEEDED(sc->Initialize(fr, kThW, kThH, WICBitmapInterpolationModeFant)) && SUCCEEDED(wic->CreateFormatConverter(&cv)) &&
              SUCCEEDED(cv->Initialize(sc, GUID_WICPixelFormat32bppBGR, WICBitmapDitherTypeNone, nullptr, 0, WICBitmapPaletteTypeCustom)) &&
              SUCCEEDED(cv->CopyPixels(nullptr, kThW * 4, kThW * kThH * 4, (BYTE*)px.data()));
    Rel(cv); Rel(sc); Rel(fr); Rel(dec);
    if (!ok) px.clear();
    return px;
}
static std::wstring g_thPath;  // the wallpaper's thumbnail as the engine made it, so the widget need not open the file again
static std::vector<DWORD> g_thPx;

static bool PaletteOf(const std::vector<DWORD>& px, D2D1_COLOR_F out[3]) {
    if (px.empty()) return false;
    float ar = 0, ag = 0, ab = 0, vx = 0, vy = 0, vw = 0, vs = 0;
    for (DWORD p : px) {
        float r = (p >> 16 & 255) / 255.f, g = (p >> 8 & 255) / 255.f, b = (p & 255) / 255.f;
        ar += r; ag += g; ab += b;
        float mx = std::max({r, g, b}), mn = std::min({r, g, b}), d = mx - mn;
        if (d < 0.05f || mx < 0.2f) continue;
        float s = d / mx, h = mx == r ? fmodf((g - b) / d, 6.f) : mx == g ? (b - r) / d + 2 : (r - g) / d + 4;
        float w = s * s * mx;  // vivid and bright counts most
        vx += w * cosf(h * 1.0471976f); vy += w * sinf(h * 1.0471976f); vw += w; vs += w * s;
    }
    const float n = (float)px.size();
    ar /= n; ag /= n; ab /= n;
    float mx = std::max({ar, ag, ab}), mn = std::min({ar, ag, ab}), d = mx - mn;
    float aH = d < 0.02f ? 220.f : (mx == ar ? fmodf((ag - ab) / d, 6.f) : mx == ag ? (ab - ar) / d + 2 : (ar - ag) / d + 4) * 60.f;
    float vH = vw > 0.01f ? atan2f(vy, vx) * 57.29578f : aH, vS = vw > 0.01f ? vs / vw : 0.5f;
    out[0] = HsvColor(aH, std::clamp(d / std::max(mx, 0.01f), 0.15f, 0.45f), 0.11f);
    out[1] = HsvColor(vH, std::clamp(vS, 0.45f, 0.85f), 0.92f);
    out[2] = Vivid(HsvColor(aH, 0.08f, 0.93f), out[0]);
    return true;
}

// ---------------------------------------------------------------- normal folder icons back
// Versions up to 2.1.3 could colour Explorer's folders. Where that is still on, Windows points at two icon files of ours: take that out
// once (it lives in HKLM, so it asks for admin) and delete the files. Nothing to do on any other PC.
static std::wstring FolderDir() {
    WCHAR d[MAX_PATH];
    ExpandEnvironmentStringsW(L"%APPDATA%\\FrameShell", d, MAX_PATH);
    CreateDirectoryW(d, nullptr);
    return d;
}
static bool FolderApplied() {  // does Windows point at our folder icon?
    WCHAR v[MAX_PATH] = L"";
    DWORD n = sizeof(v);
    return RegGetValueW(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Shell Icons", L"3",
                        RRF_RT_REG_SZ | RRF_SUBKEY_WOW6464KEY, nullptr, v, &n) == ERROR_SUCCESS && wcsstr(v, L"\\FrameShell\\folder.ico");
}
static bool FolderRegistry() {  // the one step that needs admin
    const std::wstring key = L"\"HKLM\\SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Shell Icons\"";
    const std::wstring a = L"/c \"reg delete " + key + L" /v 3 /f /reg:64 && reg delete " + key + L" /v 4 /f /reg:64\"";
    SHELLEXECUTEINFOW ex{sizeof(ex)};
    ex.fMask = SEE_MASK_NOCLOSEPROCESS;
    ex.lpVerb = L"runas";
    ex.lpFile = L"cmd.exe";
    ex.lpParameters = a.c_str();
    ex.nShow = SW_HIDE;
    if (!ShellExecuteExW(&ex) || !ex.hProcess) return false;  // the admin prompt was turned down
    WaitForSingleObject(ex.hProcess, 60000);
    DWORD code = 1;
    GetExitCodeProcess(ex.hProcess, &code);
    CloseHandle(ex.hProcess);
    return code == 0;
}
static void FolderExplorerRestart() {  // Windows keeps icons in a cache: Explorer has to start afresh without it
    DWORD pid = 0;
    if (HWND sh = GetShellWindow()) GetWindowThreadProcessId(sh, &pid);
    if (HANDLE p = pid ? OpenProcess(PROCESS_TERMINATE | SYNCHRONIZE, FALSE, pid) : nullptr) {
        TerminateProcess(p, 1);
        WaitForSingleObject(p, 5000);
        CloseHandle(p);
    }
    WCHAR d[MAX_PATH];
    ExpandEnvironmentStringsW(L"%LOCALAPPDATA%\\Microsoft\\Windows\\Explorer", d, MAX_PATH);
    WIN32_FIND_DATAW fd;
    HANDLE h = FindFirstFileW((std::wstring(d) + L"\\iconcache*.db").c_str(), &fd);
    if (h != INVALID_HANDLE_VALUE) {
        do DeleteFileW((std::wstring(d) + L"\\" + fd.cFileName).c_str()); while (FindNextFileW(h, &fd));
        FindClose(h);
    }
    Sleep(500);
    if (!GetShellWindow()) ShellExecuteW(nullptr, L"open", L"explorer.exe", nullptr, nullptr, SW_SHOWNORMAL);
}

static DWORD WINAPI FolderThread(LPVOID) {
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    const bool on = FolderApplied();
    if (!on || FolderRegistry()) {  // refused: asked again the next time the bar starts
        for (auto f : {L"\\folder.ico", L"\\folderopen.ico", L"\\folder.txt"}) DeleteFileW((FolderDir() + f).c_str());
        if (on) FolderExplorerRestart();
    }
    CoUninitialize();
    return 0;
}
static void FolderTick() {  // from the 500 ms refresh, once per start
    static bool done;
    static int n;
    if (done || n++ % 8) return;
    // restarting Explorer closes its windows: wait until no folder is open and no copy is running
    if (FolderApplied() && (FindWindowW(L"CabinetWClass", nullptr) || FindWindowW(L"OperationStatusWindow", nullptr))) return;
    done = true;
    if (HANDLE t = CreateThread(nullptr, 0, FolderThread, nullptr, 0, nullptr)) CloseHandle(t);
}

// ---------------------------------------------------------------- desktop widget
// A clock, the day and the date drawn on the desktop, behind every window (a layered window kept at the bottom of the stack; the
// transparent pixels let clicks through to the desktop). Its colours come from the wallpaper under it: light text on a dark
// picture, dark on a light one, as a gradient of the picture's own colours, with an outline in whichever of light and dark
// contrasts with the text. Right-click it to move it; the spot is remembered. shortcut: primary monitor only.
static HWND g_wg;
static ID2D1DCRenderTarget* g_wgRt;
static HDC g_wgDc;
static HBITMAP g_wgDib, g_wgOld;
static int g_wgW, g_wgH;
static POINT g_wgPos{-1, -1}, g_wgGrab;
static bool g_wgMove, g_wgSawUp;
static std::wstring g_wgPalKey, g_wgLast;
static float g_wgLum = 0.2f, g_wgHue = 210.f, g_wgSat = 0.6f;
static ULONGLONG g_wgBottomAt;
static UINT g_wgIv;
static RECT g_wgBtn[6];  // prev, play/pause, next (the disc only), pinned apps, battery, volume (surface coordinates; empty when not shown)
static int g_wgPanelWas = -1;
static int g_wgCenter;  // 1: centre it on the screen at the next draw (the first start), 2: the same, and remember it
static int g_wgHot = -1;
static bool g_wgTrack;
static WCHAR g_wgFont[64];
static bool g_wgTop;  // in front of the desktop while "show desktop" is on

static void WidgetKill() {
    if (g_wg) { KillTimer(g_wg, 1); DestroyWindow(g_wg); g_wg = nullptr; }
    Rel(g_wgRt);
    if (g_wgDc) { SelectObject(g_wgDc, g_wgOld); DeleteDC(g_wgDc); g_wgDc = nullptr; }
    if (g_wgDib) { DeleteObject(g_wgDib); g_wgDib = nullptr; }
    g_wgW = g_wgH = 0;
    g_wgIv = 0;
    g_wgTop = false;
    memset(g_wgBtn, 0, sizeof(g_wgBtn));
    g_wgHot = -1;
}

static void WgSavePos() {
    WCHAR b[48];
    swprintf_s(b, L"%ld,%ld", g_wgPos.x, g_wgPos.y);
    Wh_SetStringValue(L"widgetPos", b);
}

static void WgLoadPos() {
    WCHAR b[48] = L"";
    Wh_GetStringValue(L"widgetPos", b, ARRAYSIZE(b));
    long x, y;
    if (swscanf_s(b, L"%ld,%ld", &x, &y) == 2) g_wgPos = {x, y};
    else { g_wgPos = {0, 0}; g_wgCenter = 1; }  // never moved: the middle of the screen
}

// the wallpaper under the widget: its brightness and its most vivid hue (the whole picture's if that spot is plain)
static void WgPalette(const std::wstring& path, float fx0, float fy0, float fx1, float fy1) {
    const UINT W = kThW, H = kThH;
    const std::vector<DWORD> px = path == g_thPath ? g_thPx : ThumbOf(g_wic, path);
    if (px.empty()) return;
    auto scan = [&](UINT x0, UINT y0, UINT x1, UINT y1, float& lum, float& hue, float& sat, float& wsum) {
        float L = 0, n = 0, vx = 0, vy = 0, vw = 0, vs = 0;
        for (UINT y = y0; y < y1; y++)
            for (UINT x = x0; x < x1; x++) {
                DWORD p = px[y * W + x];
                float r = (p >> 16 & 255) / 255.f, g = (p >> 8 & 255) / 255.f, b = (p & 255) / 255.f;
                L += .2126f * r + .7152f * g + .0722f * b; n++;
                float mx = std::max({r, g, b}), mn = std::min({r, g, b}), d = mx - mn;
                if (d < 0.06f || mx < 0.2f) continue;
                float sa = d / mx, h = mx == r ? fmodf((g - b) / d, 6.f) : mx == g ? (b - r) / d + 2 : (r - g) / d + 4;
                float wt = sa * sa * mx;
                vx += wt * cosf(h * 1.0471976f); vy += wt * sinf(h * 1.0471976f); vw += wt; vs += wt * sa;
            }
        lum = n ? L / n : 0.2f;
        wsum = vw;
        if (vw > 0.01f) { hue = atan2f(vy, vx) * 57.29578f; sat = vs / vw; }
    };
    UINT x0 = (UINT)std::clamp(fx0 * W, 0.f, W - 1.f), x1 = (UINT)std::clamp(fx1 * W, x0 + 1.f, (float)W), y0 = (UINT)std::clamp(fy0 * H, 0.f, H - 1.f),
         y1 = (UINT)std::clamp(fy1 * H, y0 + 1.f, (float)H);
    float lum, hue = 210.f, sat = 0.6f, w1, hue2 = 210.f, sat2 = 0.6f, lum2, w2;
    scan(x0, y0, x1, y1, lum, hue, sat, w1);
    scan(0, 0, W, H, lum2, hue2, sat2, w2);
    if (w1 < 0.5f) { hue = hue2; sat = sat2; }
    g_wgLum = lum;
    g_wgHue = hue;
    g_wgSat = sat;
}

static float WgLum(D2D1_COLOR_F c) { return .2126f * c.r + .7152f * c.g + .0722f * c.b; }


static const WCHAR* WgFontName() { return g_wgFont[0] ? g_wgFont : g_font; }
static void WgPickFont() {  // the widget's own font if it is installed, else the bar's
    g_wgFont[0] = 0;
    if (g_s.wgFont.empty() || g_s.wgFont.size() >= 64) return;
    IDWriteFontCollection* fc = nullptr;
    UINT32 idx;
    BOOL ok = FALSE;
    if (g_dw && SUCCEEDED(g_dw->GetSystemFontCollection(&fc, FALSE)) && SUCCEEDED(fc->FindFamilyName(g_s.wgFont.c_str(), &idx, &ok)) && ok)
        wcscpy_s(g_wgFont, g_s.wgFont.c_str());
    Rel(fc);
}

static bool WgBat() { return g_s.wgStat && g_bat.present; }
static bool WgVol() { return g_s.wgStat && g_vol[0] >= 0; }
static bool WgRowOn() { return g_s.wgPins || WgBat() || WgVol(); }

// one round button of the widget's bottom row; with a label it is a pill
static void WgBtn(ID2D1RenderTarget* rt, int i, float cx, float cy, const WCHAR* glyph, const WCHAR* label, D2D1_COLOR_F c1, ID2D1Brush* ink) {
    const float hw = label ? 30.f : 17.f;
    const bool hot = g_wgHot == i;
    g_wgBtn[i] = {(LONG)(cx - hw - 2), (LONG)(cy - 19), (LONG)(cx + hw + 2), (LONG)(cy + 19)};
    ID2D1SolidColorBrush *b = nullptr, *bk = nullptr;
    IDWriteTextFormat *f = nullptr, *ft = nullptr;
    rt->CreateSolidColorBrush(Alpha(c1, hot ? 0.34f : 0.16f), &b);
    // a backing so the button reads on any picture: the bar's colour, or the opposite of the ink when the two are too alike
    const float il = WgLum(c1);
    rt->CreateSolidColorBrush(fabsf(il - WgLum(g_s.bg)) > 0.25f ? Alpha(g_s.bg, 0.72f) : il < 0.5f ? D2D1::ColorF(1.f, 1.f, 1.f, 0.72f) : D2D1::ColorF(0.05f, 0.05f, 0.08f, 0.72f), &bk);
    g_dw->CreateTextFormat(L"Segoe Fluent Icons", nullptr, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 18, L"", &f);
    if (label) g_dw->CreateTextFormat(WgFontName(), g_wgFont[0] ? nullptr : g_fontCol, DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 11, L"", &ft);
    if (b && bk && f && ink) {
        D2D1_ROUNDED_RECT rr{D2D1::RectF(cx - hw, cy - 17, cx + hw, cy + 17), 17, 17};
        rt->FillRoundedRectangle(rr, bk);
        rt->FillRoundedRectangle(rr, b);
        b->SetColor(Alpha(c1, hot ? 0.95f : 0.6f));
        rt->DrawRoundedRectangle(rr, b, 1.5f);
        for (auto t : {f, ft}) if (t) { t->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP); t->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER); t->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER); }
        rt->DrawText(glyph, 1, f, D2D1::RectF(cx - hw, cy - 17, label ? cx - 3 : cx + hw, cy + 17), ink);
        if (ft) rt->DrawText(label, (UINT32)wcslen(label), ft, D2D1::RectF(cx - 4, cy - 17, cx + hw - 3, cy + 17), ink);
    }
    Rel(b); Rel(bk); Rel(f); Rel(ft);
}

// battery, pinned apps, volume: the folder stays in the middle, and the other two close up when it is off
static void WgRow(ID2D1RenderTarget* rt, float cx, float cy, D2D1_COLOR_F c1, ID2D1Brush* ink) {
    const bool bat = WgBat(), vol = WgVol();
    const float bx = g_s.wgPins ? 57.f : vol ? 22.f : 0.f, vx = g_s.wgPins ? 44.f : bat ? 35.f : 0.f;  // 10 px between them
    if (bat) {
        const int n = std::clamp(g_bat.pct, 0, 100) / 10;
        WCHAR gl[2] = {(WCHAR)(!g_bat.charging ? (n < 10 ? 0xE850 + n : 0xE83F) : n < 9 ? 0xE85A + n : n == 9 ? 0xE83E : 0xEA93)}, t[8];
        swprintf_s(t, L"%d%%", g_bat.pct);
        WgBtn(rt, 4, cx - bx, cy, gl, t, c1, ink);
    }
    if (g_s.wgPins) WgBtn(rt, 3, cx, cy, g_wgHot == 3 ? L"\xED25" : L"\xE8B7", nullptr, c1, ink);
    if (vol) {
        const float v = g_vol[0];
        WgBtn(rt, 5, cx + vx, cy, g_mute[0] ? L"\xE74F" : v < 0.01f ? L"\xE992" : v < 0.34f ? L"\xE993" : v < 0.67f ? L"\xE994" : L"\xE995", nullptr, c1, ink);
    }
}

// The music disc: a ring of bars that dance to the sound, round glass with the clock, the weather, the song and three buttons.
static void WgDisc(ID2D1RenderTarget* rt, float ox, float oy, float S, D2D1_COLOR_F c1, D2D1_COLOR_F c2, D2D1_COLOR_F outline, bool vis,
                   const WCHAR* tm, const WCHAR* sec, const WCHAR* day, const WCHAR* date, const std::wstring& wx) {
    const float cx = ox + S / 2, cy = oy + S / 2, DR = 160.f, R0 = DR + 12.f, BL = 44.f;
    ID2D1SolidColorBrush *sb = nullptr, *ob = nullptr;
    rt->CreateSolidColorBrush(c1, &sb);
    rt->CreateSolidColorBrush(outline, &ob);
    if (!sb || !ob) { Rel(sb); Rel(ob); rt->EndDraw(); return; }
    // the ring
    const int N = 72;
    ID2D1StrokeStyle* ss = nullptr;
    g_d2d->CreateStrokeStyle(D2D1::StrokeStyleProperties(D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND), nullptr, 0, &ss);
    for (int i = 0; i < N; i++) {
        float u = (float)i / N, a = u * 6.2831853f - 1.5707963f;
        float t = 1.f - (u < 0.5f ? u * 2 : (1 - u) * 2);  // low notes at the bottom, high at the top, the same on both sides
        float len = 6.f + (vis ? std::min(VisAt(t), 1.f) * BL : 0.f);
        D2D1_POINT_2F p0 = D2D1::Point2F(cx + cosf(a) * R0, cy + sinf(a) * R0), p1 = D2D1::Point2F(cx + cosf(a) * (R0 + len), cy + sinf(a) * (R0 + len));
        sb->SetColor(D2D1::ColorF(c1.r + (c2.r - c1.r) * t, c1.g + (c2.g - c1.g) * t, c1.b + (c2.b - c1.b) * t, 0.95f));
        rt->DrawLine(p0, p1, ob, 5.6f, ss);
        rt->DrawLine(p0, p1, sb, 3.2f, ss);
    }
    Rel(ss);
    // the glass
    D2D1_ELLIPSE disc = D2D1::Ellipse(D2D1::Point2F(cx, cy), DR, DR);
    sb->SetColor(Alpha(g_s.bg, 0.78f));
    rt->FillEllipse(disc, sb);
    // the text, gradient filled
    ID2D1GradientStopCollection* gsc = nullptr;
    ID2D1LinearGradientBrush* fill = nullptr;
    D2D1_GRADIENT_STOP gst[2] = {{0.f, c1}, {1.f, c2}};
    if (SUCCEEDED(rt->CreateGradientStopCollection(gst, 2, &gsc))) {
        rt->CreateLinearGradientBrush(D2D1::LinearGradientBrushProperties(D2D1::Point2F(cx - 110, cy - 90), D2D1::Point2F(cx + 110, cy + 60)), gsc, &fill);
        gsc->Release();
    }
    const bool lightBg = WgLum(g_s.bg) > 0.5f;
    D2D1_COLOR_F ink = lightBg ? D2D1::ColorF(0.08f, 0.09f, 0.12f) : D2D1::ColorF(0.96f, 0.97f, 0.98f);
    ID2D1SolidColorBrush* ib = nullptr;
    rt->CreateSolidColorBrush(Alpha(ink, 0.72f), &ib);
    auto fmt = [&](const WCHAR* face, float size, DWRITE_FONT_WEIGHT wt) {
        IDWriteTextFormat* f = nullptr;
        g_dw->CreateTextFormat(face, face == g_font ? g_fontCol : nullptr, wt, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, size, L"", &f);
        if (f) {
            f->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            f->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            f->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            IDWriteInlineObject* el = nullptr;
            if (SUCCEEDED(g_dw->CreateEllipsisTrimmingSign(f, &el))) {
                DWRITE_TRIMMING tr{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
                f->SetTrimming(&tr, el);
                el->Release();
            }
        }
        return f;
    };
    const WCHAR* fn = WgFontName();
    IDWriteTextFormat *ft = fmt(fn, 60, DWRITE_FONT_WEIGHT_LIGHT), *fs = fmt(fn, 20, DWRITE_FONT_WEIGHT_LIGHT), *fd = fmt(fn, 15, DWRITE_FONT_WEIGHT_SEMI_BOLD),
                      *fti = fmt(fn, 20, DWRITE_FONT_WEIGHT_BOLD), *far_ = fmt(fn, 14, DWRITE_FONT_WEIGHT_NORMAL),
                      *fg = fmt(L"Segoe Fluent Icons", 19, DWRITE_FONT_WEIGHT_NORMAL);
    auto put = [&](const WCHAR* txt, IDWriteTextFormat* f, float x, float y, float w, float h, ID2D1Brush* br, bool ol) {
        if (!f || !br || !txt[0]) return;
        if (ol && g_s.wgOut)
            for (int k = 0; k < 8; k++) {
                float a = k * 0.7854f, dx = cosf(a) * 1.4f, dy = sinf(a) * 1.4f;
                rt->DrawText(txt, (UINT32)wcslen(txt), f, D2D1::RectF(x + dx, y + dy, x + w + dx, y + h + dy), ob);
            }
        rt->DrawText(txt, (UINT32)wcslen(txt), f, D2D1::RectF(x, y, x + w, y + h), br);
    };
    std::wstring title, artist;
    bool has, playing;
    EnterCriticalSection(&g_mCs);
    title = g_mTitle; artist = g_mArtist; has = g_mHas; playing = g_mPlaying;
    float prog = -1.f;  // how far into the song, 0..1 (negative: unknown)
    if (has && g_mDur > 0) prog = (float)std::clamp((g_mPos + (playing ? (GetTickCount64() - g_mPosAt) / 1000.0 : 0.0)) / g_mDur, 0.0, 1.0);
    LeaveCriticalSection(&g_mCs);
    if (prog >= 0) {  // the song's progress runs round the disc's rim, from the top, clockwise
        sb->SetColor(Alpha(ink, 0.16f));
        rt->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), DR - 2, DR - 2), sb, 4.f);  // the track, dim
        if (prog > 0.002f) {
            const float R = DR - 2, a1 = prog * 6.2831853f - 1.5707963f;
            ID2D1PathGeometry* pg = nullptr;
            ID2D1GeometrySink* sk = nullptr;
            if (SUCCEEDED(g_d2d->CreatePathGeometry(&pg)) && SUCCEEDED(pg->Open(&sk))) {
                sk->BeginFigure(D2D1::Point2F(cx, cy - R), D2D1_FIGURE_BEGIN_HOLLOW);
                if (prog > 0.999f) {  // a full circle needs two halves
                    sk->AddArc(D2D1::ArcSegment(D2D1::Point2F(cx, cy + R), D2D1::SizeF(R, R), 0, D2D1_SWEEP_DIRECTION_CLOCKWISE, D2D1_ARC_SIZE_SMALL));
                    sk->AddArc(D2D1::ArcSegment(D2D1::Point2F(cx, cy - R), D2D1::SizeF(R, R), 0, D2D1_SWEEP_DIRECTION_CLOCKWISE, D2D1_ARC_SIZE_SMALL));
                } else
                    sk->AddArc(D2D1::ArcSegment(D2D1::Point2F(cx + cosf(a1) * R, cy + sinf(a1) * R), D2D1::SizeF(R, R), 0, D2D1_SWEEP_DIRECTION_CLOCKWISE,
                                                prog > 0.5f ? D2D1_ARC_SIZE_LARGE : D2D1_ARC_SIZE_SMALL));
                sk->EndFigure(D2D1_FIGURE_END_OPEN);
                sk->Close();
                ID2D1StrokeStyle* cap = nullptr;
                g_d2d->CreateStrokeStyle(D2D1::StrokeStyleProperties(D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND), nullptr, 0, &cap);
                sb->SetColor(c2);
                rt->DrawGeometry(pg, sb, 4.f, cap);
                Rel(cap);
            }
            Rel(sk); Rel(pg);
        }
    } else {  // no length known: a plain rim
        sb->SetColor(Alpha(c1, 0.9f));
        rt->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), DR - 2, DR - 2), sb, 4.f);
    }
    if (!has || title.empty()) { title = L"Nothing playing"; artist.clear(); }
    WCHAR dd[96];
    swprintf_s(dd, L"%s  \x2022  %s", day, date);
    const bool song = g_s.wgSong;
    const float hT = 70, hD = 22, hW = 20, hGap = 10, hTi = song ? 28 : 0, hAr = song ? 22 : 0, hBt = 48;
    const bool wxOn = !wx.empty();
    float total = hT + hD + (wxOn ? hW : 0) + hGap + hTi + hAr + 8 + hBt + (WgRowOn() ? 36.f : 0);
    float y = cy - total / 2 + 4;
    const float tw = 250, x0 = cx - tw / 2;
    // the clock: the digits, with the seconds small beside them, the pair centred
    auto meas = [&](const WCHAR* txt, IDWriteTextFormat* f) {
        float w = 0;
        IDWriteTextLayout* tl = nullptr;
        if (f && txt[0] && SUCCEEDED(g_dw->CreateTextLayout(txt, (UINT32)wcslen(txt), f, 1000, 200, &tl))) {
            DWRITE_TEXT_METRICS m{};
            tl->GetMetrics(&m);
            w = m.widthIncludingTrailingWhitespace;
            tl->Release();
        }
        return w;
    };
    float wT = meas(tm, ft), wS = sec[0] ? meas(sec, fs) + 4 : 0;
    if (ft) ft->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
    if (fs) fs->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
    float xs = cx - (wT + wS) / 2;
    put(tm, ft, xs, y, wT + 4, hT, fill, true);
    if (sec[0]) put(sec, fs, xs + wT + 4, y + 22, wS + 8, 30, fill, true);
    y += hT;
    put(dd, fd, x0, y, tw, hD, fill, true);
    y += hD;
    if (wxOn) { put(wx.c_str(), fd, x0, y, tw, hW, ib, false); y += hW; }
    y += hGap / 2;
    sb->SetColor(Alpha(ink, 0.18f));
    rt->DrawLine(D2D1::Point2F(cx - 60, y), D2D1::Point2F(cx + 60, y), sb, 1.f);
    y += hGap / 2;
    if (song) {
        put(title.c_str(), fti, x0, y, tw, hTi, fill, true);
        y += hTi;
        put(artist.c_str(), far_, x0, y, tw, hAr, ib, false);
        y += hAr;
    }
    y += 8;
    // previous, play or pause, next
    const float bx[3] = {cx - 62, cx, cx + 62}, br_[3] = {19, 23, 19};
    const WCHAR* gl[3] = {L"\xE892", playing ? L"\xE769" : L"\xE768", L"\xE893"};
    for (int i = 0; i < 3; i++) {
        float by = y + hBt / 2;
        g_wgBtn[i] = {(LONG)(bx[i] - 24), (LONG)(by - 24), (LONG)(bx[i] + 24), (LONG)(by + 24)};
        D2D1_ELLIPSE e = D2D1::Ellipse(D2D1::Point2F(bx[i], by), br_[i], br_[i]);
        bool hot = g_wgHot == i;
        if (i == 1) {
            sb->SetColor(hot ? Alpha(c2, 1.f) : Alpha(c1, 0.95f));
            rt->FillEllipse(e, sb);
            ID2D1SolidColorBrush* gb = nullptr;
            rt->CreateSolidColorBrush(WgLum(c1) > 0.55f ? D2D1::ColorF(0.05f, 0.06f, 0.09f) : D2D1::ColorF(1, 1, 1), &gb);
            if (gb) { put(gl[i], fg, bx[i] - 24, by - 24, 48, 48, gb, false); gb->Release(); }
        } else {
            if (hot) { sb->SetColor(Alpha(c1, 0.28f)); rt->FillEllipse(e, sb); }
            put(gl[i], fg, bx[i] - 24, by - 24, 48, 48, hot ? (ID2D1Brush*)fill : (ID2D1Brush*)ib, false);
        }
    }
    WgRow(rt, cx, y + hBt + 20, c1, fill ? (ID2D1Brush*)fill : (ID2D1Brush*)ib);
    Rel(ft); Rel(fs); Rel(fd); Rel(fti); Rel(far_); Rel(fg); Rel(fill); Rel(ib); Rel(sb); Rel(ob);
    rt->EndDraw();
}

// The date poster: a tall day number, the month across it, the day name running up its side, the time under the month,
// and above them a sound wave that is there only while something plays
static void WgPoster(ID2D1RenderTarget* rt, float ox, float oy, float W, D2D1_COLOR_F c1, D2D1_COLOR_F c2, D2D1_COLOR_F outline, float waveRoom, float wave,
                     const SYSTEMTIME& t, const WCHAR* tm, const WCHAR* sec, const WCHAR* day, const std::wstring& wx) {
    ID2D1SolidColorBrush *ink = nullptr, *ol = nullptr;
    rt->CreateSolidColorBrush(c1, &ink);
    rt->CreateSolidColorBrush(outline, &ol);
    if (!ink || !ol) { Rel(ink); Rel(ol); return; }
    auto caps = [](const WCHAR* in) {  // capitals with air between the letters
        std::wstring u = in, out;
        CharUpperW(u.data());
        for (WCHAR c : u) { if (!out.empty()) out += L'\x2009'; out += c; }
        return out;
    };
    auto make = [&](const std::wstring& txt, float size, DWRITE_FONT_WEIGHT wt, float& w, float& base) -> IDWriteTextLayout* {
        IDWriteTextFormat* f = nullptr;  // tall and narrow, unless a widget font was chosen
        g_dw->CreateTextFormat(g_wgFont[0] ? g_wgFont : L"Bahnschrift", nullptr, wt, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_CONDENSED, size, L"", &f);
        IDWriteTextLayout* tl = nullptr;
        w = base = 0;
        if (f) {
            f->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            g_dw->CreateTextLayout(txt.c_str(), (UINT32)txt.size(), f, 2000, 600, &tl);
            f->Release();
        }
        if (tl) {
            DWRITE_TEXT_METRICS m{};
            DWRITE_LINE_METRICS lm{};
            UINT32 n = 0;
            tl->GetMetrics(&m);
            tl->GetLineMetrics(&lm, 1, &n);
            w = m.widthIncludingTrailingWhitespace;
            base = lm.baseline;
        }
        return tl;
    };
    auto put = [&](IDWriteTextLayout* tl, float x, float y, float a, bool edge = true) {
        if (!tl) return;
        if (g_s.wgOut && edge)  // no outline round the see-through number: it would show through it
            for (int k = 0; k < 8; k++) {
                ol->SetOpacity(a * .5f);  // a soft edge: a hard one smudges the small letters
                rt->DrawTextLayout(D2D1::Point2F(x + cosf(k * .7854f), y + sinf(k * .7854f)), tl, ol);
            }
        ink->SetOpacity(a);
        rt->DrawTextLayout(D2D1::Point2F(x, y), tl, ink);
    };
    WCHAR num[4], month[40];
    swprintf_s(num, L"%02d", t.wDay);
    GetDateFormatW(LOCALE_USER_DEFAULT, 0, &t, L"MMMM", month, ARRAYSIZE(month));
    std::wstring clock = std::wstring(tm) + sec;
    if (!g_s.clock24h) clock += t.wHour < 12 ? L" AM" : L" PM";
    const float capN = 250 * .71f, side = 40;  // the digits' height, and the column for the day name
    float wN, bN, wM, bM, wT, bT, wD, bD;
    IDWriteTextLayout* n = make(num, 250, DWRITE_FONT_WEIGHT_BOLD, wN, bN);
    float mSize = 58;
    IDWriteTextLayout* m = make(caps(month), mSize, DWRITE_FONT_WEIGHT_SEMI_BOLD, wM, bM);
    const float mx = side + wN * .48f, room = W - 24 - mx;
    if (wM > room && wM > 0) {  // a long month name in another language
        Rel(m);
        mSize *= room / wM;
        m = make(caps(month), mSize, DWRITE_FONT_WEIGHT_SEMI_BOLD, wM, bM);
    }
    IDWriteTextLayout* tl = make(clock, 28, DWRITE_FONT_WEIGHT_SEMI_BOLD, wT, bT);
    IDWriteTextLayout* d = make(caps(day), 17, DWRITE_FONT_WEIGHT_NORMAL, wD, bD);
    const float cw = std::max({side + wN, mx + wM, mx + wT});
    const float x0 = ox + (W - cw) / 2, top = oy + 8 + waveRoom;
    put(n, x0 + side, top + capN - bN, .42f, false);
    put(m, x0 + mx, top + capN * .56f - bM, 1.f);
    put(tl, x0 + mx + 2, top + capN * .56f + 36 - bT, .9f);
    ink->SetOpacity(.7f);
    rt->DrawLine(D2D1::Point2F(x0 + mx + 2, top + capN * .56f + 46), D2D1::Point2F(x0 + mx + 66, top + capN * .56f + 46), ink, 1.5f);
    // the day name, read from the bottom up
    const D2D1_POINT_2F mid = D2D1::Point2F(x0 + side / 2, top + capN / 2);
    rt->SetTransform(D2D1::Matrix3x2F::Rotation(-90, mid));
    put(d, mid.x - wD / 2, mid.y - 11, .85f);
    rt->SetTransform(D2D1::Matrix3x2F::Identity());
    if (waveRoom > 0 && wave > .01f) DrawVis(rt, D2D1::RectF(x0 + side, top - waveRoom + 4, x0 + cw, top - 10), g_s.visStyle, c1, c2, .9f * wave);
    Rel(n); Rel(m); Rel(tl); Rel(d);
    float y = top + capN + 12;
    ink->SetOpacity(1.f);
    if (!wx.empty()) {
        float wW, bW;
        IDWriteTextLayout* l = make(wx, 20, DWRITE_FONT_WEIGHT_SEMI_BOLD, wW, bW);
        put(l, ox + (W - wW) / 2, y, .9f);
        Rel(l);
        y += 30;
    }
    ink->SetOpacity(1.f);
    if (WgRowOn()) WgRow(rt, ox + W / 2, y + 26, c1, ink);
    Rel(ink); Rel(ol);
}

static double g_wgFade;  // when the widget began to fade in, in another style; 0: not fading
static void WidgetDraw(bool force) {
    if (!g_wg || !g_d2d || !g_dw) return;
    const float shown = g_wgFade ? (float)std::clamp((NowMs() - g_wgFade) / 450, 0.0, 1.0) : 1.f;
    if (g_wgFade) force = true;
    if (shown >= 1) g_wgFade = 0;
    SYSTEMTIME t;
    GetLocalTime(&t);
    const bool card = g_s.wgStyle == 1, discStyle = g_s.wgStyle == 2;
    WCHAR tm[16], sec[8], day[48], date[64];
    if (g_s.clock24h) swprintf_s(tm, L"%02d:%02d", t.wHour, t.wMinute);
    else swprintf_s(tm, L"%d:%02d", t.wHour % 12 ? t.wHour % 12 : 12, t.wMinute);
    swprintf_s(sec, g_s.wgSec ? L":%02d" : L"", t.wSecond);
    GetDateFormatW(LOCALE_USER_DEFAULT, 0, &t, L"dddd", day, ARRAYSIZE(day));
    GetDateFormatW(LOCALE_USER_DEFAULT, 0, &t, L"d MMMM yyyy", date, ARRAYSIZE(date));
    std::wstring wx;
    if (g_s.wgWx) {
        Wx w = WxGet();
        if (w.ok) {
            WCHAR b[96];
            swprintf_s(b, L"%d\xB0%s%s", (int)lroundf(WxTemp(w.t)), g_s.wxF ? L"F" : L"C", w.place.empty() ? L"" : (L"   " + w.place).c_str());
            wx = b;
        }
    }
    const bool vis = g_s.wgOn && g_s.visW;
    const bool live = vis && (GetTickCount64() - g_visAt < 1500 || g_visBass > 0.01f);
    std::wstring key = std::wstring(tm) + sec + day + date + wx;
    const bool poster = !card && !discStyle;
    static float wave;  // the poster's sound wave: fades in with sound and out again in silence
    const float waveTo = poster && live ? 1.f : 0.f;
    if (wave != waveTo) { wave += std::clamp(waveTo - wave, -.08f, .08f); force = true; }
    if (discStyle) {  // the song and the pressed button redraw it too
        EnterCriticalSection(&g_mCs);
        key += g_mTitle + L"|" + g_mArtist + (g_mHas ? L"1" : L"0") + (g_mPlaying ? L"p" : L"s");
        if (g_mHas && g_mDur > 0) key += std::to_wstring((int)((g_mPos + (g_mPlaying ? (GetTickCount64() - g_mPosAt) / 1000.0 : 0.0)) / g_mDur * 700));  // the rim moves about every few seconds
        LeaveCriticalSection(&g_mCs);
        key += (WCHAR)(L'a' + g_wgHot + 1);
    }
    if (!discStyle) key += (WCHAR)(L'a' + g_wgHot + 1);
    if (WgBat()) key += L"|b" + std::to_wstring(g_bat.pct) + (g_bat.charging ? L"+" : L"");
    if (WgVol()) key += L"|v" + std::to_wstring(g_mute[0] ? -1 : (int)(g_vol[0] * 100));
    if (!force && !live && key == g_wgLast) return;
    g_wgLast = key;

    // sizes
    const float pad = card ? 26.f : 8.f;
    float W = card ? 420.f : 560.f;
    const float fTime = card ? 76.f : 112.f, fDay = card ? 28.f : 38.f, fDate = card ? 18.f : 24.f, fWx = card ? 16.f : 22.f;
    const float hTime = fTime * 1.18f, hDay = fDay * 1.3f, hDate = fDate * 1.35f, hWx = fWx * 1.4f, hVis = card ? 54.f : 72.f;
    float H = pad + hTime + hDay + hDate + (wx.empty() ? 0 : hWx) + (vis ? hVis + 14 : 0) + (WgRowOn() ? 48.f : 0) + pad;
    if (discStyle) W = H = 2 * (160.f + 12.f + 44.f);
    const float waveRoom = vis ? 66.f : 0.f;
    if (poster) H = 8 + waveRoom + 250 * .71f + 12 + (wx.empty() ? 0 : 30) + (WgRowOn() ? 52.f : 0) + 8;
    const int sw = (int)W + 6, sh = (int)H + 6;
    if (g_wgCenter) {
        g_wgPos = {(g_mon.left + g_mon.right) / 2 - (int)W / 2, (g_mon.top + g_mon.bottom) / 2 - (int)H / 2};
        if (g_wgCenter == 2) WgSavePos();
        g_wgCenter = 0;
    }

    // the picture under the widget gives the colours
    std::wstring wp = WallpaperPath();
    WCHAR pk[64];
    swprintf_s(pk, L"|%ld,%ld,%d,%d", g_wgPos.x, g_wgPos.y, sw, sh);
    std::wstring palKey = wp + pk;
    if (palKey != g_wgPalKey) {
        g_wgPalKey = palKey;
        const float mw = (float)(g_mon.right - g_mon.left), mh = (float)(g_mon.bottom - g_mon.top);
        WgPalette(wp, (g_wgPos.x - g_mon.left) / mw, (g_wgPos.y - g_mon.top) / mh, (g_wgPos.x - g_mon.left + sw) / mw, (g_wgPos.y - g_mon.top + sh) / mh);
    }
    bool light = card || discStyle ? WgLum(g_s.bg) > 0.5f : g_wgLum > 0.5f;
    D2D1_COLOR_F c1, c2;
    if (g_s.wgCol == 1) {
        c1 = c2 = light ? D2D1::ColorF(g_s.accent.r * 0.45f, g_s.accent.g * 0.45f, g_s.accent.b * 0.45f) : Bright(g_s.accent);
    } else if (g_s.wgCol == 2) {
        c1 = c2 = light ? D2D1::ColorF(0.08f, 0.09f, 0.12f) : D2D1::ColorF(0.96f, 0.97f, 0.98f);
    } else {
        float sat = std::clamp(g_wgSat, 0.55f, 0.9f), v = light ? 0.30f : 0.97f;
        c1 = HsvColor(g_wgHue, light ? sat : sat * 0.8f, v);
        c2 = HsvColor(g_wgHue + 55.f, light ? sat : sat * 0.8f, v);
    }
    const bool lightFill = (WgLum(c1) + WgLum(c2)) / 2 > 0.55f;
    D2D1_COLOR_F outline = lightFill ? D2D1::ColorF(0.03f, 0.03f, 0.05f, 0.62f) : D2D1::ColorF(1.f, 1.f, 1.f, 0.55f);

    // surface
    if (!g_wgRt || sw != g_wgW || sh != g_wgH) {
        Rel(g_wgRt);
        if (g_wgDc) { SelectObject(g_wgDc, g_wgOld); DeleteDC(g_wgDc); g_wgDc = nullptr; }
        if (g_wgDib) { DeleteObject(g_wgDib); g_wgDib = nullptr; }
        HDC screen = GetDC(nullptr);
        void* bits = nullptr;
        BITMAPINFO bi{};
        bi.bmiHeader = {sizeof(BITMAPINFOHEADER), sw, -sh, 1, 32, BI_RGB};
        g_wgDib = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
        g_wgDc = CreateCompatibleDC(screen);
        ReleaseDC(nullptr, screen);
        if (!g_wgDib || !g_wgDc) return;
        g_wgOld = (HBITMAP)SelectObject(g_wgDc, g_wgDib);
        D2D1_RENDER_TARGET_PROPERTIES rp = D2D1::RenderTargetProperties(D2D1_RENDER_TARGET_TYPE_DEFAULT,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED), 96.f, 96.f);
        if (FAILED(g_d2d->CreateDCRenderTarget(&rp, &g_wgRt))) return;
        g_wgW = sw;
        g_wgH = sh;
    }
    RECT rc{0, 0, sw, sh};
    g_wgRt->BindDC(g_wgDc, &rc);
    ID2D1RenderTarget* rt = g_wgRt;
    rt->BeginDraw();
    rt->Clear(D2D1::ColorF(0, 0.f));
    rt->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
    const float ox = 3, oy = 3;  // room for the outline
    memset(g_wgBtn, 0, sizeof(g_wgBtn));
    if (discStyle) {
        WgDisc(rt, ox, oy, W, c1, c2, outline, vis, tm, sec, day, date, wx);
    } else if (poster) {
        WgPoster(rt, ox, oy, W, c1, c2, outline, waveRoom, wave, t, tm, sec, day, wx);
        rt->EndDraw();
    } else {
    if (card) {
        D2D1_ROUNDED_RECT rr{D2D1::RectF(ox, oy, ox + W, oy + H), 28, 28};
        ID2D1SolidColorBrush* b = nullptr;
        rt->CreateSolidColorBrush(Alpha(g_s.bg, 0.66f), &b);
        if (b) { rt->FillRoundedRectangle(rr, b); b->SetColor(D2D1::ColorF(1, 1, 1, 0.14f)); rr.rect = D2D1::RectF(ox + .5f, oy + .5f, ox + W - .5f, oy + H - .5f); rt->DrawRoundedRectangle(rr, b, 1.f); b->Release(); }
    }
    ID2D1GradientStopCollection* gsc = nullptr;
    ID2D1LinearGradientBrush* fill = nullptr;
    ID2D1SolidColorBrush* ol = nullptr;
    D2D1_GRADIENT_STOP gst[2] = {{0.f, c1}, {1.f, c2}};
    if (SUCCEEDED(rt->CreateGradientStopCollection(gst, 2, &gsc))) {
        rt->CreateLinearGradientBrush(D2D1::LinearGradientBrushProperties(D2D1::Point2F(ox + pad, oy), D2D1::Point2F(ox + W - pad, oy + H * 0.6f)), gsc, &fill);
        gsc->Release();
    }
    rt->CreateSolidColorBrush(outline, &ol);
    auto fmt = [&](float size, DWRITE_FONT_WEIGHT wt) {
        IDWriteTextFormat* f = nullptr;
        g_dw->CreateTextFormat(WgFontName(), g_wgFont[0] ? nullptr : g_fontCol, wt, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, size, L"", &f);
        if (f) { f->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP); f->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER); }
        return f;
    };
    auto put = [&](const WCHAR* txt, IDWriteTextFormat* f, float x, float y, float w, float h) {
        if (!f || !fill || !txt[0]) return;
        D2D1_RECT_F r = D2D1::RectF(x, y, x + w, y + h);
        if (g_s.wgOut && ol)
            for (int k = 0; k < 8; k++) {
                float a = k * 0.7854f, dx = cosf(a) * 1.6f, dy = sinf(a) * 1.6f;
                rt->DrawText(txt, (UINT32)wcslen(txt), f, D2D1::RectF(r.left + dx, r.top + dy, r.right + dx, r.bottom + dy), ol);
            }
        rt->DrawText(txt, (UINT32)wcslen(txt), f, r, fill);
    };
    IDWriteTextFormat *ft = fmt(fTime, DWRITE_FONT_WEIGHT_LIGHT), *fs = fmt(fTime * 0.34f, DWRITE_FONT_WEIGHT_LIGHT), *fd = fmt(fDay, DWRITE_FONT_WEIGHT_BOLD),
                      *fa = fmt(fDate, DWRITE_FONT_WEIGHT_SEMI_BOLD), *fw = fmt(fWx, DWRITE_FONT_WEIGHT_SEMI_BOLD);
    float y = oy + pad, x = ox + pad, tw = 0;
    if (ft) {
        IDWriteTextLayout* tl = nullptr;
        if (SUCCEEDED(g_dw->CreateTextLayout(tm, (UINT32)wcslen(tm), ft, 2000, 400, &tl))) {
            DWRITE_TEXT_METRICS tmx{};
            tl->GetMetrics(&tmx);
            tw = tmx.widthIncludingTrailingWhitespace;
            tl->Release();
        }
    }
    float sw2 = 0;  // the digits and the small seconds beside them, as one centred pair
    if (fs && sec[0]) {
        IDWriteTextLayout* tl = nullptr;
        if (SUCCEEDED(g_dw->CreateTextLayout(sec, (UINT32)wcslen(sec), fs, 2000, 400, &tl))) {
            DWRITE_TEXT_METRICS m{};
            tl->GetMetrics(&m);
            sw2 = m.widthIncludingTrailingWhitespace;
            tl->Release();
        }
    }
    const float xs = ox + W / 2 - (tw + (sw2 ? sw2 + 6 : 0)) / 2;
    if (ft) ft->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
    if (fs) fs->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
    put(tm, ft, xs, y, tw + 8, hTime);
    if (sec[0]) put(sec, fs, xs + tw + 6, y + fTime * 0.46f, sw2 + 8, fTime * 0.5f);
    y += hTime;
    put(day, fd, x, y, W - 2 * pad, hDay);
    y += hDay;
    put(date, fa, x, y, W - 2 * pad, hDate);
    y += hDate;
    if (!wx.empty()) { put(wx.c_str(), fw, x, y, W - 2 * pad, hWx); y += hWx; }
    if (vis) DrawVis(rt, D2D1::RectF(x, y + 14, ox + W - pad, y + 14 + hVis), g_s.visStyle, c1, c2, 0.92f);
    WgRow(rt, ox + W / 2, oy + H - pad - 20, c1, fill);
    Rel(ft); Rel(fs); Rel(fd); Rel(fa); Rel(fw); Rel(fill); Rel(ol);
    rt->EndDraw();
    }

    POINT pos{g_wgPos.x - (int)ox, g_wgPos.y - (int)oy}, src{0, 0};
    SIZE sz{sw, sh};
    BLENDFUNCTION bf{AC_SRC_OVER, 0, (BYTE)(255 * shown), AC_SRC_ALPHA};
    HDC screen = GetDC(nullptr);
    UpdateLayeredWindow(g_wg, screen, &pos, &sz, g_wgDc, &src, 0, &bf, ULW_ALPHA);
    ReleaseDC(nullptr, screen);
    UINT iv = g_wgMove || g_wgFade ? 16 : live || (wave > 0 && wave < 1) ? 33 : 120;
    if (iv != g_wgIv) { g_wgIv = iv; SetTimer(g_wg, 1, iv, nullptr); }
}

static void WidgetTick() {
    if (g_wgMove) {
        POINT c;
        GetCursorPos(&c);
        g_wgPos = {c.x - g_wgGrab.x, c.y - g_wgGrab.y};
        bool down = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
        if (!down) g_wgSawUp = true;
        else if (g_wgSawUp) { g_wgMove = false; WgSavePos(); g_wgPalKey.clear(); }
        WidgetDraw(true);
        return;
    }
    ULONGLONG now = GetTickCount64();
    // "Show desktop" lifts the desktop over every window, the widget with them: while the desktop is in front, the widget goes in front of it
    WCHAR cls[32] = L"";
    GetClassNameW(GetForegroundWindow(), cls, ARRAYSIZE(cls));
    bool desk = !wcscmp(cls, L"Progman") || !wcscmp(cls, L"WorkerW");
    if (desk != g_wgTop) {
        g_wgTop = desk;
        SetWindowPos(g_wg, desk ? HWND_TOPMOST : HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        if (!desk) SetWindowPos(g_wg, HWND_BOTTOM, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        g_wgBottomAt = now;
    } else if (!desk && now - g_wgBottomAt > 2000) {  // other windows raise themselves over it, never the other way round
        g_wgBottomAt = now;
        SetWindowPos(g_wg, HWND_BOTTOM, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    }
    WidgetDraw(false);
}

static LRESULT CALLBACK WgProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_TIMER: if (w == 1) WidgetTick(); return 0;
        case WM_MOUSEACTIVATE: return MA_NOACTIVATE;
        case WM_ERASEBKGND: return 1;
        case WM_MOUSELEAVE: g_wgTrack = false; if (g_wgHot != -1) { g_wgHot = -1; WidgetDraw(true); } return 0;
        case WM_LBUTTONDOWN: g_wgPanelWas = g_panelKind; return 0;  // the click outside has closed it by the time the button is let go
        case WM_MOUSEMOVE: case WM_LBUTTONUP: {
            POINT p{(short)LOWORD(l), (short)HIWORD(l)};
            int hit = -1;
            for (int i = 0; i < (int)ARRAYSIZE(g_wgBtn); i++) if (PtInRect(&g_wgBtn[i], p)) hit = i;
            if (!g_wgTrack) { TRACKMOUSEEVENT te{sizeof(te), TME_LEAVE, h, 0}; TrackMouseEvent(&te); g_wgTrack = true; }
            if (hit != g_wgHot) { g_wgHot = hit; WidgetDraw(true); }
            if (m == WM_LBUTTONUP && hit >= 0 && !g_wgMove) {
                if (hit < 3) MediaCmd(hit + 1);
                else if (const int kind = hit == 3 ? K_PINAPPS : hit == 4 ? K_BAT : K_VOL; g_wgPanelWas != kind) {
                    g_panelFrom = {g_wgPos.x - 3 + g_wgBtn[hit].left, g_wgPos.y - 3 + g_wgBtn[hit].top, g_wgPos.x - 3 + g_wgBtn[hit].right, g_wgPos.y - 3 + g_wgBtn[hit].bottom};
                    g_pinBoth = hit == 3;
                    TogglePanel(kind, 0);
                }
            }
            return 0;
        }
        case WM_SETCURSOR:
            if (g_wgHot >= 0) { SetCursor(LoadCursor(nullptr, IDC_HAND)); return TRUE; }
            break;
        case WM_RBUTTONUP: {
            POINT c;
            GetCursorPos(&c);
            HMENU mn = CreatePopupMenu();
            AppendMenuW(mn, MF_STRING, 1, L"Move the widget (then click where it goes)");
            AppendMenuW(mn, MF_STRING, 2, L"Centre it on the screen");
            SetForegroundWindow(h);
            int cmd = TrackPopupMenu(mn, TPM_RETURNCMD | TPM_RIGHTBUTTON, c.x, c.y, 0, h, nullptr);
            DestroyMenu(mn);
            if (cmd == 1) { g_wgMove = true; g_wgSawUp = false; g_wgGrab = {c.x - g_wgPos.x, c.y - g_wgPos.y}; }
            else if (cmd == 2) { g_wgCenter = 2; g_wgPalKey.clear(); }
            SetWindowPos(h, HWND_BOTTOM, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
            WidgetDraw(true);
            return 0;
        }
    }
    return DefWindowProcW(h, m, w, l);
}

static void WidgetApply() {
    if (!g_s.wgOn) { WidgetKill(); return; }
    if (g_wgPos.x < 0) WgLoadPos();
    WgPickFont();
    if (g_mEv) SetEvent(g_mEv);  // the disc needs the media session: look now
    if (!g_wg) {
        g_wg = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, L"WhWidget", L"", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, GetModuleHandle(nullptr), nullptr);
        if (!g_wg) return;
    }
    ShowWindow(g_wg, SW_SHOWNOACTIVATE);
    SetWindowPos(g_wg, HWND_BOTTOM, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    g_wgPalKey.clear();
    WxTick();
    static int style = -1;
    if (style != g_s.wgStyle) { style = g_s.wgStyle; g_wgFade = NowMs(); }
    WidgetDraw(true);
    if (!g_wgIv) { g_wgIv = 120; SetTimer(g_wg, 1, 120, nullptr); }
}

static void VisTick() {  // the bar's and the frame's own repaint while sound plays (and for a moment after, so the bars settle)
    bool live = GetTickCount64() - g_visAt < 1500 || g_visBass > 0.01f;
    static bool wasLive;
    if (!live && !wasLive) return;
    wasLive = live;
    if ((g_s.visB || (g_s.visF && Floats())) && g_shown && !FramesOn()) Redraw();  // floating islands: part of the frame is in the bar's window
    if (g_s.visF) FramesDraw();
}

static void RedrawAll() {  // the bar, then the thin frame windows (Redraw alone only does the bar)
    Redraw();
    FramesDraw();
}

// The colours and the glass picture follow the wallpaper transition on the same eased clock, so bar, frame and wallpaper change together.
// One step per screen refresh, from the frame pump, which draws the bar right after.
static void TransitionStep() {
    const ULONGLONG now = GetTickCount64();
    float p = std::clamp((now - g_wT0) / (float)g_s.wallMs, 0.f, 1.f);
    float e = p < .5f ? 4 * p * p * p : 1 - powf(-2 * p + 2, 3) / 2;
    if (g_acAnim) {
        auto mix = [&](int i) {
            const D2D1_COLOR_F &a = g_acFrom[i], &b = g_acTo[i];
            return D2D1::ColorF(a.r + (b.r - a.r) * e, a.g + (b.g - a.g) * e, a.b + (b.b - a.b) * e, 1);
        };
        g_s.bg = mix(0); g_s.accent = mix(1); g_s.text = mix(2);
    }
    if (g_glassFade) g_glassMix = e;
    FramesDraw();
}

static void AutoColorsApply() {  // after a settings load: the first palette, or switching the feature off
    if (!g_s.autoCol) { g_acHave = g_acAnim = false; return; }
    if (g_acHave || !PaletteOf(ThumbOf(g_wic, WallpaperPath()), g_acTo)) return;
    g_acHave = true;
    g_s.bg = g_acTo[0]; g_s.accent = g_acTo[1]; g_s.text = g_acTo[2];
    g_glassGen++;
    RedrawAll();
}

static IWICBitmap* WallDecode(IWICImagingFactory* wic, const std::wstring& path, UINT W, UINT H, IWICBitmapSource* from) {  // the picture (the file, or one already decoded) cover-fitted to W x H; any thread
    IWICBitmapDecoder* dec = nullptr;
    IWICBitmapFrameDecode* fr = nullptr;
    IWICBitmapScaler* sc = nullptr;
    IWICBitmapClipper* cl = nullptr;
    IWICFormatConverter* cv = nullptr;
    IWICBitmap* bmp = nullptr;
    UINT w = 0, h = 0;
    if ((from || (SUCCEEDED(wic->CreateDecoderFromFilename(path.c_str(), nullptr, GENERIC_READ, WICDecodeMetadataCacheOnDemand, &dec)) &&
                  SUCCEEDED(dec->GetFrame(0, &fr)) && (from = fr))) && SUCCEEDED(from->GetSize(&w, &h)) && w && h) {
        double s = std::max((double)W / w, (double)H / h);
        UINT sw = std::max<UINT>(W, (UINT)(w * s + 0.5)), sh = std::max<UINT>(H, (UINT)(h * s + 0.5));
        if (SUCCEEDED(wic->CreateBitmapScaler(&sc)) && SUCCEEDED(sc->Initialize(from, sw, sh, WICBitmapInterpolationModeFant)) &&
            SUCCEEDED(wic->CreateBitmapClipper(&cl))) {
            WICRect r{(INT)((sw - W) / 2), (INT)((sh - H) / 2), (INT)W, (INT)H};
            if (SUCCEEDED(cl->Initialize(sc, &r)) && SUCCEEDED(wic->CreateFormatConverter(&cv)) &&
                SUCCEEDED(cv->Initialize(cl, GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone, nullptr, 0, WICBitmapPaletteTypeCustom)))
                wic->CreateBitmapFromSource(cv, WICBitmapCacheOnLoad, &bmp);
        }
    }
    Rel(cv); Rel(cl); Rel(sc); Rel(fr); Rel(dec);
    return bmp;
}

// ---- the graphics card side
static void WallDcDrop() {
    for (auto& s : g_wMore) { Rel(s.cur); Rel(s.next); Rel(s.pre); Rel(s.root); Rel(s.tgt); }
    Rel(g_wCur); Rel(g_wNext); Rel(g_wPre); Rel(g_wRoot); Rel(g_wTgt); Rel(g_wDc); Rel(g_wCtx); Rel(g_wD3d);
}
static bool GpuMake(ID3D11Device** d3d, ID3D11DeviceContext** ctx, IDXGIDevice** dx, IDCompositionDevice** dc) {  // the graphics card, or Windows' software stand-in
    for (D3D_DRIVER_TYPE t : {D3D_DRIVER_TYPE_HARDWARE, D3D_DRIVER_TYPE_WARP})
        if (SUCCEEDED(D3D11CreateDevice(nullptr, t, nullptr, D3D11_CREATE_DEVICE_BGRA_SUPPORT, nullptr, 0, D3D11_SDK_VERSION, d3d, nullptr, ctx))) break;
    return *d3d && SUCCEEDED((*d3d)->QueryInterface(IID_PPV_ARGS(dx))) && SUCCEEDED(DCompositionCreateDevice(*dx, IID_PPV_ARGS(dc)));
}
static bool WallTarget() {
    return SUCCEEDED(g_wDc->CreateTargetForHwnd(g_wHwnd, TRUE, &g_wTgt)) && SUCCEEDED(g_wDc->CreateVisual(&g_wRoot)) && SUCCEEDED(g_wTgt->SetRoot(g_wRoot));
}
static bool WallDcMake() {
    IDXGIDevice* dx = nullptr;
    bool ok = GpuMake(&g_wD3d, &g_wCtx, &dx, &g_wDc) && WallTarget();
    for (auto& s : g_wMore) if (ok) { WallOn on(s); ok = WallTarget(); }
    Rel(dx);
    if (!ok) WallDcDrop();
    return ok;
}
static IDCompositionSurface* WallUpload(IWICBitmap* px) {
    if (!px || !g_wDc) return nullptr;
    IDCompositionSurface* s = nullptr;
    ID3D11Texture2D* tex = nullptr;
    IWICBitmapLock* lk = nullptr;
    const WICRect all{0, 0, g_wW, g_wH};
    POINT o;
    UINT stride = 0, size = 0;
    BYTE* bits = nullptr;
    bool ok = SUCCEEDED(px->Lock(&all, WICBitmapLockRead, &lk)) && SUCCEEDED(lk->GetStride(&stride)) && SUCCEEDED(lk->GetDataPointer(&size, &bits)) &&
              SUCCEEDED(g_wDc->CreateSurface(g_wW, g_wH, DXGI_FORMAT_B8G8R8A8_UNORM, DXGI_ALPHA_MODE_IGNORE, &s)) &&
              SUCCEEDED(s->BeginDraw(nullptr, IID_PPV_ARGS(&tex), &o));
    if (ok) {
        const D3D11_BOX box{(UINT)o.x, (UINT)o.y, 0, (UINT)(o.x + g_wW), (UINT)(o.y + g_wH), 1};
        g_wCtx->UpdateSubresource(tex, 0, &box, bits, stride, 0);
        ok = SUCCEEDED(s->EndDraw());
    }
    Rel(tex);
    Rel(lk);
    if (!ok) Rel(s);
    return s;
}
static IDCompositionAnimation* WallCurve(float a, float b) {  // from a to b, easing in and out (the same curve the bar's colours follow)
    IDCompositionAnimation* n = nullptr;
    const float s = g_s.wallMs / 1000.f, d = b - a;
    if (FAILED(g_wDc->CreateAnimation(&n))) return nullptr;
    n->AddCubic(0, a, 0, 0, 4 * d / (s * s * s));
    n->AddCubic(s / 2, a + d / 2, 3 * d / s, -6 * d / (s * s), 4 * d / (s * s * s));
    n->End(s, b);
    return n;
}
// Shows the old picture (move = false), or starts the movement to the new one
static bool WallScene(bool move) {
    if (!g_wDc || !g_wCur || !g_wNext) return false;
    g_wRoot->RemoveAllVisuals();
    IDCompositionVisual *a = nullptr, *b = nullptr;
    IDCompositionEffectGroup* fx = nullptr;
    IDCompositionRectangleClip* clip = nullptr;
    const float W = (float)g_wW, H = (float)g_wH;
    std::vector<IDCompositionAnimation*> made;
    auto curve = [&](float from, float to) { made.push_back(WallCurve(from, to)); return made.back(); };
    bool ok = SUCCEEDED(g_wDc->CreateVisual(&a)) && SUCCEEDED(a->SetContent(g_wCur)) && SUCCEEDED(g_wRoot->AddVisual(a, FALSE, nullptr));
    if (ok && move && (ok = SUCCEEDED(g_wDc->CreateVisual(&b)) && SUCCEEDED(b->SetContent(g_wNext)))) {
        if (g_wStyle == 1) {  // fade
            if ((ok = SUCCEEDED(g_wDc->CreateEffectGroup(&fx)))) { fx->SetOpacity(curve(0, 1)); b->SetEffect(fx); }
        } else if (g_wStyle == 4) {  // slide: the old picture leaves to the left as the new one arrives
            a->SetOffsetX(curve(0, -W));
            b->SetOffsetX(curve(W, 0));
        } else if ((ok = SUCCEEDED(g_wDc->CreateRectangleClip(&clip)))) {
            if (g_wStyle == 2) {  // wipe
                clip->SetLeft(0.f); clip->SetTop(0.f); clip->SetBottom(H);
                clip->SetRight(curve(0, W));
            } else {  // grow: a circle from the pointer reveals the new picture
                const float ox = (float)g_wOrigin.x, oy = (float)g_wOrigin.y, reach = hypotf(std::max(ox, W - ox), std::max(oy, H - oy)) + 2;
                clip->SetLeft(curve(ox, ox - reach)); clip->SetRight(curve(ox, ox + reach));
                clip->SetTop(curve(oy, oy - reach)); clip->SetBottom(curve(oy, oy + reach));
                IDCompositionAnimation* r = curve(0, reach);
                clip->SetTopLeftRadiusX(r); clip->SetTopLeftRadiusY(r); clip->SetTopRightRadiusX(r); clip->SetTopRightRadiusY(r);
                clip->SetBottomLeftRadiusX(r); clip->SetBottomLeftRadiusY(r); clip->SetBottomRightRadiusX(r); clip->SetBottomRightRadiusY(r);
                b->SetBorderMode(DCOMPOSITION_BORDER_MODE_SOFT);  // a smooth edge
            }
            b->SetClip(clip);
        }
        ok = ok && SUCCEEDED(g_wRoot->AddVisual(b, TRUE, a));
    }
    ok = ok && SUCCEEDED(g_wDc->Commit());
    for (auto& m : made) Rel(m);
    Rel(clip); Rel(fx); Rel(b); Rel(a);
    return ok;
}

// ---- the preparing side: the next picture, its colours and its glass are made on a thread of their own, 200-500 ms that would freeze the bar
struct WallJob {
    std::wstring path;
    int w = 0, h = 0;
    std::vector<SIZE> more;  // the other screens, and the picture cut for each
    std::vector<IWICBitmap*> pics;
    GlassLook look;
    HWND tell = nullptr;
    IWICBitmap* px = nullptr;
    std::vector<DWORD> thumb, glass;
    D2D1_COLOR_F pal[3]{};
    bool palOk = false;
};
static WallJob g_wJob, g_wReady;  // being made; made, waiting for its turn
static bool g_wHave;              // g_wReady holds one
static std::wstring g_wWant;      // a change asked for: a path, or * for whichever is ready
static volatile LONG g_wJobSt;    // 0 idle, 1 working, 2 done
static const UINT WM_WALLDONE = WM_APP + 1;
// The picture cut to w x h, and for the other screens into out. Each size is read by a thread of its own, so more screens hardly take longer
static IWICBitmap* WallCuts(IWICImagingFactory* wic, const std::wstring& path, int w, int h, const std::vector<SIZE>& more, std::vector<IWICBitmap*>& out) {
    out.assign(more.size(), nullptr);
    auto twin = [&](size_t i) {  // an earlier screen of the same size
        for (size_t k = 0; k < i; k++) if (more[k].cx == more[i].cx && more[k].cy == more[i].cy) return (int)k;
        return -1;
    };
    auto main = [&](size_t i) { return more[i].cx == w && more[i].cy == h; };
    std::vector<std::thread> t;
    for (size_t i = 0; i < more.size(); i++)
        if (!main(i) && twin(i) < 0) t.emplace_back([&, i] {
            CoInitializeEx(nullptr, COINIT_MULTITHREADED);
            IWICImagingFactory* f = nullptr;
            if (SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&f)))) out[i] = WallDecode(f, path, more[i].cx, more[i].cy);
            Rel(f);
            CoUninitialize();
        });
    IWICBitmap* px = WallDecode(wic, path, w, h);
    for (auto& x : t) x.join();
    for (size_t i = 0; i < more.size(); i++)
        if (!out[i] && (out[i] = main(i) ? px : twin(i) >= 0 ? out[twin(i)] : nullptr)) out[i]->AddRef();
    return px;
}
static DWORD WINAPI WallJobThread(LPVOID) {
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    IWICImagingFactory* wic = nullptr;
    WallJob& j = g_wJob;
    if (SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&wic)))) j.px = WallCuts(wic, j.path, j.w, j.h, j.more, j.pics);
    if (j.px) {
        j.thumb = ThumbOf(wic, j.path);
        j.palOk = PaletteOf(j.thumb, j.pal);
        if (j.look.autoCol && j.palOk) { j.look.bg = j.pal[0]; j.look.accent = j.pal[1]; }  // the tint is the colour the bar is blending to
        if (j.look.fx) j.glass = GlassMake(wic, j.path, j.px, j.w / 2, j.h / 2, j.look);
    }
    Rel(wic);
    CoUninitialize();
    const HWND tell = j.tell;
    InterlockedExchange(&g_wJobSt, 2);
    PostMessageW(tell, WM_WALLDONE, 0, 0);
    return 0;
}
static void WallKick(const std::wstring& path) {
    g_wJob = WallJob();
    g_wJob.path = path;
    g_wJob.w = g_wW;
    g_wJob.h = g_wH;
    g_wJob.more = WallSizes();
    g_wJob.look = GlassNow();
    g_wJob.tell = g_wHwnd;
    g_wJobSt = 1;
    if (HANDLE t = CreateThread(nullptr, 0, WallJobThread, nullptr, 0, nullptr)) CloseHandle(t); else g_wJobSt = 0;
}

static int WallPick() {
    int n = (int)g_wFiles.size();
    if (n < 2) return 0;
    if (!g_s.wallShuffle) return (g_wIdx + 1) % n;
    static std::mt19937 rng{std::random_device{}()};
    int i;
    do i = (int)(rng() % n); while (i == g_wIdx);
    return i;
}

// Windows 11 24H2 shows no window placed in the desktop layer, so the picture itself is the real wallpaper and the transition
// plays in a click-through overlay that is shown only while it runs.
static std::mutex g_wSetMx;
static volatile LONG g_wSetN;           // changes Windows is still busy with
static volatile ULONGLONG g_wSetAt;     // when it finished the last one
static void WallSet(std::wstring p) {
    for (auto& c : p) if (c == L'/') c = L'\\';
    HKEY k;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Control Panel\\Desktop", 0, KEY_SET_VALUE, &k) == 0) {
        RegSetValueExW(k, L"WallpaperStyle", 0, REG_SZ, (const BYTE*)L"10", 6);  // fill
        RegSetValueExW(k, L"TileWallpaper", 0, REG_SZ, (const BYTE*)L"0", 4);
        RegCloseKey(k);
    }
    SystemParametersInfoW(SPI_SETDESKWALLPAPER, 0, (PVOID)p.c_str(), SPIF_UPDATEINIFILE | SPIF_SENDCHANGE);
}

static DWORD WINAPI WallSetThread(LPVOID p) {  // Windows takes its time to switch and to tell every program: never on the bar's thread
    std::unique_ptr<std::wstring> path((std::wstring*)p);
    {
        std::lock_guard<std::mutex> l(g_wSetMx);
        WallSet(*path);
    }
    g_wSetAt = GetTickCount64();
    InterlockedDecrement(&g_wSetN);
    return 0;
}

static const UINT_PTR kWallHide = 2;

static void WallPump();
static void WallFinish() {
    KillTimer(g_wHwnd, kWallTimer);
    auto land = [] { Rel(g_wCur); g_wCur = g_wNext; g_wNext = nullptr; };
    land();
    for (auto& s : g_wMore) { WallOn on(s); land(); }
    g_wBusy = false;
    g_wLast = GetTickCount64();
    if (g_glassFade) GlassFadeEnd();  // the new glass picture is already in place
    if (g_acAnim) {  // land exactly on the wallpaper's colours
        g_acAnim = false;
        g_s.bg = g_acTo[0]; g_s.accent = g_acTo[1]; g_s.text = g_acTo[2];
    }
    if (g_s.autoCol || g_s.glassFx) RedrawAll();
    SetTimer(g_wHwnd, kWallHide, 50, nullptr);
    if (!g_wWant.empty()) WallPump();  // another picture was picked meanwhile
}

static LRESULT CALLBACK WallProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_TIMER:
            if (w == kWallHide) {  // keep the overlay until Explorer has painted the new wallpaper
                if (!g_wBusy && (g_wSetN || GetTickCount64() - g_wSetAt < 700)) return 0;
                KillTimer(h, kWallHide);
                if (g_wBusy) return 0;
                ShowWindow(h, SW_HIDE);
                for (auto& s : g_wMore) { ShowWindow(s.hwnd, SW_HIDE); if (s.root) s.root->RemoveAllVisuals(); }
                if (g_wRoot) { g_wRoot->RemoveAllVisuals(); g_wDc->Commit(); }
                return 0;
            }
            if (g_wBusy) WallFinish();
            return 0;
        case WM_WALLDONE: WallPump(); return 0;
        case WM_ERASEBKGND: return 1;
    }
    return DefWindowProcW(h, m, w, l);
}

static void WallBegin() {  // everything is ready: nothing below waits for a file
    g_wWant.clear();
    g_wHave = false;
    auto take = [] {
        g_wNext = g_wPre;
        g_wPre = nullptr;
        GetCursorPos(&g_wOrigin);
        ScreenToClient(g_wHwnd, &g_wOrigin);
        g_wOrigin = {std::clamp(g_wOrigin.x, 0L, (LONG)g_wW), std::clamp(g_wOrigin.y, 0L, (LONG)g_wH)};  // pointer on another screen: from the edge nearest to it
    };
    take();
    for (auto& s : g_wMore) { WallOn on(s); take(); }
    g_wPath = g_thPath = g_wReady.path;
    g_thPx = std::move(g_wReady.thumb);
    g_wIdx = (int)(std::find(g_wFiles.begin(), g_wFiles.end(), g_wPath) - g_wFiles.begin());
    static std::mt19937 rng{std::random_device{}()};
    const std::wstring& t = g_s.wallTrans;
    g_wStyle = t == L"fade" ? 1 : t == L"wipe" ? 2 : t == L"grow" ? 3 : t == L"slide" ? 4 : 1 + (int)(rng() % 4);
    if (g_s.autoCol && g_wReady.palOk) {  // the colours blend over the same time as the picture
        std::copy(g_wReady.pal, g_wReady.pal + 3, g_acTo);
        g_acFrom[0] = g_s.bg; g_acFrom[1] = g_s.accent; g_acFrom[2] = g_s.text;
        g_acHave = g_acAnim = true;
    }
    GlassFadeStart(std::move(g_wReady.glass));
    auto lift = [](HWND h) { if (h) SetWindowPos(h, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE); };
    auto show = [&] {
        if (!WallScene(false)) return false;  // without a usable graphics driver Windows just switches the picture
        ShowWindow(g_wHwnd, SW_SHOWNOACTIVATE);
        lift(g_wHwnd);
        return true;
    };
    const bool play = show();
    std::vector<WallScr*> also;
    for (auto& s : g_wMore) { WallOn on(s); if (play && show()) also.push_back(&s); }
    if (play) {
        for (auto& s : g_strips) lift(s.hwnd);  // the bar and frame stay above the overlay, so only the wallpaper changes
        for (auto& m : g_more) for (auto& s : m->s) lift(s.hwnd);
        WallScene(true);
        for (auto* s : also) { WallOn on(*s); WallScene(true); }
    }
    g_wT0 = GetTickCount64();
    g_wBusy = true;
    FrameKick();
    SetTimer(g_wHwnd, kWallTimer, g_s.wallMs + 34, nullptr);  // two refreshes later: the compositor starts at the next one
    InterlockedIncrement(&g_wSetN);  // Windows changes its own picture under the overlay meanwhile
    if (HANDLE th = CreateThread(nullptr, 0, WallSetThread, new std::wstring(g_wPath), 0, nullptr)) CloseHandle(th);
    else { WallSet(g_wPath); g_wSetAt = GetTickCount64(); InterlockedDecrement(&g_wSetN); }
}

// Does what is possible now: takes over a picture that is done, starts the change that was asked for, or has the next picture made
static void WallPump() {
    if (!g_wHwnd || g_wBusy) return;
    if (g_wJobSt == 2) {
        WallJob j = std::move(g_wJob);
        g_wJob = WallJob();
        g_wJobSt = 0;
        const auto it = std::find(g_wFiles.begin(), g_wFiles.end(), j.path);  // the folder may have changed meanwhile
        const int i = it == g_wFiles.end() ? -1 : (int)(it - g_wFiles.begin());
        if (i >= 0 && !j.px) {  // unreadable: drop it
            g_wFiles.erase(it);
            if (i < g_wIdx) g_wIdx--;
            if (g_wWant == j.path) g_wWant.clear();
        } else if (i >= 0 && (i != g_wIdx || g_wWant == j.path) && j.w == g_wW && j.h == g_wH && j.pics.size() == g_wMore.size() &&
                   std::equal(g_wMore.begin(), g_wMore.end(), j.more.begin(), [](const WallScr& a, const SIZE& b) { return a.w == b.cx && a.h == b.cy; })) {
            Rel(g_wPre);
            g_wPre = WallUpload(j.px);
            if (!g_wPre) {  // the driver was restarted or updated: start again on the new one. This change has no transition, the next one does
                WallDcDrop();
                if (WallDcMake()) g_wPre = WallUpload(j.px);
            }
            for (size_t k = 0; k < g_wMore.size(); k++) { WallOn on(g_wMore[k]); Rel(g_wPre); g_wPre = WallUpload(j.pics[k]); }
            Rel(j.px);
            for (auto& p : j.pics) Rel(p);
            g_wReady = std::move(j);
            g_wHave = true;
        }
        Rel(j.px);
        for (auto& p : j.pics) Rel(p);
    }
    if (g_wFiles.size() < 2) { g_wWant.clear(); return; }
    const bool any = g_wWant == L"*";
    if (!g_wWant.empty() && g_wHave && (any || g_wWant == g_wReady.path)) {
        GlassLook now = GlassNow();
        if (g_wReady.look == now) { WallBegin(); return; }
        g_wWant = g_wReady.path;  // the glass or the colours were changed since it was made: once more
        g_wHave = false;
    }
    if (g_wJobSt) return;  // it calls back when done
    if (!g_wWant.empty() && g_wWant != L"*") WallKick(g_wWant);
    else if (!g_wHave) WallKick(g_wFiles[WallPick()]);
}

static void WallNext(int force = -1) {  // plays the transition to the next picture (or to file number force); used by the timer, the hot corner, the tray menu and the picker
    if (!g_wHwnd || g_wFiles.size() < 2 || (g_wBusy && force < 0)) return;
    g_wWant = force >= 0 ? g_wFiles[force] : L"*";
    WallPump();
}

static void WallUnmake() {  // the windows and what is on the graphics card; which picture is shown is kept
    if (g_wHwnd) {
        if (IsWindow(g_wHwnd)) DestroyWindow(g_wHwnd);
        g_wHwnd = nullptr;
    }
    WallDcDrop();
    for (auto& s : g_wMore) if (IsWindow(s.hwnd)) DestroyWindow(s.hwnd);
    g_wMore.clear();
    g_wBusy = g_wHave = false;
}
static void WallStop() {
    WallUnmake();
    g_wWant.clear();
    g_wPath.clear();
    g_wScanned.clear();
    g_wFiles.clear();
    g_wIdx = -1;
}

static std::vector<std::wstring> ScanPics(std::wstring dir, bool sub = false) {  // the pictures in a folder (or the one picture), sorted
    std::vector<std::wstring> out;
    DWORD at = GetFileAttributesW(dir.c_str());
    if (at == INVALID_FILE_ATTRIBUTES) return out;
    if (!(at & FILE_ATTRIBUTE_DIRECTORY)) { out.push_back(dir); return out; }
    if (dir.back() != L'\\' && dir.back() != L'/') dir += L'\\';
    WIN32_FIND_DATAW fd;
    HANDLE f = FindFirstFileW((dir + L"*").c_str(), &fd);
    if (f == INVALID_HANDLE_VALUE) return out;
    do {
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            if (sub && fd.cFileName[0] != L'.') for (auto& p : ScanPics(dir + fd.cFileName)) out.push_back(p);
            continue;
        }
        PCWSTR dot = wcsrchr(fd.cFileName, L'.');
        if (!dot) continue;
        for (PCWSTR ext : {L".jpg", L".jpeg", L".png", L".bmp", L".webp", L".jxr", L".tif", L".tiff"})
            if (!_wcsicmp(dot, ext)) { out.push_back(dir + fd.cFileName); break; }
    } while (FindNextFileW(f, &fd));
    FindClose(f);
    std::sort(out.begin(), out.end());
    return out;
}
static void WallScan() { g_wFiles = ScanPics(g_s.wallFolder); }

static bool WallCreate() {
    static bool reg;
    if (!reg) {
        WNDCLASSW wc{};
        wc.lpfnWndProc = WallProc;
        wc.hInstance = GetModuleHandle(nullptr);
        wc.lpszClassName = L"WhSidebarWallpaper";
        RegisterClassW(&wc);
        reg = true;
    }
    auto make = [](const RECT& m) {
        g_wW = m.right - m.left;
        g_wH = m.bottom - m.top;
        g_wHwnd = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT | WS_EX_LAYERED | WS_EX_NOREDIRECTIONBITMAP, L"WhSidebarWallpaper", L"", WS_POPUP, m.left, m.top, g_wW, g_wH,
                                  nullptr, nullptr, GetModuleHandle(nullptr), nullptr);  // layered + transparent: clicks pass through
        if (g_wHwnd) SetLayeredWindowAttributes(g_wHwnd, 0, 255, LWA_ALPHA);
        return g_wHwnd != nullptr;
    };
    if (!make(g_mon)) return false;
    for (auto& m : g_more) {
        WallScr s;
        s.rc = m->rc;
        bool ok;
        { WallOn on(s); ok = make(m->rc); }
        if (ok) g_wMore.push_back(s);
    }
    WallDcMake();
    return true;
}

static bool WallFits() {  // the windows still match the screens
    if (g_wW != g_mon.right - g_mon.left || g_wH != g_mon.bottom - g_mon.top || g_wMore.size() != g_more.size()) return false;
    for (size_t i = 0; i < g_more.size(); i++) if (!EqualRect(&g_wMore[i].rc, &g_more[i]->rc)) return false;
    return true;
}

// Called after the settings load: starts, updates or stops the engine. A change of folder rescans it; any other change keeps the picture.
static void WallApply() {
    if (g_wHwnd && !IsWindow(g_wHwnd)) WallStop();  // Explorer restarted and took the window with it
    if (!g_s.wallOn || g_s.wallFolder.empty()) { WallStop(); return; }
    if (g_wHwnd && !WallFits()) {  // a screen came, went or changed its size
        g_wWant.clear();
        if (g_wBusy) WallFinish();
        WallUnmake();
    }
    if (g_wScanned != g_s.wallFolder) {
        WallScan();
        g_wScanned = g_s.wallFolder;
        Rel(g_wCur); Rel(g_wNext); Rel(g_wPre);
        for (auto& s : g_wMore) { Rel(s.cur); Rel(s.next); Rel(s.pre); }
        g_wBusy = g_wHave = false;
        g_wWant.clear();
        g_wPath.clear();
        g_wIdx = -1;
    }
    if (g_wFiles.empty()) { Wh_Log(L"Wallpaper folder has no pictures"); return; }
    if (!g_wHwnd && !WallCreate()) { Wh_Log(L"Wallpaper window could not attach to the desktop"); g_wScanned.clear(); return; }
    const bool first = g_wPath.empty();
    if (first || (!g_wCur && !g_wBusy && g_wDc)) {
        if (first) {
            g_wIdx = g_s.wallShuffle ? WallPick() : 0;
            g_wPath = g_wFiles[g_wIdx];
        }
        std::vector<IWICBitmap*> pics;
        IWICBitmap* px = g_wic ? WallCuts(g_wic, g_wPath, g_wW, g_wH, WallSizes(), pics) : nullptr;
        g_wCur = WallUpload(px);
        for (size_t i = 0; i < pics.size(); i++) { { WallOn on(g_wMore[i]); g_wCur = WallUpload(pics[i]); } Rel(pics[i]); }
        Rel(px);
    }
    if (first) {
        g_wLast = GetTickCount64();
        WallSet(g_wPath);
    }
}

static void WallTick() {  // from the 500 ms refresh
    if (!g_s.wallOn) return;
    if (g_wHwnd && !IsWindow(g_wHwnd)) WallApply();
    if (!g_wHwnd || g_wBusy || g_wFiles.size() < 2) return;
    WallPump();  // makes the next picture ready while nothing is moving, so a change starts at once
    if (g_wBusy || !g_wHave) return;
    if (g_s.wallMin > 0 && GetTickCount64() - g_wLast >= (ULONGLONG)g_s.wallMin * 60000) WallNext();
}


// ---- the wallpaper picker: a filmstrip of the wallpaper folder over the blurred desktop, opened by the wallpaper button.
// Clicking a picture sets it (with the engine's transition when the engine is on); the wheel, arrows and Home/End browse,
// Esc or a click outside closes. Drawn by the graphics card, one frame per screen refresh; the small pictures come from
// Windows' own thumbnail store on threads of their own, nearest to the middle first, so scrolling never waits for a file.
// All of it is made ready beforehand (WpkWarm) and kept between uses, so a click only has to show it.
struct WpkItem {
    std::wstring path;
    ID2D1Bitmap* thumb = nullptr;
    float in = 0, hot = 0;  // fading in once loaded; growing under the pointer
};
static std::vector<WpkItem> g_wpkItems;
static float g_wpkPos, g_wpkVel, g_wpkTarget, g_wpkOpen;
static int g_wpkW, g_wpkH, g_wpkHover = -1, g_wpkCur = -1;
static bool g_wpkClosing, g_wpkBrowseHot;
static ULONGLONG g_wpkLastUs;
static const int kWpkNear = 30;  // pictures kept ready on each side
struct WpkGpu {  // kept between uses, with its hidden window: making and dropping it takes 50-80 ms, which showed as a hitch
    HWND wnd = nullptr;
    int w = 0, h = 0;
    std::wstring face;
    ID3D11Device* d3d = nullptr;
    ID3D11DeviceContext* ctx = nullptr;
    IDCompositionDevice* dc = nullptr;
    IDCompositionTarget* tgt = nullptr;
    IDCompositionVisual* vis = nullptr;
    IDCompositionEffectGroup* fx = nullptr;
    IDXGISwapChain1* sc = nullptr;
    ID2D1RenderTarget* rt = nullptr;
    ID2D1SolidColorBrush* br = nullptr;
    ID2D1Bitmap* back = nullptr;
    std::wstring backKey;  // which blurred wallpaper back holds
    float backIn = 0;
    IDWriteTextFormat *font = nullptr, *bold = nullptr;
};
static WpkGpu g_wpkG;
struct WpkLoad {  // shared with the loading threads, which may outlive the picker by one picture
    std::mutex mx;
    std::condition_variable cv;
    std::vector<std::wstring> path;
    std::vector<char> st;  // 0 to do, 1 being loaded or done, 2 unreadable
    std::vector<std::pair<int, std::vector<DWORD>>> out;
    int mid = 0, w = 0, h = 0;
    int ahead = 0;     // how far the walk through the whole folder has come
    bool lead = true;  // that walk is for one thread
    bool stop = false;
};
static std::shared_ptr<WpkLoad> g_wpkLoad;
static int WpkTw() { return std::max(220, g_wpkW * 19 / 100); }
static int WpkTh() { return WpkTw() * 9 / 16; }
static int WpkGap() { return WpkTw() / 12; }
static D2D1_RECT_F WpkRect(int i) {  // the picture's place at the current scroll position
    const float tw = (float)WpkTw(), th = (float)WpkTh(), cx = g_wpkW / 2.f + (i - g_wpkPos) * (tw + WpkGap()), cy = g_wpkH / 2.f;
    return {cx - tw / 2, cy - th / 2, cx + tw / 2, cy + th / 2};
}
static D2D1_RECT_F WpkBrowse() { const float x = g_wpkW / 2.f, y = g_wpkH / 2.f + WpkTh() / 2.f; return {x - 110, y + 92, x + 110, y + 132}; }
static bool WpkIn(const D2D1_RECT_F& r, POINT p) { return p.x >= r.left && p.x < r.right && p.y >= r.top && p.y < r.bottom; }

static DWORD WINAPI WpkLoadThread(LPVOID p) {
    std::unique_ptr<std::shared_ptr<WpkLoad>> own((std::shared_ptr<WpkLoad>*)p);
    WpkLoad& L = **own;
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL);  // drawing comes first
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    IWICImagingFactory* wic = nullptr;
    CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&wic));
    bool lead;
    { std::lock_guard<std::mutex> l(L.mx); lead = std::exchange(L.lead, false); }
    while (wic) {
        int i = -1;
        bool walk = false;  // only have Windows make its thumbnail, for later
        {
            std::unique_lock<std::mutex> l(L.mx);
            L.cv.wait(l, [&] {
                for (int d = 0; !L.stop && d <= kWpkNear; d++)
                    for (int k : {L.mid + d, L.mid - d}) if (k >= 0 && k < (int)L.st.size() && !L.st[k]) { i = k; return true; }
                if (!L.stop && lead && L.ahead < (int)L.st.size()) { i = L.ahead++; walk = true; return true; }
                return L.stop;
            });
            if (L.stop) break;
            if (!walk) L.st[i] = 1;
        }
        IShellItemImageFactory* f = nullptr;
        HBITMAP hb = nullptr;
        IWICBitmap *from = nullptr, *pic = nullptr;
        if (SUCCEEDED(SHCreateItemFromParsingName(L.path[i].c_str(), nullptr, IID_PPV_ARGS(&f)))) f->GetImage({768, 768}, SIIGBF_THUMBNAILONLY | SIIGBF_BIGGERSIZEOK, &hb);
        if (walk) {
            Rel(f);
            if (hb) DeleteObject(hb);
            Sleep(20);  // in no hurry
            continue;
        }
        if (hb) wic->CreateBitmapFromHBITMAP(hb, nullptr, WICBitmapIgnoreAlpha, &from);
        pic = WallDecode(wic, L.path[i], L.w, L.h, from);  // from the thumbnail, or the file itself when Windows has none
        std::vector<DWORD> px((size_t)L.w * L.h);
        const bool ok = pic && SUCCEEDED(pic->CopyPixels(nullptr, L.w * 4, L.w * L.h * 4, (BYTE*)px.data()));
        Rel(pic); Rel(from); Rel(f);
        if (hb) DeleteObject(hb);
        std::lock_guard<std::mutex> l(L.mx);
        if (ok) L.out.emplace_back(i, std::move(px)); else L.st[i] = 2;
    }
    Rel(wic);
    CoUninitialize();
    return 0;
}

static void WpkClose() {
    if (g_wpk && !g_wpkClosing) { g_wpkClosing = true; g_wpkLastUs = 0; }
}
static void WpkForget() {  // the pictures and the threads that load them
    if (g_wpkLoad) {
        { std::lock_guard<std::mutex> l(g_wpkLoad->mx); g_wpkLoad->stop = true; }
        g_wpkLoad->cv.notify_all();
        g_wpkLoad.reset();
    }
    for (auto& it : g_wpkItems) Rel(it.thumb);
    g_wpkItems.clear();
}
static void WpkDrop() {
    WpkForget();
    WpkGpu& g = g_wpkG;
    Rel(g.font); Rel(g.bold); Rel(g.back); Rel(g.br); Rel(g.rt); Rel(g.sc); Rel(g.fx); Rel(g.vis); Rel(g.tgt); Rel(g.dc); Rel(g.ctx); Rel(g.d3d);
    if (g.wnd) DestroyWindow(g.wnd);
    g = WpkGpu();
}
static void WpkFinish(bool drop = false) {
    WpkGpu& g = g_wpkG;
    g_wpkPump = false;
    g_wpk = nullptr;
    if (drop) WpkDrop();
    else {
        ShowWindow(g.wnd, SW_HIDE);
        g.fx->SetOpacity(0.f);
        g.dc->Commit();
    }
    RedrawAll();
}

// Sets a picture: the engine plays its transition to it; with the engine off Windows just switches
static void WallGo(const std::wstring& path) {
    if (g_wHwnd && g_s.wallOn) {
        int idx = -1;
        for (int i = 0; i < (int)g_wFiles.size(); i++) if (!_wcsicmp(g_wFiles[i].c_str(), path.c_str())) idx = i;
        if (idx < 0) { g_wFiles.push_back(path); idx = (int)g_wFiles.size() - 1; }
        if (g_wFiles.size() >= 2) { WallNext(idx); return; }
    }
    WallSet(path);
    g_wPath = path;
    g_glassGen++;
    RedrawAll();
}

static void WpkPick(int i) {
    if (i < 0 || i >= (int)g_wpkItems.size()) return;
    std::wstring p = g_wpkItems[i].path;
    WpkClose();
    WallGo(p);
}

static void WpkBrowseFile() {
    WCHAR file[MAX_PATH] = L"";
    OPENFILENAMEW o{};
    o.lStructSize = sizeof(o);
    o.hwndOwner = g_wpk;
    o.lpstrFilter = L"Pictures\0*.jpg;*.jpeg;*.png;*.bmp;*.webp;*.jxr;*.tif;*.tiff\0All files\0*.*\0";
    o.lpstrFile = file;
    o.nMaxFile = MAX_PATH;
    o.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
    if (GetOpenFileNameW(&o)) { WpkClose(); WallGo(file); }
}

static bool WpkGpuMake() {
    WpkGpu& g = g_wpkG;
    IDXGIDevice* dx = nullptr;
    IDXGIAdapter* ad = nullptr;
    IDXGIFactory2* fa = nullptr;
    IDXGISurface* su = nullptr;
    DXGI_SWAP_CHAIN_DESC1 d{};
    d.Width = g_wpkW;
    d.Height = g_wpkH;
    d.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    d.SampleDesc.Count = 1;
    d.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    d.BufferCount = 2;
    d.Scaling = DXGI_SCALING_STRETCH;
    d.SwapEffect = DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL;
    d.AlphaMode = DXGI_ALPHA_MODE_IGNORE;
    const auto rp = D2D1::RenderTargetProperties(D2D1_RENDER_TARGET_TYPE_DEFAULT, D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_IGNORE), 96, 96);
    const bool ok = GpuMake(&g.d3d, &g.ctx, &dx, &g.dc) && SUCCEEDED(dx->GetAdapter(&ad)) && SUCCEEDED(ad->GetParent(IID_PPV_ARGS(&fa))) &&
                    SUCCEEDED(fa->CreateSwapChainForComposition(g.d3d, &d, nullptr, &g.sc)) && SUCCEEDED(g.sc->GetBuffer(0, IID_PPV_ARGS(&su))) &&
                    SUCCEEDED(g_d2d->CreateDxgiSurfaceRenderTarget(su, &rp, &g.rt)) && SUCCEEDED(g.rt->CreateSolidColorBrush(D2D1::ColorF(0), &g.br)) &&
                    SUCCEEDED(g.dc->CreateTargetForHwnd(g.wnd, TRUE, &g.tgt)) && SUCCEEDED(g.dc->CreateVisual(&g.vis)) && SUCCEEDED(g.dc->CreateEffectGroup(&g.fx)) &&
                    SUCCEEDED(g.vis->SetContent(g.sc)) && SUCCEEDED(g.vis->SetEffect(g.fx)) && SUCCEEDED(g.fx->SetOpacity(0.f)) && SUCCEEDED(g.tgt->SetRoot(g.vis)) && SUCCEEDED(g.dc->Commit());
    Rel(su); Rel(fa); Rel(ad); Rel(dx);
    if (!ok) return false;
    g.rt->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);  // the picker fades, which coloured edges do not survive
    for (auto [f, sz, wt] : {std::tuple{&g.font, 20.f, DWRITE_FONT_WEIGHT_NORMAL}, std::tuple{&g.bold, 34.f, DWRITE_FONT_WEIGHT_SEMI_BOLD}}) {
        if (FAILED(g_dw->CreateTextFormat(g_font, g_fontCol, wt, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, sz, L"", f))) return false;
        (*f)->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
        (*f)->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        (*f)->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        DWRITE_TRIMMING tr{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
        IDWriteInlineObject* dots = nullptr;
        g_dw->CreateEllipsisTrimmingSign(*f, &dots);
        (*f)->SetTrimming(&tr, dots);
        Rel(dots);
    }
    return true;
}

static bool WpkDraw() {
    WpkGpu& g = g_wpkG;
    ID2D1RenderTarget* rt = g.rt;
    const float W = (float)g_wpkW, H = (float)g_wpkH, th = (float)WpkTh();
    const int n = (int)g_wpkItems.size();
    const D2D1_COLOR_F tx = D2D1::ColorF(0xF5F5F7), dim = D2D1::ColorF(0xBEC0C8), slot = D2D1::ColorF(0x2C2E36);
    auto pen = [&](D2D1_COLOR_F c, float a = 1) { c.a *= a; g.br->SetColor(c); return g.br; };
    auto mix = [](D2D1_COLOR_F a, D2D1_COLOR_F b, float t) { return D2D1::ColorF(a.r + (b.r - a.r) * t, a.g + (b.g - a.g) * t, a.b + (b.b - a.b) * t, 1); };
    auto text = [&](const std::wstring& s, IDWriteTextFormat* f, const D2D1_RECT_F& r, D2D1_COLOR_F c, float a = 1) { rt->DrawText(s.c_str(), (UINT32)s.size(), f, r, pen(c, a), D2D1_DRAW_TEXT_OPTIONS_CLIP); };
    rt->BeginDraw();
    rt->Clear(g_s.bg);
    if (g.back) rt->DrawBitmap(g.back, D2D1::RectF(0, 0, W, H), g.backIn);
    rt->FillRectangle(D2D1::RectF(0, 0, W, H), pen(D2D1::ColorF(0), 110 / 255.f));  // a dark veil so the pictures stand out
    const float top = H / 2 - th / 2;
    text(L"Choose a wallpaper", g.bold, D2D1::RectF(0, top - 110, W, top - 60), tx);
    text(n == 1 ? L"1 picture" : std::to_wstring(n) + L" pictures", g.font, D2D1::RectF(0, top - 66, W, top - 32), dim);
    if (!n) text(L"No pictures here. Set a folder under Settings > Wallpaper, or browse for one.", g.font, D2D1::RectF(0, H / 2 - 20, W, H / 2 + 20), dim);
    for (int i = 0; i < n; i++) {
        WpkItem& it = g_wpkItems[i];
        D2D1_RECT_F r = WpkRect(i);
        if (r.right < -40 || r.left > W + 40) continue;
        const float gx = (r.right - r.left) / 28 * it.hot, gy = th / 28 * it.hot;
        r = {r.left - gx, r.top - gy, r.right + gx, r.bottom + gy};
        const D2D1_ROUNDED_RECT rr{r, 13, 13};
        if (!it.thumb || it.in < 1) rt->FillRoundedRectangle(rr, pen(slot));
        if (it.thumb) {
            ID2D1BitmapBrush* b = nullptr;
            const D2D1_SIZE_F s = it.thumb->GetSize();
            rt->CreateBitmapBrush(it.thumb, D2D1::BitmapBrushProperties(D2D1_EXTEND_MODE_CLAMP, D2D1_EXTEND_MODE_CLAMP, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR),
                                  D2D1::BrushProperties(it.in, D2D1::Matrix3x2F::Scale((r.right - r.left) / s.width, (r.bottom - r.top) / s.height) * D2D1::Matrix3x2F::Translation(r.left, r.top)), &b);
            if (b) rt->FillRoundedRectangle(rr, b);
            Rel(b);
        }
        const bool cur = i == g_wpkCur;
        rt->DrawRoundedRectangle(rr, pen(mix(cur ? D2D1::ColorF(1, 1, 1) : D2D1::ColorF(0x787C88), g_s.accent, it.hot)), cur ? 3 : 1 + 2 * it.hot);
        if (const float a = cur ? 1.f : it.hot; a > .01f) {  // the name (or "Current") on a chip under the picture
            std::wstring nm = cur && it.hot < .5f ? L"Current" : it.path.substr(it.path.find_last_of(L"\\/") + 1);
            const size_t dot = nm.find_last_of(L'.');
            if (dot != std::wstring::npos) nm.resize(dot);
            const D2D1_RECT_F c{r.left + 20, r.bottom + 14, r.right - 20, r.bottom + 46};
            const D2D1_ROUNDED_RECT cr{c, 16, 16};
            rt->FillRoundedRectangle(cr, pen(mix(g_s.bg, g_s.text, .1f), a));
            rt->DrawRoundedRectangle(cr, pen(mix(g_s.bg, g_s.text, .2f), a), 1);
            text(nm, g.font, D2D1::RectF(c.left + 14, c.top, c.right - 14, c.bottom), g_s.text, a);
        }
    }
    const D2D1_RECT_F b = WpkBrowse();
    const D2D1_ROUNDED_RECT br{b, 20, 20};
    rt->FillRoundedRectangle(br, pen(g_wpkBrowseHot ? D2D1::ColorF(0x464A58) : slot));
    rt->DrawRoundedRectangle(br, pen(g_wpkBrowseHot ? g_s.accent : D2D1::ColorF(0x646874)), 1);
    text(L"Browse for a file...", g.font, b, tx);
    text(L"Click a picture to apply it   -   scroll or use the arrows to browse   -   Esc to close", g.font, D2D1::RectF(0, H - 70, W, H - 36), dim);
    return SUCCEEDED(rt->EndDraw()) && SUCCEEDED(g.sc->Present(0, 0));  // the frame pump already waits for the screen
}

static void WpkPoint() {  // what is under the pointer; also while the strip moves and the pointer does not
    POINT p;
    GetCursorPos(&p);
    const bool mine = WindowFromPoint(p) == g_wpk;
    ScreenToClient(g_wpk, &p);
    g_wpkHover = -1;
    for (int i = 0; mine && i < (int)g_wpkItems.size(); i++) if (WpkIn(WpkRect(i), p)) g_wpkHover = i;
    g_wpkBrowseHot = mine && WpkIn(WpkBrowse(), p);
}

// Takes in what is ready: the blurred wallpaper and up to max pictures. True when there was something new.
static bool WpkTake(int max) {
    WpkGpu& g = g_wpkG;
    bool got = false;
    if (g_bgBlur && g.backKey != g_bgKey) {
        std::wstring path;
        BITMAP m{};
        if (g_bgKey == BgKey(path) && GetObjectW(g_bgBlur, sizeof(m), &m) && m.bmBits) {
            GdiFlush();
            Rel(g.back);
            g.rt->CreateBitmap(D2D1::SizeU(m.bmWidth, m.bmHeight), m.bmBits, m.bmWidthBytes, D2D1::BitmapProperties(D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_IGNORE)), &g.back);
            g.backIn = !g_wpk || g_wpkOpen < .1f ? 1.f : 0.f;  // there from the start, or melting in
            got = true;
        }
        g.backKey = g_bgKey;
    }
    const int mid = (int)lroundf(g_wpkPos);
    WpkLoad& L = *g_wpkLoad;
    std::lock_guard<std::mutex> l(L.mx);
    for (int i = 0; i < max && !L.out.empty(); i++) {
        auto [at, px] = std::move(L.out.back());
        L.out.pop_back();
        WpkItem& it = g_wpkItems[at];
        const D2D1_RECT_F r = WpkRect(at);
        it.in = !g_wpk || r.right < 0 || r.left > g_wpkW ? 1.f : 0.f;  // no fading for what is off the screen
        g.rt->CreateBitmap(D2D1::SizeU(L.w, L.h), px.data(), L.w * 4, D2D1::BitmapProperties(D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_IGNORE)), &it.thumb);
        got = true;
    }
    if (L.mid != mid) {
        L.mid = mid;
        for (int i = 0; i < (int)g_wpkItems.size(); i++)  // far behind: Windows still has it
            if (g_wpkItems[i].thumb && abs(i - mid) > kWpkNear * 2) { Rel(g_wpkItems[i].thumb); L.st[i] = 0; }
        L.cv.notify_all();
        got = true;
    }
    return got;
}

static void WpkTick() {  // one frame, from the frame pump
    WpkGpu& g = g_wpkG;
    LARGE_INTEGER qc, qf;
    QueryPerformanceCounter(&qc);
    QueryPerformanceFrequency(&qf);
    ULONGLONG us = (ULONGLONG)(qc.QuadPart * 1000000.0 / qf.QuadPart);
    if (!g_wpkLastUs) g_wpkLastUs = us - 16000;  // the first frame already shows something
    float dt = std::min((us - g_wpkLastUs) / 1e6f, .05f);
    g_wpkLastUs = us;
    int steps = std::max(1, (int)ceilf(dt / .004f));
    float hs = dt / steps, k = 220.f, c = 2 * sqrtf(k) * .9f;
    for (int i = 0; i < steps; i++) { g_wpkVel += (-k * (g_wpkPos - g_wpkTarget) - c * g_wpkVel) * hs; g_wpkPos += g_wpkVel * hs; }
    const float was = g_wpkOpen;
    g_wpkOpen += ((g_wpkClosing ? 0.f : 1.f) - g_wpkOpen) * (1 - expf(-dt * 18));
    if (!g_wpkClosing && g_wpkOpen > .997f) g_wpkOpen = 1;
    if (g_wpkClosing && g_wpkOpen < .03f) { WpkFinish(); return; }
    WpkTake(3);
    g.backIn = std::min(1.f, g.backIn + dt * 4);
    WpkPoint();
    for (int i = 0; i < (int)g_wpkItems.size(); i++) {
        WpkItem& it = g_wpkItems[i];
        if (it.thumb) it.in = std::min(1.f, it.in + dt * 6);
        it.hot += ((i == g_wpkHover ? 1.f : 0.f) - it.hot) * (1 - expf(-dt * 18));
    }
    if (!WpkDraw()) { WpkFinish(true); return; }  // the graphics driver was restarted
    if (g_wpkOpen != was) { g.fx->SetOpacity(g_wpkOpen); g.dc->Commit(); }
    g_wpkPump = true;
    FrameKick();
}

static LRESULT CALLBACK WpkProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_ERASEBKGND: return 1;
        case WM_SETCURSOR:
            if (LOWORD(l) == HTCLIENT) { SetCursor(LoadCursor(nullptr, g_wpkHover >= 0 || g_wpkBrowseHot ? IDC_HAND : IDC_ARROW)); return TRUE; }
            break;
        case WM_LBUTTONDOWN: {
            if (g_wpkClosing) return 0;
            POINT p{(short)LOWORD(l), (short)HIWORD(l)};
            if (WpkIn(WpkBrowse(), p)) { WpkBrowseFile(); return 0; }
            for (int i = 0; i < (int)g_wpkItems.size(); i++) if (WpkIn(WpkRect(i), p)) { WpkPick(i); return 0; }
            WpkClose();
            return 0;
        }
        case WM_MOUSEWHEEL: case WM_MOUSEHWHEEL:  // a touchpad sends many small steps, far less than the 120 of a wheel's notch
            g_wpkTarget = std::clamp(g_wpkTarget + (m == WM_MOUSEWHEEL ? -1 : 1) * GET_WHEEL_DELTA_WPARAM(w) / 120.f * 1.5f, 0.f, std::max(0.f, g_wpkItems.size() - 1.f));
            return 0;
        case WM_KEYDOWN: {
            float last = std::max(0.f, g_wpkItems.size() - 1.f);
            if (w == VK_ESCAPE) WpkClose();
            else if (w == VK_RIGHT) g_wpkTarget = std::min(last, roundf(g_wpkTarget) + 1);
            else if (w == VK_LEFT) g_wpkTarget = std::max(0.f, roundf(g_wpkTarget) - 1);
            else if (w == VK_HOME) g_wpkTarget = 0;
            else if (w == VK_END) g_wpkTarget = last;
            else if (w == VK_RETURN) WpkPick(g_wpkHover >= 0 ? g_wpkHover : (int)roundf(g_wpkTarget));
            return 0;
        }
        case WM_KILLFOCUS: case WM_ACTIVATE:
            if (m == WM_ACTIVATE && LOWORD(w) != WA_INACTIVE) return 0;
            if (!g_wpkClosing && GetForegroundWindow() != h && GetWindow(GetForegroundWindow(), GW_OWNER) != h) WpkClose();  // clicking elsewhere closes it
            return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

static bool WpkReady() {  // the window, the list of pictures and the threads loading them, for the folder, screen and wallpaper of now
    std::wstring dir = g_s.wallFolder;
    bool sub = false;
    if (dir.empty() || GetFileAttributesW(dir.c_str()) == INVALID_FILE_ATTRIBUTES) {  // no folder set: the pictures that come with Windows
        WCHAR wd[MAX_PATH];
        GetWindowsDirectoryW(wd, MAX_PATH);
        dir = std::wstring(wd) + L"\\Web\\Wallpaper";
        sub = true;
    }
    g_wpkW = g_mon.right - g_mon.left;
    g_wpkH = g_mon.bottom - g_mon.top;
    WpkGpu& g = g_wpkG;
    if (g.wnd && (g.w != g_wpkW || g.h != g_wpkH || g.face != g_font || FAILED(g.d3d->GetDeviceRemovedReason()))) WpkDrop();
    if (!g.wnd) {
        g.wnd = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOREDIRECTIONBITMAP, L"WhWallPick", L"", WS_POPUP, 0, 0, g_wpkW, g_wpkH,
                                nullptr, nullptr, GetModuleHandle(nullptr), nullptr);
        g.w = g_wpkW;
        g.h = g_wpkH;
        g.face = g_font;
        if (!g.wnd || !WpkGpuMake()) { WpkDrop(); return false; }
    }
    auto pics = ScanPics(dir, sub);
    const bool fresh = !g_wpkLoad || g_wpkLoad->path != pics;
    if (fresh) {
        WpkForget();
        for (auto& p : pics) g_wpkItems.push_back({p});
        g_wpkLoad = std::make_shared<WpkLoad>();
        g_wpkLoad->st.assign(pics.size(), 0);
        g_wpkLoad->path = std::move(pics);
        g_wpkLoad->w = WpkTw();
        g_wpkLoad->h = WpkTh();
    }
    std::wstring cur = g_s.wallOn && !g_wPath.empty() ? g_wPath : WallpaperPath();
    g_wpkCur = -1;
    for (int i = 0; i < (int)g_wpkItems.size(); i++) if (!_wcsicmp(g_wpkItems[i].path.c_str(), cur.c_str())) g_wpkCur = i;
    g_wpkPos = g_wpkTarget = (float)std::max(0, g_wpkCur);
    if (fresh) {
        g_wpkLoad->mid = (int)g_wpkPos;
        for (int i = 0; i < 3; i++) {
            auto* own = new std::shared_ptr<WpkLoad>(g_wpkLoad);
            if (HANDLE t = CreateThread(nullptr, 0, WpkLoadThread, own, 0, nullptr)) CloseHandle(t); else delete own;
        }
    }
    return true;
}
static void WpkWarm() {  // from the 500 ms refresh, while nothing moves: everything ready before the button is clicked
    static int n;
    static bool failed;
    if (!g_s.showWall) { if (g_wpkG.wnd) WpkDrop(); return; }
    if (failed || g_game) return;
    if (n++ % 10 == 0 && !WpkReady()) { failed = true; return; }  // a click still tries again
    if (g_wpkLoad && WpkTake(8) && !WpkDraw()) WpkDrop();  // drawn once unseen: the first frame of all is the slow one
}

static void WpkOpen() {
    if (g_wpk || !WpkReady()) return;
    g_wpkVel = g_wpkOpen = 0;
    g_wpkHover = -1;
    for (auto& it : g_wpkItems) it.hot = 0;
    g_wpkClosing = g_wpkBrowseHot = false;
    g_wpkLastUs = 0;
    g_wpk = g_wpkG.wnd;
    SetWindowPos(g_wpk, nullptr, g_mon.left, g_mon.top, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    ShowWindow(g_wpk, SW_SHOW);
    SetWindowPos(g_wpk, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
    for (auto& s : g_strips)  // the bar and frame stay above it, so the button can close it again
        if (s.hwnd) SetWindowPos(s.hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    SetForegroundWindow(g_wpk);
    SetFocus(g_wpk);
    RedrawAll();
    WpkTick();
}

static void WpkToggle() {
    if (g_wpk && !g_wpkClosing) WpkClose();
    else if (!g_wpk) WpkOpen();
}
static void TrailApply();
static void DlApply();
static void IdxEnsure();
// The Copilot key types Win+Shift+F23. With the setting on, a keyboard hook swallows F23, lets go of the Win and Shift the key
// pressed (after a dummy key, so the Start menu does not open) and holds Right Ctrl until the key is released.
// shortcut: works only while FrameShell runs; a hook that is slower than the system limit is dropped by Windows.
static HHOOK g_ckHook;
static bool g_ckWin, g_ckShift, g_ckOn;
static const ULONG_PTR kCkTag = 0x46534350;
static void CkeyS(WORD vk, bool up, bool ext) {
    INPUT i{};
    i.type = INPUT_KEYBOARD;
    i.ki.wVk = vk;
    i.ki.wScan = (WORD)MapVirtualKeyW(vk, MAPVK_VK_TO_VSC);
    i.ki.dwFlags = (up ? KEYEVENTF_KEYUP : 0) | (ext ? KEYEVENTF_EXTENDEDKEY : 0);
    i.ki.dwExtraInfo = kCkTag;
    SendInput(1, &i, sizeof(INPUT));
}
static LRESULT CALLBACK CkeyProc(int n, WPARAM w, LPARAM l) {
    auto* k = (KBDLLHOOKSTRUCT*)l;
    if (n == HC_ACTION && k->dwExtraInfo != kCkTag) {
        bool down = w == WM_KEYDOWN || w == WM_SYSKEYDOWN;
        if (k->vkCode == VK_LWIN) { if (!down && g_ckOn) return 1; g_ckWin = down; }
        else if (k->vkCode == VK_LSHIFT) { if (!down && g_ckOn) return 1; g_ckShift = down; }
        else if (k->vkCode == VK_F23) {
            if (down && !g_ckOn && g_ckWin && g_ckShift) {
                g_ckOn = true;
                CkeyS(0xE8, false, false);  // an unassigned key between Win down and up cancels the Start menu
                CkeyS(0xE8, true, false);
                CkeyS(VK_LSHIFT, true, false);
                CkeyS(VK_LWIN, true, true);
                CkeyS(VK_RCONTROL, false, true);
                return 1;
            }
            if (g_ckOn) {
                if (!down) { g_ckOn = false; CkeyS(VK_RCONTROL, true, true); }
                return 1;
            }
        }
    }
    return CallNextHookEx(nullptr, n, w, l);
}
// ---------------------------------------------------------------- sounds
// Small sounds for the switcher, the overview, the focus timer and (optionally) typing. They are made here in code, not
// read from files, and played on their own thread through one waveOut device, so neither the bar nor typing waits on audio.
// The device is closed again after 15 s without a sound. Themes: 1 soft, 2 glass, 3 retro.
static const int kSr = 48000;  // the usual mixer rate: no resampling on every play
struct SndBuf { std::vector<short> pcm; WAVEHDR h{}; };
static SndBuf g_sndBuf[SND_N];
static DWORD g_sndTid;
static void SndBuild(int theme, int vol) {
    std::vector<float> b[SND_N];
    uint32_t seed = 12345;
    // wave: 0 sine, 1 square, 2 noise; the pitch glides from f0 to f1; the level falls by e every 1/decay seconds
    auto tone = [&](int id, float at, float dur, float f0, float f1, float amp, float decay, int wave) {
        std::vector<float>& v = b[id];
        size_t s0 = (size_t)(at * kSr), n = (size_t)(dur * kSr);
        if (v.size() < s0 + n) v.resize(s0 + n);
        float ph = 0;
        for (size_t i = 0; i < n; i++) {
            float t = (float)i / kSr, f = f0 + (f1 - f0) * i / n;
            ph += 6.2831853f * f / kSr;
            seed = seed * 1664525u + 1013904223u;
            float w = wave == 0 ? sinf(ph) : wave == 1 ? (sinf(ph) >= 0 ? .6f : -.6f) : (seed >> 8) / 8388608.f - 1.f;
            v[s0 + i] += w * amp * std::min(1.f, t / .002f) * expf(-t * decay);
        }
    };
    if (theme == 2) {  // glass: bright sine pings
        tone(SND_TICK, 0, .03f, 3200, 3200, .25f, 220, 0); tone(SND_TICK, 0, .03f, 6400, 6400, .08f, 260, 0);
        tone(SND_OPEN, 0, .18f, 600, 1500, .22f, 14, 0);
        tone(SND_CLOSE, 0, .16f, 1500, 600, .2f, 16, 0);
        tone(SND_CHIME, 0, 1.f, 1568, 1568, .22f, 4, 0); tone(SND_CHIME, .14f, 1.f, 2093, 2093, .2f, 4, 0);
        tone(SND_KEY, 0, .02f, 4200, 4200, .22f, 350, 0);
        tone(SND_ENTER, 0, .35f, 2637, 2637, .2f, 10, 0);
    } else if (theme == 3) {  // retro: square-wave beeps and arpeggios
        tone(SND_TICK, 0, .03f, 1000, 1000, .18f, 90, 1);
        for (int i = 0; i < 3; i++) tone(SND_OPEN, i * .05f, .06f, i == 0 ? 523 : i == 1 ? 659 : 784, i == 0 ? 523 : i == 1 ? 659 : 784, .16f, 20, 1);
        for (int i = 0; i < 3; i++) tone(SND_CLOSE, i * .05f, .06f, i == 0 ? 784 : i == 1 ? 659 : 523, i == 0 ? 784 : i == 1 ? 659 : 523, .16f, 20, 1);
        for (int i = 0; i < 4; i++) { float f = i == 0 ? 523 : i == 1 ? 659 : i == 2 ? 784 : 1047; tone(SND_CHIME, i * .08f, .12f, f, f, .16f, 8, 1); }
        tone(SND_KEY, 0, .02f, 1800, 1800, .16f, 160, 1);
        tone(SND_ENTER, 0, .06f, 1200, 1200, .18f, 40, 1); tone(SND_ENTER, .06f, .08f, 1800, 1800, .18f, 40, 1);
    } else {  // soft: muted clicks, airy whooshes, a two-note bell, a typewriter
        tone(SND_TICK, 0, .03f, 1400, 1400, .3f, 180, 0);
        tone(SND_OPEN, 0, .24f, 300, 900, .14f, 10, 0); tone(SND_OPEN, 0, .24f, 0, 0, .05f, 12, 2);
        tone(SND_CLOSE, 0, .2f, 900, 300, .14f, 12, 0); tone(SND_CLOSE, 0, .2f, 0, 0, .05f, 14, 2);
        tone(SND_CHIME, 0, .9f, 660, 660, .25f, 5, 0); tone(SND_CHIME, .12f, .9f, 990, 990, .2f, 5, 0);
        tone(SND_KEY, 0, .02f, 0, 0, .3f, 250, 2); tone(SND_KEY, 0, .04f, 150, 110, .35f, 90, 0);
        tone(SND_ENTER, 0, .02f, 0, 0, .3f, 250, 2); tone(SND_ENTER, 0, .04f, 150, 110, .35f, 90, 0); tone(SND_ENTER, .03f, .4f, 2100, 2100, .14f, 9, 0);
    }
    for (int i = 0; i < SND_N; i++) {
        g_sndBuf[i].pcm.resize(b[i].size());
        for (size_t k = 0; k < b[i].size(); k++) g_sndBuf[i].pcm[k] = (short)std::clamp(b[i][k] * vol / 100.f * 32767.f, -32767.f, 32767.f);
    }
}
static DWORD WINAPI SndThread(void* ready) {
    MSG m;
    PeekMessageW(&m, nullptr, 0, 0, PM_NOREMOVE);  // the queue exists before Sound() posts to it
    SetEvent((HANDLE)ready);
    HWAVEOUT wo = nullptr;
    int built = -1;
    auto close = [&]() {
        if (!wo) return;
        waveOutReset(wo);
        for (auto& s : g_sndBuf) if (s.h.dwFlags & WHDR_PREPARED) waveOutUnprepareHeader(wo, &s.h, sizeof(WAVEHDR));
        waveOutClose(wo);
        wo = nullptr;
    };
    for (;;) {
        if (MsgWaitForMultipleObjects(0, nullptr, FALSE, wo ? 15000 : INFINITE, QS_POSTMESSAGE) == WAIT_TIMEOUT) { close(); continue; }
        while (PeekMessageW(&m, nullptr, 0, 0, PM_REMOVE)) {
            if (m.message != WM_APP || m.wParam >= SND_N) continue;
            const int want = (int)m.lParam;  // theme + volume * 8
            if (want != built) { close(); SndBuild(want & 7, want >> 3); built = want; }
            if (!wo) {
                WAVEFORMATEX f{WAVE_FORMAT_PCM, 1, kSr, kSr * 2, 2, 16, 0};
                if (waveOutOpen(&wo, WAVE_MAPPER, &f, 0, 0, CALLBACK_NULL) != MMSYSERR_NOERROR) { wo = nullptr; continue; }
                for (auto& s : g_sndBuf) {
                    s.h = {};
                    s.h.lpData = (LPSTR)s.pcm.data();
                    s.h.dwBufferLength = (DWORD)(s.pcm.size() * 2);
                    waveOutPrepareHeader(wo, &s.h, sizeof(WAVEHDR));
                }
            }
            waveOutReset(wo);  // the newest sound cuts the one before, like a key striking again
            waveOutWrite(wo, &g_sndBuf[m.wParam].h, sizeof(WAVEHDR));
        }
    }
}
static void Sound(int id, int theme) {
    if (!theme) theme = g_s.soundTheme;
    if (!theme || g_s.soundVolume <= 0) return;
    if (!g_sndTid) {
        HANDLE ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        if (HANDLE th = CreateThread(nullptr, 0, SndThread, ready, 0, &g_sndTid)) { CloseHandle(th); WaitForSingleObject(ready, 1000); }
        CloseHandle(ready);
        if (!g_sndTid) return;
    }
    PostThreadMessageW(g_sndTid, WM_APP, id, theme + std::min(g_s.soundVolume, 100) * 8);
}

// ---------------------------------------------------------------- typing: typewriter sounds and text snippets
// One low-level keyboard hook, installed only while typing sounds or snippets are on. Snippets live in snippets.txt
// ("key = text" a line, \n for a new line); when the last characters typed are a key, the key is erased and the text typed
// in its place. Only the last 40 characters are kept, in memory, and they are dropped when another window comes to the front.
struct Snip { std::wstring key, text; };
static std::vector<Snip> g_snips;
static FILETIME g_snipTime;
static std::wstring g_kbBuf;
static HWND g_kbWin;
static HHOOK g_kbHook;
static const ULONG_PTR kSnipTag = 0x46535350;  // marks the keys a snippet types, so the hook skips them (the touch keyboard's own keys still count)
static std::wstring SnipPath() {
    WCHAR p[MAX_PATH];
    if (!GetEnvironmentVariableW(L"APPDATA", p, MAX_PATH)) return L"";
    return std::wstring(p) + L"\\FrameShell\\snippets.txt";
}
static void SnipLoad() {  // reads the file again only when it changed, so an edit counts as soon as it is saved
    WIN32_FILE_ATTRIBUTE_DATA a;
    const std::wstring path = SnipPath();
    if (!GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &a)) { g_snips.clear(); return; }
    if (!CompareFileTime(&a.ftLastWriteTime, &g_snipTime)) return;
    g_snipTime = a.ftLastWriteTime;
    g_snips.clear();
    HANDLE h = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE) return;
    DWORD n = std::min<DWORD>(GetFileSize(h, nullptr), 1 << 20), got = 0;
    std::string raw(n, 0);
    if (n) ReadFile(h, raw.data(), n, &got, nullptr);
    CloseHandle(h);
    std::wstring t(MultiByteToWideChar(CP_UTF8, 0, raw.data(), (int)got, nullptr, 0), 0);
    MultiByteToWideChar(CP_UTF8, 0, raw.data(), (int)got, t.data(), (int)t.size());
    size_t at = 0;
    while (at < t.size()) {
        size_t e = t.find(L'\n', at);
        std::wstring line = t.substr(at, e == std::wstring::npos ? std::wstring::npos : e - at);
        at = e == std::wstring::npos ? t.size() : e + 1;
        if (!line.empty() && line.back() == L'\r') line.pop_back();
        if (!line.empty() && line[0] == 0xFEFF) line.erase(0, 1);
        size_t eq = line.find(L'=');
        if (line.empty() || line[0] == L'#' || eq == std::wstring::npos) continue;
        std::wstring key = line.substr(0, eq), raw2 = line.substr(eq + 1), text;
        key.erase(key.find_last_not_of(L" \t") + 1);
        key.erase(0, key.find_first_not_of(L" \t"));
        raw2.erase(0, raw2.find_first_not_of(L" \t"));
        for (size_t i = 0; i < raw2.size(); i++) {
            if (raw2[i] == L'\\' && i + 1 < raw2.size()) {
                WCHAR c = raw2[++i];
                text += c == L'n' ? L'\n' : c == L't' ? L'\t' : c;
            } else text += raw2[i];
        }
        if (key.size() >= 2 && key.size() <= 30 && !text.empty()) g_snips.push_back({key, text});
    }
}
static void SnipKey(const KBDLLHOOKSTRUCT* k) {
    HWND fg = GetForegroundWindow();
    if (fg != g_kbWin) { g_kbWin = fg; g_kbBuf.clear(); }
    const DWORD vk = k->vkCode;
    if (vk == VK_BACK) { if (!g_kbBuf.empty()) g_kbBuf.pop_back(); return; }
    if ((vk >= VK_LSHIFT && vk <= VK_RMENU) || (vk >= VK_SHIFT && vk <= VK_MENU) || vk == VK_CAPITAL) return;
    if (GetAsyncKeyState(VK_CONTROL) < 0 || GetAsyncKeyState(VK_MENU) < 0 || GetAsyncKeyState(VK_LWIN) < 0 || GetAsyncKeyState(VK_RWIN) < 0) { g_kbBuf.clear(); return; }
    BYTE ks[256] = {};
    if (GetAsyncKeyState(VK_SHIFT) < 0) ks[VK_SHIFT] = 0x80;
    if (GetKeyState(VK_CAPITAL) & 1) ks[VK_CAPITAL] = 1;
    WCHAR c[4];
    // flag 4: do not change the keyboard state, so dead keys (accents) still work in the app being typed in
    if (ToUnicodeEx(vk, k->scanCode, ks, c, 4, 4, GetKeyboardLayout(GetWindowThreadProcessId(fg, nullptr))) != 1 || c[0] < 32) { g_kbBuf.clear(); return; }
    g_kbBuf += c[0];
    if (g_kbBuf.size() > 40) g_kbBuf.erase(0, g_kbBuf.size() - 40);
    if (c[0] == L';') SnipLoad();
    for (size_t i = 0; i < g_snips.size(); i++) {
        const std::wstring& key = g_snips[i].key;
        if (g_kbBuf.size() >= key.size() && !g_kbBuf.compare(g_kbBuf.size() - key.size(), key.size(), key)) {
            g_kbBuf.clear();
            PostMessageW(g_strips[0].hwnd, WM_APP + 48, i, 0);  // typed after this key has reached the app
            return;
        }
    }
}
// Types on its own thread: the keys it sends pass through the keyboard hook, which runs on the bar's thread, so sending them
// from there would stall every key until Windows gave up on the hook (and quietly removed it).
static DWORD WINAPI SnipType(void* p) {
    std::unique_ptr<Snip> s((Snip*)p);
    std::vector<INPUT> in;
    auto key = [&](WORD vk, WCHAR ch) {
        INPUT d{};
        d.type = INPUT_KEYBOARD;
        d.ki.dwExtraInfo = kSnipTag;
        if (ch) { d.ki.wScan = ch; d.ki.dwFlags = KEYEVENTF_UNICODE; } else d.ki.wVk = vk;
        in.push_back(d);
        d.ki.dwFlags |= KEYEVENTF_KEYUP;
        in.push_back(d);
    };
    for (size_t k = 0; k < s->key.size(); k++) key(VK_BACK, 0);
    for (WCHAR ch : s->text) ch == L'\n' ? key(VK_RETURN, 0) : ch == L'\t' ? key(VK_TAB, 0) : key(0, ch);
    SendInput((UINT)in.size(), in.data(), sizeof(INPUT));
    return 0;
}
static void SnipExpand(size_t i) {
    if (i >= g_snips.size()) return;
    auto* s = new Snip(g_snips[i]);
    if (HANDLE th = CreateThread(nullptr, 0, SnipType, s, 0, nullptr)) CloseHandle(th); else delete s;
}
static LRESULT CALLBACK KbProc(int n, WPARAM w, LPARAM l) {
    auto* k = (KBDLLHOOKSTRUCT*)l;
    if (n == HC_ACTION && k->dwExtraInfo != kSnipTag && (w == WM_KEYDOWN || w == WM_SYSKEYDOWN)) {
        const DWORD vk = k->vkCode;
        const bool mod = (vk >= VK_LSHIFT && vk <= VK_RMENU) || (vk >= VK_SHIFT && vk <= VK_MENU) || vk == VK_LWIN || vk == VK_RWIN;
        if (g_s.typeSound && !mod) Sound(vk == VK_RETURN ? SND_ENTER : SND_KEY, g_s.soundTheme ? g_s.soundTheme : 1);
        if (g_s.snippets) SnipKey(k);
    }
    return CallNextHookEx(nullptr, n, w, l);
}
static void KeysApply() {
    g_kbBuf.clear();
    if (g_s.snippets) { g_snipTime = {}; SnipLoad(); }
    const bool on = g_s.typeSound || g_s.snippets;
    if (on && !g_kbHook) g_kbHook = SetWindowsHookExW(WH_KEYBOARD_LL, KbProc, GetModuleHandleW(nullptr), 0);
    else if (!on && g_kbHook) { UnhookWindowsHookEx(g_kbHook); g_kbHook = nullptr; }
}

static void CopilotApply(bool on) {
    if (on && !g_ckHook) g_ckHook = SetWindowsHookExW(WH_KEYBOARD_LL, CkeyProc, GetModuleHandleW(nullptr), 0);
    else if (!on && g_ckHook) {
        if (g_ckOn) { g_ckOn = false; CkeyS(VK_RCONTROL, true, true); }
        UnhookWindowsHookEx(g_ckHook);
        g_ckHook = nullptr;
    }
}

static void KeysApply();
// ---------------------------------------------------------------- the soft change of look
// Saving settings or picking a theme builds the bar and frame again. Pictures of the old ones stay in an overlay meanwhile, and then
// melt into the new ones. Both sit on the graphics card and Windows' compositor plays the change, so nothing the bar does can disturb it.
struct MorphPic { RECT r; IDCompositionSurface* s; };
static ID3D11Device* g_mpD3d;
static ID3D11DeviceContext* g_mpCtx;
static IDCompositionDevice* g_mpDc;
static IDCompositionTarget* g_mpTgt;
static IDCompositionVisual* g_mpRoot;
static HWND g_mpWnd;
static RECT g_mpArea;
static std::vector<MorphPic> g_mpOld, g_mpNew;
static bool g_mpAgain;  // settings changed again meanwhile: once more afterwards
static const float kMorphS = .55f;

static RECT MorphArea() {  // every screen that has a bar
    RECT a = g_mon;
    for (auto& m : g_more) UnionRect(&a, &a, &m->rc);
    return a;
}
static void MorphShots(std::vector<MorphPic>& out) {  // what each window of the bar and frame shows now
    GdiFlush();
    auto shot = [&](const Strip& st) {
        DIBSECTION d{};
        RECT at;
        if (!st.hwnd || !StripOn(st) || !IsWindowVisible(st.hwnd) || (st.edge == 0 && g_barT <= 0) || !GetWindowRect(st.hwnd, &at) || !GetObjectW(st.dib, sizeof(d), &d)) return;
        const UINT w = d.dsBm.bmWidth, h = d.dsBm.bmHeight;
        IDCompositionSurface* s = nullptr;
        ID3D11Texture2D* tex = nullptr;
        POINT o;
        if (SUCCEEDED(g_mpDc->CreateSurface(w, h, DXGI_FORMAT_B8G8R8A8_UNORM, DXGI_ALPHA_MODE_PREMULTIPLIED, &s)) && SUCCEEDED(s->BeginDraw(nullptr, IID_PPV_ARGS(&tex), &o))) {
            const D3D11_BOX box{(UINT)o.x, (UINT)o.y, 0, o.x + w, o.y + h, 1};
            g_mpCtx->UpdateSubresource(tex, 0, &box, d.dsBm.bmBits, w * 4, 0);
            s->EndDraw();
            out.push_back({at, s});
        } else Rel(s);
        Rel(tex);
    };
    for (auto& s : g_strips) shot(s);
    for (auto& m : g_more) for (auto& s : m->s) shot(s);
}
static bool MorphScene(bool move) {
    g_mpRoot->RemoveAllVisuals();
    IDCompositionVisual* under = nullptr;
    bool ok = true;
    auto add = [&](const MorphPic& p, float from, float to, float t0, float len) {  // eases from one opacity to the other
        IDCompositionVisual* v = nullptr;
        IDCompositionEffectGroup* fx = nullptr;
        IDCompositionAnimation* n = nullptr;
        ok = ok && SUCCEEDED(g_mpDc->CreateVisual(&v)) && SUCCEEDED(v->SetContent(p.s));
        if (ok) { v->SetOffsetX((float)(p.r.left - g_mpArea.left)); v->SetOffsetY((float)(p.r.top - g_mpArea.top)); }
        if (ok && move && (ok = SUCCEEDED(g_mpDc->CreateEffectGroup(&fx)) && SUCCEEDED(g_mpDc->CreateAnimation(&n)))) {
            const float d = to - from, l2 = len * len, l3 = l2 * len;
            if (t0 > 0) n->AddCubic(0, from, 0, 0, 0);
            n->AddCubic(t0, from, 0, 3 * d / l2, -2 * d / l3);
            n->End(t0 + len, to);
            fx->SetOpacity(n);
            v->SetEffect(fx);
        }
        ok = ok && SUCCEEDED(g_mpRoot->AddVisual(v, under != nullptr, under));
        Rel(n); Rel(fx); Rel(under);
        under = v;
    };
    // the new one covers the old one before that goes, so the bar never turns see-through half way
    for (auto& p : g_mpOld) add(p, 1, 0, kMorphS * .35f, kMorphS * .65f);
    if (move) for (auto& p : g_mpNew) add(p, 0, 1, 0, kMorphS * .7f);
    Rel(under);
    return ok && SUCCEEDED(g_mpDc->Commit());
}
static void MorphDrop() {
    for (auto* v : {&g_mpOld, &g_mpNew}) { for (auto& p : *v) Rel(p.s); v->clear(); }
    if (g_mpWnd) DestroyWindow(g_mpWnd);
    g_mpWnd = nullptr;
    Rel(g_mpRoot); Rel(g_mpTgt); Rel(g_mpDc); Rel(g_mpCtx); Rel(g_mpD3d);
}
static void MorphEnd() {
    g_stripA = 255;
    RedrawAll();  // the real windows are back under the overlay before it goes
    DwmFlush();
    MorphDrop();
    if (g_mpAgain) { g_mpAgain = false; PostThreadMessageW(g_threadId, g_msgReload, 0, 0); }
}
static LRESULT CALLBACK MorphProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == WM_TIMER) { KillTimer(h, 1); MorphEnd(); return 0; }
    return DefWindowProcW(h, m, w, l);
}
static bool MorphStart() {  // false: no graphics card or nothing on screen; the change is made at once
    if (!g_shown || !g_strips[0].hwnd) return false;
    static const ATOM cls = [] { WNDCLASSW wc{}; wc.lpfnWndProc = MorphProc; wc.hInstance = GetModuleHandle(nullptr); wc.lpszClassName = L"WhMorph"; return RegisterClassW(&wc); }();
    g_mpArea = MorphArea();
    IDXGIDevice* dx = nullptr;
    bool ok = cls && GpuMake(&g_mpD3d, &g_mpCtx, &dx, &g_mpDc);
    Rel(dx);
    if (ok) {
        g_mpWnd = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT | WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_NOREDIRECTIONBITMAP, L"WhMorph", L"", WS_POPUP, g_mpArea.left, g_mpArea.top,
                                  g_mpArea.right - g_mpArea.left, g_mpArea.bottom - g_mpArea.top, nullptr, nullptr, GetModuleHandle(nullptr), nullptr);
        ok = g_mpWnd && SetLayeredWindowAttributes(g_mpWnd, 0, 255, LWA_ALPHA) && SUCCEEDED(g_mpDc->CreateTargetForHwnd(g_mpWnd, TRUE, &g_mpTgt)) && SUCCEEDED(g_mpDc->CreateVisual(&g_mpRoot)) &&
             SUCCEEDED(g_mpTgt->SetRoot(g_mpRoot));
    }
    if (ok) { MorphShots(g_mpOld); ok = !g_mpOld.empty() && MorphScene(false); }
    if (!ok) { MorphDrop(); return false; }
    ShowWindow(g_mpWnd, SW_SHOWNOACTIVATE);
    DwmFlush();  // on screen before the old bar goes
    DwmFlush();
    g_stripA = 0;
    return true;
}
static void MorphGo() {
    const RECT now = MorphArea();
    RedrawAll();
    MorphShots(g_mpNew);
    SetWindowPos(g_mpWnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    if (!EqualRect(&now, &g_mpArea) || !MorphScene(true) || !SetTimer(g_mpWnd, 1, (UINT)(kMorphS * 1000) + 40, nullptr)) MorphEnd();  // a screen came or went: no change to play
}

// The bar keeps its place: its windows, and the space they reserve, can stay. Otherwise every maximised window would jump twice.
static bool SamePlace() {
    const std::wstring sd = StrSetting(L"barSide");
    if ((sd == L"right" ? 2 : sd == L"top" ? 1 : sd == L"bottom" ? 3 : 0) != g_s.barSide || (Wh_GetIntSetting(L"otherScreens") != 0) != g_s.otherScreens) return false;
    if (std::clamp((int)Wh_GetIntSetting(L"barWidth"), 20, 200) != g_s.barWidth || std::clamp((int)Wh_GetIntSetting(L"frameWidth"), 0, 100) != g_s.frameWidth) return false;
    if ((Wh_GetIntSetting(L"autoHide") != 0) != g_s.autoHide || (Wh_GetIntSetting(L"smartHide") != 0) != g_s.smartHide || (Wh_GetIntSetting(L"barBlur") != 0) != g_s.barBlur) return false;
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY), &mi);
    if (!EqualRect(&mi.rcMonitor, &g_mon)) return false;
    if (!g_s.otherScreens) return true;
    const auto o = OtherScreens();
    return o.size() == g_more.size() && std::equal(o.begin(), o.end(), g_more.begin(), [](auto& a, auto& b) { return a.first == b->mon && EqualRect(&a.second, &b->rc); });
}

static void Reload() {
    if (g_mpWnd) { g_mpAgain = true; return; }
    const bool soft = MorphStart();
    DestroyStrips(g_strips[0].hwnd && SamePlace(), g_s.hideTaskbar && Wh_GetIntSetting(L"hideTaskbar") != 0);
    LoadSettings();
    BuildStrips();
    WallApply();
    AutoColorsApply();
    TrailApply();
    VisApply();
    KeysApply();
    WidgetApply();
    DlApply();
    IdxEnsure();
    CopilotApply(g_s.copilotCtrl);
    QtHub();
    AltTabApply(g_s.swAltTab);
    if (soft) MorphGo();
}

static int HitTest(POINT p) {
    for (size_t i = 0; i < g_hits.size(); i++) if (PtInRect(&g_hits[i].r, p)) return (int)i;
    return -1;
}

// Win+key with scan codes, the Win key flagged extended and short gaps, as the shell expects from a real keyboard
static void SendChord(std::initializer_list<WORD> keys) {
    auto key = [](WORD k, bool up) {
        INPUT i{};
        i.type = INPUT_KEYBOARD;
        i.ki.wVk = k;
        i.ki.wScan = (WORD)MapVirtualKeyW(k, MAPVK_VK_TO_VSC);
        i.ki.dwFlags = (up ? KEYEVENTF_KEYUP : 0) | (k == VK_LWIN || k == VK_NEXT || k == VK_PRIOR || k == VK_LEFT || k == VK_RIGHT ? KEYEVENTF_EXTENDEDKEY : 0);
        UINT n = SendInput(1, &i, sizeof(INPUT));
        if (!n) Wh_Log(L"SendInput failed: %lu", GetLastError());
        Sleep(15);
    };
    for (WORD k : keys) key(k, false);
    for (auto it = std::rbegin(keys); it != std::rend(keys); ++it) key(*it, true);
}

static void SendWinKey(WORD vk) { SendChord({VK_LWIN, vk}); }

// Where a flyout opened by a corner goes: beside the sidebar for the left corners, against the edge for the right
static void CornerPanel(int kind, int c) {
    g_pinBoth = false;
    bool right = c == 1 || c == 3, bottom = c >= 2;
    int F = g_s.frameWidth;
    if (g_s.barHz) {  // a panel from a corner on the bar's row sits under (over) the bar, the others against the far edge
        int x = right ? g_mon.right - F - (int)kPanelW - 8 : g_mon.left + F + 8;
        bool onBar = bottom == (g_s.barSide == 3);
        TogglePanel(kind, 0, x, onBar ? 0 : bottom ? 2 : 1);
        return;
    }
    // Beside the bar when the corner is on its side, otherwise against the far edge
    int x = right == g_s.barRight ? -1 : right ? g_mon.right - F - (int)kPanelW - 8 : g_mon.left + F + 8;
    TogglePanel(kind, bottom ? g_mon.bottom : g_mon.top, x);
}

// ---------------------------------------------------------------- brightness flyout
// Windows only shows its own brightness popup for the keyboard keys (there is no call that raises it), so a swipe draws this
// small one instead: icon, level bar and number, at the bottom centre, gone after a moment. It is a layered window whose
// pixels carry their own alpha, so the rounded corners are smooth.
static HWND g_osd;
static LRESULT CALLBACK OsdProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == WM_TIMER) { KillTimer(h, 1); ShowWindow(h, SW_HIDE); return 0; }
    if (m == WM_MOUSEACTIVATE) return MA_NOACTIVATE;
    return DefWindowProcW(h, m, w, l);
}
static void OsdShow(int pct) {
    pct = std::clamp(pct, 0, 100);
    float sc = std::max(GetDpiForSystem() / 96.f, 1.f);
    int W = (int)(300 * sc), H = (int)(60 * sc);
    if (!g_osd) {
        g_osd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT, L"WhOsd", L"", WS_POPUP,
                                0, 0, 1, 1, nullptr, nullptr, GetModuleHandle(nullptr), nullptr);
        if (!g_osd) return;
    }
    void* bits = nullptr;
    BITMAPINFO bi{};
    bi.bmiHeader = {sizeof(BITMAPINFOHEADER), W, -H, 1, 32, BI_RGB};
    HDC screen = GetDC(nullptr), dc = CreateCompatibleDC(screen);
    HBITMAP bmp = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!bmp) { DeleteDC(dc); ReleaseDC(nullptr, screen); return; }
    HGDIOBJ oldBmp = SelectObject(dc, bmp);
    auto ch = [](float v) { return (int)std::clamp(v * 255.f, 0.f, 255.f); };
    COLORREF panel = RGB(0x2b, 0x2b, 0x33), track = RGB(0x58, 0x58, 0x64);
    auto lum = [&](D2D1_COLOR_F c) { return c.r * .3f + c.g * .6f + c.b * .1f; };
    D2D1_COLOR_F fc = lum(g_s.bg) > lum(g_s.accent) ? g_s.bg : g_s.accent;  // whichever shows on the dark panel
    COLORREF fill = RGB(ch(fc.r), ch(fc.g), ch(fc.b));
    RECT all{0, 0, W, H};
    HBRUSH pb = CreateSolidBrush(panel);
    FillRect(dc, &all, pb);
    DeleteObject(pb);
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, RGB(255, 255, 255));
    HFONT ic = CreateFontW(-(int)(22 * sc), 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0, ANTIALIASED_QUALITY, 0, L"Segoe Fluent Icons");
    HFONT tf = CreateFontW(-(int)(16 * sc), 0, 0, 0, FW_SEMIBOLD, 0, 0, 0, DEFAULT_CHARSET, 0, 0, ANTIALIASED_QUALITY, 0, g_font);
    HGDIOBJ of = SelectObject(dc, ic);
    RECT ir{(int)(16 * sc), 0, (int)(52 * sc), H};
    DrawTextW(dc, L"\xE706", -1, &ir, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    SelectObject(dc, tf);
    WCHAR num[8];
    swprintf_s(num, L"%d", pct);
    RECT nr{W - (int)(56 * sc), 0, W - (int)(14 * sc), H};
    DrawTextW(dc, num, -1, &nr, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
    SelectObject(dc, of);
    DeleteObject(ic);
    DeleteObject(tf);
    // the bar and the outer rounded edge, drawn per pixel with smooth coverage
    auto cov = [](float px, float py, float x0, float y0, float x1, float y1, float r) {
        float cx = (x0 + x1) / 2, cy = (y0 + y1) / 2, hx = (x1 - x0) / 2 - r, hy = (y1 - y0) / 2 - r;
        float dx = fabsf(px - cx) - hx, dy = fabsf(py - cy) - hy;
        float d = sqrtf(std::max(dx, 0.f) * std::max(dx, 0.f) + std::max(dy, 0.f) * std::max(dy, 0.f)) + std::min(std::max(dx, dy), 0.f) - r;
        return std::clamp(.5f - d, 0.f, 1.f);
    };
    float bx0 = 58 * sc, bx1 = W - 64 * sc, by = H / 2.f, bh = 6 * sc, fx = bx0 + (bx1 - bx0) * pct / 100.f;
    DWORD* px = (DWORD*)bits;
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++) {
            DWORD c = px[y * W + x];
            float r = (float)((c >> 16) & 255), g = (float)((c >> 8) & 255), b = (float)(c & 255);
            auto mix = [&](COLORREF k, float a) { r += (GetRValue(k) - r) * a; g += (GetGValue(k) - g) * a; b += (GetBValue(k) - b) * a; };
            mix(track, cov(x + .5f, y + .5f, bx0, by - bh / 2, bx1, by + bh / 2, bh / 2));
            if (pct > 0) mix(fill, cov(x + .5f, y + .5f, bx0, by - bh / 2, fx, by + bh / 2, bh / 2));
            float a = .96f * cov(x + .5f, y + .5f, 0, 0, (float)W, (float)H, 12 * sc);
            px[y * W + x] = ((DWORD)(a * 255) << 24) | ((DWORD)(r * a) << 16) | ((DWORD)(g * a) << 8) | (DWORD)(b * a);
        }
    POINT pos{(g_mon.left + g_mon.right - W) / 2, g_mon.bottom - H - (int)(90 * sc)}, src{0, 0};
    SIZE sz{W, H};
    BLENDFUNCTION bf{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(g_osd, screen, &pos, &sz, dc, &src, 0, &bf, ULW_ALPHA);
    SetWindowPos(g_osd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    SetTimer(g_osd, 1, 1500, nullptr);
    SelectObject(dc, oldBmp);
    DeleteObject(bmp);
    DeleteDC(dc);
    ReleaseDC(nullptr, screen);
}

// ---------------------------------------------------------------- download folders
// A file that finishes in the Downloads folder moves to <Downloads>\YYYY-MM-DD\<site>. The site is the page it was downloaded from, read from the
// Zone.Identifier stream that Chrome, Edge, Brave and Firefox write (Teams, Outlook, OneDrive and WhatsApp addresses are filed under the app's name, and
// files called "WhatsApp Image/Video/Audio ..." under WhatsApp); any other file without a source is left alone. Only files that appear after
// FrameShell started are touched. shortcut: polls the top of the folder every 3 s, sites come from the stream text as ASCII.
static volatile LONG g_dlGen;

static std::wstring DlSite(const std::wstring& file) {
    HANDLE h = CreateFileW((file + L":Zone.Identifier").c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE) return L"";
    char b[2048];
    DWORD n = 0;
    ReadFile(h, b, sizeof b - 1, &n, nullptr);
    CloseHandle(h);
    b[n] = 0;
    std::string z = b;
    for (const char* key : {"ReferrerUrl=", "HostUrl="}) {  // the page first, then the file's own address
        size_t p = z.find(key);
        if (p == std::string::npos) continue;
        p += strlen(key);
        std::string url = z.substr(p, z.find_first_of("\r\n", p) - p);
        size_t sch = url.find("://");
        if (sch == std::string::npos) continue;
        std::string host = url.substr(sch + 3);
        host = host.substr(0, host.find_first_of("/:?#"));
        if (host.starts_with("www.")) host.erase(0, 4);
        std::wstring w;
        for (char c : host) w += (isalnum((unsigned char)c) || c == '.' || c == '-') ? (WCHAR)tolower((unsigned char)c) : L'_';
        if (w.empty()) continue;
        // Microsoft apps and WhatsApp open their files through a web address: file them under the app, not the address
        static const std::pair<PCWSTR, PCWSTR> apps[] = {{L"whatsapp.", L"WhatsApp"}, {L"teams.", L"Teams"}, {L"outlook.", L"Outlook"}, {L"sharepoint.", L"SharePoint"},
                                                         {L"onedrive.", L"OneDrive"}, {L"office.", L"Office"}, {L"live.com", L"Microsoft"}, {L"t.me", L"Telegram"}, {L"telegram.", L"Telegram"},
                                                         {L"discord", L"Discord"}, {L"slack.", L"Slack"}, {L"zoom.", L"Zoom"}, {L"dropbox.", L"Dropbox"}, {L"drive.google.", L"Google Drive"},
                                                         {L"docs.google.", L"Google Docs"}, {L"mail.google.", L"Gmail"}, {L"notion.", L"Notion"}, {L"figma.", L"Figma"}};
        for (auto& a : apps) if (w.find(a.first) != std::wstring::npos) return a.second;
        return w;
    }
    // no address: Store apps and Windows record the app that wrote the file, as "<publisher>.<App>_<id>"
    {
        size_t p = z.find("LastWriterPackageFamilyName=");
        if (p != std::string::npos) {
            p += 28;
            std::string pf = z.substr(p, z.find_first_of("\r\n", p) - p);
            pf = pf.substr(0, pf.find('_'));
            if (size_t d = pf.find('.'); d != std::string::npos) pf.erase(0, d + 1);
            std::wstring w;
            for (char c : pf) if (isalnum((unsigned char)c)) w += (WCHAR)c;
            if (_wcsicmp(w.substr(0, 8).c_str(), L"whatsapp") == 0) return L"WhatsApp";
            if (!w.empty()) return w;
        }
    }
    return L"";
}

// the name of the place a file came from: its website or app, from the stream, else from a name WhatsApp gives its pictures, videos and voice notes
static std::wstring DlSource(const std::wstring& dir, const std::wstring& n) {
    std::wstring site = DlSite(dir + L"\\" + n);
    if (site.empty() && Lower(n).starts_with(L"whatsapp ")) site = L"WhatsApp";
    if (site.empty() && g_s.dlOther) site = L"Other";  // no address, no app name: filed together so nothing is left loose
    return site;
}


static DWORD WINAPI DlThread(LPVOID p) {
    auto* a = (std::pair<LONG, std::wstring>*)p;
    LONG gen = a->first;
    std::wstring root = a->second;
    delete a;
    FILETIME t0;
    GetSystemTimeAsFileTime(&t0);
    ULONGLONG start = FtU(t0);
    while (gen == g_dlGen) {
        Sleep(3000);
        FILETIME tn;
        GetSystemTimeAsFileTime(&tn);
        std::vector<std::wstring> names;
        WIN32_FIND_DATAW fd;
        HANDLE h = FindFirstFileW((root + L"\\*").c_str(), &fd);
        if (h == INVALID_HANDLE_VALUE) continue;
        do {
            if (fd.dwFileAttributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM)) continue;
            if (FtU(fd.ftCreationTime) < start || FtU(tn) - FtU(fd.ftLastWriteTime) < 30000000ULL) continue;  // older than we started, or still changing (3 s)
            std::wstring n = Lower(fd.cFileName);
            bool partial = false;
            for (PCWSTR e : {L".crdownload", L".part", L".tmp", L".download", L".opdownload"}) partial |= n.ends_with(e);
            if (!partial) names.push_back(fd.cFileName);
        } while (FindNextFileW(h, &fd));
        FindClose(h);
        for (auto& n : names) {
            std::wstring src = root + L"\\" + n;
            HANDLE f = CreateFileW(src.c_str(), GENERIC_READ, 0, nullptr, OPEN_EXISTING, 0, nullptr);  // fails while the browser still holds it
            if (f == INVALID_HANDLE_VALUE) continue;
            CloseHandle(f);
            std::wstring site = DlSource(root, n);
            if (site.empty()) continue;
            SYSTEMTIME st;
            GetLocalTime(&st);
            WCHAR day[16];
            swprintf_s(day, L"%04d-%02d-%02d", st.wYear, st.wMonth, st.wDay);
            std::wstring dir = root + L"\\" + (g_s.dlSiteFirst ? site + L"\\" + day : std::wstring(day) + L"\\" + site);
            SHCreateDirectoryExW(nullptr, dir.c_str(), nullptr);
            size_t dot = n.find_last_of(L'.');
            std::wstring stem = dot == std::wstring::npos || dot == 0 ? n : n.substr(0, dot), ext = stem.size() == n.size() ? L"" : n.substr(dot);
            std::wstring dst = dir + L"\\" + n;
            for (int i = 2; GetFileAttributesW(dst.c_str()) != INVALID_FILE_ATTRIBUTES && i < 1000; i++) dst = dir + L"\\" + stem + L" (" + std::to_wstring(i) + L")" + ext;
            MoveFileExW(src.c_str(), dst.c_str(), 0);
        }
    }
    return 0;
}

static void DlApply() {
    InterlockedIncrement(&g_dlGen);  // stops the previous thread, if any
    if (!g_s.dlOrg) return;
    std::wstring root = g_s.dlRoot;
    if (root.empty()) {
        PWSTR k = nullptr;
        if (SUCCEEDED(SHGetKnownFolderPath(FOLDERID_Downloads, 0, nullptr, &k))) { root = k; CoTaskMemFree(k); }
    }
    while (!root.empty() && root.back() == L'\\') root.pop_back();
    if (root.empty()) return;
    if (HANDLE t = CreateThread(nullptr, 0, DlThread, new std::pair<LONG, std::wstring>(g_dlGen, root), 0, nullptr)) CloseHandle(t);
}

// ---------------------------------------------------------------- cursor trail
// A click-through layered window that follows the pointer: the last few hundred milliseconds of positions, drawn as a line that
// thins and fades towards the tail. The window is only as big as the line, so a still pointer costs one GetCursorPos per tick.
static HWND g_trail;
struct TrailPt { POINT p; ULONGLONG t; };
static std::vector<TrailPt> g_trailPts;
static ID2D1StrokeStyle* g_tFlat;
static ID2D1PathGeometry* g_tArrow;  // the pointer shape of the ghost style, tip at 0,0
static HDC g_tDc;
static HBITMAP g_tBmp;
static HGDIOBJ g_tOld;
static int g_tCapW, g_tCapH;
static ID2D1DCRenderTarget* g_tRt;
static void TrailSurfaceFree() {
    Rel(g_tRt);
    if (g_tDc) { SelectObject(g_tDc, g_tOld); DeleteDC(g_tDc); g_tDc = nullptr; }
    if (g_tBmp) { DeleteObject(g_tBmp); g_tBmp = nullptr; }
    g_tCapW = g_tCapH = 0;
}
static void TrailTick() {
    const ULONGLONG now = (ULONGLONG)NowMs();
    POINT c;
    bool moved = GetCursorPos(&c) && (g_trailPts.empty() || c.x != g_trailPts.back().p.x || c.y != g_trailPts.back().p.y);
    if (moved) g_trailPts.push_back({c, now});
    size_t drop = 0;
    while (drop < g_trailPts.size() && now - g_trailPts[drop].t > (ULONGLONG)g_s.trailMs) drop++;
    g_trailPts.erase(g_trailPts.begin(), g_trailPts.begin() + drop);
    // moving: one step per screen refresh from the frame pump; at rest a timer only watches for the pointer to start
    const bool run = moved || g_trailPts.size() >= 2;
    if (run != g_trailRun) {
        g_trailRun = run;
        if (run) { KillTimer(g_trail, 1); FrameKick(); } else SetTimer(g_trail, 1, 15, nullptr);
    }
    if (g_trailPts.size() < 2) { if (IsWindowVisible(g_trail)) ShowWindow(g_trail, SW_HIDE); return; }
    const float gs = g_s.trailW / 6.f;  // ghost size: 1 at the default thickness
    int pad = g_s.trailStyle == 1 ? (int)(22 * gs) + 2 : g_s.trailStyle == 2 ? g_s.trailW * 2 + 4 : g_s.trailStyle == 3 || g_s.trailStyle == 4 || g_s.trailStyle == 7 || g_s.trailStyle == 10 || g_s.trailStyle >= 11 ? (int)(44 * gs) + 8 : g_s.trailStyle == 6 || g_s.trailStyle == 8 ? g_s.trailW * 2 + 6 : g_s.trailStyle == 9 ? g_s.trailW * 2 + 14 : g_s.trailW + 2;
    RECT b{g_trailPts[0].p.x, g_trailPts[0].p.y, g_trailPts[0].p.x, g_trailPts[0].p.y};
    for (auto& q : g_trailPts) { b.left = std::min(b.left, q.p.x); b.right = std::max(b.right, q.p.x); b.top = std::min(b.top, q.p.y); b.bottom = std::max(b.bottom, q.p.y); }
    InflateRect(&b, pad, pad);
    int W = b.right - b.left, H = b.bottom - b.top;
    HDC screen = GetDC(nullptr);
    if (W > g_tCapW || H > g_tCapH) {  // grow the one surface (with room to spare) instead of making one per frame
        TrailSurfaceFree();
        const int cw = std::max(W, 512) + 128, ch = std::max(H, 512) + 128;
        void* bits = nullptr;
        BITMAPINFO bi{};
        bi.bmiHeader = {sizeof(BITMAPINFOHEADER), cw, -ch, 1, 32, BI_RGB};
        g_tDc = CreateCompatibleDC(screen);
        g_tBmp = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
        if (g_tBmp) {
            g_tOld = SelectObject(g_tDc, g_tBmp);
            g_tCapW = cw; g_tCapH = ch;
        }
    }
    HDC dc = g_tDc;
    if (g_tBmp) {
        if (!g_tRt) {
            D2D1_RENDER_TARGET_PROPERTIES rp = D2D1::RenderTargetProperties(D2D1_RENDER_TARGET_TYPE_DEFAULT,
                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED), 96.f, 96.f);
            g_d2d->CreateDCRenderTarget(&rp, &g_tRt);
        }
        ID2D1DCRenderTarget* rt = g_tRt;
        if (rt) {
            RECT rc{0, 0, W, H};
            rt->BindDC(dc, &rc);
            ID2D1SolidColorBrush* br = nullptr;
            rt->CreateSolidColorBrush(g_s.trailAccent ? g_s.accent : g_s.trailCol, &br);
            if (!g_tFlat) {
                D2D1_STROKE_STYLE_PROPERTIES fp = D2D1::StrokeStyleProperties(D2D1_CAP_STYLE_FLAT, D2D1_CAP_STYLE_FLAT, D2D1_CAP_STYLE_FLAT, D2D1_LINE_JOIN_ROUND);
                g_d2d->CreateStrokeStyle(fp, nullptr, 0, &g_tFlat);
            }
            if (br) {
                rt->BeginDraw();
                rt->Clear(D2D1::ColorF(0, 0.f));
                if (g_s.trailStyle == 1 && !g_tArrow && SUCCEEDED(g_d2d->CreatePathGeometry(&g_tArrow))) {
                    ID2D1GeometrySink* gk = nullptr;
                    if (SUCCEEDED(g_tArrow->Open(&gk))) {
                        const D2D1_POINT_2F a[] = {{0, 17}, {4, 13}, {7, 20}, {10, 19}, {7, 12}, {12, 12}};
                        gk->BeginFigure(D2D1::Point2F(0, 0), D2D1_FIGURE_BEGIN_FILLED);
                        gk->AddLines(a, ARRAYSIZE(a));
                        gk->EndFigure(D2D1_FIGURE_END_CLOSED);
                        gk->Close();
                        gk->Release();
                    }
                }
                // Line, rainbow, neon, lightning and comet are drawn as a few long flat-capped strokes. One stroke per tiny segment with
                // round caps blended each joint twice, which showed up as a string of beads.
                const bool smooth = g_s.trailStyle == 0 || g_s.trailStyle == 5 || g_s.trailStyle == 6 || g_s.trailStyle == 8 || g_s.trailStyle == 9;
                if (smooth) {
                    std::vector<D2D1_POINT_2F> sp;  // the path, relative to the layer; the bolt keeps a point every ~12 px and jitters it
                    std::vector<float> sage;        // the age of each point, 0 new .. 1 old
                    for (size_t k = 0; k < g_trailPts.size(); k++) {
                        D2D1_POINT_2F q = D2D1::Point2F((float)(g_trailPts[k].p.x - b.left), (float)(g_trailPts[k].p.y - b.top));
                        const float ag = std::clamp((float)(now - g_trailPts[k].t) / g_s.trailMs, 0.f, 1.f);
                        if (g_s.trailStyle == 8) {
                            if (!sp.empty() && k + 1 < g_trailPts.size() && hypot(q.x - sp.back().x, q.y - sp.back().y) < 12.f) continue;
                            if (k > 0 && k + 1 < g_trailPts.size()) {
                                const unsigned hs = (unsigned)(k * 2654435761u) ^ (unsigned)(now / 55) * 40503u;
                                const float jj = (((hs >> 8) & 255) / 127.5f - 1.f) * 5.f * (1.f - ag);
                                const float dx = (float)(g_trailPts[k + 1].p.x - g_trailPts[k - 1].p.x), dy = (float)(g_trailPts[k + 1].p.y - g_trailPts[k - 1].p.y), ln = std::max(1.f, (float)hypot(dx, dy));
                                q.x += -dy / ln * jj;
                                q.y += dx / ln * jj;
                            }
                        }
                        sp.push_back(q);
                        sage.push_back(ag);
                    }
                    const size_t np = sp.size();
                    const size_t runs = np < 2 ? 0 : std::min<size_t>(g_s.trailStyle == 8 ? 12 : 48, np - 1);
                    for (size_t r = 0; r < runs; r++) {
                        const size_t s = (np - 1) * r / runs, e = (np - 1) * (r + 1) / runs, m = (s + e) / 2;
                        const float f = 1.f - sage[m], w = std::max(g_s.trailW * f, 1.f);
                        ID2D1PathGeometry* pg = nullptr;
                        ID2D1GeometrySink* sk = nullptr;
                        if (FAILED(g_d2d->CreatePathGeometry(&pg)) || FAILED(pg->Open(&sk))) { if (pg) pg->Release(); continue; }
                        sk->BeginFigure(sp[s], D2D1_FIGURE_BEGIN_HOLLOW);
                        for (size_t k = s + 1; k <= e; k++) sk->AddLine(sp[k]);
                        sk->EndFigure(D2D1_FIGURE_END_OPEN);
                        sk->Close();
                        sk->Release();
                        if (g_s.trailStyle == 6) {  // neon: a wide soft halo, a bright body and a white-hot core, in the trail colour
                            br->SetColor(g_s.trailAccent ? g_s.accent : g_s.trailCol);
                            br->SetOpacity(f * .18f);
                            rt->DrawGeometry(pg, br, w * 3.2f + 2.f, g_tFlat);
                            br->SetOpacity(f * .45f);
                            rt->DrawGeometry(pg, br, w * 1.6f, g_tFlat);
                            br->SetColor(D2D1::ColorF(1.f, 1.f, 1.f));
                            br->SetOpacity(f * .95f);
                            rt->DrawGeometry(pg, br, std::max(w * .35f, 1.f), g_tFlat);
                        } else if (g_s.trailStyle == 8) {  // lightning: a violet glow and a white-blue crackling core
                            br->SetColor(D2D1::ColorF(.5f, .55f, 1.f));
                            br->SetOpacity(f * .22f);
                            rt->DrawGeometry(pg, br, g_s.trailW * .9f + 3.f, g_tFlat);
                            br->SetColor(D2D1::ColorF(.8f, .9f, 1.f));
                            br->SetOpacity(f);
                            rt->DrawGeometry(pg, br, std::max(g_s.trailW * .22f * (.4f + .6f * f), 1.1f), g_tFlat);
                        } else if (g_s.trailStyle == 9) {  // comet: a pale blue tail that thins to nothing
                            br->SetColor(D2D1::ColorF(.55f, .75f, 1.f));
                            br->SetOpacity(f * .22f);
                            rt->DrawGeometry(pg, br, w * 2.4f, g_tFlat);
                            br->SetColor(D2D1::ColorF(.88f, .95f, 1.f));
                            br->SetOpacity(f * .85f);
                            rt->DrawGeometry(pg, br, w * .9f, g_tFlat);
                        } else if (g_s.trailStyle == 5) {  // rainbow: the hue runs along the ribbon and slowly rolls
                            const float hue = fmodf(s * 5.f + (float)(now % 100000) / 9.f, 360.f) / 60.f;
                            const int hi = (int)hue % 6;
                            const float fr = hue - floorf(hue), up = fr, dn = 1.f - fr;
                            const float rgb[6][3] = {{1, up, 0}, {dn, 1, 0}, {0, 1, up}, {0, dn, 1}, {up, 0, 1}, {1, 0, dn}};
                            br->SetColor(D2D1::ColorF(rgb[hi][0], rgb[hi][1], rgb[hi][2]));
                            br->SetOpacity(f * .95f);
                            rt->DrawGeometry(pg, br, w, g_tFlat);
                        } else {
                            if (g_s.trailGrad) {  // accent at the pointer, the text colour at the tail
                                D2D1_COLOR_F h = g_s.trailAccent ? g_s.accent : g_s.trailCol, t = g_s.text;
                                br->SetColor(D2D1::ColorF(t.r + (h.r - t.r) * f, t.g + (h.g - t.g) * f, t.b + (h.b - t.b) * f));
                            }
                            br->SetOpacity(f * .9f);
                            rt->DrawGeometry(pg, br, w, g_tFlat);
                        }
                        pg->Release();
                    }
                    if (g_s.trailStyle == 6 && np) {  // a round, glowing head instead of the flat end
                        const D2D1_POINT_2F hp = sp.back();
                        br->SetColor(g_s.trailAccent ? g_s.accent : g_s.trailCol);
                        br->SetOpacity(.18f);
                        rt->FillEllipse(D2D1::Ellipse(hp, g_s.trailW * 1.6f + 1.f, g_s.trailW * 1.6f + 1.f), br);
                        br->SetOpacity(.45f);
                        rt->FillEllipse(D2D1::Ellipse(hp, g_s.trailW * .8f, g_s.trailW * .8f), br);
                        br->SetColor(D2D1::ColorF(1.f, 1.f, 1.f));
                        br->SetOpacity(.95f);
                        rt->FillEllipse(D2D1::Ellipse(hp, std::max(g_s.trailW * .18f, 1.f), std::max(g_s.trailW * .18f, 1.f)), br);
                    }
                    if (g_s.trailStyle == 9 && np) {  // the bright head and a few stars left in the wake
                        br->SetColor(D2D1::ColorF(.7f, .85f, 1.f));
                        br->SetOpacity(.3f);
                        rt->FillEllipse(D2D1::Ellipse(sp.back(), g_s.trailW * 1.3f, g_s.trailW * 1.3f), br);
                        br->SetColor(D2D1::ColorF(1.f, 1.f, 1.f));
                        br->SetOpacity(1.f);
                        rt->FillEllipse(D2D1::Ellipse(sp.back(), g_s.trailW * .55f, g_s.trailW * .55f), br);
                        for (size_t k = 3; k + 1 < np; k += 4) {
                            const unsigned hs = (unsigned)(k * 2654435761u) ^ (unsigned)(now / 90) * 97u;
                            const float tw = ((hs >> 8) & 255) / 255.f, ox2 = (((hs >> 16) & 255) / 127.5f - 1.f) * g_s.trailW * 1.6f, oy2 = (((hs >> 24) & 255) / 127.5f - 1.f) * g_s.trailW * 1.6f;
                            br->SetOpacity((1.f - sage[k]) * (.4f + .6f * tw));
                            rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(sp[k].x + ox2, sp[k].y + oy2), 1.1f + tw, 1.1f + tw), br);
                        }
                    }
                }
                POINT last = g_trailPts.back().p;
                for (size_t i = smooth ? 0 : g_trailPts.size() - 1; i >= 1; i--) {
                    float f = 1.f - (float)(now - g_trailPts[i].t) / g_s.trailMs;  // 1 at the pointer, 0 at the tail
                    f = std::clamp(f, 0.f, 1.f);
                    if (g_s.trailStyle == 1) {  // a copy every 16 px along the path, smaller and fainter towards the tail
                        POINT q = g_trailPts[i].p;
                        if (g_tArrow && hypot((double)(q.x - last.x), (double)(q.y - last.y)) >= 16 * gs) {
                            last = q;
                            br->SetOpacity(f * .8f);
                            float sc = gs * (.4f + .6f * f);
                            rt->SetTransform(D2D1::Matrix3x2F::Scale(sc, sc) * D2D1::Matrix3x2F::Translation((float)(q.x - b.left), (float)(q.y - b.top)));
                            rt->FillGeometry(g_tArrow, br);
                        }
                        continue;
                    }
                    if (g_s.trailStyle == 2) {  // rocket exhaust: a flickering flame, white-hot at the pointer, orange, then red and grey smoke at the tail
                        const POINT a = g_trailPts[i - 1].p, z = g_trailPts[i].p;
                        const float fa = std::clamp(1.f - (float)(now - g_trailPts[i - 1].t) / g_s.trailMs, 0.f, 1.f);
                        const float dx = (float)(z.x - a.x), dy = (float)(z.y - a.y), len = std::max(1.f, (float)hypot(dx, dy)), nx = -dy / len, ny = dx / len;
                        const float step = std::max(2.f, g_s.trailW * .45f);
                        const int n = std::min(40, (int)ceilf(len / step));
                        for (int k = 0; k < std::max(n, 1); k++) {
                            const float u = (k + .5f) / std::max(n, 1), ff = fa + (f - fa) * u;
                            const unsigned hsh = (unsigned)(i * 2654435761u + k * 40503u + (unsigned)(now / 45) * 97u);
                            const float jr = ((hsh >> 8) & 255) / 127.5f - 1.f, jr2 = ((hsh >> 16) & 255) / 127.5f - 1.f;
                            const float spread = (1.f - ff) * g_s.trailW * .9f;
                            const float px = a.x + dx * u + nx * jr * spread - b.left, py = a.y + dy * u + ny * jr * spread - b.top;
                            float rad = g_s.trailW * (.25f + .75f * ff) * (.8f + .25f * jr2);
                            D2D1_COLOR_F col;
                            if (ff > .72f) col = D2D1::ColorF(1.f, .96f, .7f);
                            else if (ff > .4f) col = D2D1::ColorF(1.f, .58f, .12f);
                            else if (ff > .16f) col = D2D1::ColorF(.9f, .22f, .1f);
                            else { col = D2D1::ColorF(.5f, .5f, .55f); rad *= 1.25f; }
                            br->SetColor(col);
                            br->SetOpacity(ff > .16f ? std::min(1.f, ff * 1.3f) * .85f : ff * 2.2f * .35f);
                            rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(px, py), rad, rad), br);
                        }
                        continue;
                    }
                    if (g_s.trailStyle == 7 || g_s.trailStyle == 10) {  // fire embers that cool into smoke, and falling hearts and confetti
                        const POINT q = g_trailPts[i].p;
                        const float gap = (g_s.trailStyle == 7 ? 2.5f : 9.f) * gs;
                        if (hypot((double)(q.x - last.x), (double)(q.y - last.y)) < gap) continue;
                        last = q;
                        const unsigned hs = (unsigned)(q.x * 73856093) ^ (unsigned)(q.y * 19349663) ^ (unsigned)(i * 2654435761u);
                        const float r1 = (hs & 255) / 255.f, r2 = ((hs >> 8) & 255) / 255.f, r3 = ((hs >> 16) & 255) / 255.f, age = 1.f - f;
                        const float bx = (float)(q.x - b.left), by = (float)(q.y - b.top);
                        if (g_s.trailStyle == 7) {
                            const float px = bx + (r2 - .5f) * 8.f * gs + sinf(age * 9.f + r3 * 6.28f) * 3.f * gs, py = by - age * 38.f * gs;
                            if (age < .5f) {  // ember: yellow, then orange, then red, shrinking
                                const float k = age / .5f, rad = gs * (3.f + 3.f * r1) * (1.f - k * .7f);
                                br->SetColor(D2D1::ColorF(1.f, 1.f - .62f * k, .35f - .3f * k));
                                br->SetOpacity(.18f);
                                rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(px, py), rad * 2.2f, rad * 2.2f), br);
                                br->SetOpacity(.95f);
                                rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(px, py), rad, rad), br);
                            } else {  // smoke: grey, growing and fading
                                const float k = (age - .5f) / .5f, rad = gs * (2.f + 7.f * k);
                                br->SetColor(D2D1::ColorF(.55f, .55f, .6f));
                                br->SetOpacity((1.f - k) * .3f);
                                rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(px, py), rad, rad), br);
                            }
                        } else {
                            const float px = bx + sinf(age * 7.f + r3 * 6.28f) * 5.f * gs, py = by + age * 34.f * gs, sz = gs * (4.5f + 3.f * r1);
                            static const float pal[6][3] = {{1.f, .35f, .5f}, {1.f, .8f, .2f}, {.4f, .85f, 1.f}, {.6f, .5f, 1.f}, {.5f, 1.f, .6f}, {1.f, .55f, .25f}};
                            const float* c = pal[(int)(r2 * 5.99f)];
                            br->SetColor(D2D1::ColorF(c[0], c[1], c[2]));
                            br->SetOpacity(f * .95f);
                            if (r1 < .5f) {  // a heart
                                ID2D1PathGeometry* hg = nullptr;
                                ID2D1GeometrySink* hk = nullptr;
                                if (SUCCEEDED(g_d2d->CreatePathGeometry(&hg)) && SUCCEEDED(hg->Open(&hk))) {
                                    hk->BeginFigure(D2D1::Point2F(px, py + sz * .9f), D2D1_FIGURE_BEGIN_FILLED);
                                    hk->AddBezier(D2D1::BezierSegment(D2D1::Point2F(px - sz * 1.4f, py + sz * .1f), D2D1::Point2F(px - sz * 1.1f, py - sz * 1.1f), D2D1::Point2F(px, py - sz * .35f)));
                                    hk->AddBezier(D2D1::BezierSegment(D2D1::Point2F(px + sz * 1.1f, py - sz * 1.1f), D2D1::Point2F(px + sz * 1.4f, py + sz * .1f), D2D1::Point2F(px, py + sz * .9f)));
                                    hk->EndFigure(D2D1_FIGURE_END_CLOSED);
                                    hk->Close();
                                    rt->FillGeometry(hg, br);
                                }
                                if (hk) hk->Release();
                                if (hg) hg->Release();
                            } else {  // a tumbling bit of confetti
                                rt->SetTransform(D2D1::Matrix3x2F::Rotation(age * 400.f * (r3 - .5f) + r1 * 180.f, D2D1::Point2F(px, py)));
                                rt->FillRectangle(D2D1::RectF(px - sz * .7f, py - sz * .35f, px + sz * .7f, py + sz * .35f), br);
                                rt->SetTransform(D2D1::Matrix3x2F::Identity());
                            }
                        }
                        continue;
                    }
                    if (g_s.trailStyle >= 11 && g_s.trailStyle <= 15) {  // snow, petals, matrix rain, music notes and retro pixels
                        const POINT q = g_trailPts[i].p;
                        const float gap = (g_s.trailStyle == 13 ? 5.f : g_s.trailStyle == 15 ? 6.f : 9.f) * gs;
                        if (hypot((double)(q.x - last.x), (double)(q.y - last.y)) < gap) continue;
                        last = q;
                        const unsigned hs = (unsigned)(q.x * 73856093) ^ (unsigned)(q.y * 19349663) ^ (unsigned)(i * 2654435761u);
                        const float r1 = (hs & 255) / 255.f, r2 = ((hs >> 8) & 255) / 255.f, r3 = ((hs >> 16) & 255) / 255.f, age = 1.f - f;
                        const float bx = (float)(q.x - b.left), by = (float)(q.y - b.top);
                        if (g_s.trailStyle == 11) {  // snow: round flakes and six-armed crystals sinking slowly
                            const float px = bx + sinf(age * 6.f + r3 * 6.28f) * 6.f * gs, py = by + age * 30.f * gs, sz = gs * (2.f + 3.f * r1);
                            br->SetColor(D2D1::ColorF(.92f, .97f, 1.f));
                            br->SetOpacity(f * .9f);
                            if (r2 < .5f) rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(px, py), sz * .6f, sz * .6f), br);
                            else for (int k = 0; k < 3; k++) {
                                const float an = k * 1.0471976f + age * 2.f;
                                rt->DrawLine(D2D1::Point2F(px - cosf(an) * sz, py - sinf(an) * sz), D2D1::Point2F(px + cosf(an) * sz, py + sinf(an) * sz), br, 1.2f);
                            }
                        } else if (g_s.trailStyle == 12) {  // cherry blossom petals tumbling down
                            const float px = bx + sinf(age * 5.f + r3 * 6.28f) * 9.f * gs, py = by + age * 32.f * gs, sz = gs * (3.f + 2.f * r1);
                            br->SetColor(r2 < .35f ? D2D1::ColorF(1.f, .72f, .82f) : r2 < .7f ? D2D1::ColorF(1.f, .86f, .91f) : D2D1::ColorF(.97f, .6f, .76f));
                            br->SetOpacity(f * .9f);
                            rt->SetTransform(D2D1::Matrix3x2F::Rotation(age * 300.f * (r3 - .5f) + r1 * 180.f, D2D1::Point2F(px, py)));
                            rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(px, py), sz * 1.3f, sz * .7f), br);
                            rt->SetTransform(D2D1::Matrix3x2F::Identity());
                        } else if (g_s.trailStyle == 13) {  // matrix rain: a bright head and a green streak falling
                            const float px = bx + (r2 - .5f) * 8.f * gs, py = by + age * 44.f * gs;
                            for (int k = 0; k < 3; k++) {
                                br->SetColor(k == 0 ? D2D1::ColorF(.8f, 1.f, .85f) : D2D1::ColorF(.1f, .9f, .35f));
                                br->SetOpacity(f * (1.f - k * .3f));
                                const float y0 = py - k * 7.f * gs;
                                rt->FillRectangle(D2D1::RectF(px - gs * 1.1f, y0 - gs * 2.6f, px + gs * 1.1f, y0 + gs * 2.6f), br);
                            }
                        } else if (g_s.trailStyle == 14) {  // music notes floating up
                            const float px = bx + (r2 - .5f) * 10.f * gs + sinf(age * 5.f + r3 * 6.28f) * 4.f * gs, py = by - age * 36.f * gs, sz = gs * (3.5f + 2.f * r1);
                            br->SetColor(r3 < .25f ? D2D1::ColorF(.75f, .6f, 1.f) : r3 < .5f ? D2D1::ColorF(.5f, .85f, 1.f) : r3 < .75f ? D2D1::ColorF(1.f, .75f, .4f) : D2D1::ColorF(.6f, 1.f, .7f));
                            br->SetOpacity(f * .95f);
                            rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(px, py), sz * .7f, sz * .5f), br);
                            rt->DrawLine(D2D1::Point2F(px + sz * .65f, py), D2D1::Point2F(px + sz * .65f, py - sz * 2.4f), br, 1.4f);
                            if (r1 < .5f) rt->DrawLine(D2D1::Point2F(px + sz * .65f, py - sz * 2.4f), D2D1::Point2F(px + sz * 1.6f, py - sz * 1.5f), br, 1.4f);
                        } else {  // retro pixels: square blocks in arcade colours, snapped to a grid
                            static const float pal[6][3] = {{1.f, .3f, .5f}, {1.f, .85f, .2f}, {.3f, .9f, 1.f}, {.55f, .4f, 1.f}, {.4f, 1.f, .5f}, {1.f, .55f, .2f}};
                            const float cell = 4.f * gs, px = floorf((bx + (r2 - .5f) * 12.f * gs) / cell) * cell, py = floorf((by + (r3 - .5f) * 12.f * gs + age * 8.f * gs) / cell) * cell;
                            const float* c = pal[(int)(r1 * 5.99f)];
                            br->SetColor(D2D1::ColorF(c[0], c[1], c[2]));
                            br->SetOpacity(f * .95f);
                            rt->FillRectangle(D2D1::RectF(px, py, px + cell - 1.f, py + cell - 1.f), br);
                        }
                        continue;
                    }
                    if (g_s.trailStyle >= 3 && g_s.trailStyle <= 4) {  // sparkle dust and bubbles: one small thing every few pixels, drifting as it ages
                        const POINT q = g_trailPts[i].p;
                        const float gap = (g_s.trailStyle == 3 ? 5.f : 15.f) * gs;
                        if (hypot((double)(q.x - last.x), (double)(q.y - last.y)) < gap) continue;
                        last = q;
                        const unsigned hs = (unsigned)(q.x * 73856093) ^ (unsigned)(q.y * 19349663) ^ (unsigned)(i * 2654435761u);
                        const float r1 = (hs & 255) / 255.f, r2 = ((hs >> 8) & 255) / 255.f, r3 = ((hs >> 16) & 255) / 255.f, age = 1.f - f;
                        const float px = (float)(q.x - b.left) + (r2 - .5f) * 10.f * gs, base = (float)(q.y - b.top);
                        if (g_s.trailStyle == 3) {  // fairy dust: twinkling four-point stars that sink slowly
                            const float py = base + age * 22.f * gs, sz = gs * (3.f + 5.f * r1) * (.4f + .6f * f);
                            const float tw = .55f + .45f * sinf((float)(now % 100000) / 55.f + r3 * 6.28f);
                            br->SetColor(r3 < .4f ? D2D1::ColorF(1.f, .93f, .55f) : r3 < .75f ? D2D1::ColorF(1.f, 1.f, 1.f) : D2D1::ColorF(1.f, .7f, .9f));
                            br->SetOpacity(f * tw);
                            rt->DrawLine(D2D1::Point2F(px - sz, py), D2D1::Point2F(px + sz, py), br, 1.4f);
                            rt->DrawLine(D2D1::Point2F(px, py - sz), D2D1::Point2F(px, py + sz), br, 1.4f);
                            rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(px, py), sz * .35f, sz * .35f), br);
                        } else {  // bubbles: thin rings with a glint that rise and wobble
                            const float py = base - age * 28.f * gs, rad = gs * (3.f + 6.f * r1), wob = sinf(age * 9.f + r3 * 6.28f) * 3.f * gs;
                            br->SetColor(D2D1::ColorF(.7f, .92f, 1.f));
                            br->SetOpacity(f * .75f);
                            rt->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(px + wob, py), rad, rad), br, 1.3f);
                            br->SetOpacity(f * .9f);
                            rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(px + wob - rad * .35f, py - rad * .35f), rad * .16f, rad * .16f), br);
                        }
                        continue;
                    }
                }
                rt->SetTransform(D2D1::Matrix3x2F::Identity());
                if (rt->EndDraw() == (HRESULT)D2DERR_RECREATE_TARGET) Rel(g_tRt);
                br->Release();
            }
        }
        POINT pos{b.left, b.top}, src{0, 0};
        SIZE sz{W, H};
        BLENDFUNCTION bf{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        UpdateLayeredWindow(g_trail, screen, &pos, &sz, dc, &src, 0, &bf, ULW_ALPHA);
        if (!IsWindowVisible(g_trail)) SetWindowPos(g_trail, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    }
    ReleaseDC(nullptr, screen);
}
static LRESULT CALLBACK TrailProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == WM_TIMER) { TrailTick(); return 0; }
    if (m == WM_MOUSEACTIVATE) return MA_NOACTIVATE;
    return DefWindowProcW(h, m, w, l);
}
static void TrailApply() {
    if (g_s.trail) {
        if (!g_trail) g_trail = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT, L"WhTrail", L"", WS_POPUP,
                                                0, 0, 1, 1, nullptr, nullptr, GetModuleHandle(nullptr), nullptr);
        if (g_trail) { g_trailRun = false; SetTimer(g_trail, 1, 15, nullptr); }
    } else if (g_trail) {
        KillTimer(g_trail, 1);
        g_trailRun = false;
        ShowWindow(g_trail, SW_HIDE);
        g_trailPts.clear();
        TrailSurfaceFree();  // a few MB that only the trail uses
    }
}

// ---------------------------------------------------------------- window switcher
// A full-screen overlay of the open windows (most recent first) in one of four styles, driven by one spring: `pos` is the
// card in the middle, as a fraction. A three-finger swipe moves the target with the fingers (live scrub) and lifting picks
// the card in the middle; a single step (tap, four fingers, keyboard-less actions) moves one card and picks after a pause.
struct IVdm : IUnknown { virtual HRESULT STDMETHODCALLTYPE IsWindowOnCurrentVirtualDesktop(HWND, BOOL*) = 0; };
struct SwCard {
    HWND win = nullptr;
    HTHUMBNAIL th = nullptr;
    HICON icon = nullptr;
    std::wstring title;
    float srcW = 16, srcH = 10;
};
struct SwGeo { float x = 0, y = 0, w = 0, h = 0, op = 0; };
static HWND g_sw;
static std::vector<SwCard> g_swc;
static std::vector<int> g_swZ;  // the cards in thumbnail registration order (bottom first)
static float g_swPos, g_swVel, g_swTarget, g_swOpen, g_swOpenV, g_swBg;
static float g_swMorph, g_swMorphV;  // 0..1: the picked card growing into its real window
static int g_swPick = -1;
static RECT g_swTo;  // that window's visible rect, relative to the overlay
static bool g_swClosing, g_swScrub;
static bool g_swGestDone;  // this swipe has picked or cancelled already: fingers still on the pad must not open the switcher again
static ULONGLONG g_swCloseUs;  // when the pick was made, from the performance counter (GetTickCount64 moves in 15 ms steps)
static bool g_swViaAlt;  // opened by Alt+Tab: it may have a style of its own
static int g_swStyleNow;  // the style of the switcher that is up
static ULONGLONG g_swLastUs, g_swCloseAt;
static HDC g_swMem;
static HBITMAP g_swBmp;
static HFONT g_swFont, g_swBold;
static int g_swW, g_swH, g_swAlpha = -1;
static void SwCommit();

static int SwIdx(float v) {
    int n = (int)g_swc.size(), i = (int)lroundf(v);
    return n ? ((i % n) + n) % n : 0;
}
// the card's place relative to the middle, around the ring of windows; two windows do not wrap
static float SwOff(int i, float pos) {
    int n = (int)g_swc.size();
    float d = i - pos;
    return n > 2 ? d - n * floorf(d / n + .5f) : d;
}
enum { SW_STRIP = 2, SW_TUNNEL = 7, SW_ORBIT, SW_WHEEL, SW_STAIRS, SW_SPOTLIGHT, SW_SIDE, SW_CINEMA, SW_DUO, SW_GRID, SW_MOSAIC, SW_LIST, SW_DOCK };
static bool SwIcons() { return g_swStyleNow == SW_STRIP || g_swStyleNow == SW_DOCK; }  // app icons only, no previews
// the card's place in the ring counted from lo, and how visible it is: it fades out halfway between two resting places, where it jumps to the other end
static float SwSpan(int i, float pos, int n, float lo, float& fade) {
    float d = i - pos;
    d -= n * floorf((d - lo) / n);
    fade = std::clamp(std::min(d - lo, lo + n - d) * 2, 0.f, 1.f);
    return d;
}
static float SwMid(int n) { return -(float)((n - 1) / 2) - .5f; }  // lo for a style with cards on both sides
static float SwDepth(int i, float pos) {  // the lower, the nearer the front
    float fade;
    switch (g_swStyleNow) {
        case SW_TUNNEL: case SW_STAIRS: case SW_SIDE: return SwSpan(i, pos, (int)g_swc.size(), -.5f, fade);
        case SW_CINEMA: case SW_DUO: case SW_GRID: case SW_MOSAIC: case SW_LIST: return (float)i;  // nothing overlaps: a fixed order never has to be rebuilt
    }
    return fabsf(SwOff(i, pos));
}
// Grid and Mosaic: where each card rests, worked out once when the switcher opens
static std::vector<SwGeo> g_swSlots;
static void SwLayout() {
    const int n = (int)g_swc.size();
    const float W = (float)g_swW, H = (float)g_swH, AW = W * .86f, AH = H * .76f, gap = 44, cy = H * .47f;
    auto asp = [](int i) { return std::clamp(g_swc[i].srcW / std::max(g_swc[i].srcH, 1.f), .4f, 3.f); };
    g_swSlots.assign(n, SwGeo());
    float best = 0;
    for (int k = 1; k <= n; k++) {  // k: columns of the grid, rows of the mosaic
        std::vector<SwGeo> s(n);
        float score = 0;
        if (g_swStyleNow == SW_GRID) {
            const int rows = (n + k - 1) / k;
            const float cw = (AW - (k - 1) * gap) / k, ch = std::min((AH - (rows - 1) * gap) / rows, H * .5f);
            if (cw < 20 || ch < 20) continue;
            for (int i = 0; i < n; i++) {
                const int row = i / k, inRow = std::min(k, n - row * k);  // a short last row is centred
                const float w = std::min(cw, ch * asp(i)), h = w / asp(i);
                s[i] = {W / 2 + (i % k - (inRow - 1) / 2.f) * (cw + gap) - w / 2, cy + (row - (rows - 1) / 2.f) * (ch + gap) - h / 2, w, h, 1};
                score += w * h;
            }
        } else {
            float total = 0, sum = 0, y = 0, sc = 1;
            for (int i = 0; i < n; i++) total += asp(i);
            std::vector<int> row(n);
            for (int i = 0; i < n; i++) { row[i] = std::min(k - 1, (int)((sum + asp(i) / 2) / total * k)); sum += asp(i); }
            std::vector<float> hs;
            for (int i = 0; i < n;) {
                int j = i;
                float a = 0;
                while (j < n && row[j] == row[i]) a += asp(j++);
                hs.push_back(std::min((AW - (j - i - 1) * gap) / a, H * .5f));
                i = j;
            }
            for (float h : hs) y += h;
            const float room = AH - (hs.size() - 1) * gap;
            if (room < 20) continue;
            if (y > room) { sc = room / y; y = room; }
            float top = cy - (y + (hs.size() - 1) * gap) / 2;
            for (int i = 0, q = 0; i < n; q++) {
                int j = i;
                float wide = 0;
                const float h = hs[q] * sc;
                while (j < n && row[j] == row[i]) wide += asp(j++) * h;
                float x = W / 2 - (wide + (j - i - 1) * gap) / 2;
                for (; i < j; i++) { s[i] = {x, top, asp(i) * h, h, 1}; x += s[i].w + gap; score += s[i].w * h; }
                top += h + gap;
            }
        }
        if (score > best) { best = score; g_swSlots = s; }
    }
}
// Title list: one row for each window; the list slides when there are more than fit
static RECT SwRow(int i, float pos) {
    const int n = (int)g_swc.size(), fit = std::max(3, (int)(g_swH * .74f / 56));
    const float P = pos - n * floorf(pos / n), top = n <= fit ? 0 : std::clamp(P - (fit - 1) / 2.f, 0.f, (float)(n - fit));
    const float y = g_swH * .47f - std::min(n, fit) * 28 + (i - top) * 56;
    return {(int)(g_swW * .07f), (int)y, (int)(g_swW * .39f), (int)y + 52};
}
// Magnifying dock: the icon's middle and size; the row makes room for the big ones
static float SwDockAt(int i, float pos, float& size) {
    const int n = (int)g_swc.size();
    const float base = std::min(68.f, g_swW * .8f / (n + 2.f) - 14);
    float x = 0, all = 0;
    for (int j = 0; j < n; j++) {
        const float d = SwOff(j, pos), s = base * (1 + .9f * expf(-d * d / 1.6f));
        if (j == i) { x = all + s / 2; size = s; }
        all += s + 14;
    }
    return g_swW / 2.f + x - (all - 14) / 2;
}
static SwGeo SwPlaceNew(int i, float pos, float os) {
    const SwCard& c = g_swc[i];
    const int n = (int)g_swc.size();
    const float W = (float)g_swW, H = (float)g_swH, asp = c.srcW / std::max(c.srcH, 1.f);
    float w = 0, h = 0, cx = W / 2, cy = H * .47f, op = 1, fade = 1;
    auto fit = [&](float bw, float bh) { w = std::min(bw, bh * asp); h = w / asp; };
    auto slide = [&](float bw, float bh, float x, float y, float e) {  // from where it is now towards a second place
        const float w0 = w, h0 = h;
        fit(bw, bh);
        w = w0 + (w - w0) * e; h = h0 + (h - h0) * e; cx += (x - cx) * e; cy += (y - cy) * e;
    };
    auto ease = [](float t) { t = std::clamp(t, 0.f, 1.f); return t * t * (3 - 2 * t); };
    switch (g_swStyleNow) {
        case SW_TUNNEL: {  // straight behind each other; the front one flies past you
            const float f = SwSpan(i, pos, n, -.5f, fade), sc = f >= 0 ? 1 / (1 + .28f * f) : 1 - f * .7f;
            fit(W * .5f * sc, H * .52f * sc);
            cy = H * (f >= 0 ? .55f - (1 - sc) * .62f : .55f - f * .2f);
            op = fade * std::clamp(5.5f - f, 0.f, 1.f);
            break;
        }
        case SW_ORBIT: {  // a ring seen from slightly above
            const float a = 6.2831853f * (i - pos) / n, z = (cosf(a) + 1) / 2, sc = .34f + .66f * z * sqrtf(z);
            fit(W * .42f * sc, H * .52f * sc);
            cx += sinf(a) * W * .33f; cy = H * (.22f + .3f * z);
            op = .45f + .55f * z;
            break;
        }
        case SW_WHEEL: {  // a drum turning towards you: the cards get flatter as they roll away
            const float a = SwSpan(i, pos, n, SwMid(n), fade) * .7f, z = cosf(std::clamp(a, -1.5f, 1.5f));
            fit(W * .42f * (.7f + .3f * z), H * .42f * (.7f + .3f * z));
            cy += sinf(std::clamp(a, -1.5f, 1.5f)) * H * .4f; h *= z;
            op = fade * std::clamp(z * 1.6f, 0.f, 1.f);
            break;
        }
        case SW_STAIRS: {  // steps down to the right; the front one leaves to the upper left
            const float f = SwSpan(i, pos, n, -.5f, fade), sc = 1 - .05f * std::max(f, 0.f);
            fit(W * .4f * sc, H * .42f * sc);
            cx = W * (.3f + f * (f >= 0 ? .1f : .3f)); cy = H * (.3f + f * (f >= 0 ? .1f : .2f));
            op = fade * std::clamp(5.f - f, 0.f, 1.f);
            break;
        }
        case SW_SPOTLIGHT: {  // the picked one on the stage, the rest in a row below
            const float d = SwSpan(i, pos, n, SwMid(n), fade), e = ease(fabsf(d));
            fit(W * .66f, H * .58f); cy = H * .36f;
            slide(W * .11f, H * .12f, W / 2 + (d - (d < 0 ? -.5f : .5f) * std::min(fabsf(d), 1.f)) * W * .125f, H * .815f, e);
            op = fade * std::clamp(4.5f - fabsf(d), 0.f, 1.f);
            break;
        }
        case SW_SIDE: {  // the picked one on the stage, the rest in a column on the left
            const float f = SwSpan(i, pos, n, -.5f, fade), e = ease(f), rows = std::min(n - 1.f, 5.f);
            const float out = std::min(f, 0.f);
            fit(W * .64f * (1 + out * .4f), H * .7f * (1 + out * .4f)); cx = W * .57f;
            slide(W * .13f, H * .13f, W * .12f, H * (.47f + (std::max(f, 1.f) - 1 - (rows - 1) / 2) * .16f), e);
            op = fade * std::clamp(6.f - f, 0.f, 1.f);
            break;
        }
        case SW_CINEMA: {  // nearly the whole screen, one at a time
            const float d = SwSpan(i, pos, n, SwMid(n), fade);
            const float sc = 1 - .1f * ease(fabsf(d));
            fit(W * .86f * sc, H * .8f * sc);
            cx += d * W * .9f;
            op = fade;
            break;
        }
        case SW_DUO: {  // the window you are on stays on the left; the others pass on the right
            fit(W * .45f, H * .66f);
            if (i == 0) { cx = W * .26f; break; }
            const float P = pos - n * floorf(pos / n);
            const float d = n == 2 ? 0 : SwSpan(i - 1, std::max(P - 1, 0.f), n - 1, SwMid(n - 1), fade);
            cx = W * .74f; cy += d * H * .75f;
            op = fade * std::clamp(1.4f - fabsf(d) * 1.4f, 0.f, 1.f);
            break;
        }
        case SW_LIST: {  // the preview beside the list
            const float d = SwSpan(i, pos, n, SwMid(n), fade);
            fit(W * .5f, H * .68f);
            cx = W * .68f; cy += d * H * .05f;
            op = fade * std::clamp(1 - fabsf(d) * 1.3f, 0.f, 1.f);
            break;
        }
        default: {  // Grid and Mosaic: everything stays in place, the picked one swells by a few pixels
            const SwGeo& s = g_swSlots[i];
            const float grow = 1 + 20 * (1 - ease(fabsf(SwOff(i, pos)))) / std::max({s.w, s.h, 1.f});
            w = s.w * grow; h = s.h * grow; cx = s.x + s.w / 2; cy = s.y + s.h / 2;
        }
    }
    w *= os; h *= os; cx = W / 2 + (cx - W / 2) * os; cy = H * .47f + (cy - H * .47f) * os;
    return {cx - w / 2, cy - h / 2, w, h, op};
}
static SwGeo SwPlace(int i, float pos, float os) {
    if (g_swStyleNow >= SW_TUNNEL) return SwPlaceNew(i, pos, os);
    const SwCard& c = g_swc[i];
    float W = (float)g_swW, H = (float)g_swH, d = SwOff(i, pos), ad = fabsf(d), sg = d < 0 ? -1.f : 1.f, m = std::min(ad, 1.f);
    float SW = W * .30f, SH = H * .42f, asp = c.srcW / std::max(c.srcH, 1.f);
    float w = std::min(SW, SH * asp), h = w / asp, sc = 1, wf = 1, dx = 0, dy = 0, op = 1;
    switch (g_swStyleNow) {
        case 1:  // coverflow: the side cards are squeezed and pushed to the sides, as if turned
            wf = 1 - .5f * m; sc = std::max(.5f, 1 - .18f * m - .04f * std::max(ad - 1, 0.f));
            dx = sg * (ad <= 1 ? ad * .62f : .62f + (ad - 1) * .2f) * SW + sg * m * .1f * SW;
            op = std::clamp(1 - .15f * m - std::max(ad - 3, 0.f) * .6f, 0.f, 1.f);
            break;
        case 3:  // deck: nearly on top of each other, the further ones smaller, higher and dimmer
            sc = std::max(.5f, 1 - .06f * ad); dx = d * .14f * SW; dy = -ad * .025f * H;
            op = std::clamp(1 - .2f * ad, 0.f, 1.f);
            break;
        case 4:  // Flip 3D: the cards stand in a diagonal stack going back to the upper right; the one in front swings out to the left
            if (d >= 0) { sc = std::max(.4f, 1 - .1f * d); dx = (d * .36f - .5f) * SW; dy = -d * .09f * H; op = std::clamp(1 - std::max(d - 3.5f, 0.f) * .9f, 0.f, 1.f); }
            else { sc = 1 + .04f * d; dx = (d * .9f - .5f) * SW; dy = -d * .06f * H; op = std::clamp(1 + d * 1.2f, 0.f, 1.f); }
            break;
        case 5:  // fan: an arc, the middle card highest
            sc = std::max(.55f, 1 - .09f * ad); dx = d * .5f * SW; dy = ad * ad * .04f * H;
            op = std::clamp(1 - std::max(ad - 2.f, 0.f) * .7f, 0.f, 1.f);
            break;
        case 6:  // filmstrip: a straight row, the middle card big and the rest sunk to a baseline
            sc = std::max(.4f, 1 - .34f * m - .02f * std::max(ad - 1, 0.f));
            dx = sg * (ad <= 1 ? ad * .8f : .8f + (ad - 1) * .5f) * SW; dy = m * .17f * H;
            op = std::clamp(1 - .1f * m - std::max(ad - 3, 0.f) * .5f, 0.f, 1.f);
            break;
        default:  // carousel
            sc = std::max(.45f, 1 - .28f * m - .05f * std::max(ad - 1, 0.f));
            dx = sg * (ad <= 1 ? ad * .88f : .88f + (ad - 1) * .46f) * SW;
            op = std::clamp(1 - .3f * m - std::max(ad - 2, 0.f) * .7f, 0.f, 1.f);
    }
    w *= sc * wf * os; h *= sc * os;
    float cx = W / 2 + dx * os, cy = H * .47f + dy * os;
    return {cx - w / 2, cy - h / 2, w, h, op};
}

// SwPlace, except while a card is being picked: that card flies to its window's rect and the others fade away
static SwGeo SwFly(int i, float pos, float os) {
    SwGeo g = SwPlace(i, pos, os);
    if (g_swPick < 0) return g;
    float e = std::clamp(g_swMorph, 0.f, 1.f);
    if (i != g_swPick) { g.op *= 1 - std::min(e * 1.8f, 1.f); return g; }
    auto mix = [&](float a, float b) { return a + (b - a) * e; };
    g.x = mix(g.x, (float)g_swTo.left); g.y = mix(g.y, (float)g_swTo.top);
    g.w = mix(g.w, (float)(g_swTo.right - g_swTo.left)); g.h = mix(g.h, (float)(g_swTo.bottom - g_swTo.top));
    g.op = 1;
    return g;
}

static void SwPushThumb(int i, const SwGeo& g) {
    if (!g_swc[i].th) return;
    DWM_THUMBNAIL_PROPERTIES p{};
    p.dwFlags = DWM_TNP_RECTDESTINATION | DWM_TNP_OPACITY | DWM_TNP_VISIBLE;
    p.rcDestination = {(LONG)g.x, (LONG)g.y, (LONG)(g.x + g.w), (LONG)(g.y + g.h)};
    p.opacity = (BYTE)std::clamp(g.op * 255.f, 0.f, 255.f);
    p.fVisible = g.op > .02f && g.w > 2;
    DwmUpdateThumbnailProperties(g_swc[i].th, &p);
}

// DWM stacks thumbnails in registration order: keep the cards nearest the middle on top by re-registering from the
// first place the order changed
static void SwRestack(float pos) {
    if (SwIcons() || !g_s.swThumbs) return;
    std::vector<int> want(g_swc.size());
    for (size_t i = 0; i < want.size(); i++) want[i] = (int)i;
    std::stable_sort(want.begin(), want.end(), [&](int a, int b) { return SwDepth(a, pos) > SwDepth(b, pos); });
    size_t k = 0;
    while (k < want.size() && k < g_swZ.size() && want[k] == g_swZ[k]) k++;
    if (k == want.size() && g_swZ.size() == want.size()) return;
    for (size_t j = k; j < g_swZ.size(); j++)
        if (g_swc[g_swZ[j]].th) { DwmUnregisterThumbnail(g_swc[g_swZ[j]].th); g_swc[g_swZ[j]].th = nullptr; }
    g_swZ.resize(k);
    for (size_t j = k; j < want.size(); j++) {
        SwCard& c = g_swc[want[j]];
        if (SUCCEEDED(DwmRegisterThumbnail(g_sw, c.win, &c.th))) {
            SIZE sz{};
            if (SUCCEEDED(DwmQueryThumbnailSourceSize(c.th, &sz)) && sz.cx > 0 && sz.cy > 0) { c.srcW = (float)sz.cx; c.srcH = (float)sz.cy; }
        }
        g_swZ.push_back(want[j]);
    }
}

static void SwFinish() {
    if (!g_sw) return;
    UnregisterHotKey(g_sw, 1);
    KillTimer(g_sw, 1);
    KillTimer(g_sw, 2);
    for (auto& c : g_swc) if (c.th) DwmUnregisterThumbnail(c.th);
    g_swc.clear(); g_swZ.clear();
    DestroyWindow(g_sw);
    g_sw = nullptr;
    if (g_swMem) { DeleteDC(g_swMem); g_swMem = nullptr; }
    if (g_swBmp) { DeleteObject(g_swBmp); g_swBmp = nullptr; }
    if (g_swFont) { DeleteObject(g_swFont); g_swFont = nullptr; }
    if (g_swBold) { DeleteObject(g_swBold); g_swBold = nullptr; }
    g_swClosing = g_swScrub = g_swPump = false;
    if (g_ovNoMinAnim) { OvMinAnim(true); g_ovNoMinAnim = false; }
    timeEndPeriod(1);
}

static void SwPaint(HWND h) {
    PAINTSTRUCT ps;
    HDC dc = BeginPaint(h, &ps);
    HDC m = g_swMem;
    if (!m) { EndPaint(h, &ps); return; }
    int W = g_swW, H = g_swH;
    if (g_bgSharp && g_bgBlur) {  // sharp wallpaper melting into the blurred one
        const bool full = g_swBg > .995f;
        BitBlt(m, 0, 0, W, H, full ? g_dcBlur : g_dcSharp, 0, 0, SRCCOPY);
        BLENDFUNCTION bf{AC_SRC_OVER, 0, (BYTE)std::clamp(g_swBg * 255.f, 0.f, 255.f), 0};
        if (!full) AlphaBlend(m, 0, 0, W, H, g_dcBlur, 0, 0, W, H, bf);
    } else {
        RECT r{0, 0, W, H};
        HBRUSH b = CreateSolidBrush(Cr(g_s.bg));
        FillRect(m, &r, b);
        DeleteObject(b);
    }
    SetBkMode(m, TRANSPARENT);
    HGDIOBJ oldFont = SelectObject(m, g_swFont);
    int n = (int)g_swc.size();
    float os = .88f + .12f * std::clamp(g_swOpen, 0.f, 1.f);
    int sel = SwIdx(g_swPos);
    std::vector<int> order(n);
    for (int i = 0; i < n; i++) order[i] = i;
    std::stable_sort(order.begin(), order.end(), [&](int a, int b) { return SwDepth(a, g_swPos) > SwDepth(b, g_swPos); });
    auto drawIcon = [&](HICON ic, float cx, float cy, int sz) {
        if (sz < 8) return;
        DrawIconEx(m, (int)(cx - sz / 2), (int)(cy - sz / 2), ic ? ic : LoadIconW(nullptr, IDI_APPLICATION), sz, sz, 0, nullptr, DI_NORMAL);
    };
    if (g_swStyleNow == SW_DOCK) {
        const float cy = H * .5f;
        float a, b;
        const float x0 = SwDockAt(0, g_swPos, a) - a / 2 - 28, x1 = SwDockAt(n - 1, g_swPos, b) + b / 2 + 28;
        UiBox(m, {(int)x0, (int)(cy - 4 * os), (int)x1, (int)(cy + 84 * os)}, MixC(Cr(g_s.bg), Cr(g_s.text), .08f), MixC(Cr(g_s.bg), Cr(g_s.text), .16f), 1, 40);
        for (int i = 0; i < n; i++) {
            float z;
            const float x = SwDockAt(i, g_swPos, z);
            drawIcon(g_swc[i].icon, x, cy + 70 * os - z * os / 2, (int)(z * os));  // they stand on the same line and grow upwards, out of the dock
        }
        SelectObject(m, g_swBold);
        const int pw = std::min((int)(W * .5f), 120 + 11 * (int)g_swc[sel].title.size());
        UiPill(m, {W / 2 - pw / 2, (int)cy + 112, W / 2 + pw / 2, (int)cy + 152}, g_swc[sel].title, true);
    } else if (g_swStyleNow == SW_STRIP) {  // icon strip
        float cy = H * .5f, panelW = std::min(W * .7f, 190.f * n + 80.f);
        UiBox(m, {(int)(W / 2 - panelW / 2 * os), (int)(cy - 100 * os), (int)(W / 2 + panelW / 2 * os), (int)(cy + 112 * os)},
              MixC(Cr(g_s.bg), Cr(g_s.text), .08f), MixC(Cr(g_s.bg), Cr(g_s.text), .16f), 1, 44);
        for (int i : order) {
            float d = SwOff(i, g_swPos), ad = fabsf(d), sc = 1 - .3f * std::min(ad, 1.f) - .03f * std::max(ad - 1, 0.f);
            float x = W / 2 + d * 128 * os;
            if (fabsf(x - W / 2) > panelW / 2 - 56 || sc < .4f) continue;
            int sz = (int)(88 * sc * os);
            if (i == sel) UiPlate(m, {(int)(x - sz * .75f), (int)(cy - sz * .75f - 8), (int)(x + sz * .75f), (int)(cy + sz * .75f - 8)}, true, 1.f);
            drawIcon(g_swc[i].icon, x, cy - 8, sz);
        }
        SelectObject(m, g_swBold);
        UiPill(m, {(int)(W / 2 - panelW / 2 + 40), (int)(cy + 62 * os), (int)(W / 2 + panelW / 2 - 40), (int)(cy + 100 * os)}, g_swc[sel].title, true);
    } else {
        const bool slots = g_swStyleNow == SW_GRID || g_swStyleNow == SW_MOSAIC;
        if ((slots || g_swStyleNow == SW_LIST) && g_swPick < 0) {  // the highlight glides from one card or row to the next
            const float lo = floorf(g_swPos), t = g_swPos - lo;
            const int p = SwIdx(lo), q = SwIdx(lo + 1);
            RECT a, b;
            if (slots) {
                auto box = [&](int i) { const SwGeo g = SwPlace(i, g_swPos, os); return RECT{(int)g.x - 9, (int)g.y - 9, (int)(g.x + g.w) + 9, (int)(g.y + g.h) + 9}; };
                a = box(p); b = box(q);
            } else {
                a = SwRow(p, g_swPos); b = SwRow(q, g_swPos);
                const RECT f = SwRow(0, 0), z = SwRow(std::min(n, std::max(3, (int)(H * .74f / 56))) - 1, 0);
                UiBox(m, {f.left - 14, f.top - 14, z.right + 14, z.bottom + 14}, MixC(Cr(g_s.bg), Cr(g_s.text), .06f), MixC(Cr(g_s.bg), Cr(g_s.text), .16f), 1, 28);
                IntersectClipRect(m, f.left - 13, f.top - 4, z.right + 13, z.bottom + 4);
            }
            auto mix = [&](LONG x, LONG y) { return (LONG)lroundf(x + (y - x) * t); };
            UiPlate(m, {mix(a.left, b.left), mix(a.top, b.top), mix(a.right, b.right), mix(a.bottom, b.bottom)}, true, 1.f);
            if (!slots) {
                for (int i = 0; i < n; i++) {
                    RECT r = SwRow(i, g_swPos);
                    drawIcon(g_swc[i].icon, r.left + 32.f, (r.top + r.bottom) / 2.f, 32);
                    SetTextColor(m, i == sel ? Cr(g_s.text) : MixC(Cr(g_s.bg), Cr(g_s.text), .8f));
                    r.left += 62; r.right -= 16;
                    DrawTextW(m, g_swc[i].title.c_str(), -1, &r, DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX | DT_END_ELLIPSIS);
                }
                SelectClipRgn(m, nullptr);
            }
        }
        for (int i : order) {
            SwGeo g = SwFly(i, g_swPos, os);
            if (g.op < .03f || g.w < 4) continue;
            bool isSel = i == sel && g_swPick < 0 && !slots;
            RECT pr{(int)g.x - 6, (int)g.y - 6, (int)(g.x + g.w) + 6, (int)(g.y + g.h) + 6};
            if (!g_s.swThumbs) {  // no live preview: a card with the app icon and name
                UiPlate(m, {(int)g.x, (int)g.y, (int)(g.x + g.w), (int)(g.y + g.h)}, isSel, g.op);
                if (g.op > .3f) {
                    drawIcon(g_swc[i].icon, g.x + g.w / 2, g.y + g.h * .42f, (int)(std::min(g.w, g.h) * .42f));
                    SetTextColor(m, isSel ? Cr(g_s.text) : MixC(Cr(g_s.bg), Cr(g_s.text), .82f));
                    RECT tr{(int)g.x + 12, (int)(g.y + g.h * .72f), (int)(g.x + g.w) - 12, (int)(g.y + g.h) - 8};
                    DrawTextW(m, g_swc[i].title.c_str(), -1, &tr, DT_CENTER | DT_NOPREFIX | DT_END_ELLIPSIS | DT_WORDBREAK);
                }
            } else if (g_swPick < 0 && !(slots && i == sel)) {  // the thumbnail itself comes from DWM; this is the plate around it
                UiPlate(m, pr, isSel, g.op);
            }
        }
        if ((g_s.swThumbs || g_swStyleNow >= SW_TUNNEL) && g_swPick < 0 && g_swStyleNow != SW_LIST) {  // the name of the card in the middle, under it
            SwGeo g = SwPlace(sel, g_swPos, os);
            SelectObject(m, g_swBold);
            int pw = std::min((int)(W * .5f), 120 + 11 * (int)g_swc[sel].title.size()), py = g_swStyleNow < SW_TUNNEL ? (int)(g.y + g.h) + 24 : g_swStyleNow == SW_SPOTLIGHT ? (int)(H * .7f) - 20 : (int)(H * .93f) - 20;  // clear of the previews, which Windows draws over this
            UiPill(m, {W / 2 - pw / 2, py, W / 2 + pw / 2, py + 40}, g_swc[sel].title, true);
        }
    }
    SelectObject(m, oldFont);
    BitBlt(dc, 0, 0, W, H, m, 0, 0, SRCCOPY);
    EndPaint(h, &ps);
}

static void SwTick() {
    LARGE_INTEGER qc, qf;
    QueryPerformanceCounter(&qc);
    QueryPerformanceFrequency(&qf);
    ULONGLONG us = (ULONGLONG)(qc.QuadPart * 1000000.0 / qf.QuadPart);
    if (!g_swLastUs) g_swLastUs = us;
    float dt = std::min((us - g_swLastUs) / 1e6f, .05f);
    g_swLastUs = us;
    int steps = std::max(1, (int)ceilf(dt / .004f));
    float h = dt / steps;
    static const float kK[4] = {170.f, 380.f, 760.f, 2200.f};
    float k = kK[std::clamp(g_s.swSpeed, 0, 3)];
    // pos is a little under-damped on purpose: it overshoots a hair and settles, like a card dropping into place
    auto spring = [&](float& x, float& v, float target, float zeta, float kk) {
        float c = 2 * sqrtf(kk) * zeta;
        for (int i = 0; i < steps; i++) { v += (-kk * (x - target) - c * v) * h; x += v * h; }
    };
    spring(g_swPos, g_swVel, g_swTarget, g_swScrub ? .9f : .72f, k);
    bool morphing = g_swClosing && g_swPick >= 0 && !SwIcons() && g_s.swThumbs;
    spring(g_swOpen, g_swOpenV, g_swClosing && !morphing ? 0.f : 1.f, .85f, k * 1.2f);
    if (morphing) {  // critically damped: the window must not overshoot its real size
        g_swMorph = std::clamp((us - g_swCloseUs) / 1000.f / (g_s.swSpeed == 3 ? 110.f : 280.f), 0.f, 1.f);  // a fixed 280 ms ease-out, like macOS
        g_swMorph = 1 - (1 - g_swMorph) * (1 - g_swMorph) * (1 - g_swMorph);
        g_swBg = 1 - std::clamp(g_swMorph, 0.f, 1.f);
    } else g_swBg += ((g_swClosing ? 0.f : 1.f) - g_swBg) * (1 - expf(-dt * (g_s.swSpeed == 3 ? 30 : 9)));
    float os = .88f + .12f * std::clamp(g_swOpen, 0.f, 1.f);
    SwRestack(g_swPos);
    if (!SwIcons() && g_s.swThumbs)
        for (int i = 0; i < (int)g_swc.size(); i++) SwPushThumb(i, SwFly(i, g_swPos, os));
    int a = (int)std::clamp(g_swOpen * 254.f, 1.f, 254.f);
    if (morphing) a = std::min(a, std::max(1, (int)(254 * std::clamp((1 - g_swMorph) / .1f, 0.f, 1.f))));  // the desktop comes up as the card lands, not all at once after it
    if (a != g_swAlpha) { SetLayeredWindowAttributes(g_sw, 0, (BYTE)a, LWA_ALPHA); g_swAlpha = a; }
    InvalidateRect(g_sw, nullptr, FALSE);
    UpdateWindow(g_sw);
    // the spring's tail is long: stopping at 99.5% left the card a few pixels short of the window, and removing the overlay then was the small step.
    // Wait for the last half pixel, and for the picked window to be in front and painted underneath.
    bool landed = morphing && g_swMorph >= 1.f && (GetForegroundWindow() == g_swc[g_swPick].win || GetTickCount64() - g_swCloseAt > 450);
    if (g_swClosing && ((morphing ? landed : g_swOpen < .02f) || GetTickCount64() - g_swCloseAt > 900)) { SwFinish(); return; }
    // The next frame comes from the frame pump. Waiting for the refresh here and posting the next frame to itself kept a message in the queue at all
    // times, and Windows hands out touchpad input and timers only when there is none: the fingers lifting was never heard and the switcher stayed up.
    g_swPump = true;
    FrameKick();
}

// close without changing window: glide back to the first card, the window you are on
static void SwCancel() {
    if (!g_sw || g_swClosing) return;
    g_swTarget = (float)lroundf(g_swPos + SwOff(0, g_swPos));
    SwCommit();
}
static int SwCardAt(float x, float y) {  // the card under a point, the front one first; -1 for none
    std::vector<int> o(g_swc.size());
    for (size_t i = 0; i < o.size(); i++) o[i] = (int)i;
    std::stable_sort(o.begin(), o.end(), [](int a, int b) { return SwDepth(a, g_swPos) < SwDepth(b, g_swPos); });
    for (int i : o) {
        if (g_swStyleNow == SW_DOCK) { float z; if (fabsf(x - SwDockAt(i, g_swPos, z)) < z / 2 + 7 && fabsf(y - g_swH / 2.f) < 110) return i; continue; }
        if (g_swStyleNow == SW_LIST) { const RECT q = SwRow(i, g_swPos); if (PtInRect(&q, {(LONG)x, (LONG)y})) return i; }
        if (g_swStyleNow == SW_STRIP) { if (fabsf(x - (g_swW / 2.f + SwOff(i, g_swPos) * 128)) < 64 && fabsf(y - g_swH / 2.f) < 90) return i; continue; }
        const SwGeo g = SwPlace(i, g_swPos, 1);
        if (g.op > .1f && x >= g.x && x < g.x + g.w && y >= g.y && y < g.y + g.h) return i;
    }
    return -1;
}

static LRESULT CALLBACK SwProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_ERASEBKGND: return 1;
        case WM_PAINT: SwPaint(h); return 0;
        case WM_TIMER:
            if (w == 1 && g_swClosing && GetTickCount64() - g_swCloseAt > 2500) SwFinish();  // a closing animation that never finished (its frame message was lost): take the overlay down
            else if (w == 1 && !g_swPump) SwTick();
            else if (w == 2) SwCommit();
            return 0;
        case WM_HOTKEY: SwCancel(); return 0;  // Esc
        case WM_LBUTTONUP: {  // a card picks its window, anywhere else closes the switcher
            const int i = SwCardAt((float)(short)LOWORD(l), (float)(short)HIWORD(l));
            if (i < 0) { SwCancel(); return 0; }
            if (!g_swClosing) g_swTarget = (float)lroundf(g_swPos + SwOff(i, g_swPos));
            SwCommit();
            return 0;
        }
        case WM_MOUSEACTIVATE: return MA_NOACTIVATE;
    }
    return DefWindowProcW(h, m, w, l);
}

static std::vector<HWND> SwWindows() {
    std::vector<HWND> all, out;
    std::vector<std::wstring> seen;
    EnumWindows(EnumAllProc, (LPARAM)&all);
    IVdm* vdm = nullptr;
    if (g_s.swWins == 2) {
        static const GUID clsid = {0xAA509086, 0x5CA9, 0x4C25, {0x8F, 0x95, 0x58, 0x9D, 0x3C, 0x07, 0xB4, 0x8A}};
        static const GUID iid = {0xA5CD92FF, 0x29BE, 0x454C, {0x8D, 0x04, 0xD8, 0x28, 0x79, 0xFB, 0x3F, 0x1B}};
        CoCreateInstance(clsid, nullptr, CLSCTX_ALL, iid, (void**)&vdm);
    }
    for (HWND w : all) {
        BOOL on = TRUE;
        if (vdm && SUCCEEDED(vdm->IsWindowOnCurrentVirtualDesktop(w, &on)) && !on) continue;
        if (g_s.swWins == 1) {
            std::wstring e = Lower(ExeOf(w));
            if (std::find(seen.begin(), seen.end(), e) != seen.end()) continue;
            seen.push_back(e);
        }
        out.push_back(w);
    }
    if (vdm) vdm->Release();
    return out;
}

static bool SwOpen() {
    if (g_sw && !g_swClosing) return true;
    if (g_sw) SwFinish();
    if (g_ov) return false;  // the Activities overview is up
    std::vector<HWND> wins = SwWindows();
    if (wins.size() < 2) return false;
    g_swW = g_mon.right - g_mon.left;
    g_swH = g_mon.bottom - g_mon.top;
    g_sw = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_LAYERED | WS_EX_NOACTIVATE, L"WhSwitcher", L"", WS_POPUP,
                           g_mon.left, g_mon.top, g_swW, g_swH, nullptr, nullptr, GetModuleHandle(nullptr), nullptr);
    if (!g_sw) return false;
    g_swStyleNow = g_swViaAlt && !g_s.swAltSame ? g_s.swAltStyle : g_s.swStyle;
    g_swAlpha = -1;
    SetLayeredWindowAttributes(g_sw, 0, 1, LWA_ALPHA);
    g_swFont = CreateFontW(-18, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, g_font);
    g_swBold = CreateFontW(-24, 0, 0, 0, FW_SEMIBOLD, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, g_font);
    if (!BuildBackgrounds()) Wh_Log(L"Switcher: wallpaper blur unavailable, using a flat backdrop");
    HDC dc = GetDC(g_sw);
    g_swMem = CreateCompatibleDC(dc);
    g_swBmp = CreateCompatibleBitmap(dc, g_swW, g_swH);
    SelectObject(g_swMem, g_swBmp);
    ReleaseDC(g_sw, dc);
    g_swc.clear(); g_swZ.clear();
    for (HWND w : wins) {
        SwCard c;
        c.win = w;
        WCHAR b[256];
        WinText(w, b, ARRAYSIZE(b));
        c.title = b;
        c.icon = WindowIcon(w);
        RECT r;
        GetWindowRect(w, &r);
        c.srcW = (float)std::max<LONG>(r.right - r.left, 100); c.srcH = (float)std::max<LONG>(r.bottom - r.top, 80);
        g_swc.push_back(c);
    }
    g_swPos = g_swVel = g_swTarget = g_swOpen = g_swOpenV = g_swBg = g_swMorph = g_swMorphV = 0;
    g_swPick = -1;
    g_swClosing = g_swScrub = g_swPump = false;
    g_swLastUs = 0;
    RegisterHotKey(g_sw, 1, MOD_NOREPEAT, VK_ESCAPE);
    SwRestack(0);
    if (g_swStyleNow == SW_GRID || g_swStyleNow == SW_MOSAIC) SwLayout();  // after the restack: that is when the previews tell their real size
    timeBeginPeriod(1);
    ShowWindow(g_sw, SW_SHOWNOACTIVATE);
    SetWindowPos(g_sw, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    for (auto& s : g_strips)
        if (s.hwnd) SetWindowPos(s.hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    SetTimer(g_sw, 1, 10, nullptr);
    return true;
}

// Pick the card in the middle (the first one is the window you are already on: nothing to do) and let the overlay fade out
static void SwCommit() {
    if (!g_sw || g_swClosing) return;
    KillTimer(g_sw, 2);
    if (g_swScrub) g_swGestDone = true;
    g_swScrub = false;
    SetWindowLongPtrW(g_sw, GWL_EXSTYLE, GetWindowLongPtrW(g_sw, GWL_EXSTYLE) | WS_EX_TRANSPARENT);  // it is on its way out: clicks belong to the window below
    int i = SwIdx(g_swTarget);
    g_swTarget = (float)lroundf(g_swTarget);
    HWND w = g_swc[i].win;
    if (IsWindow(w)) {
        const bool icon = IsIconic(w);  // minimized: it grows into the place it comes back to (maximized: the work area)
        RECT to = icon ? RestoredRect(w) : VisibleRect(w);
        OffsetRect(&to, -g_mon.left, -g_mon.top);
        if (to.right - to.left > 40 && to.bottom - to.top > 40) { g_swTo = to; g_swPick = i; g_swMorph = g_swMorphV = 0; }
        if (i != 0) {
            ANIMATIONINFO ai{sizeof(ai)};  // the card's glide is the animation: restore without the system's zoom
            if (icon && !g_ovNoMinAnim && SystemParametersInfoW(SPI_GETANIMATION, sizeof(ai), &ai, 0) && ai.iMinAnimate) { OvMinAnim(false); g_ovNoMinAnim = true; }
            FocusSoon(w);
        }
    }
    g_swClosing = true;
    g_swCloseAt = GetTickCount64();
    LARGE_INTEGER qc, qf;
    QueryPerformanceCounter(&qc);
    QueryPerformanceFrequency(&qf);
    g_swCloseUs = (ULONGLONG)(qc.QuadPart * 1000000.0 / qf.QuadPart);
}

// Live: the cards follow the fingers. `cards` is how far they have gone, in cards (positive = further back in the list)
static void SwScrub(float cards) {
    if (!g_sw || g_swClosing) g_swViaAlt = false;
    if (!SwOpen()) return;
    const bool first = !g_swScrub;
    g_swScrub = true;
    int n = (int)g_swc.size();
    const float to = n > 2 ? cards : std::clamp(fabsf(cards), 0.f, 1.f);
    // fingers that rest pick the card after 2 seconds; a pad reports resting fingers too, so only real movement restarts the wait
    static float still;
    if (first || fabsf(to - still) > .06f) { still = to; SetTimer(g_sw, 2, 2000, nullptr); }
    g_swTarget = to;
    static int lastCard = -1;
    if (SwIdx(g_swTarget) != lastCard) { lastCard = SwIdx(g_swTarget); Sound(SND_TICK); }  // a tick as each card passes the middle
}

// One step (a tap, a four-finger swipe): moves a card and picks it after a short pause, like holding Alt and tapping Tab
static void SwStep(int dir, bool alt = false) {
    bool fresh = !g_sw || g_swClosing;
    if (fresh) g_swViaAlt = alt;
    if (!SwOpen()) return;
    g_swScrub = false;
    int n = (int)g_swc.size();
    float t = fresh ? 0.f : (float)lroundf(g_swTarget);
    g_swTarget = n > 2 ? t + dir : (t > .5f ? 0.f : 1.f);
    Sound(SND_TICK);
    SetTimer(g_sw, 2, 1100, nullptr);
}

// ---------------------------------------------------------------- quick tools: notes, clipboard history, screenshot text, ask AI
// Small windows opened by touchpad gestures. The clipboard history lives in memory only (never written to disk) and skips what
// password managers mark as private. shortcut: text only, no images; the AI answer is one non-streamed reply of up to 1024 tokens.
enum { QT_NOTES = 1, QT_CLIP, QT_ANSWER, QT_SAVE };  // QT_SAVE: name a workspace
static const WCHAR kQtClass[] = L"FsQuickTool";
static const UINT WM_QT_OCR = WM_APP + 42, WM_QT_KEY = WM_APP + 43;
static HWND g_qtWnd, g_qtEdit, g_qtList, g_qtHub, g_qtPrev;
static int g_qtKind;
static std::wstring g_qtTitle;
static HFONT g_qtFont, g_qtFontB, g_qtFontS;
static HBRUSH g_qtBg, g_qtField;
static WNDPROC g_qtEditProc;
static std::vector<std::wstring> g_clips;  // newest first
static std::vector<WsWin> g_wsNew;         // the windows the workspace being saved will hold
static std::vector<int> g_clipShown;       // the entries of g_clips the search lets through
static ULONGLONG g_ocrWait, g_clipSelf;
static DWORD WINAPI QtOcrThread(LPVOID);

// a colour part way from a to b: the same card, edge and field tints the bar's own flyouts use
static COLORREF QtMixC(const D2D1_COLOR_F& a, const D2D1_COLOR_F& b, float t) {
    return RGB((int)((a.r + (b.r - a.r) * t) * 255 + .5f), (int)((a.g + (b.g - a.g) * t) * 255 + .5f), (int)((a.b + (b.b - a.b) * t) * 255 + .5f));
}
static COLORREF QtRgb(const D2D1_COLOR_F& c) { return RGB((int)(c.r * 255 + .5f), (int)(c.g * 255 + .5f), (int)(c.b * 255 + .5f)); }

static std::wstring QtNotesPath() {
    WCHAR p[MAX_PATH];
    if (!GetEnvironmentVariableW(L"APPDATA", p, MAX_PATH)) return L"";
    std::wstring d = std::wstring(p) + L"\\FrameShell";
    CreateDirectoryW(d.c_str(), nullptr);
    return d + L"\\notes.txt";
}
static std::wstring QtReadNotes() {
    HANDLE h = CreateFileW(QtNotesPath().c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE) return L"";
    DWORD n = GetFileSize(h, nullptr), got = 0;
    std::string b(n, 0);
    if (n) ReadFile(h, b.data(), n, &got, nullptr);
    CloseHandle(h);
    int w = MultiByteToWideChar(CP_UTF8, 0, b.data(), (int)got, nullptr, 0);
    std::wstring t(w, 0), r;
    MultiByteToWideChar(CP_UTF8, 0, b.data(), (int)got, t.data(), w);
    for (size_t i = 0; i < t.size(); i++) {  // the edit control wants CR LF
        if (t[i] == L'\n' && (i == 0 || t[i - 1] != L'\r')) r += L'\r';
        r += t[i];
    }
    return r;
}
static void QtSaveNotes() {
    if (g_qtKind != QT_NOTES || !g_qtEdit) return;
    int n = GetWindowTextLengthW(g_qtEdit);
    std::wstring t(n + 1, 0);
    GetWindowTextW(g_qtEdit, t.data(), n + 1);
    t.resize(n);
    int u = WideCharToMultiByte(CP_UTF8, 0, t.c_str(), n, nullptr, 0, nullptr, nullptr);
    std::string b(u, 0);
    WideCharToMultiByte(CP_UTF8, 0, t.c_str(), n, b.data(), u, nullptr, nullptr);
    HANDLE h = CreateFileW(QtNotesPath().c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE) return;
    DWORD w;
    WriteFile(h, b.data(), (DWORD)b.size(), &w, nullptr);
    CloseHandle(h);
}
// "note …" in Spotlight: adds a line to the quick notes. When a notes editor is open the line goes into it (and is saved), so
// that editor does not later save over the file without it.
static void NoteAppend(const std::wstring& line) {
    if (g_s.notesKeep) {  // Keep takes no text from other apps: copy it and open Keep to paste
        if (OpenClipboard(nullptr)) {
            EmptyClipboard();
            if (HGLOBAL g = GlobalAlloc(GMEM_MOVEABLE, (line.size() + 1) * sizeof(WCHAR))) { memcpy(GlobalLock(g), line.c_str(), (line.size() + 1) * sizeof(WCHAR)); GlobalUnlock(g); SetClipboardData(CF_UNICODETEXT, g); }
            CloseClipboard();
        }
        ToastText(L"Note copied. Paste it into Google Keep.");
        KeepOpen();
        return;
    }
    MdSaveNotes();
    if (!g_meetDlg) NotesLoad();
    int i = NoteFind(L"quick");
    if (i < 0) { g_notes.push_back({L"quick", L"Quick notes", L"", 0}); i = (int)g_notes.size() - 1; }
    Note& n = g_notes[i];
    if (n.del) { n.del = false; n.body = L"Quick notes"; }
    n.body += (n.body.empty() ? L"" : L"\r\n") + line;
    n.upd = NoteNow();
    NoteWrite(n);
    if (g_meetDlg) {
        if (g_nCur == L"quick") NoteShow(i); else NotesList();
    }
}
static void QtClose() {
    if (!g_qtWnd) return;
    QtSaveNotes();
    HWND w = g_qtWnd;
    g_qtWnd = g_qtEdit = g_qtList = nullptr;
    g_qtKind = 0;
    DestroyWindow(w);
}

static void QtSetClipboard(const std::wstring& t) {
    g_clipSelf = GetTickCount64();
    for (int i = 0; i < 10; i++) {
        if (!OpenClipboard(g_qtHub)) { Sleep(15); continue; }
        EmptyClipboard();
        size_t bytes = (t.size() + 1) * sizeof(WCHAR);
        if (HGLOBAL g = GlobalAlloc(GMEM_MOVEABLE, bytes)) {
            memcpy(GlobalLock(g), t.c_str(), bytes);
            GlobalUnlock(g);
            if (!SetClipboardData(CF_UNICODETEXT, g)) GlobalFree(g);
        }
        CloseClipboard();
        return;
    }
}
static std::wstring QtGetClipboardText() {
    std::wstring r;
    for (int i = 0; i < 10; i++) {
        if (!OpenClipboard(nullptr)) { Sleep(15); continue; }
        if (HANDLE h = GetClipboardData(CF_UNICODETEXT)) if (auto* p = (const WCHAR*)GlobalLock(h)) { r = p; GlobalUnlock(h); }
        CloseClipboard();
        break;
    }
    return r;
}

static void QtClipFill() {
    WCHAR q[256] = L"";
    GetWindowTextW(g_qtEdit, q, 256);
    std::wstring ql = Lower(q);
    SendMessageW(g_qtList, LB_RESETCONTENT, 0, 0);
    g_clipShown.clear();
    for (size_t i = 0; i < g_clips.size(); i++) {
        if (!ql.empty() && Lower(g_clips[i]).find(ql) == std::wstring::npos) continue;
        std::wstring line = g_clips[i].substr(0, 140);
        for (auto& c : line) if (c == L'\r' || c == L'\n' || c == L'\t') c = L' ';
        SendMessageW(g_qtList, LB_ADDSTRING, 0, (LPARAM)line.c_str());
        g_clipShown.push_back((int)i);
    }
    if (g_clipShown.empty()) SendMessageW(g_qtList, LB_ADDSTRING, 0, (LPARAM)(g_s.clipHistory ? L"Nothing copied yet" : L"Clipboard history is off: turn it on in settings (Focus and modes)"));
    else SendMessageW(g_qtList, LB_SETCURSEL, 0, 0);
}
static void QtClipPick() {
    int sel = (int)SendMessageW(g_qtList, LB_GETCURSEL, 0, 0);
    if (sel < 0 || sel >= (int)g_clipShown.size()) return;
    std::wstring t = g_clips[g_clipShown[sel]];
    HWND prev = g_qtPrev;
    QtClose();
    QtSetClipboard(t);
    if (prev && IsWindow(prev)) { Focus(prev); Sleep(120); SendChord({VK_CONTROL, 'V'}); }
}

static bool QtField() { return g_qtKind == QT_CLIP || g_qtKind == QT_SAVE; }  // a one-line field over a list
static RECT QtSaveBtn(HWND h) { RECT rc; GetClientRect(h, &rc); return {rc.right - 104, 40, rc.right - 12, 76}; }
static std::wstring QtName() {
    WCHAR b[64] = L"";
    GetWindowTextW(g_qtEdit, b, 64);
    std::wstring s = b;
    while (!s.empty() && iswspace(s.back())) s.pop_back();
    while (!s.empty() && iswspace(s[0])) s.erase(0, 1);
    return s;
}
static void QtSaveFill() {
    const int top = (int)SendMessageW(g_qtList, LB_GETTOPINDEX, 0, 0);
    SendMessageW(g_qtList, LB_RESETCONTENT, 0, 0);
    for (auto& w : g_wsNew) {
        std::wstring n = w.title.substr(0, 120);
        for (auto& c : n) if (c < 32) c = L' ';
        SendMessageW(g_qtList, LB_ADDSTRING, 0, (LPARAM)(n + (w.show == 2 ? L"  (minimised)" : L"")).c_str());
    }
    SendMessageW(g_qtList, LB_SETTOPINDEX, top, 0);
}
static void QtSaveDone() {
    const std::wstring name = QtName();
    if (name.empty() || g_wsNew.empty()) { MessageBeep(MB_OK); return; }
    WsLoad();
    const int i = WsFind(name);
    if (i >= 0) g_ws[i] = {name, g_wsNew}; else g_ws.push_back({name, g_wsNew});
    if (!WsStore()) { MessageBoxW(g_qtWnd, L"The workspace could not be saved.", L"FrameShell", MB_OK | MB_ICONWARNING); return; }
    QtClose();
}

static void QtLayout() {
    if (!g_qtWnd) return;
    RECT rc;
    GetClientRect(g_qtWnd, &rc);
    int w = rc.right, h = rc.bottom;
    SetWindowRgn(g_qtWnd, CreateRoundRectRgn(0, 0, w + 1, h + 1, 40, 40), TRUE);  // the flyouts' 20 px corners
    if (QtField()) {
        MoveWindow(g_qtEdit, 28, 47, w - (g_qtKind == QT_SAVE ? 152 : 56), 22, TRUE);
        MoveWindow(g_qtList, 10, 82, w - 20, h - 94, TRUE);
    } else MoveWindow(g_qtEdit, 22, 54, w - 44, h - 74, TRUE);
}

static LRESULT CALLBACK QtEditProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == WM_KEYDOWN) {
        if (w == VK_ESCAPE) { PostMessageW(g_qtWnd, WM_CLOSE, 0, 0); return 0; }
        if (w == 'A' && (GetKeyState(VK_CONTROL) & 0x8000)) { SendMessageW(h, EM_SETSEL, 0, -1); return 0; }
        if (g_qtKind == QT_SAVE && w == VK_RETURN) { PostMessageW(g_qtWnd, WM_QT_KEY, w, 0); return 0; }
        if (g_qtKind == QT_CLIP && (w == VK_UP || w == VK_DOWN || w == VK_RETURN)) { PostMessageW(g_qtWnd, WM_QT_KEY, w, 0); return 0; }
    }
    if (m == WM_CHAR && QtField() && w == VK_RETURN) return 0;
    return CallWindowProcW(g_qtEditProc, h, m, w, l);
}

static LRESULT CALLBACK QtProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_SIZE: QtLayout(); return 0;
        case WM_ERASEBKGND: return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC dc = BeginPaint(h, &ps);
            RECT rc;
            GetClientRect(h, &rc);
            FillRect(dc, &rc, g_qtBg);
            HPEN edge = CreatePen(PS_SOLID, 1, QtMixC(g_s.bg, D2D1::ColorF(1, 1, 1), .16f));
            HGDIOBJ op = SelectObject(dc, edge), ob = SelectObject(dc, GetStockObject(NULL_BRUSH));
            RoundRect(dc, 0, 0, rc.right, rc.bottom, 40, 40);
            if (QtField()) {  // the text field, a lighter rounded track like the flyout sliders
                SelectObject(dc, GetStockObject(NULL_PEN));
                SelectObject(dc, g_qtField);
                RoundRect(dc, 12, 40, rc.right - (g_qtKind == QT_SAVE ? 112 : 12), 76, 18, 18);
            }
            if (g_qtKind == QT_SAVE) {
                RECT b = QtSaveBtn(h);
                HBRUSH ab = CreateSolidBrush(QtRgb(g_s.accent));
                SelectObject(dc, ab);
                RoundRect(dc, b.left, b.top, b.right, b.bottom, 18, 18);
                SelectObject(dc, GetStockObject(NULL_BRUSH));
                DeleteObject(ab);
                SetBkMode(dc, TRANSPARENT);
                SelectObject(dc, g_qtFontB);
                SetTextColor(dc, g_s.accent.r * .299f + g_s.accent.g * .587f + g_s.accent.b * .114f > .55f ? RGB(20, 20, 24) : RGB(255, 255, 255));
                WsLoad();
                DrawTextW(dc, WsFind(QtName()) >= 0 ? L"Replace" : L"Save", -1, &b, DT_SINGLELINE | DT_CENTER | DT_VCENTER);
            }
            SelectObject(dc, op);
            SelectObject(dc, ob);
            DeleteObject(edge);
            SetBkMode(dc, TRANSPARENT);
            SelectObject(dc, g_qtFontB);
            SetTextColor(dc, QtRgb(g_s.text));
            RECT t{20, 12, rc.right - (g_qtKind == QT_SAVE ? 220 : 110), 38};
            DrawTextW(dc, g_qtTitle.c_str(), -1, &t, DT_SINGLELINE | DT_NOPREFIX | DT_END_ELLIPSIS);
            SelectObject(dc, g_qtFontS);
            SetTextColor(dc, QtMixC(g_s.bg, g_s.text, .6f));
            RECT e{0, 14, rc.right - 20, 38};
            DrawTextW(dc, g_qtKind == QT_SAVE ? L"Click \x2715 to leave a window out" : L"Esc to close", -1, &e, DT_SINGLELINE | DT_RIGHT);
            EndPaint(h, &ps);
            return 0;
        }
        case WM_MEASUREITEM: ((MEASUREITEMSTRUCT*)l)->itemHeight = 36; return TRUE;
        case WM_DRAWITEM: {
            auto* d = (DRAWITEMSTRUCT*)l;
            if (d->itemID == (UINT)-1) return TRUE;
            FillRect(d->hDC, &d->rcItem, g_qtBg);
            RECT r = d->rcItem;
            InflateRect(&r, -2, -2);
            if (d->itemState & ODS_SELECTED) {  // the flyouts' soft highlight
                HBRUSH sb = CreateSolidBrush(QtMixC(g_s.bg, g_s.text, .12f));
                HGDIOBJ op = SelectObject(d->hDC, GetStockObject(NULL_PEN)), ob = SelectObject(d->hDC, sb);
                RoundRect(d->hDC, r.left, r.top, r.right, r.bottom, 16, 16);
                SelectObject(d->hDC, op);
                SelectObject(d->hDC, ob);
                DeleteObject(sb);
            }
            WCHAR buf[200] = L"";
            if (SendMessageW(g_qtList, LB_GETTEXTLEN, d->itemID, 0) < 200) SendMessageW(g_qtList, LB_GETTEXT, d->itemID, (LPARAM)buf);
            SetBkMode(d->hDC, TRANSPARENT);
            SelectObject(d->hDC, g_qtFont);
            SetTextColor(d->hDC, QtRgb(g_s.text));
            r.left += 12;
            r.right -= 8;
            if (g_qtKind == QT_SAVE) {
                RECT x{r.right - 24, r.top, r.right, r.bottom};
                DrawTextW(d->hDC, L"\x2715", -1, &x, DT_SINGLELINE | DT_VCENTER | DT_CENTER);
                r.right -= 32;
            }
            DrawTextW(d->hDC, buf, -1, &r, DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX | DT_END_ELLIPSIS);
            return TRUE;
        }
        case WM_NCHITTEST: {
            POINT p{(short)LOWORD(l), (short)HIWORD(l)};
            ScreenToClient(h, &p);
            if (p.y >= 0 && p.y < 38) return HTCAPTION;
            break;
        }
        case WM_CTLCOLOREDIT: case WM_CTLCOLORLISTBOX: case WM_CTLCOLORSTATIC: {
            bool field = (HWND)l == g_qtEdit && QtField();
            SetTextColor((HDC)w, QtRgb(g_s.text));
            SetBkColor((HDC)w, field ? QtMixC(g_s.bg, D2D1::ColorF(1, 1, 1), .10f) : QtRgb(g_s.bg));
            return (LRESULT)(field ? g_qtField : g_qtBg);
        }
        case WM_COMMAND:
            if ((HWND)l == g_qtEdit && HIWORD(w) == EN_CHANGE) {
                if (g_qtKind == QT_NOTES) SetTimer(h, 1, 800, nullptr);
                else if (g_qtKind == QT_CLIP) QtClipFill();
                else if (g_qtKind == QT_SAVE) { RECT b = QtSaveBtn(h); InvalidateRect(h, &b, FALSE); }
            } else if ((HWND)l == g_qtList && g_qtKind == QT_SAVE) {
                if (HIWORD(w) != LBN_SELCHANGE) return 0;
                const int i = (int)SendMessageW(g_qtList, LB_GETCURSEL, 0, 0);
                POINT p;
                RECT rc;
                GetCursorPos(&p);
                ScreenToClient(g_qtList, &p);
                GetClientRect(g_qtList, &rc);
                SendMessageW(g_qtList, LB_SETCURSEL, (WPARAM)-1, 0);  // so the next click on the same row counts again
                if (i >= 0 && i < (int)g_wsNew.size() && p.x > rc.right - 42) { g_wsNew.erase(g_wsNew.begin() + i); QtSaveFill(); }
                SetFocus(g_qtEdit);
            } else if ((HWND)l == g_qtList && HIWORD(w) == LBN_DBLCLK) QtClipPick();
            return 0;
        case WM_TIMER:
            KillTimer(h, 1);
            QtSaveNotes();
            return 0;
        case WM_QT_KEY:
            if (g_qtKind == QT_SAVE) QtSaveDone();
            else if (w == VK_RETURN) QtClipPick();
            else if (g_qtList) {
                int n = (int)SendMessageW(g_qtList, LB_GETCOUNT, 0, 0), s = (int)SendMessageW(g_qtList, LB_GETCURSEL, 0, 0);
                if (n > 0) SendMessageW(g_qtList, LB_SETCURSEL, std::clamp(s + (w == VK_DOWN ? 1 : -1), 0, n - 1), 0);
            }
            return 0;
        case WM_LBUTTONUP: {
            RECT b = QtSaveBtn(h);
            if (g_qtKind == QT_SAVE && PtInRect(&b, {(short)LOWORD(l), (short)HIWORD(l)})) QtSaveDone();
            return 0;
        }
        case WM_ACTIVATE:
            if (LOWORD(w) == WA_INACTIVE && g_qtKind == QT_CLIP) PostMessageW(h, WM_CLOSE, 0, 0);
            return 0;
        case WM_CLOSE: QtClose(); return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

static void QtOpen(int kind, const std::wstring& title, const std::wstring& body = L"") {
    if (g_qtWnd && g_qtKind == kind && kind != QT_ANSWER) { QtClose(); return; }
    HWND prev = GetForegroundWindow();
    QtClose();
    static bool reg;
    if (!reg) {
        WNDCLASSW wc{};
        wc.lpfnWndProc = QtProc;
        wc.hInstance = GetModuleHandleW(nullptr);
        wc.lpszClassName = kQtClass;
        wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
        RegisterClassW(&wc);
        reg = true;
    }
    if (!g_qtFont) {
        g_qtFont = CreateFontW(-16, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
        g_qtFontB = CreateFontW(-17, 0, 0, 0, FW_SEMIBOLD, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
        g_qtFontS = CreateFontW(-13, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
    }
    if (g_qtField) DeleteObject(g_qtField);
    g_qtField = CreateSolidBrush(QtMixC(g_s.bg, D2D1::ColorF(1, 1, 1), .10f));
    if (g_qtBg) DeleteObject(g_qtBg);
    g_qtBg = CreateSolidBrush(QtRgb(g_s.bg));
    const bool list = kind == QT_CLIP || kind == QT_SAVE;
    int w = list ? 520 : 580, h = list ? 440 : 420;
    int x = (g_mon.left + g_mon.right - w) / 2, y = (g_mon.top + g_mon.bottom - h) / 2 - 40;
    g_qtKind = kind;
    g_qtTitle = title;
    g_qtPrev = prev;
    g_qtWnd = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW, kQtClass, title.c_str(), WS_POPUP, x, y, w, h, nullptr, nullptr, GetModuleHandleW(nullptr), nullptr);
    if (!g_qtWnd) { g_qtKind = 0; return; }
    int dark = 1, round = 2;
    DwmSetWindowAttribute(g_qtWnd, 20, &dark, sizeof(dark));
    DwmSetWindowAttribute(g_qtWnd, 33, &round, sizeof(round));
    DWORD es = WS_CHILD | WS_VISIBLE | (list ? ES_AUTOHSCROLL : WS_VSCROLL | ES_MULTILINE | ES_AUTOVSCROLL | ES_WANTRETURN) | (kind == QT_ANSWER ? ES_READONLY : 0);
    g_qtEdit = CreateWindowExW(0, L"EDIT", L"", es, 0, 0, 10, 10, g_qtWnd, nullptr, GetModuleHandleW(nullptr), nullptr);
    SendMessageW(g_qtEdit, WM_SETFONT, (WPARAM)g_qtFont, TRUE);
    g_qtEditProc = (WNDPROC)SetWindowLongPtrW(g_qtEdit, GWLP_WNDPROC, (LONG_PTR)QtEditProc);
    if (list) {
        g_qtList = CreateWindowExW(0, L"LISTBOX", L"", WS_CHILD | WS_VISIBLE | WS_VSCROLL | LBS_NOTIFY | LBS_NOINTEGRALHEIGHT | LBS_OWNERDRAWFIXED | LBS_HASSTRINGS, 0, 0, 10, 10, g_qtWnd, nullptr, GetModuleHandleW(nullptr), nullptr);
        SendMessageW(g_qtList, WM_SETFONT, (WPARAM)g_qtFont, TRUE);
        if (kind == QT_CLIP) QtClipFill();
        else { SendMessageW(g_qtEdit, EM_SETLIMITTEXT, 28, 0); QtSaveFill(); }
    } else SetWindowTextW(g_qtEdit, kind == QT_NOTES ? QtReadNotes().c_str() : body.c_str());
    if (auto st = (HRESULT(WINAPI*)(HWND, PCWSTR, PCWSTR))GetProcAddress(LoadLibraryW(L"uxtheme.dll"), "SetWindowTheme"))
        for (HWND c : {g_qtEdit, g_qtList}) if (c) st(c, L"DarkMode_Explorer", nullptr);  // dark scroll bars
    QtLayout();
    if (kind == QT_SAVE) { SetWindowTextW(g_qtEdit, body.c_str()); SendMessageW(g_qtEdit, EM_SETSEL, 0, -1); }  // once the field has its width, or it stays scrolled
    ShowWindow(g_qtWnd, SW_SHOW);
    Focus(g_qtWnd);
    SetFocus(g_qtEdit);
    if (kind == QT_NOTES) SendMessageW(g_qtEdit, EM_SETSEL, -1, -1);
}

static void WsSaveBox() {
    g_wsNew = WsCapture();
    WsLoad();
    int n = 1;
    while (WsFind(L"Workspace " + std::to_wstring(n)) >= 0) n++;
    QtOpen(QT_SAVE, L"Save workspace", L"Workspace " + std::to_wstring(n));
}

// ---- the clipboard watcher (also how a screenshot is noticed for the text reader)
static void QtClipChanged() {
    if (GetTickCount64() - g_clipSelf < 600) return;
    static const UINT fmtPrivate = RegisterClipboardFormatW(L"ExcludeClipboardContentFromMonitorProcessing");
    if (g_ocrWait && GetTickCount64() < g_ocrWait && IsClipboardFormatAvailable(CF_DIB)) {
        g_ocrWait = 0;
        auto* dib = new std::vector<BYTE>;
        for (int i = 0; i < 10 && dib->empty(); i++) {
            if (!OpenClipboard(g_qtHub)) { Sleep(20); continue; }
            if (HANDLE h = GetClipboardData(CF_DIB)) if (auto* p = (const BYTE*)GlobalLock(h)) { dib->assign(p, p + GlobalSize(h)); GlobalUnlock(h); }
            CloseClipboard();
            break;
        }
        if (dib->size() < sizeof(BITMAPINFOHEADER) || !CreateThread(nullptr, 0, QtOcrThread, dib, 0, nullptr)) { delete dib; PostMessageW(g_qtHub, WM_QT_OCR, 0, (LPARAM) new std::wstring()); }
        return;
    }
    if (!g_s.clipHistory || !IsClipboardFormatAvailable(CF_UNICODETEXT) || IsClipboardFormatAvailable(fmtPrivate)) return;
    std::wstring t = QtGetClipboardText();
    if (t.empty() || t.size() > 200000) return;
    g_clips.erase(std::remove(g_clips.begin(), g_clips.end(), t), g_clips.end());
    g_clips.insert(g_clips.begin(), t);
    if ((int)g_clips.size() > g_s.clipKeep) g_clips.resize(g_s.clipKeep);
}

static DWORD WINAPI QtOcrThread(LPVOID p) {
    auto* dib = (std::vector<BYTE>*)p;
    std::wstring out;
    try {
        winrt::init_apartment(winrt::apartment_type::multi_threaded);
        using namespace winrt::Windows::Storage::Streams;
        using namespace winrt::Windows::Graphics::Imaging;
        BITMAPINFOHEADER bi;
        memcpy(&bi, dib->data(), sizeof(bi));
        DWORD colors = bi.biBitCount <= 8 ? (bi.biClrUsed ? bi.biClrUsed : 1u << bi.biBitCount) : bi.biClrUsed;
        DWORD offs = 14 + bi.biSize + (bi.biCompression == BI_BITFIELDS && bi.biSize == 40 ? 12 : 0) + colors * 4;
        std::vector<BYTE> bmp(14 + dib->size());
        bmp[0] = 'B'; bmp[1] = 'M';
        *(DWORD*)&bmp[2] = (DWORD)bmp.size();
        *(DWORD*)&bmp[10] = offs;
        memcpy(&bmp[14], dib->data(), dib->size());
        InMemoryRandomAccessStream st;
        DataWriter dw(st);
        dw.WriteBytes(winrt::array_view<const uint8_t>(bmp.data(), bmp.data() + bmp.size()));
        dw.StoreAsync().get();
        dw.DetachStream();
        st.Seek(0);
        auto dec = BitmapDecoder::CreateAsync(st).get();
        auto sb = dec.GetSoftwareBitmapAsync(BitmapPixelFormat::Bgra8, BitmapAlphaMode::Premultiplied).get();
        auto eng = winrt::Windows::Media::Ocr::OcrEngine::TryCreateFromUserProfileLanguages();
        if (eng) out = eng.RecognizeAsync(sb).get().Text().c_str();
    } catch (...) {}
    delete dib;
    PostMessageW(g_qtHub, WM_QT_OCR, 0, (LPARAM) new std::wstring(out));
    return 0;
}

// Alt+Tab opens the window switcher instead of Windows' own. A keyboard hook swallows Tab while Alt is down and posts to the hub
// (the hook itself must return fast); letting go of Alt picks the card, Esc cancels.
// shortcut: works only while FrameShell runs, and not inside elevated windows (Windows keeps those keys from a non-elevated hook).
static const UINT WM_AT_STEP = WM_APP + 44, WM_AT_PICK = WM_APP + 45;
static HHOOK volatile g_atHook;
static bool g_atHeld;
static LRESULT CALLBACK AltTabProc(int n, WPARAM w, LPARAM l) {
    auto* k = (KBDLLHOOKSTRUCT*)l;
    if (n == HC_ACTION && k->dwExtraInfo != kCkTag && g_qtHub) {
        bool down = w == WM_KEYDOWN || w == WM_SYSKEYDOWN;
        if (k->vkCode == VK_TAB && (k->flags & LLKHF_ALTDOWN) && !(GetAsyncKeyState(VK_CONTROL) & 0x8000)) {
            if (down) { g_atHeld = true; PostMessageW(g_qtHub, WM_AT_STEP, (GetAsyncKeyState(VK_SHIFT) & 0x8000) ? (WPARAM)-1 : 1, 0); }
            return 1;
        }
        if (g_atHeld && down && k->vkCode == VK_ESCAPE) { g_atHeld = false; PostMessageW(g_qtHub, WM_AT_PICK, 1, 0); return 1; }
        if (g_atHeld && !down && (k->vkCode == VK_LMENU || k->vkCode == VK_RMENU || k->vkCode == VK_MENU)) {
            g_atHeld = false;
            CkeyS(0xE8, false, false);  // an unassigned key between Alt down and up keeps the app's menu bar from lighting up
            CkeyS(0xE8, true, false);
            PostMessageW(g_qtHub, WM_AT_PICK, 0, 0);
        }
    }
    return CallNextHookEx(nullptr, n, w, l);
}
// The hook lives on a thread of its own. A low-level hook is called on the thread that installed it, and Windows skips it (so Alt+Tab opens
// the built-in switcher over ours) when that thread does not answer within a fraction of a second. The bar's thread is busy for a moment each time
// the switcher opens (it draws the blurred wallpaper), which made the two switchers fight when Alt+Tab was pressed quickly.
static HANDLE g_atThread;
static DWORD g_atTid;
static DWORD WINAPI AltTabThread(LPVOID) {
    MSG m;
    PeekMessageW(&m, nullptr, WM_USER, WM_USER, PM_NOREMOVE);  // makes the message queue
    g_atHook = SetWindowsHookExW(WH_KEYBOARD_LL, AltTabProc, GetModuleHandleW(nullptr), 0);
    while (GetMessageW(&m, nullptr, 0, 0) > 0) {}
    if (g_atHook) UnhookWindowsHookEx(g_atHook);
    g_atHook = nullptr;
    return 0;
}
static void AltTabApply(bool on) {
    if (on && !g_atThread) g_atThread = CreateThread(nullptr, 0, AltTabThread, nullptr, 0, &g_atTid);
    else if (!on && g_atThread) {
        PostThreadMessageW(g_atTid, WM_QUIT, 0, 0);
        WaitForSingleObject(g_atThread, 1000);
        CloseHandle(g_atThread);
        g_atThread = nullptr;
        g_atHeld = false;
    }
}

// Windows drops a low-level keyboard hook without a word when the thread that owns it was too slow to answer once (a busy machine, WSL under
// load): Alt+Tab and the key shortcuts then just stop. Putting the hooks back once a minute makes that last at most a minute.
static void HooksRefresh() {
    if (g_sw) return;  // not while the switcher is in use
    if (g_kbHook) { UnhookWindowsHookEx(g_kbHook); g_kbHook = SetWindowsHookExW(WH_KEYBOARD_LL, KbProc, GetModuleHandleW(nullptr), 0); }
    if (g_ckHook) { UnhookWindowsHookEx(g_ckHook); g_ckHook = SetWindowsHookExW(WH_KEYBOARD_LL, CkeyProc, GetModuleHandleW(nullptr), 0); }
}

static LRESULT CALLBACK QtHubProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == WM_CLIPBOARDUPDATE) { QtClipChanged(); return 0; }
    if (m == WM_AT_STEP) {
        SwStep((int)w, true);
        if (g_sw) SetTimer(g_sw, 2, 8000, nullptr);  // Alt is held: the release picks; this only rescues a lost key-up
        return 0;
    }
    if (m == WM_AT_PICK) {
        if (w) SwCancel(); else SwCommit();  // Esc: back to the window you were on
        return 0;
    }
    if (m == WM_QT_OCR) {
        std::unique_ptr<std::wstring> t((std::wstring*)l);
        if (t->empty()) QtOpen(QT_ANSWER, L"Screenshot text", L"No text found in the screenshot.");
        else { QtSetClipboard(*t); QtOpen(QT_ANSWER, L"Text from the screenshot (copied)", *t); }
        return 0;
    }
    return DefWindowProcW(h, m, w, l);
}
static void QtHub() {
    if (g_qtHub) return;
    WNDCLASSW wc{};
    wc.lpfnWndProc = QtHubProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = L"FsQuickHub";
    RegisterClassW(&wc);
    g_qtHub = CreateWindowExW(0, L"FsQuickHub", L"", 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, wc.hInstance, nullptr);
    if (g_qtHub) AddClipboardFormatListener(g_qtHub);
}

static void QtFocus() {  // one gesture starts a focus session with notifications silenced, the next ends it
    if (g_phase == PH_IDLE) { PomoEnter(PH_WORK); if (!g_s.pomoDnd) SetDnd(true); }
    else { PomoEnter(PH_IDLE); if (!g_s.pomoDnd) SetDnd(false); }
    Redraw();
}
// Meeting mode and Research mode: open the notepad with a dated heading, plus the calendar or the browser with an AI page.
static void QtMeeting() {
    ShellExecuteW(nullptr, L"open", g_s.meetingCal.empty() ? L"outlookcal:" : g_s.meetingCal.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
    MeetDialog(0, L"Meeting");
}
static void QtResearch() {
    ShellExecuteW(nullptr, L"open", g_s.researchUrl.empty() ? L"https://www.google.com" : g_s.researchUrl.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
    MeetDialog(0, L"Research");
}
static void QtOcr() {
    QtHub();
    g_ocrWait = GetTickCount64() + 60000;  // the next picture copied within a minute is the one to read
    SendChord({VK_LWIN, VK_SHIFT, 'S'});
}

// c = the corner the action comes from (anchors the pinned lists), or -1 when a touchpad gesture runs it
// Next (dir 1) or previous (dir -1) window in most-recently-used order, switched directly: no overlay, so nothing can be left on screen.
static void CycleWin(int dir) {
    std::vector<HWND> w = SwWindows();
    if (w.size() < 2) return;
    HWND to = dir > 0 ? w[1] : w.back();
    FocusSoon(to);
}
static void WsPanel(int c) {  // beside its button on the bar, or in the corner it was called from
    if (g_panelKind == K_WORK) { HidePanel(); return; }
    const Hit* b = nullptr;
    for (auto& x : g_hits) if (x.kind == K_WORK) b = &x;
    if (c >= 0) CornerPanel(K_WORK, c);
    else if (b) TogglePanel(K_WORK, HitAnchor(b->r));
    else CornerPanel(K_WORK, (g_s.barRight ? 1 : 0) + (g_s.barSide == 3 ? 2 : 0));
    g_panelKeep = true;
}
static void VolKeys(BYTE vk, int n) {  // each press is two percent, and Windows shows its own slider
    for (; n > 0; n--) {
        keybd_event(vk, 0, KEYEVENTF_EXTENDEDKEY, 0);
        keybd_event(vk, 0, KEYEVENTF_EXTENDEDKEY | KEYEVENTF_KEYUP, 0);
    }
}
static void FireAction(const std::wstring& a, int c) {
    if (a == L"taskview") SendWinKey(VK_TAB);
    else if (a == L"activities") OpenActivities();
    else if (a == L"spotlight") OpenSpot();
    else if (a == L"desktop") SendWinKey('D');
    else if (a == L"start") SendChord({VK_LWIN});
    else if (a == L"lock") LockWorkStation();
    else if (a == L"displayoff") SendMessageTimeoutW(HWND_BROADCAST, WM_SYSCOMMAND, SC_MONITORPOWER, 2, SMTO_ABORTIFHUNG, 200, nullptr);
    else if (a == L"prevapp") PrevApp();
    else if (a == L"nextwin") CycleWin(1);
    else if (a == L"prevwin") CycleWin(-1);
    else if (a == L"screenshot") SendChord({VK_LWIN, VK_SHIFT, 'S'});
    else if (a == L"pinnedapps" && c >= 0) CornerPanel(K_PINAPPS, c);
    else if (a == L"pinnedfiles" && c >= 0) CornerPanel(K_PINFILES, c);
    else if (a == L"nextwall") WallNext();
    else if (a == L"gaming") GameToggle();
    else if (a == L"workspaces") WsPanel(c);
    else if (a == L"switcher") SwStep(1);
    else if (a == L"focus") QtFocus();
    else if (a == L"notes") MeetDialog(0, nullptr);
    else if (a == L"meetings") MeetDialog(1, nullptr);
    else if (a == L"rewrite") MeetDialog(2, nullptr);
    else if (a == L"clipboard") { QtHub(); QtOpen(QT_CLIP, L"Clipboard history"); }
    else if (a == L"ocr") QtOcr();
    else if (a == L"meeting") QtMeeting();
    else if (a == L"research") QtResearch();
    else if (a == L"middleclick") {  // the middle mouse button where the pointer is (a click on a link opens a new tab, on a tab closes it)
        INPUT in[2] = {};
        in[0].type = in[1].type = INPUT_MOUSE;
        in[0].mi.dwFlags = MOUSEEVENTF_MIDDLEDOWN;
        in[1].mi.dwFlags = MOUSEEVENTF_MIDDLEUP;
        SendInput(2, in, sizeof(INPUT));
    }
    else if (a == L"playpause") {
        keybd_event(VK_MEDIA_PLAY_PAUSE, 0, KEYEVENTF_EXTENDEDKEY, 0);
        keybd_event(VK_MEDIA_PLAY_PAUSE, 0, KEYEVENTF_EXTENDEDKEY | KEYEVENTF_KEYUP, 0);
    }
    else if (a == L"desknext" || a == L"deskprev") SendChord({VK_LWIN, VK_CONTROL, (WORD)(a == L"desknext" ? VK_RIGHT : VK_LEFT)});  // Windows' own shortcut and animation
    else if (a == L"alttab") SendChord({VK_MENU, VK_TAB});
    else if (a == L"alttabprev") SendChord({VK_MENU, VK_SHIFT, VK_TAB});
    else if (a == L"volup" || a == L"voldown" || a == L"mute") {  // the volume keys, so Windows shows its own slider
        if (a == L"mute") VolKeys(VK_VOLUME_MUTE, 1);
        else VolKeys(a == L"volup" ? VK_VOLUME_UP : VK_VOLUME_DOWN, 5);  // a tap or a sideways swipe: ten percent
    }
    else if (a == L"briup" || a == L"bridown") {
        int cur = Brightness(0), up = a == L"briup" ? 1 : -1;
        if (cur >= 0) {  // five points a swipe; a panel whose levels are further apart moves one level
            int got = Brightness(0, std::clamp(cur + 5 * up, 0, 100));
            if (got == cur) got = Brightness(up);
            g_bri = got;
            OsdShow(got);
            Redraw();
        }
    }
}
static void FireHotCorner(int c) {
    Wh_Log(L"Hot corner %d: %s", c, g_s.corner[c].c_str());
    FireAction(g_s.corner[c], c);
}

// The Windows taskbar (one per monitor) is hidden while the mod runs; auto-hide would still pop it up at the screen
// edge, so it is kept hidden, and shown again when the mod stops. shortcut: if windhawk.exe is killed it stays hidden
// until Explorer restarts or the mod runs once more.
static bool g_tbHidden;

// A hidden taskbar still reserves its strip of the work area, so maximised windows stopped short of the screen edge.
// Switching Explorer's taskbar to auto-hide while we run releases it; the original state is put back on exit.
static LPARAM g_tbState = -1;

static void HideTaskbarsNow(bool hide) {
    APPBARDATA ab{sizeof(ab)};
    ab.hWnd = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (hide && g_tbState < 0 && ab.hWnd) {
        g_tbState = (LPARAM)SHAppBarMessage(ABM_GETSTATE, &ab);
        if (!(g_tbState & ABS_AUTOHIDE)) { ab.lParam = g_tbState | ABS_AUTOHIDE; SHAppBarMessage(ABM_SETSTATE, &ab); }
    } else if (!hide && g_tbState >= 0 && ab.hWnd) {
        if (!(g_tbState & ABS_AUTOHIDE)) { ab.lParam = g_tbState; SHAppBarMessage(ABM_SETSTATE, &ab); }
        g_tbState = -1;
    }
    if (hide) g_tbHidden = true;
    else if (!g_tbHidden) return;
    for (PCWSTR cls : {L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd"})
        for (HWND h = nullptr; (h = FindWindowExW(nullptr, h, cls, nullptr));) {
            if (hide && IsWindowVisible(h)) ShowWindow(h, SW_HIDE);
            else if (!hide && !IsWindowVisible(h)) ShowWindow(h, SW_SHOWNA);
        }
    if (!hide) g_tbHidden = false;
}

// Hiding or showing Explorer's taskbar is a call into Explorer that waits for its answer. Explorer is slow while WSL or a network path is busy, and
// waiting on the bar's own thread froze the bar and the switcher. It runs on a short-lived thread now, one at a time; the 200 ms poll only
// starts it when the taskbar is actually showing.
static volatile LONG g_tbBusy;
static DWORD WINAPI TaskbarThread(LPVOID p) {
    HideTaskbarsNow(p != nullptr);
    InterlockedExchange(&g_tbBusy, 0);
    return 0;
}

static void HideTaskbars(bool hide) {
    if (hide) {  // nothing to do unless a taskbar is visible (or the auto-hide flag is still to be set); these calls never wait on Explorer
        bool work = g_tbState < 0 && FindWindowW(L"Shell_TrayWnd", nullptr);
        for (PCWSTR cls : {L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd"})
            for (HWND h = nullptr; !work && (h = FindWindowExW(nullptr, h, cls, nullptr));) work = IsWindowVisible(h);
        if (!work) return;
    } else {
        for (int i = 0; i < 40 && g_tbBusy; i++) Sleep(50);  // closing: let a running call finish first
    }
    if (InterlockedExchange(&g_tbBusy, 1)) return;
    HANDLE t = CreateThread(nullptr, 0, TaskbarThread, (LPVOID)(INT_PTR)hide, 0, nullptr);
    if (!t) { InterlockedExchange(&g_tbBusy, 0); return; }
    if (!hide) WaitForSingleObject(t, 3000);  // closing: the taskbar must be back before the bar is gone
    CloseHandle(t);
}

// ---- auto-hide: the bar slides off its edge when the pointer leaves it and returns at the screen edge
static ULONGLONG g_barAway;

static void PlaceBar(Strip& st) {
    if (!st.hwnd) return;
    int ext = g_s.barHz ? st.rc.bottom - st.rc.top : st.rc.right - st.rc.left, off = (int)((1 - g_barT) * ext + 0.5f);
    int dx = g_s.barSide == 0 ? -off : g_s.barSide == 2 ? off : 0, dy = g_s.barSide == 1 ? -off : g_s.barSide == 3 ? off : 0;
    SetWindowPos(st.hwnd, HWND_TOPMOST, st.rc.left + dx, st.rc.top + dy, 0, 0,
                 SWP_NOSIZE | SWP_NOACTIVATE);
}

static void BarSlideStep() {
    const double now = NowMs();
    const float d = g_barTarget - g_barT, step = .14f * (.4f + fabsf(d)) * (float)std::clamp((now - g_slideLast) / 15.6, 0.0, 3.0);  // the same speed at any refresh rate
    g_slideLast = now;
    g_barT = fabsf(d) <= step ? g_barTarget : g_barT + (d > 0 ? step : -step);
    g_barT = std::clamp(g_barT, 0.f, 1.f);
    PlaceBar(g_strips[0]);
    for (auto& m : g_more) PlaceBar(m->s[0]);
    if (g_barT == g_barTarget) g_slideRun = false;
}

// exact: the window is exactly the monitor, the way Chromium and Electron make an HTML5 full-screen video (Windows does not always report those as "busy")
static bool FrontCoversScreen(bool exact = false) {
    HWND f = GetForegroundWindow();
    if (!f || f == GetShellWindow() || f == GetDesktopWindow() || (!exact && (GetWindowLongW(f, GWL_STYLE) & WS_CAPTION) == WS_CAPTION)) return false;
    WCHAR cls[32];
    GetClassNameW(f, cls, 32);
    if (!wcscmp(cls, L"Progman") || !wcscmp(cls, L"WorkerW")) return false;
    RECT r;
    MONITORINFO mi{sizeof(mi)};
    if (!GetWindowRect(f, &r) || !GetMonitorInfoW(MonitorFromWindow(f, MONITOR_DEFAULTTONEAREST), &mi)) return false;
    if (exact) return r.left == mi.rcMonitor.left && r.top == mi.rcMonitor.top && r.right == mi.rcMonitor.right && r.bottom == mi.rcMonitor.bottom;
    return r.left <= mi.rcMonitor.left && r.top <= mi.rcMonitor.top && r.right >= mi.rcMonitor.right && r.bottom >= mi.rcMonitor.bottom;
}

// ---------------------------------------------------------------- Gaming mode
// Freezes (suspends, never kills) the apps named in "gameApps", so they use no CPU and their memory is trimmed for the game; they
// resume the moment the mode ends, or while one is in front of the game. It also raises the full-screen game's priority, asks
// Windows for its best-performance power mode and turns Do Not Disturb on, and puts all of it back afterwards. Windows' own
// processes, security software and anything the bar needs are never frozen, whatever the list says.
// shortcut: apps started after the mode began are not frozen (it takes the list once); a crash leaves them frozen until the
// bar starts again (gaming.txt records them and the next start resumes them).
struct GameProc { DWORD pid; FILETIME ct; std::wstring exe; bool frozen; };
static bool g_gameAuto;
static int g_gameQuiet;
static std::vector<GameProc> g_gameProcs;
static DWORD g_gameFg;                // the game whose priority was raised
static DWORD g_gameFgPrio;
static bool g_gamePrevDnd, g_gameDndSet;
static GUID g_gamePrevOv;
static bool g_gameOvSet;
typedef LONG(NTAPI* NtProcFn)(HANDLE);
typedef DWORD(WINAPI* PwrGetOv)(GUID*);
typedef DWORD(WINAPI* PwrSetOv)(const GUID*);
static const GUID kOvBest = {0xded574b5, 0x45a0, 0x4f42, {0x87, 0x37, 0x46, 0x34, 0x5c, 0x09, 0xc2, 0x38}};

static std::wstring GamePath() {
    WCHAR p[MAX_PATH];
    if (!GetEnvironmentVariableW(L"APPDATA", p, MAX_PATH)) return L"";
    std::wstring d = std::wstring(p) + L"\\FrameShell";
    CreateDirectoryW(d.c_str(), nullptr);
    return d + L"\\gaming.txt";
}
static std::wstring LowerW(std::wstring s) { for (auto& c : s) c = towlower(c); return s; }
static std::wstring ExeOfPid(DWORD pid) {
    std::wstring r;
    if (HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid)) {
        WCHAR b[MAX_PATH];
        DWORD n = MAX_PATH;
        if (QueryFullProcessImageNameW(h, 0, b, &n)) { r = b; r = r.substr(r.find_last_of(L'\\') + 1); }
        CloseHandle(h);
    }
    return LowerW(r);
}
static bool GameNever(const std::wstring& e) {  // lower case exe names that are never frozen
    static const PCWSTR kNever[] = {L"explorer.exe", L"dwm.exe", L"winlogon.exe", L"csrss.exe", L"lsass.exe", L"services.exe", L"svchost.exe",
        L"smss.exe", L"sihost.exe", L"ctfmon.exe", L"fontdrvhost.exe", L"wininit.exe", L"taskmgr.exe", L"msmpeng.exe", L"securityhealthsystray.exe",
        L"searchhost.exe", L"startmenuexperiencehost.exe", L"shellexperiencehost.exe", L"textinputhost.exe", L"audiodg.exe", L"frameshell.exe",
        L"settings.exe", L"fsindex.exe", L"system", L"registry", L"conhost.exe", L"runtimebroker.exe", L"wudfhost.exe"};
    for (PCWSTR n : kNever) if (e == n) return true;
    return false;
}
static void GameSave() {
    std::string s = std::string("D ") + (g_gameDndSet ? (g_gamePrevDnd ? "1" : "0") : "-") + " ";
    if (g_gameOvSet) { char b[48]; sprintf_s(b, "%08lX-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X", g_gamePrevOv.Data1, g_gamePrevOv.Data2, g_gamePrevOv.Data3, g_gamePrevOv.Data4[0], g_gamePrevOv.Data4[1], g_gamePrevOv.Data4[2], g_gamePrevOv.Data4[3], g_gamePrevOv.Data4[4], g_gamePrevOv.Data4[5], g_gamePrevOv.Data4[6], g_gamePrevOv.Data4[7]); s += b; }
    else s += "-";
    s += "\n";
    for (auto& p : g_gameProcs) s += "P " + std::to_string(p.pid) + " " + std::to_string(p.ct.dwLowDateTime) + " " + std::to_string(p.ct.dwHighDateTime) + "\n";
    std::wstring path = GamePath();
    if (g_gameProcs.empty() && !g_gameDndSet && !g_gameOvSet) { DeleteFileW(path.c_str()); return; }
    HANDLE h = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return;
    DWORD w;
    WriteFile(h, s.data(), (DWORD)s.size(), &w, nullptr);
    CloseHandle(h);
}
static void GameFreeze(GameProc& p, bool on) {  // the process is the same one (same start time) or nothing happens
    static auto fn = [](bool suspend) { return (NtProcFn)GetProcAddress(GetModuleHandleW(L"ntdll.dll"), suspend ? "NtSuspendProcess" : "NtResumeProcess"); };
    HANDLE h = OpenProcess(PROCESS_SUSPEND_RESUME | PROCESS_QUERY_LIMITED_INFORMATION | PROCESS_SET_QUOTA, FALSE, p.pid);
    if (!h) return;
    FILETIME c, e, k, u;
    if (GetProcessTimes(h, &c, &e, &k, &u) && c.dwLowDateTime == p.ct.dwLowDateTime && c.dwHighDateTime == p.ct.dwHighDateTime) {
        if (auto f = fn(on)) f(h);
        if (on) EmptyWorkingSet(h);  // its memory goes to the page file: the game gets the RAM
        p.frozen = on;
    }
    CloseHandle(h);
}
static void GamePrio(DWORD pid, DWORD cls) {
    if (HANDLE h = OpenProcess(PROCESS_SET_INFORMATION, FALSE, pid)) { SetPriorityClass(h, cls); CloseHandle(h); }
}
static void GameTick() {  // runs twice a second while the mode is on
    if (!g_game) return;
    HWND fg = GetForegroundWindow();
    DWORD pid = 0;
    if (fg) GetWindowThreadProcessId(fg, &pid);
    std::wstring fe = pid ? ExeOfPid(pid) : L"";
    for (auto& p : g_gameProcs) {  // an app you switch to wakes up, and sleeps again when you leave it
        const bool want = p.exe != fe;
        if (want != p.frozen) GameFreeze(p, want);
    }
    if (pid && pid != g_gameFg && FrontCoversScreen() && !GameNever(fe) && pid != GetCurrentProcessId()) {
        if (g_gameFg) GamePrio(g_gameFg, g_gameFgPrio);
        g_gameFg = pid;
        HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
        g_gameFgPrio = h ? GetPriorityClass(h) : NORMAL_PRIORITY_CLASS;
        if (h) CloseHandle(h);
        if (g_gameFgPrio != HIGH_PRIORITY_CLASS) GamePrio(pid, HIGH_PRIORITY_CLASS);
    }
}
static void GameOn() {
    if (g_game) return;
    g_game = true;
    std::vector<std::wstring> names;
    {
        std::wstring cur;
        for (wchar_t c : g_s.gameApps + L",") {
            if (c == L',' || c == L';' || c == L'\n' || c == L'\r') { while (!cur.empty() && iswspace(cur.back())) cur.pop_back(); if (!cur.empty()) names.push_back(LowerW(cur)); cur.clear(); }
            else if (!(cur.empty() && iswspace(c))) cur += c;
        }
    }
    DWORD session = 0, me = GetCurrentProcessId();
    ProcessIdToSessionId(me, &session);
    if (HANDLE sn = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0)) {
        PROCESSENTRY32W pe{sizeof(pe)};
        for (BOOL ok = Process32FirstW(sn, &pe); ok; ok = Process32NextW(sn, &pe)) {
            std::wstring e = LowerW(pe.szExeFile);
            if (pe.th32ProcessID == me || GameNever(e) || std::find(names.begin(), names.end(), e) == names.end()) continue;
            DWORD s2 = 0;
            if (!ProcessIdToSessionId(pe.th32ProcessID, &s2) || s2 != session) continue;
            HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pe.th32ProcessID);
            if (!h) continue;
            FILETIME c, x, k, u;
            if (GetProcessTimes(h, &c, &x, &k, &u)) g_gameProcs.push_back({pe.th32ProcessID, c, e, false});
            CloseHandle(h);
        }
        CloseHandle(sn);
    }
    if (g_s.gameDnd) { g_gamePrevDnd = g_dnd; g_gameDndSet = true; SetDnd(true); }
    if (g_s.gamePower) {
        HMODULE pw = LoadLibraryW(L"powrprof.dll");
        auto get = pw ? (PwrGetOv)GetProcAddress(pw, "PowerGetActualOverlayScheme") : nullptr;
        auto set = pw ? (PwrSetOv)GetProcAddress(pw, "PowerSetActiveOverlayScheme") : nullptr;
        if (get && set && get(&g_gamePrevOv) == 0 && set(&kOvBest) == 0) g_gameOvSet = true;
    }
    GameSave();  // before anything is frozen: a crash must not leave apps asleep without a note
    GameTick();
}
static void GameResumeAll() {
    for (auto& p : g_gameProcs) if (p.frozen) GameFreeze(p, false);
}
static void GameOff() {
    if (!g_game) return;
    g_game = false;
    GameResumeAll();
    g_gameProcs.clear();
    if (g_gameFg) { GamePrio(g_gameFg, g_gameFgPrio); g_gameFg = 0; }
    if (g_gameDndSet) { SetDnd(g_gamePrevDnd); g_gameDndSet = false; }
    if (g_gameOvSet) {
        if (HMODULE pw = LoadLibraryW(L"powrprof.dll"))
            if (auto set = (PwrSetOv)GetProcAddress(pw, "PowerSetActiveOverlayScheme")) set(&g_gamePrevOv);
        g_gameOvSet = false;
    }
    GameSave();
}
static void GameToggle() { g_gameAuto = false; if (g_game) GameOff(); else GameOn(); Redraw(); }
// the start after a crash or a kill: resume what the last run froze and put the settings back
static void GameRecover() {
    std::wstring path = GamePath();
    HANDLE h = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return;
    char b[8192];
    DWORD n = 0;
    ReadFile(h, b, sizeof(b) - 1, &n, nullptr);
    CloseHandle(h);
    b[n] = 0;
    char* ctx = nullptr;
    for (char* ln = strtok_s(b, "\n", &ctx); ln; ln = strtok_s(nullptr, "\n", &ctx)) {
        if (ln[0] == 'P') {
            unsigned long pid = 0, lo = 0, hi = 0;
            if (sscanf_s(ln, "P %lu %lu %lu", &pid, &lo, &hi) == 3) { GameProc p{pid, {lo, hi}, L"", true}; GameFreeze(p, false); }
        } else if (ln[0] == 'D') {
            char d = 0;
            if (sscanf_s(ln, "D %c", &d, 1) == 1 && (d == '0' || d == '1')) SetDnd(d == '1');
            GUID g{};
            unsigned a[11];
            if (const char* sp = strchr(ln + 2, ' ')) if (sscanf_s(sp + 1, "%8x-%4x-%4x-%2x%2x-%2x%2x%2x%2x%2x%2x", &a[0], &a[1], &a[2], &a[3], &a[4], &a[5], &a[6], &a[7], &a[8], &a[9], &a[10]) == 11) {
                g.Data1 = a[0]; g.Data2 = (USHORT)a[1]; g.Data3 = (USHORT)a[2];
                for (int i = 0; i < 8; i++) g.Data4[i] = (BYTE)a[3 + i];
                if (HMODULE pw = LoadLibraryW(L"powrprof.dll"))
                    if (auto set = (PwrSetOv)GetProcAddress(pw, "PowerSetActiveOverlayScheme")) set(&g);
            }
        }
    }
    DeleteFileW(path.c_str());
}
// called from the half-second refresh: starts and ends the mode by itself when "gameAuto" is on
static void GameAuto(bool full) {
    if (g_s.gameAuto) {
        if (full && !g_game) { GameOn(); g_gameAuto = true; g_gameQuiet = 0; Redraw(); }
        else if (g_game && g_gameAuto) {
            g_gameQuiet = full ? 0 : g_gameQuiet + 1;
            if (g_gameQuiet >= 6) { GameOff(); g_gameAuto = false; Redraw(); }  // three seconds out of the game, so alt-tab does not flap it
        }
    }
    GameTick();
}

static void BarAutoHide() {
    if (!(g_s.autoHide || g_s.smartHide || g_s.hideOnDesktop) || !g_shown || !g_strips[0].hwnd) return;
    POINT p;
    GetCursorPos(&p);
    auto at = [&](const RECT& m, const Strip& bar, int hover) {  // the pointer is at the bar's edge of this screen, or on the bar
        return (PtInRect(&m, p) && (g_s.barSide == 2 ? p.x >= m.right - 1 : g_s.barSide == 1 ? p.y <= m.top : g_s.barSide == 3 ? p.y >= m.bottom - 1 : p.x <= m.left)) ||
               (g_barT > 0.05f && PtInRect(&bar.rc, p)) || hover >= 0;
    };
    bool edge = at(g_mon, g_strips[0], g_hover);
    for (auto& m : g_more) edge |= at(m->rc, m->s[0], m->b.hover);  // the bars come and go together
    bool busy = (g_s.smartHide || g_s.hideOnDesktop) && std::any_of(g_apps.begin(), g_apps.end(), [](const App& a) { return !a.wins.empty() && !a.minimized; });
    bool want = (g_s.smartHide && !busy) || (g_s.hideOnDesktop && busy) || edge || g_panel.hwnd;
    if (want) g_barAway = 0;
    else if (!g_barAway) g_barAway = GetTickCount64();
    float target = want || (g_barAway && GetTickCount64() - g_barAway < 600) ? 1.f : 0.f;
    if (target != g_barTarget) {
        g_barTarget = target;
        if (!g_slideRun) { g_slideLast = NowMs(); g_slideRun = true; }
        FrameKick();
    }
}

// ---------------------------------------------------------------- touchpad gestures
// Three and four finger swipes and taps on a Precision Touchpad, read from the raw touch data (Raw Input), so they can
// run any hot-corner style action. Windows' own gestures for the same finger counts are switched off while ours are on
// (GestHandOff) and put back afterwards, so a swipe is never handled twice.

// ==gest-recogniser-begin
struct GestTrack {
    bool armed = true, active = false, fired = false;
    int peak = 0, prevN = 0;
    DWORD t0 = 0, tTouch = 0;
    float sx = 0, sy = 0, cx = 0, cy = 0;  // where the gesture began and where it is, in pad widths
    float px = 0, py = 0;                  // where the first fingers went down, to tell a scroll from a landing
};
// Feed one frame: n fingers down and their centre (in pad widths). Returns fingers * 10 + kind (1 tap, 2 left, 3 right, 4 up, 5 down),
// or 0 while nothing is decided. A swipe fires as soon as it is long enough; a tap when the fingers lift quickly.
static int GestFeed(GestTrack& g, int n, float cx, float cy, DWORD now, float swipe, float tall = 1.f) {
    if (n > 0 && g.prevN == 0) g.tTouch = now;
    if (n != g.prevN) { g.px = cx; g.py = cy; }  // the centre jumps when a finger lands or lifts: measure travel from there
    g.prevN = n;
    if (n == 0) g.armed = true;
    bool three = n >= 3 && n <= 4;
    // fingers that already travelled before the third one landed are a scroll or pinch, not a gesture
    if (n > 0 && n < 3 && std::max(fabsf(cx - g.px), fabsf(cy - g.py)) > .06f) g.armed = false;
    if (three && !g.active) {
        if (g.armed && now - g.tTouch <= 600) {
            g.active = true; g.fired = false; g.peak = n; g.t0 = now;
            g.sx = g.cx = cx; g.sy = g.cy = cy;
        }
        g.armed = false;
        return 0;
    }
    if (three) {
        if (n > g.peak) { g.peak = n; g.sx = g.cx = cx; g.sy = g.cy = cy; return 0; }  // another finger landed: measure from here
        if (n < g.peak) return 0;
        g.cx = cx; g.cy = cy;
        float dx = cx - g.sx, dy = cy - g.sy, ax = fabsf(dx), ay = fabsf(dy);
        // the pad is shorter than it is wide (tall = height / width), so an up or down swipe needs less distance
        float vs = swipe * tall * .75f;
        if (!g.fired && ((ax >= swipe && ax >= 1.5f * ay) || (ay >= vs && ay >= 1.5f * ax))) {
            g.fired = true;
            return g.peak * 10 + (ax > ay ? (dx < 0 ? 2 : 3) : (dy < 0 ? 4 : 5));
        }
        return 0;
    }
    if (!g.active) return 0;
    g.active = false;  // fewer than three (or five or more) fingers: the gesture is over
    bool tap = !g.fired && n < 3 && now - g.t0 <= 350 && std::max(fabsf(g.cx - g.sx), fabsf(g.cy - g.sy)) < swipe * .4f;
    return tap ? g.peak * 10 + 1 : 0;
}
// ==gest-recogniser-end

struct TpInfo {
    std::vector<BYTE> prep;
    std::vector<USHORT> links, conf;  // the contact slots of a report, and those that carry a Confidence bit
    LONG xl = 0, yl = 0;
    float lx = 1, ly = 1, aspect = 1;
    bool ok = false;
};
static std::map<HANDLE, TpInfo> g_tp;
static GestTrack g_gt;
static std::vector<std::pair<float, float>> g_gFrame;  // the fingers of the frame being collected
static int g_gExpect, g_gSeen;

static TpInfo* TpGet(HANDLE dev) {
    auto it = g_tp.find(dev);
    if (it != g_tp.end()) return it->second.ok ? &it->second : nullptr;
    TpInfo& t = g_tp[dev];
    UINT sz = 0;
    GetRawInputDeviceInfoW(dev, RIDI_PREPARSEDDATA, nullptr, &sz);
    if (!sz) return nullptr;
    t.prep.resize(sz);
    if (GetRawInputDeviceInfoW(dev, RIDI_PREPARSEDDATA, t.prep.data(), &sz) == (UINT)-1) return nullptr;
    auto pp = (PHIDP_PREPARSED_DATA)t.prep.data();
    HIDP_CAPS caps;
    if (HidP_GetCaps(pp, &caps) != HIDP_STATUS_SUCCESS) return nullptr;
    USHORT n = caps.NumberInputValueCaps;
    std::vector<HIDP_VALUE_CAPS> vc(n);
    if (!n || HidP_GetValueCaps(HidP_Input, vc.data(), &n, pp) != HIDP_STATUS_SUCCESS) return nullptr;
    LONG xh = 0, yh = 0, xp = 0, yp = 0, yl = 0;
    for (USHORT i = 0; i < n; i++) {
        HIDP_VALUE_CAPS& c = vc[i];
        if (c.IsRange || c.UsagePage != 0x01) continue;
        if (c.NotRange.Usage == 0x30) { t.links.push_back(c.LinkCollection); t.xl = c.LogicalMin; xh = c.LogicalMax; xp = c.PhysicalMax - c.PhysicalMin; }
        if (c.NotRange.Usage == 0x31) { yl = c.LogicalMin; yh = c.LogicalMax; yp = c.PhysicalMax - c.PhysicalMin; }
    }
    t.yl = yl;
    if (t.links.empty() || xh <= t.xl || yh <= yl) return nullptr;
    std::sort(t.links.begin(), t.links.end());
    t.links.erase(std::unique(t.links.begin(), t.links.end()), t.links.end());
    t.lx = (float)(xh - t.xl);
    t.ly = (float)(yh - yl);
    t.aspect = xp > 0 && yp > 0 ? (float)yp / xp : t.ly / t.lx;
    USHORT bn = caps.NumberInputButtonCaps;
    std::vector<HIDP_BUTTON_CAPS> bc(bn);
    if (bn && HidP_GetButtonCaps(HidP_Input, bc.data(), &bn, pp) == HIDP_STATUS_SUCCESS)
        for (USHORT i = 0; i < bn; i++)
            if (!bc[i].IsRange && bc[i].UsagePage == 0x0D && bc[i].NotRange.Usage == 0x47) t.conf.push_back(bc[i].LinkCollection);
    t.ok = true;
    return &t;
}

// "windows" leaves a swipe to Windows' own gesture. Windows has one setting for all swipes of a finger count, so it takes all of them.
static bool GestWindows(int f) {
    for (int j = 1; j < 5; j++) if (g_s.gestAct[f - 3][j] == L"windows") return true;
    return false;
}

static void GestRun(int code) {
    int f = code / 10, k = code % 10;
    if (f < 3 || f > 4 || k < 1 || k > 5) return;
    const std::wstring& a = g_s.gestAct[f - 3][k - 1];
    if (a == L"windows" || (k > 1 && GestWindows(f))) return;
    if (a == L"switcher") { SwStep(k == 3 ? -1 : 1); return; }  // a flick too quick to follow: one card, right = back
    if (!a.empty() && a != L"none") { Wh_Log(L"Gesture %d: %s", code, a.c_str()); FireAction(a, -1); }
}

// One frame of the pad: n fingers down and their centre, in pad widths
static void GestFrame(int n, float cx, float cy, float aspect) {
    const bool was = g_gt.active;
    const DWORD now = GetTickCount();
    int code = GestFeed(g_gt, n, cx, cy, now, g_s.gestSwipe, aspect);
    // Three fingers moving sideways, with the switcher on a left or right swipe: the cards follow the fingers, lifting picks the middle one
    static float ax, ay;  // where the last sideways movement ended: moving down from there cancels
    if (!was && g_gt.active) { g_swGestDone = false; ax = cx; ay = cy; }
    if (g_gt.active && g_gt.peak == 3 && n == 3 && !g_swGestDone && !GestWindows(3) && (g_s.gestAct[0][1] == L"switcher" || g_s.gestAct[0][2] == L"switcher")) {
        const float dx = g_gt.cx - g_gt.sx, dy = g_gt.cy - g_gt.sy;
        if (g_swScrub || (!g_gt.fired && fabsf(dx) > g_s.gestSwipe * .2f && fabsf(dx) > 1.5f * fabsf(dy))) {
            if (!g_swScrub || fabsf(cx - ax) > .03f) { ax = cx; ay = cy; }
            if (g_swScrub && cy - ay > .07f) SwCancel();
            else SwScrub(-dx / (g_s.gestSwipe * .9f));
        }
    }
    // Volume on an up or down swipe follows the fingers, as Windows' own gesture does: two percent for each small movement,
    // back again when they move back, and it starts after a much shorter travel than a swipe
    static int vol;       // while following: +1 moving up is louder, -1 quieter, 0 not following
    static float volAt;   // the height the last volume step was taken at
    if (!was && g_gt.active) vol = 0;
    if (g_gt.active && n == g_gt.peak && !g_swScrub && !g_swGestDone && !GestWindows(g_gt.peak)) {
        const float dx = g_gt.cx - g_gt.sx, dy = g_gt.cy - g_gt.sy;
        if (!vol && fabsf(dy) > g_s.gestSwipe * .15f && fabsf(dy) > 1.5f * fabsf(dx)) {
            const std::wstring& a = g_s.gestAct[g_gt.peak - 3][dy < 0 ? 3 : 4];
            if (a == L"volup" || a == L"voldown") {
                vol = (a == L"volup") == (dy < 0) ? 1 : -1;
                volAt = g_gt.sy;
                g_gt.fired = true;  // not a swipe or a tap any more
            }
        }
        const float step = g_s.gestSwipe * .08f;  // medium: the height of the pad is about three quarters of the volume
        if (vol)
            if (const int by = (int)((volAt - g_gt.cy) / step)) {
                volAt -= by * step;
                VolKeys(by * vol > 0 ? VK_VOLUME_UP : VK_VOLUME_DOWN, abs(by));
            }
    }
    if (vol) code = 0;
    if (g_swScrub || (g_swGestDone && (was || g_gt.active))) code = 0;  // the swipe is being followed, not fired
    if (was && !g_gt.active && g_swScrub) SwCommit();
    if (was && !g_gt.active)
        Wh_Log(L"touchpad: gesture over, %d fingers, moved %.3f,%.3f pad widths in %lu ms, %s", g_gt.peak, g_gt.cx - g_gt.sx, g_gt.cy - g_gt.sy, now - g_gt.t0,
               g_swGestDone ? L"window switcher" : code ? L"recognised as a tap" : g_gt.fired ? L"swipe already run" : L"too short or too slow for a swipe or tap");
    GestRun(code);
}

static void GestReport(TpInfo& t, BYTE* rep, ULONG len) {
    auto pp = (PHIDP_PREPARSED_DATA)t.prep.data();
    ULONG cnt = 0;
    bool haveCount = HidP_GetUsageValue(HidP_Input, 0x0D, 0, 0x54, &cnt, pp, (PCHAR)rep, len) == HIDP_STATUS_SUCCESS;
    if (haveCount && cnt > 0) { g_gFrame.clear(); g_gExpect = (int)cnt; g_gSeen = 0; }  // the first report of a frame
    else if (!haveCount) { g_gFrame.clear(); g_gExpect = (int)t.links.size(); g_gSeen = 0; }
    if (g_gExpect <= 0) return;
    int valid = std::min((int)t.links.size(), g_gExpect - g_gSeen);
    ULONG maxU = HidP_MaxUsageListLength(HidP_Input, 0x0D, pp);
    std::vector<USHORT> us(maxU ? maxU : 1);
    for (int i = 0; i < valid; i++) {
        USHORT link = t.links[i];
        ULONG un = maxU;
        bool tip = false, conf = std::find(t.conf.begin(), t.conf.end(), link) == t.conf.end();
        if (HidP_GetUsages(HidP_Input, 0x0D, link, us.data(), &un, pp, (PCHAR)rep, len) == HIDP_STATUS_SUCCESS)
            for (ULONG u = 0; u < un; u++) {
                if (us[u] == 0x42) tip = true;
                if (us[u] == 0x47) conf = true;
            }
        ULONG x = 0, y = 0;
        if (tip && conf && HidP_GetUsageValue(HidP_Input, 0x01, link, 0x30, &x, pp, (PCHAR)rep, len) == HIDP_STATUS_SUCCESS &&
            HidP_GetUsageValue(HidP_Input, 0x01, link, 0x31, &y, pp, (PCHAR)rep, len) == HIDP_STATUS_SUCCESS)
            g_gFrame.push_back({((float)(LONG)x - t.xl) / t.lx, ((float)(LONG)y - t.yl) / t.ly * t.aspect});
    }
    g_gSeen += valid;
    if (g_gSeen < g_gExpect) return;  // the rest comes in the next report
    g_gExpect = 0;
    float cx = 0, cy = 0;
    for (auto& p : g_gFrame) { cx += p.first; cy += p.second; }
    int n = (int)g_gFrame.size();
    static int lastN = -1;
    if (n != lastN) { Wh_Log(L"touchpad: %d finger(s) down", n); lastN = n; }
    if (n) { cx /= n; cy /= n; }
    GestFrame(n, cx, cy, t.aspect);
}

static void GestInput(HRAWINPUT h) {
    UINT sz = 0;
    if (GetRawInputData(h, RID_INPUT, nullptr, &sz, sizeof(RAWINPUTHEADER)) || !sz) return;
    std::vector<BYTE> buf(sz);
    if (GetRawInputData(h, RID_INPUT, buf.data(), &sz, sizeof(RAWINPUTHEADER)) != sz) return;
    RAWINPUT* ri = (RAWINPUT*)buf.data();
    if (ri->header.dwType != RIM_TYPEHID || !g_s.gestOn) return;
    TpInfo* t = TpGet(ri->header.hDevice);
    if (!t) return;
    for (DWORD i = 0; i < ri->data.hid.dwCount; i++) GestReport(*t, ri->data.hid.bRawData + i * ri->data.hid.dwSizeHid, ri->data.hid.dwSizeHid);
}

static bool GestUses(int f, bool tap) {
    if (!tap && GestWindows(f)) return false;
    for (int j = 0; j < 5; j++) {
        if ((j == 0) != tap) continue;
        const std::wstring& a = g_s.gestAct[f - 3][j];
        if (!a.empty() && a != L"none" && a != L"windows") return true;
    }
    return false;
}

// Windows' own gestures for a finger count are set to "Nothing" while ours use it; the old value is kept in state.ini
// and written back when ours are off, when FrameShell quits, or on the next start after a crash.
static void GestHandOff(bool quitting) {
    struct W { PCWSTR name; int fingers; bool tap; };
    static const W ws[] = {{L"ThreeFingerSlideEnabled", 3, false}, {L"ThreeFingerTapEnabled", 3, true},
                           {L"FourFingerSlideEnabled", 4, false}, {L"FourFingerTapEnabled", 4, true}};
    HKEY k;
    if (RegCreateKeyExW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\PrecisionTouchPad", 0, nullptr, 0, KEY_QUERY_VALUE | KEY_SET_VALUE,
                        nullptr, &k, nullptr) != ERROR_SUCCESS)
        return;
    bool changed = false;
    for (const W& w : ws) {
        bool want = !quitting && g_s.gestOn && g_s.gestWin && GestUses(w.fingers, w.tap);
        WCHAR bk[64], old[32] = L"";
        swprintf_s(bk, L"gestBak_%s", w.name);
        Wh_GetStringValue(bk, old, 32);
        DWORD cur = 0, sz = sizeof(cur), ty = 0;
        bool has = RegQueryValueExW(k, w.name, nullptr, &ty, (BYTE*)&cur, &sz) == ERROR_SUCCESS && ty == REG_DWORD;
        if (want) {
            if (!old[0]) Wh_SetStringValue(bk, has ? std::to_wstring(cur).c_str() : L"-");
            if (!has || cur != 0) { DWORD z = 0; RegSetValueExW(k, w.name, 0, REG_DWORD, (BYTE*)&z, sizeof(z)); changed = true; }
        } else if (old[0]) {
            if (!wcscmp(old, L"-")) RegDeleteValueW(k, w.name);
            else { DWORD v = (DWORD)_wtoi(old); RegSetValueExW(k, w.name, 0, REG_DWORD, (BYTE*)&v, sizeof(v)); }
            Wh_SetStringValue(bk, L"");
            changed = true;
        }
    }
    RegCloseKey(k);
    if (changed) SendMessageTimeoutW(HWND_BROADCAST, WM_SETTINGCHANGE, 0, (LPARAM)L"ImmersiveColorSet", SMTO_ABORTIFHUNG, 200, nullptr);
}

static void GestRegister(HWND h) {
    RAWINPUTDEVICE d{0x0D, 0x05, h ? (DWORD)RIDEV_INPUTSINK : (DWORD)RIDEV_REMOVE, h};
    RegisterRawInputDevices(&d, 1, sizeof(d));
    g_gt = GestTrack();
    g_gFrame.clear();
    g_gExpect = 0;
}

// ---------------------------------------------------------------- the dock
// The apps in a dock of their own, at the left or bottom edge: a full-length strip that keeps its space, or a floating
// plank that hides until the edge is touched. The bar goes to the top and keeps everything else.
namespace dk {
static Strip st;
static std::map<std::wstring, ID2D1Bitmap*> icons;
static std::map<std::wstring, float> grow;          // each icon's magnification, easing
static std::map<std::wstring, ULONGLONG> launched;  // apps that were just started: they hop
struct Cell { float a, b; std::wstring key; };      // along the edge, in units
static std::vector<Cell> cells;
static float scale = 1, slide = 0;                  // slide: 0 shown, 1 hidden
static bool full, strip, bottom, reserved;
static ULONGLONG awayAt;
static UINT interval;
static const float kIcon = 40, kCell = 48, kThick = 56, kWin = 100;  // units at 96 dpi

static void Tick();
static void Stop() {
    if (!st.hwnd) return;
    if (reserved) UnregisterBar(st);
    reserved = false;
    for (auto& [k, b] : icons) b->Release();
    icons.clear();
    grow.clear();
    launched.clear();
    cells.clear();
    FreeBuffers(st);
    DestroyWindow(st.hwnd);
    st.hwnd = nullptr;
    interval = 0;
}
static const App* At(float m) {
    for (auto& c : cells)
        if (m >= c.a && m < c.b)
            for (auto& a : g_apps) if (a.key == c.key) return &a;
    return nullptr;
}
static float Along(LPARAM l) { return (bottom ? (short)LOWORD(l) : (short)HIWORD(l)) / scale; }
static LRESULT CALLBACK Proc(HWND h, UINT msg, WPARAM w, LPARAM l) {
    switch (msg) {
        case WM_MOUSEACTIVATE: return MA_NOACTIVATE;
        case WM_TIMER: Tick(); return 0;
        case WM_LBUTTONUP:
        case WM_MBUTTONUP: {
            const App* a = At(Along(l));
            if (!a) return 0;
            if (msg == WM_MBUTTONUP) { for (HWND x : a->wins) PostMessageW(x, WM_CLOSE, 0, 0); return 0; }
            if (a->wins.empty()) launched[a->key] = GetTickCount64();
            const App copy = *a;
            ClickApp(copy, false);
            Tick();
            return 0;
        }
        case WM_RBUTTONUP: {  // the bar's own app menu, opened beside the dock
            const App* a = At(Along(l));
            if (!a) return 0;
            g_menuKey = a->key;
            HidePanel();
            GetCursorPos(&g_menuOrigin);
            g_menuAway = 0;
            const int off = (int)((kThick + 14) * scale);
            if (bottom) TogglePanel(K_APP, 0, std::max((int)g_menuOrigin.x - (int)kPanelW / 2, (int)g_mon.left + 8), 2);
            else TogglePanel(K_APP, g_menuOrigin.y, g_mon.left + off);
            return 0;
        }
    }
    return DefWindowProcW(h, msg, w, l);
}
// Where the dock's window goes, in pixels: along the whole edge, thick enough for a magnified, hopping icon.
static RECT Place() {
    const int F = g_s.frameWidth, T = (int)(kWin * scale);
    const int top = g_strips[0].rc.bottom;
    if (bottom) return {g_mon.left + F, g_mon.bottom - F - T, g_mon.right - F, g_mon.bottom - F};
    return {g_mon.left + F, top, g_mon.left + F + T, g_mon.bottom - F};
}
static void Start() {
    static bool reg;
    if (!reg) {
        WNDCLASSW wc{};
        wc.lpfnWndProc = Proc;
        wc.hInstance = GetModuleHandle(nullptr);
        wc.lpszClassName = L"FsDock";
        wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
        RegisterClassW(&wc);
        reg = true;
    }
    scale = std::max(GetDpiForSystem() / 96.f, 1.f);
    bottom = g_s.dock == 2;
    strip = !g_s.dockPlank;
    st.edge = 9;
    st.rc = Place();
    st.hwnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE, L"FsDock", L"", WS_POPUP,
                              st.rc.left, st.rc.top, 1, 1, nullptr, nullptr, GetModuleHandle(nullptr), nullptr);
    if (!st.hwnd) return;
    CreateBuffers(st);
    if (strip) {  // windows stop beside the full-length dock
        RegisterBar(st, bottom ? ABE_BOTTOM : ABE_LEFT, g_s.frameWidth + (int)(kThick * scale));
        reserved = true;
    }
    slide = strip ? 0.f : 1.f;
}
static void Draw(float len, POINT cur, bool over, ULONGLONG now) {
    ID2D1DCRenderTarget* rt = st.rt;
    const int W = st.rc.right - st.rc.left, H = st.rc.bottom - st.rc.top;
    RECT all{0, 0, W, H};
    rt->BindDC(st.mdc, &all);
    rt->BeginDraw();
    rt->Clear(D2D1::ColorF(0, 0));
    rt->SetTransform(D2D1::Matrix3x2F::Scale(scale, scale));
    ID2D1SolidColorBrush *bg = nullptr, *tx = nullptr, *ac = nullptr, *edge = nullptr;
    rt->CreateSolidColorBrush(Alpha(g_s.bg, 0.8f), &bg);
    rt->CreateSolidColorBrush(g_s.text, &tx);
    rt->CreateSolidColorBrush(Bright(g_s.accent), &ac);
    rt->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 0.14f), &edge);
    // d counts inward from the screen edge, m along it
    const auto R = [&](float m, float d, float m2, float d2) { return bottom ? D2D1::RectF(m, kWin - d2, m2, kWin - d) : D2D1::RectF(d, m, d2, m2); };
    const int n = (int)std::min<size_t>(g_apps.size(), 64);
    const float gap = kCell - kIcon;
    std::vector<float> s(n, 1.f);
    float total = 0, extra = 0;
    for (int i = 0; i < n; i++) total += kCell;
    float start = strip && !bottom ? 10.f : (len - total) / 2;
    const float m = (bottom ? cur.x : cur.y) / scale;
    for (int i = 0; i < n; i++) {  // magnify: the nearer the pointer, the bigger
        const float c = start + i * kCell + kCell / 2, f = over ? std::max(0.f, 1 - fabsf(m - c) / (2.4f * kCell)) : 0.f;
        float& g = grow.try_emplace(g_apps[i].key, 1.f).first->second;
        g += (1 + 0.55f * f * f * (3 - 2 * f) - g) * 0.35f;
        if (fabsf(g - 1) < .005f) g = 1;
        s[i] = g;
        extra += (g - 1) * kIcon;
    }
    float at = std::max(4.f, start - extra / 2);
    if (strip) {
        const D2D1_RECT_F r = bottom ? R(0, 0, len, kThick) : R(0, 0, len, kThick);
        rt->FillRectangle(r, bg);
    } else if (n) {
        const D2D1_RECT_F r = R(at - 8, 6, at + total + extra + 8, 6 + kThick);
        rt->FillRoundedRectangle(D2D1::RoundedRect(r, 18, 18), bg);
        rt->DrawRoundedRectangle(D2D1::RoundedRect(r, 18, 18), edge, 1);
    }
    cells.clear();
    const float base = strip ? 8.f : 14.f;
    for (int i = 0; i < n; i++) {
        const App& a = g_apps[i];
        const float z = kIcon * s[i], cell = z + gap;
        cells.push_back({at, at + cell, a.key});
        float hop = 0;
        auto it = launched.find(a.key);
        if (it != launched.end()) {
            if (now - it->second > 6000 || (!a.wins.empty() && now - it->second > 700)) launched.erase(it);
            else hop = 14 * fabsf(sinf((now - it->second) % 100000 * 3.14159f / 420));
        }
        if (ID2D1Bitmap* b = IconBitmap(rt, a, icons))
            rt->DrawBitmap(b, R(at + gap / 2, base + hop, at + gap / 2 + z, base + hop + z), a.wins.empty() ? 0.85f : a.minimized ? 0.5f : 1.f);
        if (!a.wins.empty()) {  // the dot of a running app, at the edge
            const float mm = at + cell / 2, dd = base - 4;
            rt->FillEllipse(D2D1::Ellipse(bottom ? D2D1::Point2F(mm, kWin - dd) : D2D1::Point2F(dd, mm), a.active ? 3.f : 2.f, a.active ? 3.f : 2.f), a.active ? ac : tx);
        }
        at += cell;
    }
    Rel(bg); Rel(tx); Rel(ac); Rel(edge);
    rt->EndDraw();
}
static void Tick() {
    if (!g_s.dock || !g_strips[0].hwnd) { Stop(); return; }
    if (st.hwnd && (bottom != (g_s.dock == 2) || strip == g_s.dockPlank)) Stop();
    if (!st.hwnd) Start();
    if (!st.hwnd) return;
    const ULONGLONG now = GetTickCount64();
    const RECT w = st.rc;
    const float len = (bottom ? w.right - w.left : w.bottom - w.top) / scale;
    const bool hidden = full || (g_ov && IsWindowVisible(g_ov));
    POINT p;
    const bool have = GetCursorPos(&p) != 0;
    const POINT cur{p.x - w.left, p.y - w.top};
    // how far in from the edge the pointer is, and whether it is beside the icons
    const float in = have ? (bottom ? w.bottom - p.y : p.x - w.left) / scale : 1e6f, m = (bottom ? cur.x : cur.y) / scale;
    const bool beside = !cells.empty() && m >= cells.front().a - 12 && m < cells.back().b + 12;
    const bool over = !hidden && have && beside && in >= -g_s.frameWidth - 1 && in < (slide < .5f ? kThick + 14 : 3);
    if (!strip) {  // the plank comes out at the edge and leaves 400 ms after the pointer does
        const bool menu = g_panel.hwnd && g_panelKind == K_APP;
        const bool edgeHit = have && (bottom ? p.y >= g_mon.bottom - 2 : p.x <= g_mon.left + 1) && (cells.empty() || beside);
        bool want = !hidden && (edgeHit || (over && slide < .5f) || menu || !launched.empty());
        if (want) awayAt = 0;
        else if (slide < 1) {
            if (!awayAt) awayAt = now;
            if (!hidden && now - awayAt < 400) want = true;
        }
        slide += ((want ? 0.f : 1.f) - slide) * 0.3f;
        if (slide < .01f) slide = 0;
        if (slide > .99f) slide = 1;
    }
    bool moving = slide > 0 && slide < 1;
    for (auto& [k, g] : grow) moving |= g != 1 && !over;
    const UINT want = moving || over || !launched.empty() ? 10 : strip ? 150 : 50;
    if (want != interval) SetTimer(st.hwnd, 1, interval = want, nullptr);
    if (hidden || slide >= 1) {
        if (cells.empty() && !hidden) Draw(len, cur, false, now);  // so the edge knows where the icons will be
        if (IsWindowVisible(st.hwnd)) ShowWindow(st.hwnd, SW_HIDE);
        return;
    }
    Draw(len, cur, over, now);
    POINT pos{w.left, w.top}, src{0, 0};
    if (bottom) pos.y += (int)(slide * (kThick + 14) * scale);
    else pos.x -= (int)(slide * (kThick + 14) * scale);
    SIZE sz{w.right - w.left, w.bottom - w.top};
    BLENDFUNCTION bf{AC_SRC_OVER, 0, (BYTE)(255 * (1 - slide * .5f)), AC_SRC_ALPHA};
    UpdateLayeredWindow(st.hwnd, nullptr, &pos, &sz, st.mdc, &src, 0, &bf, ULW_ALPHA);
    if (!IsWindowVisible(st.hwnd)) SetWindowPos(st.hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
}
}  // namespace dk

// ---------------------------------------------------------------- the music player
// Middle-clicking the play button on the bar opens a small panel: search your own music and click to play; when the list runs out,
// similar songs follow by themselves. YouTube opens in the browser, which plays it in YouTube's own player.
namespace mp {
// kind: 0 heading, 1 song, 2 search YouTube, 4 add folders, 5 a folder you added, 6 a folder always searched
struct Row { int kind; std::wstring title, sub, src; };
struct Result { int what, gen; std::vector<Row> rows; };  // what: 0 search, 2 similar songs, 3 all your songs
static HWND wnd, edit;
static std::vector<Row> found, queue, folderRows, library;  // library: every song in your folders
static bool listing;  // the library is being read
static bool folders, picking;  // the folder list is showing; the folder window is open
static std::set<std::wstring> heard;  // files already played, so similar songs are new ones
static std::wstring status, nowTitle, nowSub;
static int cur = -1, gen, scroll, hover = -1;
static bool loaded, playing, searching, fetchingMore, mute;
static float scale = 1;
static HFONT font, fontB, fontS, fontI;
static IMFPMediaPlayer* player;
static const int kW = 430, kH = 540, kTop = 52, kRowH = 44, kFoot = 92;  // units at 96 dpi
enum { WM_RESULT = WM_APP + 1, ID_QUERY = 1, ID_TICK = 2 };
static void Play(int i);
static void Start(int what, const std::wstring& arg);

static bool Playing() { return playing; }
static bool Owns() { return loaded && (playing || !g_mHas); }  // the bar's buttons are ours while we play, or nobody else is there
static void Repaint() { if (wnd && IsWindowVisible(wnd)) InvalidateRect(wnd, nullptr, FALSE); }
static void Changed() { Repaint(); MediaChanged(); }

struct Events : IMFPMediaPlayerCallback {  // Windows calls back on this thread as the song is opened, starts and ends
    STDMETHODIMP QueryInterface(REFIID id, void** p) override {
        if (id == __uuidof(IUnknown) || id == __uuidof(IMFPMediaPlayerCallback)) { *p = this; return S_OK; }
        *p = nullptr;
        return E_NOINTERFACE;
    }
    STDMETHODIMP_(ULONG) AddRef() override { return 1; }
    STDMETHODIMP_(ULONG) Release() override { return 1; }
    void STDMETHODCALLTYPE OnMediaPlayerEvent(MFP_EVENT_HEADER* e) override {
        if (!player) return;
        if (e->eEventType == MFP_EVENT_TYPE_MEDIAITEM_CREATED) {
            auto* c = (MFP_MEDIAITEM_CREATED_EVENT*)e;
            if ((int)c->dwUserData != cur) return;  // another song was chosen meanwhile
            if (FAILED(e->hrEvent) || !c->pMediaItem) { status = L"Could not open that song"; playing = loaded = false; Changed(); return; }
            player->SetMediaItem(c->pMediaItem);
        } else if (e->eEventType == MFP_EVENT_TYPE_MEDIAITEM_SET) {
            player->SetMute(mute);
            player->Play();
            status.clear();
            playing = true;
            Changed();
        } else if (e->eEventType == MFP_EVENT_TYPE_PLAYBACK_ENDED) {
            if (cur + 1 < (int)queue.size()) Play(cur + 1);
            else { playing = false; Changed(); }
        } else if (FAILED(e->hrEvent)) { status = L"Could not play that song"; playing = false; Changed(); }
    }
};
static Events events;

static std::wstring Enc(const std::wstring& s, bool slash = false) {
    const int n = WideCharToMultiByte(CP_UTF8, 0, s.c_str(), -1, nullptr, 0, nullptr, nullptr);
    std::string u(n > 0 ? n - 1 : 0, 0);
    if (n > 1) WideCharToMultiByte(CP_UTF8, 0, s.c_str(), -1, u.data(), n, nullptr, nullptr);
    std::wstring o;
    for (unsigned char c : u)
        if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~' || (slash && c == '/')) o += (wchar_t)c;
        else { WCHAR b[4]; swprintf_s(b, L"%%%02X", c); o += b; }
    return o;
}
static void Play(int i) {
    if (i < 0 || i >= (int)queue.size()) return;
    if (!player && FAILED(MFPCreateMediaPlayer(nullptr, FALSE, MFP_OPTION_NONE, &events, nullptr, &player))) { player = nullptr; status = L"Windows could not start a player"; Changed(); return; }
    cur = i;
    const Row& r = queue[i];
    nowTitle = r.title;
    nowSub = r.sub;
    heard.insert(r.src);
    loaded = true;
    playing = false;
    status = L"Opening...";
    player->ClearMediaItem();
    player->CreateMediaItemFromURL(r.src.c_str(), FALSE, (DWORD_PTR)i, nullptr);
    if (cur == (int)queue.size() - 1 && !fetchingMore) {  // the last one: look for what follows it
        fetchingMore = true;
        Start(2, r.src);
    }
    Changed();
}
static void Cmd(int c) {  // 1 previous, 2 play or pause, 3 next
    if (!loaded || !player) return;
    if (c == 1) Play(std::max(cur - 1, 0));
    else if (c == 3) Play(cur + 1);
    else {
        MFP_MEDIAPLAYER_STATE s = MFP_MEDIAPLAYER_STATE_EMPTY;
        player->GetState(&s);
        if (s == MFP_MEDIAPLAYER_STATE_PLAYING) { player->Pause(); playing = false; }
        else { player->Play(); playing = true; }
        Changed();
    }
}

// ---- finding songs (on a thread of its own)
static std::wstring FolderFile() {
    WCHAR p[MAX_PATH];
    if (!GetEnvironmentVariableW(L"APPDATA", p, MAX_PATH)) return L"";
    return std::wstring(p) + L"\\FrameShell\\music-folders.txt";
}
static std::vector<std::wstring> Added() {  // the folders you chose, one a line
    std::vector<std::wstring> v;
    std::wstring line;
    const std::wstring f = FolderFile();
    if (GetFileAttributesW(f.c_str()) == INVALID_FILE_ATTRIBUTES) return v;  // no folder added yet
    for (wchar_t c : ql::ReadText(f) + L"\n")
        if (c == L'\n') { if (!line.empty()) v.push_back(line); line.clear(); }
        else if (c != L'\r' && c != 0xFEFF) line += c;
    return v;
}
static void SaveFolders(const std::vector<std::wstring>& v) {
    const std::wstring f = FolderFile();
    CreateDirectoryW(f.substr(0, f.find_last_of(L'\\')).c_str(), nullptr);
    FILE* o = _wfopen(f.c_str(), L"wb");
    if (!o) { status = L"Could not save the folder list"; return; }
    std::wstring all(1, 0xFEFF);
    for (auto& x : v) all += x + L"\r\n";
    fwrite(all.data(), sizeof(wchar_t), all.size(), o);
    fclose(o);
}
static std::vector<std::wstring> Roots() {  // where your own songs are
    std::vector<std::wstring> v;
    for (const GUID* g : {&FOLDERID_Music, &FOLDERID_Downloads}) {
        PWSTR p = nullptr;
        if (SUCCEEDED(SHGetKnownFolderPath(*g, 0, nullptr, &p))) v.push_back(std::wstring(p) + (g == &FOLDERID_Downloads ? L"\\Telegram Desktop" : L""));
        CoTaskMemFree(p);
    }
    for (auto& a : Added()) v.push_back(a);
    return v;
}
static void Scan(const std::wstring& dir, std::vector<std::wstring>& out, int depth) {
    WIN32_FIND_DATAW f;
    HANDLE h = FindFirstFileW((dir + L"\\*").c_str(), &f);
    if (h == INVALID_HANDLE_VALUE) return;
    do {
        if (f.cFileName[0] == L'.' || (f.dwFileAttributes & (FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_REPARSE_POINT))) continue;
        const std::wstring p = dir + L"\\" + f.cFileName;
        if (f.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) { if (depth < 6) Scan(p, out, depth + 1); continue; }
        PCWSTR x = PathFindExtensionW(f.cFileName);
        for (PCWSTR e : {L".flac", L".mp3", L".m4a", L".wav", L".aac", L".wma"})
            if (!_wcsicmp(x, e)) { out.push_back(p); break; }
    } while (out.size() < 5000 && FindNextFileW(h, &f));
    FindClose(h);
}
static Row Own(const std::wstring& p) {
    std::wstring name = p.substr(p.find_last_of(L'\\') + 1), dir = p.substr(0, p.find_last_of(L'\\'));
    PCWSTR x = PathFindExtensionW(name.c_str());
    std::wstring ext = *x ? x + 1 : L"";
    for (auto& c : ext) c = towupper(c);
    name = name.substr(0, name.size() - (ext.size() + (ext.empty() ? 0 : 1)));
    return {1, name, dir.substr(dir.find_last_of(L'\\') + 1) + L"  " + ext, p};
}
struct Job { int what, gen; std::wstring arg; std::set<std::wstring> heard; HWND to; };
static DWORD WINAPI Worker(void* p) {
    std::unique_ptr<Job> j((Job*)p);
    auto* r = new Result{j->what, j->gen, {}};
    std::vector<std::wstring> files;
    for (auto& d : Roots()) Scan(d, files, 0);
    if (j->what != 2) {  // your own songs that have every word; with no word, all of them
        std::vector<std::wstring> words;
        std::wstring w;
        for (wchar_t c : j->arg + L" ")
            if (c != L' ') w += c;
            else if (!w.empty()) { words.push_back(w); w.clear(); }
        for (auto& f : files) {
            bool all = true;
            for (auto& x : words) all &= StrStrIW(f.c_str(), x.c_str()) != nullptr;
            if (all && r->rows.size() < (words.empty() ? 2000u : 100u)) r->rows.push_back(Own(f));  // shortcut: a longer list is cut here, search finds the rest
        }
        if (j->what == 0 && !r->rows.empty()) r->rows.insert(r->rows.begin(), {0, L"Your music"});
    } else {  // similar to a song: its folder, then the folder above, then any
        const std::wstring dir = j->arg.substr(0, j->arg.find_last_of(L'\\')), up = dir.substr(0, dir.find_last_of(L'\\'));
        for (const std::wstring& near_ : {dir + L"\\", up + L"\\", std::wstring()}) {
            for (auto& f : files)
                if (r->rows.size() < 20 && !j->heard.count(f) && f != j->arg && (near_.empty() || !_wcsnicmp(f.c_str(), near_.c_str(), near_.size()))) r->rows.push_back(Own(f));
            if (!r->rows.empty()) break;
        }
    }
    if (!PostMessageW(j->to, WM_RESULT, 0, (LPARAM)r)) delete r;
    return 0;
}
static void Start(int what, const std::wstring& arg) {
    auto* j = new Job{what, what == 0 ? ++gen : 0, arg, heard, wnd};
    if (what == 0) searching = true;
    if (what == 3) listing = true;
    if (HANDLE t = CreateThread(nullptr, 0, Worker, j, 0, nullptr)) CloseHandle(t);
    else delete j;
}

// ---- the panel
static void ListFolders() {
    auto row = [](int kind, const std::wstring& path, PCWSTR hint) {
        return Row{kind, path.substr(path.find_last_of(L'\\') + 1), path + hint, path};
    };
    folderRows = {{0, L"Music folders"}, {4, L"Add folders...", L"Pick one or several"}};
    const std::vector<std::wstring> added = Added();
    for (auto& a : added) folderRows.push_back(row(5, a, L"   (click to remove)"));
    folderRows.push_back({0, L"Always searched"});
    std::vector<std::wstring> all = Roots();
    for (size_t i = 0; i + added.size() < all.size(); i++) folderRows.push_back(row(6, all[i], L""));
}
static void AddFolders(const std::vector<std::wstring>& more) {
    std::vector<std::wstring> v = Added();
    for (auto& m : more)
        if (std::none_of(v.begin(), v.end(), [&](auto& x) { return !_wcsicmp(x.c_str(), m.c_str()); })) v.push_back(m);
    SaveFolders(v);
    ListFolders();
}
static void RemoveFolder(const std::wstring& path) {
    std::vector<std::wstring> v = Added();
    std::erase(v, path);
    SaveFolders(v);
    ListFolders();
}
static void PickFolders() {
    IFileOpenDialog* d = nullptr;
    if (FAILED(CoCreateInstance(CLSID_FileOpenDialog, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&d)))) return;
    DWORD opt = 0;
    d->GetOptions(&opt);
    d->SetOptions(opt | FOS_PICKFOLDERS | FOS_ALLOWMULTISELECT | FOS_FORCEFILESYSTEM);
    d->SetTitle(L"Choose your music folders");
    std::vector<std::wstring> got;
    IShellItemArray* items = nullptr;
    picking = true;  // the panel stays while that window has the focus
    if (SUCCEEDED(d->Show(wnd)) && SUCCEEDED(d->GetResults(&items))) {
        DWORD n = 0;
        items->GetCount(&n);
        for (DWORD i = 0; i < n; i++) {
            IShellItem* it = nullptr;
            PWSTR p = nullptr;
            if (FAILED(items->GetItemAt(i, &it))) continue;
            if (SUCCEEDED(it->GetDisplayName(SIGDN_FILESYSPATH, &p))) got.push_back(p);
            CoTaskMemFree(p);
            it->Release();
        }
        items->Release();
    }
    picking = false;
    d->Release();
    if (!wnd) return;  // the app was closed meanwhile
    if (!got.empty()) {
        AddFolders(got);
        folders = false;
        scroll = 0;
        SetWindowTextW(edit, L"");
        Start(3, L"");
    }
    SetForegroundWindow(wnd);
    SetFocus(edit);
}
static int S(int v) { return (int)(v * scale); }
static RECT FolderBtn() { return {S(kW - 44), S(10), S(kW - 10), S(42)}; }
static const size_t kNext = 4;  // songs in line shown above the library
static std::wstring Query() {
    WCHAR q[200] = L"";
    if (edit) GetWindowTextW(edit, q, ARRAYSIZE(q));
    return q;
}
static std::wstring YouTubeUrl(const std::wstring& q) { return L"https://www.youtube.com/results?search_query=" + Enc(q); }
static void YouTube() {
    const std::wstring q = Query();
    if (q.empty()) return;
    if (playing) Cmd(2);  // two songs at once helps nobody
    ShellExecuteW(nullptr, L"open", YouTubeUrl(q).c_str(), nullptr, nullptr, SW_SHOWNORMAL);
    ShowWindow(wnd, SW_HIDE);
}
static std::vector<Row> Shown() {  // what was found; with nothing typed, the songs lined up
    if (folders) return folderRows;
    if (edit && GetWindowTextLengthW(edit)) {  // YouTube first, then your own songs
        std::vector<Row> v = {{2, L"Search YouTube for \"" + Query() + L"\"", L"Opens in your browser  (Enter)"}};
        v.insert(v.end(), found.begin(), found.end());
        return v;
    }
    std::vector<Row> v;
    if (!queue.empty()) {
        v.push_back({0, L"Playing now and next"});
        for (size_t i = std::max(cur, 0); i < queue.size() && v.size() <= kNext; i++) v.push_back(queue[i]);
    }
    if (!library.empty()) {
        v.push_back({0, L"Your music  (" + std::to_wstring(library.size()) + L")"});
        v.insert(v.end(), library.begin(), library.end());
    }
    return v;
}
static int MaxScroll() { return std::max(0, (int)Shown().size() * S(kRowH) - (S(kH) - S(kTop) - S(kFoot))); }
static RECT Btn(int i) { return {S(14 + i * 40), S(kH - 46), S(50 + i * 40), S(kH - 10)}; }  // previous, play, next
static RECT Bar() { return {S(146), S(kH - 32), S(kW - 90), S(kH - 24)}; }
static void Text(HDC dc, const std::wstring& t, RECT r, COLORREF c, HFONT f, UINT how = DT_LEFT) {
    SelectObject(dc, f);
    SetTextColor(dc, c);
    DrawTextW(dc, t.c_str(), -1, &r, how | DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS | DT_NOPREFIX);
}
static COLORREF Mix(COLORREF a, COLORREF b, int pc) {
    return RGB((GetRValue(a) * (100 - pc) + GetRValue(b) * pc) / 100, (GetGValue(a) * (100 - pc) + GetGValue(b) * pc) / 100, (GetBValue(a) * (100 - pc) + GetBValue(b) * pc) / 100);
}
static void Fill(HDC dc, RECT r, COLORREF c, int round = 0) {
    HBRUSH b = CreateSolidBrush(c);
    if (round) {
        HGDIOBJ ob = SelectObject(dc, b), op = SelectObject(dc, GetStockObject(NULL_PEN));
        RoundRect(dc, r.left, r.top, r.right + 1, r.bottom + 1, round, round);
        SelectObject(dc, ob);
        SelectObject(dc, op);
    } else FillRect(dc, &r, b);
    DeleteObject(b);
}
static void Paint(HDC dc) {
    const COLORREF bg = QtRgb(g_s.bg), tx = QtRgb(g_s.text), ac = QtRgb(Bright(g_s.accent)), dim = Mix(tx, bg, 40), soft = Mix(bg, tx, 10);
    SetBkMode(dc, TRANSPARENT);
    Fill(dc, {0, 0, S(kW), S(kH)}, bg);
    Fill(dc, {S(10), S(10), S(kW - 50), S(42)}, soft, S(12));
    Fill(dc, FolderBtn(), folders ? Mix(bg, ac, 30) : soft, S(12));
    Text(dc, L"\xE8B7", FolderBtn(), folders ? tx : dim, fontI, DT_CENTER);
    Text(dc, L"\xE721", {S(16), S(10), S(40), S(42)}, dim, fontI, DT_CENTER);
    const std::vector<Row> v = Shown();
    const int saved = SaveDC(dc);
    IntersectClipRect(dc, 0, S(kTop), S(kW), S(kH - kFoot));
    for (size_t i = 0; i < v.size(); i++) {
        const int y = S(kTop) + (int)i * S(kRowH) - scroll;
        if (y + S(kRowH) < S(kTop) || y > S(kH - kFoot)) continue;
        const Row& r = v[i];
        if (r.kind == 0) { Text(dc, r.title, {S(16), y + S(12), S(kW - 16), y + S(kRowH)}, ac, fontB); continue; }
        const bool on = loaded && cur >= 0 && cur < (int)queue.size() && queue[cur].src == r.src && !r.src.empty();
        if ((int)i == hover) Fill(dc, {S(8), y + S(2), S(kW - 8), y + S(kRowH - 2)}, soft, S(10));
        Text(dc, r.kind == 4 ? L"\xE710" : r.kind == 5 ? L"\xE74D" : r.kind == 6 ? L"\xE8B7" : r.kind == 2 ? L"\xE8A7" : on && playing ? L"\xE769" : L"\xE768", {S(12), y, S(44), y + S(kRowH)}, on ? ac : dim, fontI, DT_CENTER);
        Text(dc, r.title, {S(50), y + S(3), S(kW - 16), y + S(25)}, on ? ac : tx, font);
        Text(dc, r.sub, {S(50), y + S(23), S(kW - 16), y + S(41)}, dim, fontS);
    }
    RestoreDC(dc, saved);
    if (v.empty())
        Text(dc, listing ? L"Looking for your songs..." : L"No songs yet: add a folder with the folder button", {S(16), S(kTop + 40), S(kW - 16), S(kTop + 70)}, dim, font, DT_CENTER);
    else if (searching) Text(dc, L"Searching...", {S(16), S(kH - kFoot - 20), S(kW - 16), S(kH - kFoot)}, dim, fontS, DT_RIGHT);
    Fill(dc, {0, S(kH - kFoot), S(kW), S(kH - kFoot) + 1}, soft);
    std::wstring t = nowTitle, sub = !status.empty() ? status : nowSub;
    double pos = 0, dur = 0;
    if (loaded && player) {
        PROPVARIANT a, b;
        PropVariantInit(&a);
        PropVariantInit(&b);
        if (SUCCEEDED(player->GetPosition(MFP_POSITIONTYPE_100NS, &a))) pos = a.hVal.QuadPart / 1e7;
        if (SUCCEEDED(player->GetDuration(MFP_POSITIONTYPE_100NS, &b))) dur = b.hVal.QuadPart / 1e7;
    } else {
        t = L"Nothing playing here";
        sub = L"The buttons control your other players";
    }
    Text(dc, t, {S(16), S(kH - kFoot + 6), S(kW - 16), S(kH - kFoot + 28)}, tx, fontB);
    Text(dc, sub, {S(16), S(kH - kFoot + 26), S(kW - 16), S(kH - kFoot + 44)}, dim, fontS);
    const bool pl = loaded ? playing : g_mPlaying;
    for (int i = 0; i < 3; i++) Text(dc, i == 0 ? L"\xE892" : i == 2 ? L"\xE893" : pl ? L"\xE769" : L"\xE768", Btn(i), tx, fontI, DT_CENTER);
    if (dur > 0) {
        RECT br = Bar(), done = br;
        Fill(dc, br, soft, S(8));
        done.right = br.left + (int)((br.right - br.left) * std::clamp(pos / dur, 0.0, 1.0));
        Fill(dc, done, ac, S(8));
        WCHAR b[32];
        swprintf_s(b, L"%d:%02d / %d:%02d", (int)pos / 60, (int)pos % 60, (int)dur / 60, (int)dur % 60);
        Text(dc, b, {br.right + S(6), S(kH - 46), S(kW - 8), S(kH - 10)}, dim, fontS, DT_CENTER);
    }
}
static int RowAt(int y) {
    if (y < S(kTop) || y >= S(kH - kFoot)) return -1;
    const int i = (y - S(kTop) + scroll) / S(kRowH);
    return i < (int)Shown().size() ? i : -1;
}
static void Click(int x, int y) {
    const POINT p{x, y};
    for (int i = 0; i < 3; i++) {
        const RECT b = Btn(i);
        if (!PtInRect(&b, p)) continue;
        if (loaded) Cmd(i + 1);
        else MediaCmd(i + 1);
        Repaint();
        return;
    }
    RECT br = Bar();
    InflateRect(&br, 0, S(8));
    if (loaded && player && PtInRect(&br, p)) {
        PROPVARIANT d, to;
        PropVariantInit(&d);
        PropVariantInit(&to);
        if (SUCCEEDED(player->GetDuration(MFP_POSITIONTYPE_100NS, &d))) {
            to.vt = VT_I8;
            to.hVal.QuadPart = (LONGLONG)(d.hVal.QuadPart * (double)(x - br.left) / (br.right - br.left));
            player->SetPosition(MFP_POSITIONTYPE_100NS, &to);
        }
        return;
    }
    const RECT f = FolderBtn();
    if (PtInRect(&f, p)) {
        folders = !folders;
        scroll = 0;
        hover = -1;
        if (folders) ListFolders();
        else {  // the folders may have changed
            SendMessageW(wnd, WM_TIMER, ID_QUERY, 0);
            Start(3, L"");
        }
        Repaint();
        return;
    }
    const std::vector<Row> v = Shown();
    const int i = RowAt(y);
    if (i < 0) return;
    const Row r = v[i];
    if (r.kind == 4) PickFolders();
    else if (r.kind == 5) RemoveFolder(r.src);
    else if (r.kind == 2) YouTube();
    else if (r.kind == 1 && !folders && Query().empty() && !queue.empty() && i <= (int)std::min(kNext, queue.size() - std::max(cur, 0))) Play(std::max(cur, 0) + i - 1);  // already in line: the line stays
    else if (r.kind == 1) {  // this song, and the others of its list after it
        std::vector<Row> q;
        int at = 0, from = i;
        while (from > 0 && v[from - 1].kind == 1) from--;
        for (int k = from; k < (int)v.size() && v[k].kind == 1; k++) { if (k == i) at = (int)q.size(); q.push_back(v[k]); }
        queue = q;
        fetchingMore = false;
        Play(at);
    }
    Repaint();
}
static LRESULT CALLBACK EditProc(HWND h, UINT m, WPARAM w, LPARAM l, UINT_PTR, DWORD_PTR) {
    if (m == WM_KEYDOWN && w == VK_ESCAPE) { ShowWindow(GetParent(h), SW_HIDE); return 0; }
    if (m == WM_KEYDOWN && w == VK_RETURN) { YouTube(); return 0; }
    if (m == WM_CHAR && (w == VK_ESCAPE || w == VK_RETURN)) return 0;
    return DefSubclassProc(h, m, w, l);
}
static LRESULT CALLBACK Proc(HWND h, UINT m, WPARAM w, LPARAM l) {
    static HBRUSH back;
    switch (m) {
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC dc = BeginPaint(h, &ps);
            HDC mem = CreateCompatibleDC(dc);
            HBITMAP bm = CreateCompatibleBitmap(dc, S(kW), S(kH));
            HGDIOBJ old = SelectObject(mem, bm);
            Paint(mem);
            BitBlt(dc, 0, 0, S(kW), S(kH), mem, 0, 0, SRCCOPY);
            SelectObject(mem, old);
            DeleteObject(bm);
            DeleteDC(mem);
            EndPaint(h, &ps);
            return 0;
        }
        case WM_ERASEBKGND: return 1;
        case WM_CTLCOLOREDIT: {
            const COLORREF bg = QtRgb(g_s.bg), tx = QtRgb(g_s.text), soft = Mix(bg, tx, 10);
            SetTextColor((HDC)w, tx);
            SetBkColor((HDC)w, soft);
            if (back) DeleteObject(back);
            back = CreateSolidBrush(soft);
            return (LRESULT)back;
        }
        case WM_COMMAND:
            if (HIWORD(w) == EN_CHANGE) { folders = false; scroll = 0; SetTimer(h, ID_QUERY, 450, nullptr); Repaint(); }
            return 0;
        case WM_TIMER:
            if (w == ID_QUERY) {
                KillTimer(h, ID_QUERY);
                WCHAR q[200];
                GetWindowTextW(edit, q, ARRAYSIZE(q));
                if (q[0]) Start(0, q);
                else { searching = false; gen++; found.clear(); }
            }
            Repaint();
            return 0;
        case WM_RESULT: {
            std::unique_ptr<Result> r((Result*)l);
            if (r->what == 3) {
                listing = false;
                library = std::move(r->rows);
            } else if (r->what == 2) {  // what follows the last song
                fetchingMore = false;
                if (!r->rows.empty() && loaded) {
                    const bool ended = !playing && cur == (int)queue.size() - 1 && status.empty();
                    queue.insert(queue.end(), r->rows.begin(), r->rows.end());
                    if (ended) Play(cur + 1);
                }
            } else if (r->gen == gen) {
                searching = false;
                status.clear();
                scroll = 0;
                found = std::move(r->rows);
            }
            Repaint();
            return 0;
        }
        case WM_MOUSEMOVE: {
            const int i = RowAt((short)HIWORD(l));
            if (i != hover) { hover = i; Repaint(); }
            return 0;
        }
        case WM_LBUTTONUP: Click((short)LOWORD(l), (short)HIWORD(l)); return 0;
        case WM_MOUSEWHEEL: scroll = std::clamp(scroll - GET_WHEEL_DELTA_WPARAM(w) * S(kRowH) / 120, 0, MaxScroll()); hover = -1; Repaint(); return 0;
        case WM_KEYDOWN: if (w == VK_ESCAPE) ShowWindow(h, SW_HIDE); return 0;
        case WM_ACTIVATE:
            if (LOWORD(w) == WA_INACTIVE && !picking) ShowWindow(h, SW_HIDE);
            return 0;
        case WM_SHOWWINDOW:
            if (w) SetTimer(h, ID_TICK, 500, nullptr);  // the position moves
            else KillTimer(h, ID_TICK);
            break;
    }
    return DefWindowProcW(h, m, w, l);
}
static bool Create() {
    if (wnd) return true;
    scale = std::max(GetDpiForSystem() / 96.f, 1.f);
    WNDCLASSW wc{};
    wc.lpfnWndProc = Proc;
    wc.hInstance = GetModuleHandle(nullptr);
    wc.lpszClassName = L"FsMusic";
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    RegisterClassW(&wc);
    wnd = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST, L"FsMusic", L"Music", WS_POPUP | WS_CLIPCHILDREN, 0, 0, S(kW), S(kH), nullptr, nullptr, GetModuleHandle(nullptr), nullptr);
    if (!wnd) return false;
    const int round = 2;
    DwmSetWindowAttribute(wnd, 33, &round, sizeof round);
    auto mk = [](int px, int wt, PCWSTR face) { return CreateFontW(-S(px), 0, 0, 0, wt, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, face); };
    font = mk(14, FW_NORMAL, L"Segoe UI"); fontB = mk(14, FW_SEMIBOLD, L"Segoe UI"); fontS = mk(12, FW_NORMAL, L"Segoe UI"); fontI = mk(15, FW_NORMAL, L"Segoe Fluent Icons");
    edit = CreateWindowExW(0, L"EDIT", L"", WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL, S(44), S(16), S(kW - 100), S(20), wnd, nullptr, GetModuleHandle(nullptr), nullptr);
    SendMessageW(edit, WM_SETFONT, (WPARAM)font, TRUE);
    SendMessageW(edit, EM_SETCUEBANNER, TRUE, (LPARAM)L"Search your music or YouTube");
    SetWindowSubclass(edit, EditProc, 1, 0);
    return true;
}
// Opens beside the button (its box in screen pixels), or closes if it is open.
static void Toggle(const RECT& b) {
    if (!Create()) return;
    static ULONGLONG hidden;
    if (IsWindowVisible(wnd)) { ShowWindow(wnd, SW_HIDE); return; }
    const int w = S(kW), h = S(kH), side = g_s.barSide, gap = S(8);
    int x = (b.left + b.right - w) / 2, y = (b.top + b.bottom - h) / 2;
    if (side == 1) y = g_strips[0].rc.bottom + gap;
    else if (side == 3) y = g_strips[0].rc.top - h - gap;
    else if (side == 2) x = g_strips[0].rc.left - w - gap;
    else x = g_strips[0].rc.right + gap;
    x = std::max((int)g_mon.left + gap, std::min(x, (int)g_mon.right - w - gap));
    y = std::max((int)g_mon.top + gap, std::min(y, (int)g_mon.bottom - h - gap));
    scroll = 0;
    hover = -1;
    folders = false;
    Start(3, L"");  // new downloads show up
    SetWindowPos(wnd, HWND_TOPMOST, x, y, w, h, SWP_SHOWWINDOW);
    SetForegroundWindow(wnd);
    SetFocus(edit);
    Repaint();
}
static void Stop() {
    if (player) { player->Shutdown(); player->Release(); player = nullptr; }
    loaded = playing = false;
    if (wnd) DestroyWindow(wnd);
    wnd = edit = nullptr;
}
}  // namespace mp

static void PollHotCorner() {
    BarAutoHide();
    static int tb;
    if (g_s.hideTaskbar && tb++ % 5 == 0) HideTaskbars(true);  // five times a second keeps Explorer's bar hidden
    POINT p;
    if (!GetCursorPos(&p)) return;  // a UAC prompt or the lock screen: no pointer to read, so no corner
    bool l = p.x <= g_mon.left, r = p.x >= g_mon.right - 1, t = p.y <= g_mon.top, b = p.y >= g_mon.bottom - 1;
    int c = !PtInRect(&g_mon, p) ? -1 : t && l ? 0 : t && r ? 1 : b && l ? 2 : b && r ? 3 : -1;  // not when it is on another screen
    if (g_hotBlock) {  // free again once the pointer is out of every corner and three seconds have passed
        if (c < 0 && GetTickCount64() - g_wakeAt > 3000) g_hotBlock = false;
        else { g_hotActive = c; g_hotSince = 0; return; }
    }
    if (c != g_hotActive) { g_hotActive = c; g_hotSince = GetTickCount(); return; }
    if (c >= 0 && g_hotSince && GetTickCount() - g_hotSince >= (DWORD)g_s.hotDelay) {
        g_hotSince = 0;  // once per visit
        // A screenshot / snipping overlay in front: dragging a selection into a corner must not open the overview etc.
        std::wstring fg = ExeOf(GetForegroundWindow());
        for (PCWSTR n : {L"\\SnippingTool.exe", L"\\ScreenClippingHost.exe", L"\\ScreenSketch.exe"})
            if (fg.size() >= wcslen(n) && !_wcsicmp(fg.c_str() + fg.size() - wcslen(n), n)) return;
        FireHotCorner(c);
    }
}

// Shift+drag a bar button: dropped at a pointer position along the bar, it goes before the first button whose
// centre lies beyond it (or last if none), and the new order is saved.
static int g_reorder = -1;  // the Kind being dragged, or -1

static bool IsBtnKind(int k) {
    for (auto& n : kBtnNames) if ((int)n.k == k) return true;
    return false;
}

static void ReorderDrop(POINT p) {
    Kind k = (Kind)g_reorder;
    g_reorder = -1;
    ReleaseCapture();
    float pos = (float)(g_s.barHz ? p.x : p.y);
    if (!g_layout.empty()) {
        const Hit* near_ = nullptr;
        float best = 1e9f;
        for (auto& h : g_hits) {
            if (h.kind == k || !IsBtnKind(h.kind)) continue;
            const float d = fabsf((g_s.barHz ? (h.r.left + h.r.right) / 2.f : (h.r.top + h.r.bottom) / 2.f) - pos);
            if (d < best) { best = d; near_ = &h; }
        }
        auto from = std::find_if(g_layout.begin(), g_layout.end(), [&](auto& x) { return x.first == k; });
        if (near_ && from != g_layout.end()) {
            std::pair<Kind, int> moved = *from;
            g_layout.erase(from);
            auto to = std::find_if(g_layout.begin(), g_layout.end(), [&](auto& x) { return x.first == near_->kind; });
            if (to != g_layout.end()) {
                moved.second = to->second;
                const float c = g_s.barHz ? (near_->r.left + near_->r.right) / 2.f : (near_->r.top + near_->r.bottom) / 2.f;
                g_layout.insert(c >= pos ? to : to + 1, moved);
            } else g_layout.push_back(moved);
            SaveLayout();
        }
        Redraw();
        return;
    }
    g_btnOrder.erase(std::remove(g_btnOrder.begin(), g_btnOrder.end(), k), g_btnOrder.end());
    int before = -1, after = -1;
    for (auto& h : g_hits) {
        if (h.kind == k || !IsBtnKind(h.kind)) continue;
        auto it = std::find(g_btnOrder.begin(), g_btnOrder.end(), h.kind);
        if (it == g_btnOrder.end()) continue;
        int ix = (int)(it - g_btnOrder.begin());
        float c = g_s.barHz ? (h.r.left + h.r.right) / 2.f : (h.r.top + h.r.bottom) / 2.f;
        if (c >= pos) before = before < 0 ? ix : std::min(before, ix);
        else after = std::max(after, ix);
    }
    g_btnOrder.insert(g_btnOrder.begin() + (before >= 0 ? before : after >= 0 ? after + 1 : (int)g_btnOrder.size()), k);
    SaveOrder();
    Redraw();
}

// ---------------------------------------------------------------- level label
// Wheel over volume, microphone or brightness: a small pill with the new percentage appears beside the button, away
// from the bar, stays about a second after the last notch and fades out. Clicks pass through it.
static ULONGLONG g_tipT0;
static const int kTipW = 60, kTipH = 28;

static void TipPaint(BYTE alpha) {
    POINT pos{g_tip.rc.left, g_tip.rc.top}, src{0, 0};
    SIZE sz{kTipW, kTipH};
    BLENDFUNCTION bf{AC_SRC_OVER, 0, alpha, AC_SRC_ALPHA};
    UpdateLayeredWindow(g_tip.hwnd, nullptr, &pos, &sz, g_tip.mdc, &src, 0, &bf, ULW_ALPHA);
}

static void ShowTip(const RECT& hit, int pct) {
    Strip& bar = g_strips[0];
    if (!bar.hwnd || !g_clockFmt) return;
    RECT b{hit.left + bar.rc.left, hit.top + bar.rc.top, hit.right + bar.rc.left, hit.bottom + bar.rc.top};
    int x, y;
    if (g_s.barHz) {
        x = (b.left + b.right - kTipW) / 2;
        y = g_s.barSide == 1 ? b.bottom + 8 : b.top - 8 - kTipH;
    } else {
        x = g_s.barRight ? b.left - 8 - kTipW : b.right + 8;
        y = (b.top + b.bottom - kTipH) / 2;
    }
    x = std::clamp(x, (int)g_mon.left, (int)g_mon.right - kTipW);
    y = std::clamp(y, (int)g_mon.top, (int)g_mon.bottom - kTipH);
    bool fresh = !g_tip.hwnd;
    if (fresh) {
        g_tip.edge = 6;
        g_tip.rc = {x, y, x + kTipW, y + kTipH};
        g_tip.hwnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE,
                                     L"WhSidebarFrame", L"", WS_POPUP, x, y, kTipW, kTipH, nullptr, nullptr,
                                     GetModuleHandle(nullptr), &g_tip);
        CreateBuffers(g_tip);
    }
    g_tip.rc = {x, y, x + kTipW, y + kTipH};
    ID2D1DCRenderTarget* rt = g_tip.rt;
    RECT rc{0, 0, kTipW, kTipH};
    rt->BindDC(g_tip.mdc, &rc);
    rt->BeginDraw();
    rt->Clear(D2D1::ColorF(0, 0));
    ID2D1SolidColorBrush *bg = nullptr, *tx = nullptr, *edge = nullptr;
    rt->CreateSolidColorBrush(Alpha(g_s.bg, 0.96f), &bg);
    rt->CreateSolidColorBrush(g_s.text, &tx);
    rt->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 0.14f), &edge);
    D2D1_ROUNDED_RECT pill = D2D1::RoundedRect(D2D1::RectF(0.5f, 0.5f, kTipW - 0.5f, kTipH - 0.5f), kTipH / 2.f, kTipH / 2.f);
    rt->FillRoundedRectangle(pill, bg);
    rt->DrawRoundedRectangle(pill, edge, 1);
    WCHAR s[16];
    swprintf_s(s, L"%d%%", std::clamp(pct, 0, 100));
    Text(rt, g_clockFmt, s, D2D1::RectF(0, 0, kTipW, kTipH), tx);
    Rel(bg); Rel(tx); Rel(edge);
    rt->EndDraw();
    g_tipT0 = GetTickCount64();
    TipPaint(255);
    SetWindowPos(g_tip.hwnd, HWND_TOPMOST, x, y, 0, 0, SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    SetTimer(bar.hwnd, ID_TIP, 30, nullptr);
}

static void TipTick() {
    ULONGLONG age = GetTickCount64() - g_tipT0;
    if (age >= 1000 || !g_tip.hwnd) {
        if (g_tip.hwnd) ShowWindow(g_tip.hwnd, SW_HIDE);
        KillTimer(g_strips[0].hwnd, ID_TIP);
        return;
    }
    TipPaint(age < 750 ? 255 : (BYTE)(255 * (1000 - age) / 250));
}

static void VolAt(const Hit& b, int x) {  // the Hyprland look's volume bar
    if (b.kind != K_VBAR) return;
    g_vol[0] = std::clamp((float)(x - b.r.left) / std::max(1L, b.r.right - b.r.left - 1), 0.f, 1.f);
    AudioSetLevel(0, g_vol[0]);
    Redraw();
}

static LRESULT CALLBACK Proc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == WM_NCCREATE) SetWindowLongPtrW(h, GWLP_USERDATA, (LONG_PTR)((CREATESTRUCT*)l)->lpCreateParams);
    Strip* st = (Strip*)GetWindowLongPtrW(h, GWLP_USERDATA);
    bool side = st && st->edge == 0;
    if (g_away && side && (m == WM_TIMER || m >= WM_APP || m == WM_MOUSELEAVE || (m >= WM_MOUSEFIRST && m <= WM_MOUSELAST))) {
        if (m != WM_TIMER) PostMessageW(h, m, w, l);  // came in while another screen's bar is being drawn: after that
        return 0;
    }
    if (st && st->edge == 5 && m != WM_MOUSEACTIVATE) {  // the Spotlight box
        if (m == WM_TIMER || m == WM_ACTIVATE || m == WM_KEYDOWN || m == WM_CHAR || m == WM_LBUTTONDOWN)
            return SpotMessage(h, m, w, l);
    }
    switch (m) {
        case WM_MOUSEACTIVATE: return st && st->edge == 5 ? MA_ACTIVATE : MA_NOACTIVATE;
        case WM_MOUSEMOVE:
            if (side) {
                int id = HitTest({(short)LOWORD(l), (short)HIWORD(l)});
                if (id != g_hover) { g_hover = id; Redraw(); }
                if (id >= 0 && (w & MK_LBUTTON)) VolAt(g_hits[id], (short)LOWORD(l));
                TRACKMOUSEEVENT te{sizeof(te), TME_LEAVE, h, 0};
                TrackMouseEvent(&te);
            } else if (st && st->edge == 4) {
                PanelMouse(h, m, (float)(short)LOWORD(l), (float)(short)HIWORD(l));
            }
            return 0;
        case WM_MOUSELEAVE:
            if (g_hover != -1) { g_hover = -1; Redraw(); }
            return 0;
        case WM_LBUTTONUP:
        case WM_MBUTTONUP:
            if (m == WM_LBUTTONUP && g_reorder >= 0) { ReorderDrop({(short)LOWORD(l), (short)HIWORD(l)}); return 0; }
            if (side) {
                int id = HitTest({(short)LOWORD(l), (short)HIWORD(l)});
                if (id < 0) return 0;
                Hit hit = g_hits[id];
                if (hit.kind == K_APP) {
                    if (hit.idx < (int)g_apps.size()) {
                        if (m == WM_MBUTTONUP) { for (HWND w : g_apps[hit.idx].wins) PostMessage(w, WM_CLOSE, 0, 0); }  // middle click closes
                        else ClickApp(g_apps[hit.idx], false);
                    }
                } else if (hit.kind == K_FILE) {
                    if (hit.idx < (int)g_files.size()) {
                        const std::wstring& f = g_files[hit.idx];
                        if (m == WM_MBUTTONUP) {  // show it in Explorer
                            std::wstring arg = L"/select,\"" + f + L"\"";
                            ShellExecuteW(nullptr, L"open", L"explorer.exe", arg.c_str(), nullptr, SW_SHOWNORMAL);
                        } else {
                            ShellExecuteW(nullptr, L"open", f.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
                        }
                    }
                } else if (hit.kind == K_TRAYPIN) {
                    if (m == WM_LBUTTONUP && hit.idx < (int)g_trayPins.size()) OpenTrayApp(g_trayPins[hit.idx]);
                } else if (m == WM_LBUTTONUP && (hit.kind == K_MEDPREV || hit.kind == K_MEDIA || hit.kind == K_MEDNEXT)) {
                    MediaCmd(hit.kind == K_MEDPREV ? 1 : hit.kind == K_MEDIA ? 2 : 3);  // right click opens the flyout
                } else if (hit.kind == K_WORK) {
                    if (m == WM_LBUTTONUP && hit.idx >= 0) DeskGo(hit.idx);
                    else if (m == WM_LBUTTONUP) SendChord({VK_LWIN, VK_CONTROL, 'D'});  // the +: a new desktop
                } else if (hit.kind == K_VBAR) {  // set on the way down
                } else if (m == WM_LBUTTONUP && hit.kind == K_POWER) {
                    PowerMenu(h);
                } else if (m == WM_LBUTTONUP && hit.kind == K_RAM) {
                    TogglePanelD(K_CPU, HitAnchor(hit.r), false);  // one flyout shows both
                } else if (m == WM_LBUTTONUP && hit.kind == K_SEARCH) {
                    OpenSpot(g_s.showShelf || g_s.showDownloads);
                } else if (m == WM_LBUTTONUP && hit.kind == K_WALL) {
                    WpkToggle();
                } else if (m == WM_LBUTTONUP && hit.kind == K_GAME) {
                    GameToggle();
                } else if (m == WM_LBUTTONUP && hit.kind == K_LSEND) {
                    LocalSendOpen();
                } else if (m == WM_LBUTTONUP && hit.kind == K_LAUNCH) {
                    LaunchRun(false);
                } else if (m == WM_LBUTTONUP && hit.kind != K_APP) {
                    // Every other button opens its flyout beside the sidebar
                    TogglePanelD(hit.kind, HitAnchor(hit.r), false);
                } else if (m == WM_MBUTTONUP) {  // middle click: toggle mute / radio
                    if (hit.kind == K_VOL || hit.kind == K_MIC || hit.kind == K_QS) { AudioAct(hit.kind == K_MIC, 0); ReadAudio(); }
                    else if (hit.kind == K_WIFI) ToggleWifi();
                    else if (hit.kind == K_BT) ToggleBluetooth();
                    else if (hit.kind == K_MEDIA && g_s.musicPlayer) {  // the player: search, songs, folders
                        RECT b = hit.r;
                        OffsetRect(&b, g_strips[0].rc.left, g_strips[0].rc.top);
                        mp::Toggle(b);
                    } else if (hit.kind == K_MEDIA) MediaCmd(2);
                    else if (hit.kind == K_POMO) PomoToggle();
                    else if (hit.kind == K_DND) SetDnd(!g_dnd);
                }
                RefreshApps();
                Redraw();
            } else if (st && st->edge == 4) {
                PanelMouse(h, m, (float)(short)LOWORD(l), (float)(short)HIWORD(l));
            }
            return 0;
        case WM_LBUTTONDOWN:
            if (side) if (int id = HitTest({(short)LOWORD(l), (short)HIWORD(l)}); id >= 0) VolAt(g_hits[id], (short)LOWORD(l));
            if (side && GetKeyState(VK_SHIFT) < 0) {
                int id = HitTest({(short)LOWORD(l), (short)HIWORD(l)});
                if (id >= 0 && IsBtnKind(g_hits[id].kind)) { g_reorder = g_hits[id].kind; SetCapture(h); }
            }
            if (st && st->edge == 4) PanelMouse(h, m, (float)(short)LOWORD(l), (float)(short)HIWORD(l));
            return 0;
        case WM_RBUTTONUP:
            if (side) {
                int id = HitTest({(short)LOWORD(l), (short)HIWORD(l)});
                PCWSTR page = nullptr;
                if (id >= 0 && g_hits[id].kind == K_APP && g_hits[id].idx < (int)g_apps.size()) {
                    g_menuKey = g_apps[g_hits[id].idx].key;
                    HidePanel();  // a second app's menu replaces the first instead of toggling it
                    GetCursorPos(&g_menuOrigin);
                    g_menuAway = 0;
                    TogglePanel(K_APP, HitAnchor(g_hits[id].r));
                    return 0;
                }
                if (id >= 0 && g_hits[id].kind == K_TRAYPIN && g_hits[id].idx < (int)g_trayPins.size()) {
                    TrayMenu(h, g_trayPins[g_hits[id].idx]);
                    return 0;
                }
                if (id >= 0 && g_hits[id].kind == K_WORK) { WsPanel(-1); return 0; }  // the saved sets of windows
                if (id >= 0 && g_hits[id].kind == K_RAM) { TogglePanelD(K_CPU, HitAnchor(g_hits[id].r), true); return 0; }
                if (id >= 0 && (IsLiveKind(g_hits[id].kind) || g_hits[id].kind == K_LAUNCH)) {
                    TogglePanelD(g_hits[id].kind, HitAnchor(g_hits[id].r), true);  // right click: the details flyout
                    return 0;
                }
                if (id >= 0 && (g_hits[id].kind == K_MEDIA || g_hits[id].kind == K_MEDPREV || g_hits[id].kind == K_MEDNEXT)) {
                    TogglePanel(K_MEDIA, HitAnchor(g_hits[id].r));
                    return 0;
                }
                if (id >= 0 && g_hits[id].kind == K_FILE && g_hits[id].idx < (int)g_files.size()) {
                    g_files.erase(g_files.begin() + g_hits[id].idx);  // unpin
                    SaveFiles();
                    Redraw();
                    return 0;
                }
                if (id >= 0) switch (g_hits[id].kind) {
                    case K_WIFI: page = L"ms-settings:network-wifi"; break;
                    case K_WALL: page = L"ms-settings:personalization-background"; break;
                    case K_GAME: page = L"ms-settings:gaming-gamemode"; break;
                    case K_BT: page = L"ms-settings:bluetooth"; break;
                    case K_BAT: page = L"ms-settings:batterysaver"; break;
                    case K_BRI: page = L"ms-settings:display"; break;
                    case K_VOL: page = L"ms-settings:sound"; break;
                    default: break;
                }
                if (page) ShellExecuteW(nullptr, L"open", page, nullptr, nullptr, SW_SHOWNORMAL);
#ifdef STANDALONE
                else StandaloneSettings();  // a right-click on the bar itself opens the separate settings app
#endif
            } else if (st && st->edge == 4 && g_panelKind == K_TRAY) {  // a tray row: its menu
                int i = PanelRowAt((float)(short)HIWORD(l));
                if (i >= 0 && g_rows[i].act == A_TRAYOPEN && g_rows[i].arg < (int)g_tray.size()) TrayMenu(g_strips[0].hwnd, g_tray[g_rows[i].arg].exe);
            } else if (st && st->edge == 4 && g_panelKind == K_WORK) {
                int i = PanelRowAt((float)(short)HIWORD(l));
                if (i >= 0 && g_rows[i].act == A_WSOPEN) WsMenu(g_strips[0].hwnd, g_rows[i].text);
            }
            return 0;
        case WM_MOUSEWHEEL:
            if (st && st->edge == 4) {  // a panel with a slider (volume, mic, brightness): the wheel moves it, 5% a notch, anywhere over the panel
                POINT p{(short)LOWORD(l), (short)HIWORD(l)};
                ScreenToClient(h, &p);
                const int at = PanelRowAt((float)p.y);
                const bool on = at >= 0 && g_rows[at].type == R_SLIDER;  // two sliders: the one under the pointer, else the first
                for (auto& r : g_rows)
                    if (r.type == R_SLIDER && (!on || &r == &g_rows[at])) {
                        float f = std::clamp(r.val + (GET_WHEEL_DELTA_WPARAM(w) > 0 ? 0.05f : -0.05f), 0.f, 1.f);
                        SliderTo(r, kTrackL + f * (kPanelW - kTrackPad - kTrackL));
                        return 0;
                    }
            }
            if (st && st->edge == 4 && g_panelKind == K_POMO) {
                POINT p{(short)LOWORD(l), (short)HIWORD(l)};
                ScreenToClient(h, &p);
                int i = PanelRowAt((float)p.y);
                if (i >= 0 && g_rows[i].type == R_CLOCK) { ClockWheel((float)p.x, (float)p.y - g_rows[i].y, GET_WHEEL_DELTA_WPARAM(w) > 0 ? 1 : -1); DrawPanel(); }
                return 0;
            }
            if (side) {
                POINT p{(short)LOWORD(l), (short)HIWORD(l)};
                ScreenToClient(h, &p);
                int id = HitTest(p);
                int dir = GET_WHEEL_DELTA_WPARAM(w) > 0 ? 1 : -1;
                if (id >= 0 && g_hits[id].kind == K_WORK) {
                    DeskGo(g_deskCur - dir);
                    Redraw();
                } else if (id >= 0 && (g_hits[id].kind == K_VOL || g_hits[id].kind == K_MIC || g_hits[id].kind == K_VBAR || g_hits[id].kind == K_QS)) {
                    AudioAct(g_hits[id].kind == K_MIC, dir);
                    ReadAudio();
                    ShowTip(g_hits[id].r, (int)(std::max(g_vol[g_hits[id].kind == K_MIC], 0.f) * 100 + .5f));
                    Redraw();
                } else if (id >= 0 && g_hits[id].kind == K_BRI) {
                    int lv = Brightness(dir);
                    if (lv >= 0) ShowTip(g_hits[id].r, lv);
                } else if (g_s.wheelCycle && PtInRect(&g_listRect, p) && (id < 0 || g_hits[id].kind == K_APP)) {
                    // Over the app icons: cycle windows, one step per notch (fine-grained wheels accumulate)
                    static int acc;
                    acc += GET_WHEEL_DELTA_WPARAM(w);
                    for (; acc >= WHEEL_DELTA; acc -= WHEEL_DELTA) CycleWindows(-1);
                    for (; acc <= -WHEEL_DELTA; acc += WHEEL_DELTA) CycleWindows(1);
                    RefreshApps();
                    Redraw();
                }
            }
            return 0;
        case WM_APP + 9:  // another desktop, or one more or less
            if (side) { DeskRead(); Redraw(); }
            return 0;
        case WM_APP + 8:  // the media state changed
            if (side) Redraw();
            return 0;
        case WM_APP + 7:  // the wheel worker moved focus
            if (side) { RefreshApps(); Redraw(); }
            return 0;
        case WM_DROPFILES:
            if (side) {
                HDROP d = (HDROP)w;
                POINT dp{};
                DragQueryPoint(d, &dp);
                UINT n = DragQueryFileW(d, 0xFFFFFFFF, nullptr, 0);
                const int on = HitTest(dp);
                if (on >= 0 && g_s.showShelf && g_hits[on].kind == K_SEARCH) {  // dropped on the button: held there, not pinned
                    for (UINT i = 0; i < n; i++) {
                        WCHAR p[MAX_PATH];
                        if (DragQueryFileW(d, i, p, ARRAYSIZE(p))) ShelfAdd(p);
                    }
                    DragFinish(d);
                    ShelfChanged();
                    return 0;
                }
                // Programs (.exe, or a shortcut to one) are pinned as apps; everything else (files, folders) as pinned files.
                for (UINT i = 0; i < n; i++) {
                    WCHAR p[MAX_PATH];
                    if (!DragQueryFileW(d, i, p, ARRAYSIZE(p))) continue;
                    std::wstring exe = p;
                    PCWSTR ext = PathFindExtensionW(p);
                    if (!_wcsicmp(ext, L".lnk")) exe = LnkTarget(p);
                    bool isExe = exe.size() > 4 && !_wcsicmp(exe.c_str() + exe.size() - 4, L".exe");
                    if (isExe) {
                        if (FindPath(g_s.pinned, exe) < 0) TogglePin(exe);
                    } else if (std::find(g_files.begin(), g_files.end(), p) == g_files.end()) g_files.push_back(p);
                }
                DragFinish(d);
                SaveFiles();
                RefreshApps();
                Redraw();
            }
            return 0;
        case WM_INPUT:
            GestInput((HRAWINPUT)l);
            return DefWindowProcW(h, m, w, l);
        case WM_POWERBROADCAST:
            if (w == PBT_APMRESUMEAUTOMATIC || w == PBT_APMRESUMESUSPEND) { g_hotBlock = true; g_wakeAt = GetTickCount64(); }
            return DefWindowProcW(h, m, w, l);
        case WM_DISPLAYCHANGE:
            g_hotBlock = true;
            g_wakeAt = GetTickCount64();
            PostThreadMessage(g_threadId, g_msgReload, 0, 0);
            return 0;
        case WM_APP + 48: SnipExpand(w); return 0;  // a snippet key was typed
        case WM_APP + 43: {  // the traveller: one frame per screen refresh for everything that moves
            if (!side) return 0;
            if (g_swPump) { g_swPump = false; if (g_sw) SwTick(); }
            if (g_ovPump) { g_ovPump = false; if (g_ov) OverlayTick(); }
            if (g_wpkPump) { g_wpkPump = false; if (g_wpk) WpkTick(); }
            if (g_slideRun) BarSlideStep();
            const bool blend = g_wBusy && (g_acAnim || g_glassFade);
            if (blend) TransitionStep();
            if (g_animOn) {
                const double now = NowMs();
                const float dt = (float)std::clamp((now - g_animLast) / 1000.0, 0.0, 0.05);
                g_animLast = now;
                bool on = StepAnims(dt);
                for (auto& sc : g_more) { OnScreen o(sc->b); on |= StepAnims(dt); }
                if (!on) g_animOn = false;
                Redraw();
            } else if (blend || CharSeen()) Redraw(blend);  // the whole bar: redrawing only a box round the figure left smoke and trails behind
            if (g_charOn) {
                LASTINPUTINFO li{sizeof(li)};
                g_charNap = g_s.barCharReact && !g_charHop && GetLastInputInfo(&li) && GetTickCount() - li.dwTime >= 120000;
            }
            if (g_trailRun) TrailTick();
            g_charPending = 0;  // only now, after the work: the pump then always leaves a gap in which input and timers get through
            return 0;
        }
        case WM_SCAN: {  // the worker's answers
            std::unique_ptr<ScanOut> o((ScanOut*)l);
            if (side) ScanTake(*o);
            return 0;
        }
        case WM_TIMER:
            if (!side) return 0;
            if (w == ID_PANELCLICK) {
                POINT p;
                GetCursorPos(&p);
                if (g_panelKind == K_APP && g_panel.hwnd) {  // an app's menu closes 100 ms after the pointer leaves it
                    RECT r = g_panel.rc, o{g_menuOrigin.x - 48, g_menuOrigin.y - 48, g_menuOrigin.x + 48, g_menuOrigin.y + 48};
                    InflateRect(&r, 24, 24);  // bridges the gap between the icon and the menu
                    if (PtInRect(&r, p) || PtInRect(&o, p) || g_drag >= 0) g_menuAway = 0;
                    else if (!g_menuAway) g_menuAway = GetTickCount();
                    else if (GetTickCount() - g_menuAway >= 100) { HidePanel(); return 0; }
                }
                bool down = (GetAsyncKeyState(VK_LBUTTON) | GetAsyncKeyState(VK_RBUTTON) | GetAsyncKeyState(VK_MBUTTON)) & 0x8000;
                if (down && g_panel.hwnd && !PtInRect(&g_panel.rc, p) && !PtInRect(&g_strips[0].rc, p)) HidePanel();
                return 0;
            }
            if (w == ID_REFRESH) {
                // Full-screen apps and games hide the frame
                // "Busy" alone is not enough: after Explorer restarts Windows can report it for a plain maximised window, which
                // hid the bar for good. Busy counts only when the front window really covers the screen without a title bar.
                QUERY_USER_NOTIFICATION_STATE qs;
                bool full = SUCCEEDED(SHQueryUserNotificationState(&qs)) &&
                            (qs == QUNS_RUNNING_D3D_FULL_SCREEN || (qs == QUNS_BUSY && FrontCoversScreen())) ||
                            FrontCoversScreen(true);
                const int fs = full ? ScreenOf(GetForegroundWindow()) : -1;
                ShowMore(fs);
                ShowAll(!full || fs >= 0 || g_ov || (g_wHwnd && IsWindowVisible(g_wHwnd)));  // our own overview and wallpaper transition are full-screen too: they must not hide the bar
                GameAuto(full);
                dk::full = full;
                dk::Tick();
                RefreshApps();
                ScanKick(g_tick);
                ReadBattery(false);
                LiveTick();
                DeskRead();
                if (g_tick++ % 4 == 0) ReadBluetooth();
                if (g_tick % 2 == 0) ReadDnd();
                if (g_tick % 120 == 60) HooksRefresh();
                PomoTick();
                ActUpdate(g_tick);
                WallTick();
                FolderTick();
                if (!g_ov && !g_sw) BgPrepare();  // both draw these pictures
                if (!g_wpk && !g_ov && !g_sw && !Moving()) WpkWarm();
                if (!FramesOn()) Redraw();  // also ticks the clock
                else if (!g_animOn) RedrawMore();  // only the traveller is moving, on the main bar
                PanelTick();
            } else if (w == ID_ACT) {
                ActStep();
            } else if (w == ID_TIP) {
                TipTick();
            } else if (w == ID_HOT) {
                PollHotCorner();
            } else if (w == ID_VIS) {
                VisTick();
            }
            return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

static LRESULT CALLBACK MoreProc(HWND h, UINT m, WPARAM w, LPARAM l) {  // the bar and frame of another screen
    if (m == WM_NCCREATE) SetWindowLongPtrW(h, GWLP_USERDATA, (LONG_PTR)((CREATESTRUCT*)l)->lpCreateParams);
    if (m == WM_MOUSEACTIVATE) return MA_NOACTIVATE;
    Strip* st = (Strip*)GetWindowLongPtrW(h, GWLP_USERDATA);
    Screen2* sc = nullptr;
    for (auto& x : g_more) if (st == &x->s[0]) sc = x.get();
    if (!sc || g_away) return DefWindowProcW(h, m, w, l);
    auto hover = [&](int id) { if (id != sc->b.hover) { sc->b.hover = id; RedrawMore(); } };
    auto hitAt = [&](POINT p) {
        for (size_t i = 0; i < sc->b.hits.size(); i++) if (PtInRect(&sc->b.hits[i].r, p)) return (int)i;
        return -1;
    };
    POINT p{(short)LOWORD(l), (short)HIWORD(l)};
    switch (m) {
        case WM_MOUSEMOVE: {
            hover(hitAt(p));
            TRACKMOUSEEVENT te{sizeof(te), TME_LEAVE, h, 0};
            TrackMouseEvent(&te);
            return 0;
        }
        case WM_MOUSELEAVE: hover(-1); return 0;
        case WM_LBUTTONUP: case WM_MBUTTONUP: case WM_RBUTTONUP: {
            const int id = hitAt(p);
            const Hit hit = id >= 0 ? sc->b.hits[id] : Hit{{}, K_CLOCK, 0};
            const bool app = id >= 0 && hit.kind == K_APP && hit.idx < (int)sc->b.apps.size();
            const App a = app ? sc->b.apps[hit.idx] : App{};  // a copy: a menu lets the list change meanwhile
            int act = m == WM_MBUTTONUP ? 2 : 0;
            if (m == WM_RBUTTONUP) {
                if (!app) {
#ifdef STANDALONE
                    StandaloneSettings();
#endif
                    return 0;
                }
                HMENU menu = CreatePopupMenu();
                AppendMenuW(menu, MF_STRING, 1, L"Minimise");
                AppendMenuW(menu, MF_STRING, 2, L"Close window");
                GetCursorPos(&p);
                SetForegroundWindow(h);
                act = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON, p.x, p.y, 0, h, nullptr);
                DestroyMenu(menu);
                if (!act) return 0;
            }
            if (app) {
                if (act == 2) { for (HWND x : a.wins) PostMessageW(x, WM_CLOSE, 0, 0); }
                else if (act == 1) { for (HWND x : a.wins) ShowWindowAsync(x, SW_MINIMIZE); }
                else ClickApp(a, false);
            } else if (id >= 0 && hit.kind == K_WORK && m == WM_LBUTTONUP) {
                if (hit.idx >= 0) DeskGo(hit.idx); else SendChord({VK_LWIN, VK_CONTROL, 'D'});
            }
            RefreshApps();
            Redraw();
            return 0;
        }
        case WM_MOUSEWHEEL: {
            ScreenToClient(h, &p);
            const int id = hitAt(p);
            if (id >= 0 && sc->b.hits[id].kind == K_WORK) { DeskGo(g_deskCur - (GET_WHEEL_DELTA_WPARAM(w) > 0 ? 1 : -1)); Redraw(); }
            return 0;
        }
    }
    return DefWindowProcW(h, m, w, l);
}

static void BuildStrip(Strip& st, int i, PCWSTR cls) {
    static const UINT edgeOf[4] = {ABE_LEFT, ABE_TOP, ABE_RIGHT, ABE_BOTTOM};
    auto thickOf = [](int s) { return s == g_s.barSide ? g_s.barWidth : g_s.frameWidth; };  // 0: no frame, nothing reserved
    st.edge = i;
    const bool kept = !g_kept.empty();
    if (kept) {
        st.hwnd = g_kept.front();
        g_kept.erase(g_kept.begin());
        SetWindowLongPtrW(st.hwnd, GWLP_USERDATA, (LONG_PTR)&st);
    } else st.hwnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE |
                                  (i == 0 && !st.mon ? WS_EX_ACCEPTFILES : 0),
                              cls, L"", WS_POPUP, st.rc.left, st.rc.top, st.rc.right - st.rc.left,
                              st.rc.bottom - st.rc.top, nullptr, nullptr, GetModuleHandle(nullptr), &st);
    CreateBuffers(st);
    if (g_s.barBlur && g_s.barOpacity < 100) {  // shortcut: undocumented user32 call; may do nothing on a layered window
        struct ACCENT { int state, flags, color, anim; } acc{3, 0, 0, 0};  // 3 = blur behind
        struct WCA { int attr; void* data; ULONG size; } wca{19, &acc, sizeof(acc)};
        using Fn = BOOL(WINAPI*)(HWND, WCA*);
        if (auto fn = (Fn)GetProcAddress(GetModuleHandleW(L"user32.dll"), "SetWindowCompositionAttribute")) fn(st.hwnd, &wca);
    }
    if (!kept && thickOf(st.side) > 0 && !(i == 0 && (g_s.autoHide || g_s.smartHide))) RegisterBar(st, edgeOf[st.side], thickOf(st.side));  // an auto-hiding bar reserves no space
    // The appbar calls may move the window onto the reserved rect: restore the real geometry
    SetWindowPos(st.hwnd, HWND_TOPMOST, st.rc.left, st.rc.top, st.rc.right - st.rc.left, st.rc.bottom - st.rc.top,
                 SWP_NOACTIVATE | (StripOn(st) ? SWP_SHOWWINDOW : SWP_HIDEWINDOW));
    if (i) DrawStrip(st);
}

static void DropFonts() {
    g_lblW.clear();
    g_roomW.clear();
    for (auto** f : {&g_glyphFmt, &g_clockFmt, &g_symFmt, &g_smallFmt, &g_panelFmt, &g_panelTitleFmt, &g_panelRightFmt, &g_panelSmallFmt, &g_nameFmt, &g_spotFmt, &g_spotSubFmt, &g_numFmt, &g_ckFmt[0], &g_ckFmt[1],
                     &g_ckFmt[2], &g_dayFmt}) { Rel(*f); *f = nullptr; }
}
static void BuildStrips() {
    g_more.clear();
    Layout();
    const std::wstring was = g_font;
    const auto* wasCol = g_fontCol;
    PickFont();
    if (g_glyphFmt && (was != g_font || wasCol != g_fontCol)) {  // another font: every text style again, and the app's name measured anew
        DropFonts();
        g_nameCur.clear();
    }
    if (!g_glyphFmt) {
        g_dw->CreateTextFormat(L"Segoe Fluent Icons", nullptr, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL,
                               DWRITE_FONT_STRETCH_NORMAL, 18, L"", &g_glyphFmt);
        g_glyphFmt->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
        g_glyphFmt->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        g_dw->CreateTextFormat(g_font, g_fontCol, DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_FONT_STYLE_NORMAL,
                               DWRITE_FONT_STRETCH_NORMAL, 15, L"", &g_clockFmt);
        g_clockFmt->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
        g_clockFmt->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);  // wide digits on a thin side bar
        g_clockFmt->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        auto make = [](PCWSTR font, DWRITE_FONT_WEIGHT wt, float size, bool center, IDWriteTextFormat** out) {
            g_dw->CreateTextFormat(font, font == g_font ? g_fontCol : nullptr, wt, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, size, L"",
                                   out);
            (*out)->SetTextAlignment(center ? DWRITE_TEXT_ALIGNMENT_CENTER : DWRITE_TEXT_ALIGNMENT_LEADING);
            (*out)->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        };
        make(L"Segoe UI Symbol", DWRITE_FONT_WEIGHT_NORMAL, 18, true, &g_symFmt);
        make(g_font, DWRITE_FONT_WEIGHT_NORMAL, 11, true, &g_smallFmt);
        g_smallFmt->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);  // always one line: "24\xB0" once broke in two
        make(g_font, DWRITE_FONT_WEIGHT_NORMAL, 14, false, &g_panelFmt);
        make(g_font, DWRITE_FONT_WEIGHT_SEMI_BOLD, 16, false, &g_panelTitleFmt);
        make(g_font, DWRITE_FONT_WEIGHT_NORMAL, 13, false, &g_panelRightFmt);
        g_panelRightFmt->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_TRAILING);
        make(g_font, DWRITE_FONT_WEIGHT_SEMI_BOLD, 12, false, &g_panelSmallFmt);
        make(g_font, DWRITE_FONT_WEIGHT_SEMI_BOLD, 15, true, &g_nameFmt);
        g_nameFmt->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        DWRITE_TRIMMING trim{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
        IDWriteInlineObject* ellipsis = nullptr;
        if (SUCCEEDED(g_dw->CreateEllipsisTrimmingSign(g_nameFmt, &ellipsis))) {
            g_nameFmt->SetTrimming(&trim, ellipsis);
            ellipsis->Release();
        }
        make(g_font, DWRITE_FONT_WEIGHT_NORMAL, 22, false, &g_spotFmt);
        make(g_font, DWRITE_FONT_WEIGHT_NORMAL, 12, false, &g_spotSubFmt);
        g_spotFmt->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        for (auto* f : {g_panelFmt, g_panelRightFmt, g_panelTitleFmt, g_panelSmallFmt, g_spotSubFmt})
            f->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
    }
    for (int i = 0; i < 4; i++) BuildStrip(g_strips[i], i, L"WhSidebarFrame");
    for (auto& m : g_more) for (int i = 0; i < 4; i++) BuildStrip(m->s[i], i, L"WhSidebarMore");
    {  // sidebar.log (when the file exists) records what was reserved, to diagnose gaps beside maximised windows
        RECT wa{};
        SystemParametersInfoW(SPI_GETWORKAREA, 0, &wa, 0);
        Wh_Log(L"monitor %d,%d,%d,%d work area %d,%d,%d,%d bar %d", (int)g_mon.left, (int)g_mon.top, (int)g_mon.right, (int)g_mon.bottom, (int)wa.left, (int)wa.top, (int)wa.right, (int)wa.bottom, g_s.barWidth);
    }
    g_barT = g_barTarget = 1;
    g_shown = true;
    g_apps.clear();
    RefreshApps();
    ReadAudio();
    ReadBattery(false);
    ReadWifi();
    ReadBluetooth();
    g_briOk = Brightness(0) >= 0;
    if (g_s.hypr) LiveSample();
    DeskRead();
    DrawStrip(g_strips[0]);
    RedrawMore();
    if (g_s.spotHotkey && !RegisterHotKey(nullptr, 1, MOD_ALT | MOD_NOREPEAT, VK_SPACE))
        Wh_Log(L"Alt+Space is taken by another program");
    if (g_s.workKey && !RegisterHotKey(nullptr, 2, MOD_WIN | MOD_CONTROL | MOD_NOREPEAT, 'W'))
        Wh_Log(L"Win+Ctrl+W is taken by another program");
    GestHandOff(false);
    GestRegister(g_s.gestOn ? g_strips[0].hwnd : nullptr);
    SetTimer(g_strips[0].hwnd, ID_REFRESH, 500, nullptr);
    SetTimer(g_strips[0].hwnd, ID_HOT, 40, nullptr);
}

static void DestroyStrips(bool keep, bool noTaskbar) {  // keep: the windows and the space they reserve stay for the next BuildStrips; noTaskbar: Windows' own stays hidden
    auto drop = [&](Strip& s) {
        if (!keep) UnregisterBar(s);
        FreeBuffers(s);
        if (keep) { SetWindowLongPtrW(s.hwnd, GWLP_USERDATA, 0); g_kept.push_back(s.hwnd); }
        else DestroyWindow(s.hwnd);
    };
    if (g_tip.hwnd) { DestroyWindow(g_tip.hwnd); FreeBuffers(g_tip); g_tip.hwnd = nullptr; }
    if (!noTaskbar) HideTaskbars(false);
    HidePanel();
    HideSpot();
    dk::Stop();
    g_ovFocus = nullptr;
    FinishOverlay();
    UnregisterHotKey(nullptr, 1);
    UnregisterHotKey(nullptr, 2);
    GestRegister(nullptr);
    for (auto& s : g_strips) {
        if (!s.hwnd) continue;
        KillTimer(s.hwnd, ID_REFRESH);
        KillTimer(s.hwnd, ID_HOT);
        KillTimer(s.hwnd, ID_VIS);
        g_animOn = false;
        KillTimer(s.hwnd, ID_ACT);
        g_actTimer = false;
        drop(s);
        s.hwnd = nullptr;
    }
    for (auto& m : g_more) {
        OnScreen on(m->b);  // the icons freed are that bar's own
        for (auto& s : m->s) drop(s);
    }
    g_more.clear();
}

static DWORD WINAPI UiThread(void*) {
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &g_d2d);
    DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory), (IUnknown**)&g_dw);
    CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&g_wic));

    WNDCLASSW wc{};
    wc.lpfnWndProc = Proc;
    wc.hInstance = GetModuleHandle(nullptr);
    wc.lpszClassName = L"WhSidebarFrame";
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    RegisterClassW(&wc);
    wc.lpfnWndProc = MoreProc;
    wc.lpszClassName = L"WhSidebarMore";
    RegisterClassW(&wc);
    WNDCLASSW oc{};
    oc.lpfnWndProc = OverlayProc;
    oc.hInstance = GetModuleHandle(nullptr);
    oc.lpszClassName = L"WhSidebarOverlay";
    oc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    RegisterClassW(&oc);
    WNDCLASSW swc{};
    swc.lpfnWndProc = SwProc;
    swc.hInstance = GetModuleHandle(nullptr);
    swc.lpszClassName = L"WhSwitcher";
    RegisterClassW(&swc);
    WNDCLASSW wpc{};
    wpc.lpfnWndProc = WpkProc;
    wpc.hInstance = GetModuleHandle(nullptr);
    wpc.lpszClassName = L"WhWallPick";
    wpc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    RegisterClassW(&wpc);

    WNDCLASSW osc{};
    osc.lpfnWndProc = OsdProc;
    osc.hInstance = GetModuleHandle(nullptr);
    osc.lpszClassName = L"WhOsd";
    RegisterClassW(&osc);
    WNDCLASSW tc{};
    tc.lpfnWndProc = TrailProc;
    tc.hInstance = GetModuleHandle(nullptr);
    tc.lpszClassName = L"WhTrail";
    RegisterClassW(&tc);
    WNDCLASSW wgc{};
    wgc.lpfnWndProc = WgProc;
    wgc.hInstance = GetModuleHandle(nullptr);
    wgc.lpszClassName = L"WhWidget";
    wgc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    RegisterClassW(&wgc);
    StartWheelWorker();
    StartMedia();
    if (HANDLE dw = CreateThread(nullptr, 0, DeskWatch, nullptr, 0, nullptr)) CloseHandle(dw);
    BuildStrips();
    WallApply();
    AutoColorsApply();
    TrailApply();
    VisApply();
    KeysApply();
    WidgetApply();
    DlApply();
    IdxEnsure();
    CopilotApply(g_s.copilotCtrl);
    QtHub();
    AltTabApply(g_s.swAltTab);
    LidStay(false);  // left over from a crash
    MSG msg;
    while (GetMessage(&msg, nullptr, 0, 0) > 0) {
        if (!msg.hwnd && msg.message == g_msgReload) { Reload(); continue; }
        if (!msg.hwnd && msg.message == g_msgWall) { WallNext(); continue; }
        if (!msg.hwnd && msg.message == WM_HOTKEY) { if (msg.wParam == 1) OpenSpot(); else if (msg.wParam == 2) WsPanel(-1); continue; }
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    CopilotApply(false);
    AltTabApply(false);
    if (g_phase != PH_IDLE) PomoEnter(PH_IDLE);  // gives Do Not Disturb back
    StopMedia();
    StopWheelWorker();
    g_caffeine = false;
    ApplyCaffeine();
    if (g_powerReq) { CloseHandle(g_powerReq); g_powerReq = nullptr; }
    WallStop();
    if (g_wpk) WpkFinish(true); else WpkDrop();
    SwFinish();
    MorphDrop();
    DestroyStrips();
    GestHandOff(true);
    DropFonts();
    Rel(g_wbem);
    FreeBackgrounds();
    Rel(g_dw); Rel(g_wic); Rel(g_d2d);
    if (g_wlan) { WlanCloseHandle(g_wlan, nullptr); g_wlan = nullptr; }
    if (g_batDev != INVALID_HANDLE_VALUE) { CloseHandle(g_batDev); g_batDev = INVALID_HANDLE_VALUE; }
    UnregisterClassW(L"WhSidebarFrame", GetModuleHandle(nullptr));
    UnregisterClassW(L"WhSidebarMore", GetModuleHandle(nullptr));
    UnregisterClassW(L"WhSidebarOverlay", GetModuleHandle(nullptr));
    UnregisterClassW(L"WhSwitcher", GetModuleHandle(nullptr));
    if (g_osd) { DestroyWindow(g_osd); g_osd = nullptr; }
    mp::Stop();
    UnregisterClassW(L"WhOsd", GetModuleHandle(nullptr));
    if (g_trail) { DestroyWindow(g_trail); g_trail = nullptr; }
    WidgetKill();
    VisStop();
    UnregisterClassW(L"WhWidget", GetModuleHandle(nullptr));
    UnregisterClassW(L"WhTrail", GetModuleHandle(nullptr));
    InterlockedIncrement(&g_dlGen);
    Rel(g_tFlat);
    Rel(g_tArrow);
    CoUninitialize();
    return 0;
}

// ---------------------------------------------------------------- tool mod entry points
BOOL WhTool_ModInit() {
    if (!SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2)) SetProcessDPIAware();  // older Windows: unscaled pixels, so the bar and its reserved strip stay the same size
    g_msgReload = RegisterWindowMessageW(L"WhSidebarFrameReload");
    g_msgWall = RegisterWindowMessageW(L"WhSidebarFrameNextWall");
    GameRecover();
    LoadSettings();
    g_thread = CreateThread(nullptr, 0, UiThread, nullptr, 0, &g_threadId);
    return g_thread != nullptr;
}

void WhTool_ModSettingsChanged() {
    // Settings are re-read on the UI thread, which owns every other global
    PostThreadMessage(g_threadId, g_msgReload, 0, 0);
}

void WhTool_NextWallpaper() {  // from the standalone tray menu
    PostThreadMessage(g_threadId, g_msgWall, 0, 0);
}

void WhTool_ModUninit() {
    PostThreadMessage(g_threadId, WM_QUIT, 0, 0);
    WaitForSingleObject(g_thread, 5000);
    GameOff();  // nothing stays frozen when the bar quits (the UI thread has ended, so this is the only user)
    CloseHandle(g_thread);
}

