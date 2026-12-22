# FrameShell v2.1.8

## New

- **One button for the quick settings on a bar at the side.** Wi-Fi, volume and battery share one pill, as in GNOME. A click opens every switch, the volume and the brightness; the arrow on a switch opens its details. The apps get about twice the room. The live numbers, the tray arrow and a running timer stay on the bar. Scroll over the pill for the volume, middle-click it to mute. To get the single buttons back: settings → *Bar at the side: quick settings in one button*.
- **How much this Wi-Fi connection has used.** Click the network speed button: the flyout shows what was downloaded and uploaded since you connected. It starts at zero with every new connection and goes on when the bar restarts.
- **Caffeine keeps the PC running with the lid closed.** While it is on, closing the lid only turns the screen off; every program goes on working. When caffeine ends, the lid does again what it did before.
- **Activity bubbles instead of the glow.** The glow behind the quick-settings buttons is gone. Each job now has its own round bubble beside the buttons: charging, a download, a file copy and a busy program, all at the same time if need be. A bubble has the percent in it, or a sign when the job reports none. A check mark means finished, a red one failed. Two looks in settings → Icons and bubbles: *Filling bubble*, which fills up like water, and *Ring bubble*.
- **Live buttons as on a Mac: CPU, memory, disk, temperature and power**, next to network speed and weather (settings → *Live buttons*). Each is an icon with its number beside it, or below it on a bar at the side. The icon is drawn in the icon style you use. Click one for the last minute as a graph, or for every drive; right-click to hide it. Temperature and power need a PC that reports them to Windows; no administrator rights are needed.
- **Theme, icons and font go together.** A theme now sets the matching font too. Choosing an icon style in the settings brings its font, and switches the accent rounds behind the buttons on or off as that style wants. You can change both again before you save.
- **The font follows the icon style** (settings → Colours and font → *Font* → Match the icons): Inter with macOS, JetBrains Mono with Hyprland and Pixel art, Fira Code with Arch Linux, Cantarell with GNOME, Nunito with Phosphor, Geist with Lucide, Roboto with Material You and Segoe UI with Windows. The fonts come with FrameShell; nothing is installed on your PC. A font you picked yourself stays.
- A new font shows at once; before, the bar had to be restarted.

## Changed

- The old glow styles and *Progress fill motion* are removed. If you used one of them, you get the filling bubble.
- **A new battery icon in the macOS style**: a thin outline with a solid bar inside. A lightning bolt cuts through it while it charges. The bar is green while charging, yellow in battery saver and red at 20 % or less. It lies flat on a top or bottom bar and stands upright on a bar at the side.
- The percent stands left of the battery, or below it on a bar at the side. The battery has no round background any more. The other battery styles are still in settings → Buttons → *Battery icon style*.
- The brightness button has the same accent round as Wi-Fi, Bluetooth and volume.
- The CPU and memory button is now two buttons. If you used it, turn on *Memory button* too.
- The macOS, Ubuntu, Hyprland, Arch and Minimal themes have no accent rounds; AMOLED, Pastel and Neon keep them.

## Fixed

- **The Activities overview could freeze and stay on the screen**, from the hot corner and with Alt+Tab, when the window you picked belonged to a busy program. It now never waits for another program, and always closes.
- The overview, the switcher and the bar no longer ask each program for its window title. With busy programs that took up to half a second, and their windows could go missing.
- The weather button broke "24°" into two lines. Every live number now gets the room it needs and stays on one line.
- The network speed was several times too high on PCs where Windows lists one network card more than once, and the flyout showed no IP address there.
- Reading the network speed held the bar up for about 30 ms every second. It now happens in the background.

# FrameShell v2.1.7

## New

- **Themes: one click changes the whole look** (settings → *Themes*, the first page). Eight ready-made ones: macOS, Ubuntu, Hyprland, Arch, Minimal, AMOLED, Pastel and Neon. A theme sets the bar's side and shape, the frame, the icons, the colours, the glass, where the clock and buttons sit, and the style of the desktop widget. Your pinned apps, your choice of buttons and your wallpaper stay as they are.
- **Your own looks.** Save the look you have now as a card, up to twelve, and go back to it with one click. The look you had before you tried a theme is kept for you. They travel with *Export settings*.

## Changed

- **Saving settings no longer blinks.** The old bar and frame melt softly into the new ones, played by the graphics card. The Windows taskbar does not flash up in between, and maximised windows do not jump when the bar keeps its place and size.
- The page *Theme and colours* is now called *Colours and font*.

# FrameShell v2.1.6

## New

- **Bar and frame on every screen.** Your other screens get the frame with its round corners and a smaller bar: the workspace dots, the apps open on that screen, and the clock. Click an app to open or minimise it, middle-click to close it. Quick settings stay on the main screen.
- **Your choice of look for the other screens** (settings → Bar and frame → *Other screens*): the same as the main screen, solid, floating islands or Hyprland, with the dots, apps and clock each on or off, or no bar there at all.
- **The wallpaper engine plays on every screen at the same time**, with the picture cut to each screen's size.
- This is new and was tested with a simulated second screen only. If something looks wrong on yours, switch it off in the same place.

## Changed

- With more than one screen, the main bar shows the apps of the main screen only. Pinned apps stay there.

## Fixed

- A full-screen program on another screen no longer hides the main bar.

# FrameShell v2.1.5

## Changed

- **The wallpaper picker opens right away, with its pictures already there.** Small thumbnails around your current wallpaper are loaded before you click, and it fades in twice as fast.
- The bar has Windows make thumbnails for your whole wallpaper folder in the background, so scrolling to a new part of it does not have to wait for them.

# FrameShell v2.1.4

## Changed

- **Explorer folders no longer take the wallpaper's colour.** The feature and its switch are gone. If it was on, the bar puts the normal folder icons back by itself: Windows asks for admin once, and Explorer restarts when no folder is open.

# FrameShell v2.1.3

## Changed

- **The wallpaper picker scrolls smoothly.** The graphics card draws it once per screen refresh, and the small pictures load in the background, nearest first. It used to open every full-size picture while you scrolled, and stood still each time.
- Pictures in the picker grow gently under the pointer, and fade in once loaded.

## Fixed

- Slow touchpad scrolling in the wallpaper picker no longer gets lost, and sideways swipes work too.
- The picture under the pointer is the one highlighted, also while the strip moves.

# FrameShell v2.1.2

## Fixed

- **The wallpaper engine is smooth now.** Windows' own compositor plays the transition at every screen refresh, so nothing else can make it stutter. It ran at about 39 frames a second before.
- **No more freeze before the wallpaper changes.** The picture, its colours and its glass are made ready in the background. The bar used to stop for up to half a second.
- The bar's colours and glass now blend at every screen refresh too.
- Picking a wallpaper while another one is still arriving is no longer lost: it follows right after.

# FrameShell v2.1.1

## New

- **A new welcome guide.** One small picture of your screen stays with you from start to finish. The banner shrinks into it, and it shows every choice as you make it: the edge, the shape, the colours, the glass and the features.
- **Pages turn into each other.** The cards of one page move and change shape into the cards of the next. If you turned animations off in Windows, the pages change at once.
- **Hyprland is now a choice in the guide**, next to the solid bar and the islands.
- **Your own colours have a card in the guide**, so you can go back to them after trying a theme.
- **The guide works with the keyboard**: Tab, Space, Enter and the arrow keys.

## Fixed

- Leaving the guide after trying a theme now also turns "colours from the wallpaper" back on, if it was on before.

# FrameShell v2.1.0

Everything since v2.0.0, in short. The entries below have the details.

## New

- **A Hyprland look for the bar**: workspace dots on the left, the clock in the middle, and a volume bar, ring gauges and a power button on the right. Each gauge (CPU, memory, battery, disk) has its own switch.
- **Eight new icon styles**: macOS, Hyprland, Arch Linux, GNOME, Phosphor, Lucide, Material You and Pixel art.
- **Workspaces**: save the windows you have open as a set and bring them all back with one click.
- **Workspace dots in every look**, one for each Windows desktop.
- **Dark mode for the Settings window**: pure black with electric purple.
- **Battery percentage and a volume button on the desktop widget.**

## Changed

- The Line, Filled and Duotone icon styles, the icon weight and the icon colour setting are gone. If you used one of those styles, you now have the macOS icons.

## Fixed

- On the Hyprland look, icons and text can be read on light and dark wallpapers.
- The big clock widget's folder icon was hard to see on a light wallpaper.

# FrameShell v2.0.6

## New

- **Eight new icon styles** in Settings, Icons and glow: macOS, Hyprland, Arch Linux (with the Arch logo on the search button), GNOME, Phosphor, Lucide, Material You and Pixel art. The Windows icons are still there. The volume button now shows a quieter speaker below half volume.
- **A switch for each Hyprland gauge** in Settings, Live buttons: CPU, memory, battery and disk. Right-click the CPU or memory gauge to hide it straight from the bar.

## Changed

- The Line, Filled and Duotone icon styles, the icon weight and the icon colour setting are gone. If you used one of those styles, you now have the macOS icons.

# FrameShell v2.0.5

## Fixed

- **Hyprland look: every icon can be read on every wallpaper.** The icons, dots, clock and app name used to stay white on a white wallpaper. They now look at the picture behind them and take a dark or light shade of the wallpaper's own colour, each part of the bar for itself. Icons that are on use the stronger accent, and the volume bar, the rings and the power button get deeper colours on light pictures.

# FrameShell v2.0.4

## New

- **Battery and volume on the desktop widget**, in all three styles: the battery percentage on the left of the folder button and a volume button on the right. Click one for the bar's own battery or sound panel. A switch in Settings, Desktop widget turns them off.

## Fixed

- The big clock widget's folder icon was hard to see on a light wallpaper.

# FrameShell v2.0.3

## New

- **Dark mode for the Settings window**: pure black for OLED screens, with electric purple switches and buttons. Turn it on at the top of Theme and colours. It changes at once, and the welcome guide follows it.

# FrameShell v2.0.2

## New

- **A Hyprland look for the bar** (Settings, Bar and frame, Look of the bar). Workspace dots on the left, the clock in the middle, and on the right a volume bar, plain icons, ring gauges for processor, memory, battery and disk, and a power button. Point at a gauge to read it. App icons are hidden in this look; a switch brings them back.
- **Workspace dots in every look.** One dot per Windows desktop, with the one you are on filled in. Click a dot to go there, turn the wheel over the dots to step through them, and press + for a new desktop.

## Changed

- The dots replace the Workspaces button. Right-click them for your saved workspaces. Win+Ctrl+W still opens the same list.

# FrameShell v2.0.1

## New

- **Workspaces: save the windows you have open as a set and bring them all back with one click.** Opening one puts each window back in its place and size, starts the programs that are closed and minimises everything else. Nothing is ever closed.
- Open the list from the new button on the bar, with Win+Ctrl+W, or from a touchpad swipe or a screen corner (pick Workspaces in Settings).
- Save open windows asks for a name and shows the list, so you can leave windows out. Right-click a workspace to update or delete it.

# FrameShell v2.0.0

Everything since v1.31.0, in short. The entries below have the details.

## New

- **A new look for Settings**, in the style of Ubuntu: a grey sidebar with plain icons, white cards, orange switches and one header bar. The welcome guide matches, with a new banner, and the app has a new icon.
- **The three-finger window switcher is back.** The cards follow your fingers, and lifting picks the middle one. Esc, a click beside the cards or a swipe down leaves without changing window.
- **Twelve new window switcher styles**, for the three-finger swipe and for Alt+Tab, and a new speed with hardly any animation.
- **Alt+Tab can open the overview**, with your last four Edge or Chrome tabs after the windows, and an X on each card to close that window.
- **Folders in Explorer can follow the wallpaper colour.** Off until you turn it on; Windows asks for admin.
- **A "Windows default" gesture choice** leaves a swipe to Windows.

## Changed

- **Smoother everywhere on the bar.** Everything that moves now follows the screen refresh, and slow checks run in the background.
- Quit and Uninstall are in the menu (three lines) at the top of the Settings sidebar.
- Volume gestures show the Windows volume slider.

## Fixed

- The window switcher could stay stuck on screen until a restart.
- The little traveller jerked and left trails behind.
- With islands in the accent colour, some icons and the dot under the active app were invisible.

# FrameShell v1.31.13

## Changed

- A new app icon, in the tray, the settings window and File Explorer.
- The welcome guide opens with the Aurelia Business Solutions banner.
- The developer credit at the bottom of the settings window and in its menu now opens the Aurelia Business Solutions website.

# FrameShell v1.31.12

## Changed

- The settings window is redesigned in the style of Ubuntu: a grey sidebar with plain icons, white cards with taller rows, orange switches, and one header bar with round window buttons.
- Save and apply sits in the header and turns orange when there is something to save.
- A drop-down opens from anywhere on its row, and the current choice has a tick.
- Quit and Uninstall moved to the menu (three lines) at the top of the sidebar. The welcome guide has the same new colours.

# FrameShell v1.31.11

## New

- Twelve new window switcher styles, for the three-finger swipe and for Alt+Tab. Pick one in Settings, on the Window switcher page.
- Moving cards: Time tunnel, Orbit, Vertical wheel and Staircase.
- One big preview: Spotlight stage, Side stage, Cinema and Then and now.
- Everything at a glance: Grid, Mosaic, Title list and Magnifying dock.

# FrameShell v1.31.10

## New

- The three-finger window switcher is back. Set a three-finger swipe left or right to Window switcher on the gestures page: the cards follow your fingers and lifting picks the middle one. Fingers that rest for half a second pick it too.
- Three ways out of the switcher without changing window: Esc, a click beside the cards, or moving your three fingers down. A click on a card picks that window.
- A new switcher speed, Instant, with hardly any animation.

## Changed

- The blurred wallpaper behind the switcher and the overview is prepared in the background, so they open without a pause after a new wallpaper.

## Fixed

- The window switcher could stay stuck on screen until a restart. Its own animation kept touchpad input and timers waiting, so it never heard the fingers lift. The overview was drawn the same way and is fixed too.

# FrameShell v1.31.9

## Changed

- Smoother everywhere on the bar: hover, sliding icons, the app name, the auto-hide slide, the cursor trail and the little traveller now all move once per screen refresh, on one precise clock. Before, a timer moved them at uneven steps.
- Wi-Fi, sound, download, copy and busy-app checks run in the background, so they no longer hold up a frame every two seconds.
- The next wallpaper is prepared in the background instead of freezing the bar for a moment.
- The traveller rests while auto-hide has the bar off the screen, which uses much less power.
- Alt+Tab reads only the tab strip of Edge and Chrome, not the web pages, and only when a tab changes. This is lighter on the browser.
- The page list in Settings has more room between its groups.

## Fixed

- With islands in the accent colour, the brightness icon, the dot under the active app and the discs of buttons that are on were invisible.
- A new folder colour restarted Explorer while folders were open and closed them. It now waits until no folder window or file copy is open.
- Pressing Alt+Tab again right after a switch was ignored.
- A resting mouse pointer could take over the selection when Alt+Tab opened.
- Closing a browser window with the X in the overview left its tab cards behind.
- App names written in small letters now start with a capital in the bar.

# FrameShell v1.31.8

## New

- **A "Windows default" gesture choice.** Under Gestures in Settings, give a swipe the "Windows default (app switcher)" action to leave it to Windows. Windows has one setting for all swipes of a finger count, so FrameShell then stops acting on the other three-finger (or four-finger) swipes too.

## Changed

- **Volume gestures show the Windows volume slider.** Brightness gestures keep the FrameShell pop-up, because Windows does not show its brightness slider when a program changes the brightness.

# FrameShell v1.31.7

## New

- **Folders in Explorer can follow the wallpaper.** Turn on "Folders in Explorer follow the wallpaper" in Settings, under Colours. Windows asks for admin once, Explorer restarts, and folders take the colour of your wallpaper. When the wallpaper colour changes clearly, Explorer restarts again (open Explorer windows close). Turn it off (one more admin prompt) to get the yellow folders back. Folders with their own icon, such as Documents and Downloads, keep it.

# FrameShell v1.31.5

## Changed

- **Smoothness comes before saving resources.** FrameShell no longer hands memory back to Windows once a minute, which could make it hitch the next time it was needed, and the charging glow runs at its earlier, smoother rate.

# FrameShell v1.31.4

## Fixed

- **The little traveller moves cleanly again.** It no longer leaves smoke or trails behind or jerks along: the bar is redrawn fully for each frame, as before the earlier speed-up, and memory is no longer handed back once a minute while the traveller is on, which caused a hitch.

# FrameShell v1.31.3

## New

- **Recent browser tabs in Alt+Tab.** After the windows, the overview shows the last four tabs you used in Edge or Chrome (not the one already showing) as cards with the tab title. Pick one to switch to that browser window and open the tab. Typing in the overview filters tabs too.

## Changed

- Alt+Tab now cycles: after the last card, Tab goes back to the first one.

# FrameShell v1.31.2

## New

- **Alt+Tab opens the overview.** Press Alt+Tab and the overview opens on the window you were on before. Keep Tab (or Shift+Tab) pressed to move along, or use the arrow keys or the mouse, and the cards glide as the highlight moves. Letting go of Alt switches to the highlighted window and Esc goes back. Turn on "Use this switcher for Alt+Tab" in Settings, and "Alt+Tab opens the overview" chooses it over the other switcher styles.

# FrameShell v1.31.1

## New

- **A close button in the overview.** Hover a window card and a round X appears on its corner. Click it to close that window, and the other cards slide in to fill the space.

# FrameShell v1.31.0

## Changed

- **FrameShell Drop is removed.** The Drop button, file sharing with a phone, the shelf and the "Send with FrameShell Drop" entry in Explorer's right-click menu are gone, and so is the Drop page of the welcome guide and its settings. FrameShell is a bar and a frame again.

# FrameShell v1.30.0

## New

- **FrameShell Drop: get files and text from an Android phone, with no app.** The Drop button is now a Quick Share (Nearby Share) receiver built into the bar. Turn it on in Settings, Live buttons. On the phone, share a photo, a file or some text and pick "FrameShell Drop" from the Quick Share list. The bar asks Accept or Decline (or turn on "Accept without asking"), shows the progress, and saves files in Downloads, FrameShell Drop. Shared text goes straight to the clipboard. The flyout lists what arrived; click one to show it in its folder.
- **Pop-ups for what arrives.** A toast when a file is received or text lands on the clipboard. "Pop up when something arrives" turns it off.
- **Place the Drop button where you want it.** Beside the clock, or at the start, centre or end of the bar.
- **A light, macOS-style look for Settings and the welcome guide.** A soft grey window with white grouped cards, a light sidebar with coloured page icons, a blue selection and green switches, in Segoe UI Variable. It is light whatever Windows uses.
- **The welcome guide covers FrameShell Drop, and opens after an upgrade.** A new page turns the Drop button on, sets whether to accept without asking and where the button sits, and shows how to send from the phone. The guide now also opens the first time you start a new major or minor version (1.29 to 1.30), not just on the first install.

## Changed

- **AirBridge is gone from FrameShell.** The phone button (battery, calls, notifications, file transfers through AirBridge) and the AirBridge send window are removed, and so is the copy of AirBridge that came along. Sending from the PC to the phone is not in FrameShell Drop yet.

# FrameShell v1.29.2

## New

- **A Drop button, next to the phone button.** Click it to pick files, or drop files on it, and AirBridge opens its send window with them. Turn on "Drop button" in Settings, Live buttons.
- **Place the phone and Drop buttons where you want them.** "Where the phone and Drop buttons sit on the bar" puts them beside the clock (as before), or at the start, centre or end of the bar. On the islands style they get an island of their own.

# FrameShell v1.29.1

## New

- **Drop files on the phone button to send them.** Drag files onto the phone button, on the bar or on the islands, and AirBridge opens its send window with them ready to go. The phone flyout also has a "Send files" row. It uses AirBridge's own send pipe, so it works with the stock AirBridge as well as the FrameShell build.

# FrameShell v1.29.0

## New

- **A phone button, from AirBridge.** Shows your phone on the bar: its battery next to the icon, and a flyout with every connected device and its battery, the call in progress, the latest phone notifications and file transfers with their progress. It works through a small fork of AirBridge's Windows app (in the `airbridge-fork` folder); your Android phone keeps the stock AirBridge app and pairs as usual. Turn on "Phone button" in Settings, Live buttons.
- **Pop-ups for your phone.** A toast when the phone rings (and the flyout opens and stays up while it rings), for each new phone notification, and when a file transfer finishes. "Pop up for calls, notifications and finished transfers" turns them off.

# FrameShell v1.28.5

## New

- **The three-finger window switcher is gone.** Swiping three fingers left or right now switches straight to the next or previous window, with no switcher screen, so nothing can be left stuck on screen. The two new gesture actions are "Next window" and "Previous window"; a "Window switcher" setting saved by an older version is treated the same way. Alt+Tab, bar buttons and hot corners still open the switcher.

# FrameShell v1.28.4

## New

- **Fixes the screen freezing on the window switcher after a three-finger swipe (or Alt+Tab).** When you let go, FrameShell brought the chosen window forward and waited for that program to answer. If it was busy or not responding, FrameShell waited too, and its full-screen switcher stayed frozen on top while everything else carried on behind it. Bringing the window forward now happens on a separate thread, and reading window titles gives up after a fraction of a second instead of waiting, so a stuck program can no longer freeze the bar.

# FrameShell v1.28.3

## New

- **The window switcher can no longer get stuck on screen after a three-finger swipe.** The switcher follows your fingers and closes when you lift them. If that "fingers lifted" report was ever lost, nothing closed it: its full-screen picture stayed on top of everything while the apps kept running behind it. It now closes by itself two seconds after the last movement, and a closing animation that does not finish is taken down after two and a half seconds.

# FrameShell v1.28.2

## New

- **Alt+Tab no longer shows Windows' own switcher over FrameShell's.** The Alt+Tab key hook ran on the bar's main thread, which is busy for a moment each time the switcher opens. If Alt+Tab was pressed again in that moment, Windows skipped the hook and opened its built-in switcher as well, so the two took turns on screen. The hook now has a thread of its own, so a busy bar can no longer make it miss a key.

# FrameShell v1.28.1

## New

- **No more freezing while WSL (or a busy Explorer) is running.** Hiding the Windows taskbar waits for Explorer to answer, and Explorer is slow while WSL is busy; the wait happened on the bar's own thread, so the bar froze, the taskbar flickered back and the window switcher stopped. That call now runs on its own short-lived thread, and window icons are asked for at most once every 10 seconds instead of twice every refresh.
- **Alt+Tab and key shortcuts recover by themselves.** Windows silently drops a keyboard hook when the program was too slow to answer once. FrameShell now puts its hooks back once a minute, so a stall can no longer leave the switcher dead.

# FrameShell v1.28.0

## New

- **Lighter on CPU and memory.** The charging glow now animates at 10 frames a second instead of 15, the traveller stops waking the PC when the bar is hidden behind a full-screen app, copy detection checks every second instead of twice a second, and FrameShell hands back memory it is not using once a minute.
- **Low resource mode.** Settings > General > Performance has a switch that turns off the traveller, cursor trail, sound bars and charging glow, the parts that keep the CPU busy all day.

# FrameShell v1.27.0

## New

- **Export and import your settings.** Settings > General > Back up and move has Export (saves every setting, your pinned apps and the hidden list to a file) and Import (loads such a file, keeping the old settings as sidebar.ini.bak). Use it to back up or move FrameShell to another PC.

# FrameShell v1.26.2

## New

- **No stray pop-ups after waking from sleep.** Waking the PC or changing the screens can leave the pointer in a corner, which opened the hot-corner action (for example the meeting window) by itself. Hot corners now stay quiet after a wake until the pointer has left every corner and three seconds have passed. A meeting that had already started while the PC slept no longer pops up as a reminder on wake.

# FrameShell v1.26.1

## New

- **Downloads from every app go into Date\App folders.** The download organiser now recognises more apps (Telegram, Discord, Slack, Zoom, Dropbox, Google Drive, Docs, Gmail and any Store app Windows records as the writer), and files with no known source are filed under *Other* instead of being left loose. A new switch, *Also file downloads with no known source*, turns that last part off.

# FrameShell v1.26.0

## New

- **Gaming mode.** A game-controller button on the bar (Settings -> Buttons -> Gaming mode button), or the *Gaming mode* hot-corner action, freezes the apps on a list so the game gets the PC: they use no CPU and their memory is trimmed to free RAM. Nothing is killed, so no unsaved work is lost. Apps wake while you have one in front and resume the moment the mode ends.
- **Safe by design.** Windows' own processes, security software and FrameShell are never frozen, whatever the list says. A note of what was frozen is kept, so if the bar is ever killed, the next start resumes everything.
- **The rest of the boost.** The full-screen game gets a higher priority, Windows is asked for its best-performance power mode, and Do Not Disturb turns on; all of it is put back afterwards. Each part has its own switch, and the app list is editable.
- **Automatic option.** Turn on *Start by itself in a full-screen game* and the mode starts when a game goes full screen and ends a few seconds after you leave it.

# FrameShell v1.25.1

## New

- **A close button on the meeting window.** The notes, meetings and rewrite window now has an X at its top right corner, next to the existing Esc key.

# FrameShell v1.25.0

## New

- **The meeting and notes window in a hot corner.** Settings -> Mouse and corners: each corner can now open the *Notes window*, the *Meetings window* or the new *Rewrite* tab.
- **A Rewrite tab for professional writing.** The meeting and notes window has a third tab. Paste or type text, pick a tone (Professional, Friendly, Concise or Fix grammar only) and press Rewrite (or Ctrl+Enter). It runs a small AI model, Qwen2.5 1.5B, offline on your CPU, so nothing leaves the PC. Copy the result or use it as the next input.
- **One-click model download.** The first time, the tab offers *Download model* (about 1.1 GB, resumable). It also fetches the llama.cpp program for your PC: the ARM64 build on a Snapdragon PC, the x64 build on Intel and AMD. Until then, Rewrite does a quick rule-based polish (spacing, capitals, casual words).

# FrameShell v1.24.0

## New

- **A wallpaper button.** Turn it on under Settings -> Buttons -> *Wallpaper button*. Clicking it dims and blurs the desktop and shows a filmstrip of your wallpaper folder in the middle of the screen. Click a picture to apply it, and the wallpaper morphs to it with the transition you chose (fade, wipe, grow or slide). Scroll with the wheel or the arrow keys, press Esc or click outside to close, or use *Browse for a file* for any picture. With no folder set it lists the pictures that come with Windows. Right-click the button for Windows' own background settings.

# FrameShell v1.23.4

## New

- **A What's new page in Settings.** A new entry under *System*, below *General*, lists every release and what it added, newest first. It is built from the changelog, so each new release shows up in it by itself.

## Changed

- The page list in Settings is a little more compact to make room for it.

# FrameShell v1.23.3

## New

- **The traveller reacts.** After two minutes without input it stops and naps, with z's drifting up, and redraws only five times a second (the bar used about 4% of a core asleep instead of about 20%). When a download, copy or terminal job finishes, or the charger goes in, it wakes up for a happy double hop with sparkles. You can turn this off in Settings > Traveller on the bar.
- **Portal shuffle.** With the traveller on Random, opening the clock or battery flyout swaps it. The current figure spins down into a dark portal with a turning swirl, and a different one spins out of it, all in under a second.
