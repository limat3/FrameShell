# FrameShell v2.1.24

## New
- **App icons on window cards** in the Activities overview and Alt+Tab, at the top of each card, so you can tell windows apart at a glance. The list style already had them.

# FrameShell v2.1.23

## Fixed
- **A browser or other app that would not come to the front or stayed blank.** Gaming mode could start by itself, with its button hidden, when something filled the screen, and froze browsers, chat and office apps. The built-in LiMaT theme switched this on.

## Removed
- **Gaming mode**: its button, quick settings tile, hot corner action and settings. If it had left programs frozen, FrameShell wakes them when it starts.

# FrameShell v2.1.22

## New
- **Screen ripple.** Click a bar button, app icon, the clock, a music button or a quick settings tile and a soft ring in your accent colour spreads from that point across the screen. The wallpaper button stays quiet. Switch it off under **Screen ripple when you click a button** in Settings.

## Changed
- Alt+Tab has one switcher style, on the Window switcher page.
- The Touchpad page and the other switches that no longer did anything are gone from Settings.
- If your three or four finger gestures still do nothing after upgrading from an older version, sign out of Windows once.

## Removed
- **Clipboard history, focus mode, meeting mode, research mode** and **screenshot to text**. Only the old gestures could open them. The focus timer, break reminder, Do Not Disturb, notes and text snippets stay.

# FrameShell v2.1.21

## New
- **Charging at a glance.** While the battery fills, a green level rises inside its icon. On the charger but holding, it is green with a small plug. The Battery page shows the same.
- **Your buddy charges the battery.** On a top or bottom bar it holds a small orb while the charger is in, and fires a soft beam into the battery while it fills. The beam passes behind everything in between, wherever you put the buddy.

## Changed
- The battery percentage now sits to the right of its icon.
- The file search helper and the bar were reworked to use less memory, and the bar may now be drawn by the graphics card.

## Removed
- **Rewrite** and its offline AI model. If you downloaded the model, you can delete the folder %APPDATA%\FrameShell\ai to free about 1.1 GB.
- **Three and four finger touchpad gestures.** Windows gets its own gestures back. Alt+Tab with FrameShell's switcher still works.
- **All sounds**, the typing sound included.
- **Weather and calendar links.** Meetings you add yourself and their reminders still work.
- Settings still lists some of these; those switches no longer do anything.

# FrameShell v2.1.20

## Changed
- **A two-minute video.** The website and the GitHub page now show FrameShell through a day at the desk. The app itself works the same as in v2.1.19.

# FrameShell v2.1.19

## Changed
- **The X is on the front app only.** Pointing at an app behind no longer opens an X beside its icon, so a click there only switches to it. Rest on the front app's icon to close it; a middle click still closes an app.
- **Browser tabs too:** only the current tab has an X. The small icons of the other tabs only switch; a middle click still closes one.

# FrameShell v2.1.18

## New
- **LocalSend closes itself:** once files have been shared, it is closed after 5 minutes without use, so it stops running in the background. It starts again from its bar button or when you drop files on it; until then your phone cannot send to this PC. Turn it off in Settings.
- **Aurelia Browser in the welcome guide.** The extras page suggests Aurelia, our open-source browser: zero bloat, zero tracking, and made to sit fluidly with FrameShell. **Get** opens its page.
- **Other programs can follow your colours.** FrameShell saves the colours on show to `%APPDATA%\FrameShell\colors.json`, and updates the file when they change with the wallpaper or the theme.

# FrameShell v2.1.17

## New

- **Your browser's tabs on the bar.** See the tabs of Helium, Edge or Chrome beside the browser's icon on your bar, in one capsule with that icon: the current tab shows its title and an X, the others are their site icons. Click a tab to open it and bring the browser forward; point at a small icon and an X opens beside it; middle click closes; + opens a new one. With many tabs they shrink, then scroll with the wheel. With two browsers open, the bar shows the tabs of the one you used last. Turn it on in Settings, Mouse and Touch, Mouse and corners; the buttons there help you add the small extension it needs. Titles and icons stay on your PC.
- **Close apps from the bar.** Point at a running app that is not in front and an X opens beside its icon; a click on the icon still switches to it. On the app in front, rest on its icon for half a second and the icon turns into an X. Only the X closes, and only the app's front window; a middle click still closes all of its windows. You can turn it off in Settings, Mouse and Touch, Mouse and corners.
- **A reminder to drink water and stand up.** After 20 minutes of steady use the screen dims and a card asks you to take a break, with Done and Snooze 5 minutes. Five minutes away, or a sleeping laptop, starts the count again, and it waits while a video or game is full screen. Change the minutes or turn it off in Settings, under Break reminder.
- **The buddy talks.** Click it and it types a little hello or a kind word into a speech bubble. With the offline AI model from the Rewrite tab, the lines are written on your PC; without it, built-in lines are used. A switch under Buddy in Settings turns it off.
- **Snowflakes, soap bubbles and fireflies.** Snow is now turning crystal flakes instead of white dots. Two new click effects: bubbles you can pop with the pointer, and fireflies that shy away from it.
- **The welcome guide offers the extras.** A new page adds LocalSend, fast file search, SpeedCraft (video speed and zoom for your browser) and your browser tabs on the bar, each only when you click it.
- **LocalSend installs itself.** If this PC does not have LocalSend, FrameShell installs it once with Windows' package installer (winget) and tells you. Windows may ask for permission. Turn it off in the LocalSend settings.
- **LiMaT favorite theme updated** with a thin frame, rounded corners, the neon mouse trail, the wallpaper button, browser tabs and the close X.

## Changed

- **Tidier settings.** Wording matches what the software does now and uses plain words; Positions names its columns once; empty Pinned apps and Hidden lists say how to fill them, with a button to add a program; theme pictures draw the bar larger so the looks are easier to tell apart.

## Fixed

- **Helium can be pinned to the bar.** Helium was taken for an installed web app, so its menu had no Pin item.

# FrameShell v2.1.16

## New

- **A frame round each snapped app.** Snap two, three or four apps side by side and each gets its own frame, with a slim gap in the bar's colour between them. A thin line in your accent colour shows the active one and glides to the next. The apps stay snapped, and the gaps close when you quit FrameShell or turn the frame off.

# FrameShell v2.1.15

## New

- **A frame round the active window.** A slim border in the bar's own colour or glass surrounds the window in front and glides to the next one. Where the window touches a solid bar or the frame it melts into it with curved joins. It steps aside while you drag a window. Settings, Bar, "Frame round the active window" turns it off.
- **The bar steps aside for full-screen video.** It fades out the moment a video or game takes the screen, and fades back in as you leave. It used to vanish and pop back up to half a second late.

# FrameShell v2.1.14

## Fixed

- **Menus in quick settings** open where quick settings is, with a way back. They used to appear off to one side.
- **Songs not listed.** The music player now lists every song in your folders as soon as it opens, without typing.

## New

- **Liquid pop-ups.** Quick settings, the calendar and every other pop-up of the bar run out of its edge as one shape, with curved joins and a soft swing. Open another and the same drop glides over to it. With floating islands or the Hyprland look they grow as a drop of their own.
- **LiMaT favorite.** A ready-made theme with the maker's full setup: look, buttons and their places, gestures, corners, window switcher and widget. "The look you had before" brings all of yours back.
- **Click the island** for what it shows: the timer's controls, the music window, the battery panel, or your Downloads folder.
- **The island.** A pill beside the clock fills while something is going on: charging, a download or copy, the song, a timer.
- **Drop files on the LocalSend button** and the shelf opens with them, ready to send.
- **Screen effects.** Click the buddy on the bar for snow, rain, leaves, petals, matrix, comets or lightning for 15 seconds. Right-click stops it.
- **Shuffle, favourites and volume** in the music window, and the mouse wheel over the music buttons changes the volume.
- **Hidden but still in quick settings.** A button with Combine on and Visible off stays off the bar and appears inside quick settings.
- **Dock like a Mac.** Set the icon size, the space between icons and the magnification, and icons jump when clicked.
- **Microphone slider** in quick settings.
- **Music visualizer on the bar.** Its own spot that you can move in Positions; colour it white, rainbow or from the wallpaper (the colour applies to every visualizer).
- **Mic and camera dot.** Orange while the microphone is in use, green for the camera; click it for the privacy settings.
- **Short notices.** "Charging", "20% left", "10% left" and "Headphones" appear beside the bar.
- **A buddy on the bar.** A little face whose eyes follow the mouse. It bobs to music, dozes when you are away, cheers for downloads and charging, and looks worried at low battery or a very busy processor. Four looks: orb, cat, robot or just two eyes. Turn it on in Settings, Buttons.
- **Combined button on every bar.** One capsule like Ubuntu's, at the top, bottom or side. Settings, Buttons, Positions has a switch for it and a Combine switch for each button. Click Wi-Fi, volume or battery inside it for quick settings.
- **Put every button where you like.** Settings, Buttons, Positions lists each button, the apps, search, workspace dots and clock. Move each to the left, middle or right, change the order with the arrows, or hide it. Themes change the look and keep your places.
- **Your music folders.** The folder button in the music player adds folders to search, several at once. Click one in the list to remove it.

## Changed

- **One way of moving.** The bar, pop-ups, search box, dock and wallpaper picker share the same three springs. With "Animation effects" off in Windows they change without moving.
- **The mouse wheel switches windows anywhere on the bar** where it has nothing else to do, not only over the app icons.
- **The visualizer hides while nothing is playing** and comes back with the sound.
- **Notes, Meetings and Rewrite window.** A new sheet design: one segmented switch for the tabs, your list on the left, the form in soft cards, and minus and plus for the reminder.
- **Smoother live buttons.** The ring gauge is thicker and coloured by the load, and glides to each new value. The icon-only look has a soft wash of colour that blends from green to amber to red.
- **Wallpaper change speed** is now Fast, Medium or Slow.
- **A simpler cursor trail.** Four styles (neon, rainbow, lightning, comet) and a short, medium or long length. The other styles and the colour and thickness options are gone.
- **A tidier settings menu.** The show/hide lists on Button options and Live buttons are gone (use Positions), fine-tuning sits under "More options", and the colour boxes appear only when colours do not follow the wallpaper.
- **Wallpaper colours stay on.** Picking a theme or a saved look no longer switches "Colours follow the wallpaper" off; only you can.
- **One battery look.** The macOS battery is now used with every icon style; the other battery styles are gone.
- **Play button.** Left click plays and pauses again. Middle-click opens the music player with search.
- **YouTube instead of the Internet Archive.** Type and press Enter to search YouTube in your browser. The player itself plays your own music.

## Removed

- **Google Keep for notes.** Notes are the simple notes on this PC.
- **Blurred live desktop** overview backdrop. The blurred wallpaper and flat colour stay.
- The activity bubbles and the busy-program watcher. The island takes their place.
- The visualizer behind the app icons, the frame edge glow and the visualizer looks. Rounded bars is the one look left.
- **The little traveller.** The figure that ran along the bar is removed.

# FrameShell v2.1.13

## New

- **Music player.** Click the play button on the bar to search your own music and the openly licensed recordings on the Internet Archive, and play them, in lossless FLAC where there is one. When the list ends, similar songs follow. Previous and next on the bar control it while it plays.

## Fixed

- **Music buttons missing from the bar.** Previous, play and next now always show. With a player that does not tell Windows what it is playing, they work like the keyboard's media keys.

## Removed

- **Dynamic Island.** The black pill at the top of the screen is gone. Meeting reminders arrive as ordinary notifications, and volume and brightness changes show the small on-screen bar again.
- **Genie.** The minimise animation is gone; windows minimise the Windows way.

# FrameShell v2.1.12

## New

- **Genie.** A minimised window pours into its icon on the dock or bar, and pours back out when you click the icon. On by default; choose slow, medium, fast or off in Settings → Bar and Dock → Dock.
- **LocalSend at hand.** If [LocalSend](https://localsend.org) is installed, FrameShell starts it hidden in the tray, and a send button on the bar brings it up. Both can be turned off in Settings → Buttons.
- **Dock.** Move your apps into a dock at the left or the bottom (Settings → Bar and Dock → Dock): a full-length strip that windows stop beside, or a floating plank that hides until you touch the edge. Icons magnify under the pointer and hop when an app starts. The bar becomes a top bar with the clock in the middle.
- **Dynamic Island.** A black pill at the top centre of the screen. It shows music with its cover, volume and brightness changes, timers, meeting reminders, battery and sound-device changes, and opens into player controls when you point at it. It stays hidden when nothing is happening and over full-screen apps. (Settings → Bar and Dock to turn it off.)
- **One search button.** It opens search with two more tabs, **Shelf** and **Downloads**, in the middle of the screen. Click a tab or press Tab; start typing to search. Alt+Space stays plain search.
- **Quick Look.** Select a file in File Explorer or on the desktop and press **Space** to see it: pictures, PDFs, text and code, video and audio, and whatever Office or another app can preview. The arrow keys move to the next file; Space or Esc closes. (Settings → Search to turn it off.)
- **Shelf.** Drag files onto the search button to hold them: drag them out again, open them, zip them, or send them to your phone with [LocalSend](https://localsend.org) (install it on the PC and the phone). Files your phone sends land in the shelf with a notice.
- **Downloads tab.** Your 20 newest downloads. Double-click to open, drag one out, or send it to your phone, zip it or put it on the shelf.

## Changed

- **Settings, redesigned.** Eight sections in a sidebar with coloured icons, related pages as tabs on top, a macOS-like look in blue, and every change applies at once: there is no Save button.
- **Simple notes or Google Keep.** The welcome guide (Get things done) has a switch: keep notes on this PC, or have the notes button open Google Keep in your browser.
- **Notes like Keep.** The Notes tab is now a list of notes with search, an editor, check boxes you click to tick, pinning, colours and reminders that pop up on the PC. Your old notepad becomes the first note, and `notes.txt` is left where it is.
- **The Big clock widget is now a date poster.** A tall day number with the month across it, the day name running up its side and the time underneath, in your wallpaper's colours. With the widget's music bars on, a sound wave appears above it only while something plays. If you used the Big clock, you get the poster.

## Removed

- The AI usage button and everything behind it.

# FrameShell v2.1.11

## New

- **Volume follows your fingers.** With volume on an up or down swipe (three or four fingers), it now changes smoothly as your fingers move, like the Windows gesture, and goes back when they move back. The touchpad sensitivity setting makes it faster or slower.
- **Volume on three fingers.** Volume up, volume down and mute were only for four-finger gestures; three fingers have them now too, with the Windows volume slider.
- **Virtual desktops on three and four fingers.** Any swipe or tap can go to the next or previous virtual desktop (settings → Touchpad).

# FrameShell v2.1.10

## Changed

- **A theme no longer changes the style of the desktop clock.** Big clock, Glass card or Music disc stays as you picked it, with the ready-made themes and with your own looks. The clock still takes its colours and font from the theme.
- **The Pastel theme has a frame all the way round.** The pale frame now runs along the bar's side too, all four corners match, and the purple islands float inside it with a small gap. For your own look: settings → Bar and frame → *Islands float inside a full frame*. Every other look stays as it was.
- **The little traveller fades at the clock.** It becomes nearly invisible while it passes behind the time, then comes back.
- **Restart from the settings menu.** The menu at the top left of the settings window now has *Restart FrameShell*.
- **The active app's name morphs.** When you switch apps, the old name reshapes into the new one. Pick **Slow**, **Medium** or **Fast** (settings → Icons and bubbles); it starts at Medium.
- **Resting fingers wait 2 seconds.** In the three-finger window switcher, holding your fingers still now picks the window after 2 seconds, not half a second. Lifting still picks at once.
- **Colours from the wallpaper are now the default.** A new install takes its background, accent and text colours from your picture. Choices you saved, and the ready-made themes, keep their own colours.

## Removed

- **The neon glow on the active app name**, and the millisecond slider for its slide.
- **"Alt+Tab opens the overview" is gone.** Alt+Tab always uses the window switcher now. The recent browser tabs that came with it, and the background check that read them, are gone too. The overview still opens from a hot corner or a gesture.

# FrameShell v2.1.9

## New

- **The welcome guide has six pages, sorted into looks and productivity.** *Make it yours* holds the desktop clock, colours from the wallpaper, matching icons and font, activity bubbles, the little traveller and the cursor trail. *Get things done* holds Spotlight, touchpad gestures, Alt+Tab, live buttons, meetings and sorting your downloads. The picture beside the switches shows what each one does.
- **A new website**, in black and purple, with every feature in two chapters: Make it yours, and Get things done. Try the eight themes on the page, and see the window switcher and the bubbles move.

## Changed

- *Hide taskbar* and *Open at sign-in* are now on the page where you place the bar. The update check left the guide; it is in settings → General, and stays as you set it.
- A switch in the guide that you turn off and on again gets your earlier choice back, such as your own font or traveller.

## Fixed

- **A program that stopped answering could freeze the bar.** Clicking its icon, its tray entry or its Spotlight result, or minimising it from the menu, made the bar wait for it. The bar no longer waits.
- The guide shows the right state for a setting you never touched.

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

# FrameShell v1.23.2

## New

- **Sound themes.** Soft, Glass or Retro sounds for the switcher (a tick as each card passes), the overview opening and closing, and the focus timer, with a volume setting. An optional typewriter mode clicks with every key. The sounds are made in code and played on their own thread. They are off by default and use nothing at rest.
- **Text snippets.** Type a key such as ;sig anywhere and it becomes your saved text, line breaks included. The list is snippets.txt (Settings > Quick tools > Edit snippets), and changes count as soon as the file is saved.
- **Quick notes from Spotlight.** Type `note` followed by any text, then press Enter, and it is added to your quick notes, even while the notes window is open.

## Smoother

- **The little traveller glides.** It moves once per screen refresh (60 steps a second, evenly spaced) with a precise clock, instead of 25 uneven steps a second, so it no longer stutters. Each step repaints and sends only a small box around it, not the whole bar, so the bar uses about a quarter less CPU while it is on.
- **Traveller speed is now Slow, Medium or Fast** instead of a pixels-per-second slider. Medium is the default.

# FrameShell v1.23.1

## Faster

- **Smoother Activities overview.** Each frame now paints in about 2.5 ms instead of 8.5 ms, and the frames around each window stay in step with its live preview. Opening and picking a window no longer drop frames.
- **Less CPU and battery when idle.** The cursor trail checks the pointer 25 times a second while it rests, not 125, and reuses its drawing surface. The visualiser listens 10 times a second after 2 s of silence, not 80. The app list no longer looks up every window's program twice a second.
- **macOS-style hand-off when you pick a window.** In the Activities overview and the window switcher, the picked window now lands in a fixed 280 ms ease-out (it was a spring whose last pixels crept on for about 0.45 s). Every frame starts right after the screen refreshes, so frames stay even. In the overview the other windows glide back to their real places behind it, like Mission Control, and the overlay fades out as the window lands, so the desktop no longer pops in at the end. The switcher restores minimized windows to their real place without Windows' own zoom.
- **Minimized windows in the Activities overview.** Picking one no longer shrinks it into a box in the middle, pauses and then pops it open. The tile now grows straight to where the window comes back (its normal or maximized size), and the window is restored without Windows' own zoom, so the glide is the only animation. When the overview opens, minimized windows fade up from that same spot.
- **No bump in the apps island.** When the active app's name goes away (the overview opening, the desktop in front), the island used to snap narrower in one frame while the icons were still sliding, so icons stuck out past its edges. The name's space now closes smoothly with the island, and the icons follow the island's edges exactly.
- **Frame thickness 0 now means no frame.** It used to be raised to 1 px, so a hairline frame and its rounded corners stayed on screen and 1 px was reserved on every edge. At 0 the frame strips are gone and windows reach the screen edges.
- The battery icon uses the same colour as the other quick-settings icons, and turns green only while charging.

# FrameShell v1.23.0

## Added

- **Six more battery icon styles.** Settings, Buttons, *Battery icon style*: the iOS rounded body (as before), an outline with the percent beside it, a ring gauge, a vertical cell, a slim pill, a row of five dots, or the percent alone with a status dot. *Random* picks one each time the bar restarts. Charging shows a small bolt on the outline and vertical styles, and the icon colours follow your icon colour setting as before.

# FrameShell v1.22.1

## Fixed

- **The bar could crash for no visible reason** while music or video was playing. When a media session was closing, Windows could hand back an empty object for its title, state or timeline, and the bar read it. Each is now checked first.

# FrameShell v1.22.0

## Added

- **A search button at the start of the apps.** A magnifier, or a wide *Search* box on a horizontal bar, that opens Spotlight search. Settings, Layout and clock, *Search button before the apps*: Off, Search icon (the default) or Search box. On a side bar the box shows as the icon.

# FrameShell v1.21.0

## Added

- **Five more cursor trails:** snow, blossom petals, matrix rain, music notes and retro pixels.
- **Clock:** two new settings, *Show AM or PM* (12-hour clock) and *Show seconds*, on the Layout and clock page. The one-line clock on a thin bar no longer wraps onto a second line: it is as wide as its text.
- **Five more little travellers:** a turtle, a helicopter, a bee, a hot-air balloon and a ghost.
- **Random.** Both the trail style and the traveller have a *Random* choice that picks a new one every time the bar restarts. A new **Surprise me** button (Settings, Glass and trail) picks a random trail and traveller right now, switches the trail on and applies it.
# FrameShell v1.20.0

## Changed

- **The settings window is redesigned in the style of macOS System Settings.** Settings now sit in rounded blocks with hairlines between the rows instead of a stack of separate cards. Every page has a small coloured icon in the page list, the selected page is a blue pill, switches are green, and the small headings are in sentence case.
# FrameShell v1.19.0

## Added

- **Four more cursor trails.** *Fire and smoke* (embers that cool into grey smoke), *Lightning* (a crackling bolt), *Comet* (a bright head, a tapering tail and stars) and *Hearts and confetti* (drifting down). Settings -> Glass and trail -> *Trail style*.
- **Four more bar travellers.** A **dinosaur** that trots, a **jet** with a contrail, a **sailboat** that rocks on the waves and a **skateboarder** who ollies and kickflips.

## Changed

- **The F1 car is redrawn** in the look of a modern Red Bull car (navy and blue body, red and yellow accents, halo, big rear wing, red-ringed tyres), without any logo. It no longer looks generic on builds that have no picture files.
- **The bike is redrawn** as a sportbike with a tucked rider in white leathers.
- **Wheels turn and leave smoke.** The car and the bike trail exhaust smoke while they move and throw a cloud of tyre smoke each time they pull away.
- The neon trail now ends in a round glowing head.
# FrameShell v1.18.1

## Fixed

- **Cursor trails are smooth.** The line, rainbow and neon trails showed a string of small dots along the path, because every tiny segment was drawn with round ends that blended twice where they met. They are now drawn as a few long strokes, so the trail is one clean line.

# FrameShell v1.18.0

## Added

- **Four new cursor trail styles.** *Sparkle dust* (twinkling stars that sink slowly), *Bubbles* (thin rings with a glint that rise and wobble), *Rainbow ribbon* (a ribbon whose colours roll along it) and *Neon glow* (a bright line with a soft halo and a white core; it uses the trail colour). Settings -> Glass and trail -> *Trail style*.
- **Four new bar travellers.** A **cat** that walks with swinging legs and a swaying tail, a **UFO** that bobs and sometimes beams down, a **train** with a smoking chimney and turning wheels, and a **rocket** flying with a flickering flame. They are drawn by the program, so they need no picture files.
# FrameShell v1.17.0

## Added

- **Rocket flame mouse trail.** A new *Trail style* for the cursor trail: a glowing rocket exhaust that follows the pointer, white-hot at the pointer, orange, then red, and fading into grey smoke at the tail, flickering as it goes. Settings -> Glass and trail -> *Trail style* -> *Rocket flame*. The trail length and thickness settings apply; the colour settings do not, because the flame has its own colours.
# FrameShell v1.16.0

## Added

- **Basketball traveller.** A new choice for the little traveller on the bar: a basketball that bounces along the bar, flattening a little as it lands and spinning as it goes.
- **Your own pictures for the traveller.** Put PNG files named `f1.png`, `bike.png`, `astronaut.png` and `basketball.png` in a folder called `traveller` next to `frameshell.exe` (transparent background, facing right, about 70 to 250 pixels wide) and the traveller uses them instead of the drawn figures. A missing file falls back to the drawn figure. No pictures are shipped in the download.
# FrameShell v1.15.0

## Added

- **A little traveller on the bar.** An optional small figure that drives or floats from one end of the bar to the other and back, behind the icons: an **F1 car**, a **bike**, an **astronaut** or a **comet**. It works on every side of the screen and turns to follow the bar. Settings -> Glass and trail -> *Traveller on the bar*: pick the figure and its speed. It is off by default and costs nothing while off.
# FrameShell v1.14.0

## Added

- **Date and time pickers in the Meetings tab.** Next to the date and time fields there is now a calendar button and a clock button. The calendar is a month view (previous and next month, a Today shortcut, mouse wheel to change month); the clock is a list of times every 15 minutes, in 24 hour or AM/PM to match your bar clock. Typing a date or time still works.
- **Frame thickness can be 0.** The thin frame round the screen can now be switched off completely by setting *Frame thickness* to 0 (Bar and frame page). The bar itself stays.

## Fixed

- **Drop-down lists in the settings window.** A list opened near the bottom of the screen ran off the screen, so the lower entries could not be reached or clicked. It now opens upward when there is more room above, and shrinks to fit (with scrolling by mouse wheel) when the screen is short.
# FrameShell v1.13.0

## Added

- **Add to Google Calendar.** On the Meetings tab, select a meeting and press **Google Calendar**: Google's new-event page opens in your browser with the title, time and meeting link filled in, and you press Save there. It makes a half-hour event; change the length in Google. Nothing is sent from FrameShell and no sign-in is stored.
- **Join links from your calendar.** Meetings that come from your calendar links now get a **Join** link when the event has one: the Google Meet link of a Google event, the Teams link of an Outlook event, or a Zoom, Meet, Teams or Webex address in the location or description. The reminder toast opens it when you click it.
# FrameShell v1.12.0

## Changed

- **Quick notes and Meetings are now one window.** It has two tabs, **Notes** and **Meetings**. The notes are the same `notes.txt` as before and save as you type; the Meetings tab is the editor for meeting titles, links, times and reminders. The *Add or edit meetings...* row in the Meetings flyout opens it on the Meetings tab.
- **Touchpad gestures and hot corners.** The existing *Quick notes* action opens the window on the Notes tab, and a new *Meetings* action opens it on the Meetings tab. Using the same action again closes the window. Meeting mode and Research mode still add their dated heading to the notes.
# FrameShell v1.11.0

## Added

- **Choose where the Meetings button sits.** New setting *Where the button sits on the bar*: beside the clock (the default, as before), or alone at the start, the centre or the end of the bar, like the apps, quick settings and clock.
- **A Meetings settings page** (Tools). Everything about the button is in one place: show or hide it, where it sits, the reminder switch and lead time, and your calendar links. These used to be spread over the Buttons, Layout and clock, and Focus and calendar pages. The last one is now called **Focus and modes** and keeps the focus timer, Do Not Disturb, Meeting mode and Research mode.

## Changed

- **The Meetings flyout matches the other flyouts.** Meetings are grouped under Today, Tomorrow or the weekday, the header says when the next one starts, and the footer rows are *Add or edit meetings...* and *Meeting settings...* (which opens the new page).
- **The meetings editor has the look of the notes and clipboard windows:** rounded, in the bar's colours, with dark fields and flat buttons. The date is typed as year-month-day and the time as 15:30 or 3:30 PM; Enter saves and Esc closes.
# FrameShell v1.10.0

## Added

- **Meetings button next to the clock.** A small video-camera icon sits beside the clock and lights up when a meeting is within the hour. Click it to see the next meetings (manual ones and those from your calendar links) and join with one click, or choose **Add or edit meetings...** to enter a title, a meeting link (Zoom, Meet, Teams), a date and time, and how many minutes before to be reminded. Turn the button off with *Meetings button* under Buttons.
- **Reminder 5 minutes ahead, adjustable.** The default lead time is now 5 minutes. Each meeting you add has its own value; meetings from calendar links use *Minutes before a calendar meeting to notify* (Focus and calendar). The reminder toast says "click to join" and opens the link when the meeting has one.

## Fixed

- **Reminder and AI-usage notifications did not appear in 1.9.0.** The notification app id was written with a broken path, so Windows dropped the toast. Reminders and the AI-usage warning now show again. They appear under the name "Windows PowerShell", because that is the app id FrameShell notifies through.
# FrameShell v1.9.0

## Added

- **Meeting reminders.** Add your calendar link (a private ICS / iCal address from Google Calendar or Outlook) under settings → Focus and calendar → *Calendar links*, and FrameShell shows a Windows notification before each meeting starts: *Meeting in 10 min: Team sync (10:30)*. Turn it on or off with *Notify before a meeting* (on by default) and pick how early with *Minutes before the meeting to notify* (10 by default). The links are read in the background at most every 10 minutes, so an event you just added can take that long to show up. All-day events never notify. Titles are cleaned before they are shown, so a calendar entry cannot run anything.

# FrameShell v1.8.0

## Added

- **First-run setup wizard.** The first time FrameShell starts with no saved settings, a short wizard opens: which edge the bar sits on and its style, a colour theme and a glass effect, and a few switches (start with Windows, hide the Windows taskbar, desktop widget, Alt+Space Spotlight, touchpad gestures, update check). The real bar changes behind the window as you pick. **Skip setup**, Esc or closing the window puts everything back as it was. It opens once; an install that already has a `sidebar.ini` is never interrupted. Run it again any time from the tray menu (**Setup wizard...**).

# FrameShell v1.7.0

## Added

- **Desktop widget** (settings → Desktop widget, off by default): a clock with the day and date drawn on the desktop behind your windows, centred on the screen the first time. Three styles: **Big clock**, **Glass card** and the round **Music disc**. Its colours come from the wallpaper (a gradient in light or dark to suit it, your accent colour, or plain), with an outline that contrasts with the text. Optional seconds and weather, and your own **font** from a dropdown. Right-click it to move it (the spot is remembered) or to centre it again. It stays visible when you use Show desktop or the three-finger swipe down.
- **Music disc**: a ring of bars that dance to the sound around a glass disc with the clock, date, weather, the song and artist (switch to hide them), a progress arc round the rim that follows the song, and previous, play/pause and next buttons that work with Spotify, browsers and any app that reports to Windows (the media key is used when none does).
- **Pinned apps button** (a small folder icon in every widget style, switch in the same page): opens one menu with your pinned apps and your pinned files and folders.
- **Music visualizer**: reacts to whatever your PC plays. Show it in the widget, faintly behind the app icons on the bar, and as a thin line along the frame edge that glows with the bass. Five looks (rounded bars, mirrored bars, waveform, filled wave, dots) and a sensitivity setting. Each part has its own switch and everything is off by default.

# FrameShell v1.6.6

## Changed

- **Floating islands hang from the screen edge.** Each island (clock, apps, quick settings) is flush with the edge the bar sits on and flares out into it with a smooth curve, with rounded far corners. The first and last islands run into the frame with no gap, at any frame thickness, on all four sides.
- **Islands are filled with the accent colour.** Text and icons on them switch to dark or white, whichever reads best on your accent.

## Added

- **"Fill the floating islands with the accent colour"** (settings → Bar and frame): on by default; turn it off for the glass look.

# FrameShell v1.6.5

## Added

- **Download sorting knows Microsoft apps and WhatsApp** (settings → Search and files → *Organise downloads*, off by default): a file that came from Teams, Outlook, SharePoint, OneDrive, Office or WhatsApp is filed under the app's name instead of a web address, for example `Downloads\2026-12-08\Teams`. Files named "WhatsApp Image / Video / Audio ..." go in a `WhatsApp` folder. As before, only files that appear after FrameShell starts are moved, and a file with no known source is left alone.

# FrameShell v1.6.4

## Changed

- **The Activities overlay and the window switcher have a new look**, in your theme colours: a veil in the background colour over the wallpaper so cards and text read on any picture, a plate behind each window preview, an accent ring with a soft halo on the selected one, and its name on a rounded label. The Activities search box matches, and turns accent-coloured while you type. All seven switcher styles (Card carousel, Coverflow, Icon strip, Stacked deck, Flip 3D, Fan, Filmstrip) share it.
- **Text is brighter**: on a dark background it goes nearly white, on a light one nearly black, in the clock, flyouts, Spotlight and both overlays. Dimmed labels are brighter too.

## Added

- **"Bright or dark text to suit the background"** (settings → Theme and colours): on by default; turn it off to use your exact text colour.

# FrameShell v1.6.3

## Added

- **Floating islands** (settings → Bar and frame → *Look of the bar*): instead of one solid bar, the apps, the quick-settings buttons and the clock each get their own glass capsule, with the wallpaper showing between them. Groups in the same region share a capsule. The bar opacity and glass settings apply to each capsule.
- **Search in the settings window**: type in the box at the top right, or press Ctrl+F, to find any setting by name across every page. Results are grouped under their page names.
- **Flyouts and Spotlight**: section labels are in capitals and switch rows sit on a card, as in the settings window; the selected Spotlight row says what Enter does (Open, Switch or Copy).

## Changed

- **The settings pages are reorganised** into five groups: Look (Theme and colours, Bar and frame, Icons and glow, Glass and trail, Wallpaper), Bar (Layout and clock, Buttons, Live buttons, Pinned apps), Controls (Touchpad, Window switcher, Mouse and corners), Tools (Search and files, Focus and calendar, Hidden from search) and System (General). The window switcher options moved off the Touchpad page, and the mouse wheel and hot corners share a page.
- **The active app's capsule and the clock text are bright**: a vivid version of your accent colour, instead of the icon's own colour and the plain text colour.

## Removed

- **"Tile behind each icon"** is gone from the settings.
# FrameShell v1.6.2

## Added

- **Choose where the apps and the quick-settings buttons sit** (settings → Bar → *Apps position* and *Quick-settings buttons position*): start, centre or end of the bar, the same choice the clock already had. Defaults are unchanged (apps at the start, quick settings at the end). The three blocks are kept clear of each other, and the apps list shortens to fit the space that is left.

# FrameShell v1.6.1

## Changed

- **A maintenance release with no change in behaviour.** The version number and the README are updated, and a stray experimental folder that was never part of FrameShell was removed from the project folder.

# FrameShell v1.6.0

## Added

- **Alt+Tab opens the FrameShell window switcher** (Settings → Touchpad → Window switcher → "Use this switcher for Alt+Tab", off by default). Hold Alt, tap Tab (Shift+Tab goes back), let go to pick, Esc to cancel.
- **Three new switcher styles: Flip 3D, Fan and Filmstrip**, joining Card carousel, Coverflow, Icon strip and Stacked deck.
- **Alt+Tab can have its own style.** Turn off "Alt+Tab uses the same style as the gestures" to choose a separate one; while the two are the same, that row is greyed out.
- **The picked card morphs into its real window**: after a three-finger swipe or Alt+Tab, the chosen card flies into the window's exact place while the other cards and the backdrop fade, instead of a crossfade.

## Changed

- **A new settings colour scheme**: neutral graphite with one blue accent, brighter text and a softer red for Uninstall.
- **README refreshed**: touchpad gestures, the window switcher, Alt+Tab, Activities and the quick tools are documented, and the settings screenshots show the new look.

## Fixed

- **A small step at the end of a switch**: the switcher now waits until the card has fully landed on the window (and the window is in front) before it disappears.
- **Clipboard history now starts at launch**; it used to begin only after a settings reload.

# FrameShell v1.5.4

## Fixed

- **A small bump when picking a window in Activities.** The window tile flew back to the window's full rectangle, which includes its invisible resize border (about 9 px a side), so it landed slightly off and the picture jumped when the overview closed. It now uses the window's visible bounds, both when the overview opens and when it closes.
- **The Activities overview closes about a quarter of a second sooner**: it no longer waits for the last, invisible part of the backdrop fade.

# FrameShell v1.5.3

## Added

- **Exit button in settings**, beside Uninstall: it quits the FrameShell bar and closes the settings window.
- **A proper app icon** (a magnifier on a blue tile): on `frameshell.exe` and `settings.exe`, in the tray, the taskbar and the settings window.

## Changed

- **Settings window polish**: an icon header with the app name, a tidier button row (Close, Exit, Uninstall) and footer, and the window now opens centred on the screen.
- **The AI gestures were removed** (Ask AI and Smart write), along with their settings. Research mode now opens a page of your choice (Google by default) with the notepad.

# FrameShell v1.5.2

## Added

- **Refresh button beside the AI model** (Focus and calendar settings, Quick tools): press the small refresh button to list the models your API key can use on the chosen service (Gemini, Claude or OpenAI) and pick one.

## Changed

- **Quick notes, Clipboard history and the AI answer pop-up now look like the bar's own flyouts**: the same rounded card, edge, colours, soft highlight and fonts.

# FrameShell v1.5.1

## Added

- **Smart write** (any three or four finger gesture, Touchpad page): select text in any app, do the gesture, and it is rewritten in place. Choose **Fix spelling and grammar**, **Professional tone**, **Friendly tone** or **Shorter**. Ctrl+Z in the app undoes it.
- **Meeting mode** (opens your calendar and the notepad with a dated heading) and **Research mode** (opens an AI page in the browser and the notepad). The calendar page and the AI page can be set in the Focus and calendar settings.
- **Choose the AI service** for Ask AI and Smart write: Google Gemini (default), Anthropic Claude or OpenAI, with your own API key and an optional model.

# FrameShell v1.5

## Added

- **Five new touchpad actions** for any three or four finger gesture (Touchpad page): **Focus mode** (starts the focus timer and silences notifications; the next gesture ends it), **Quick notes** (a floating notepad that autosaves), **Clipboard history** (searchable list of what you copied, Enter pastes; kept in memory only, switch on in Focus and calendar settings), **Screenshot and read its text** (Win+Shift+S, then the text of the snip is shown and copied) and **Ask AI about the selected text** (uses your own Anthropic API key from settings; the answer opens in a pop-up).
- Meeting mode and Research mode are not included yet.

# FrameShell v1.4.4

## Added

- **Copilot key as Right Ctrl** (General page, off by default). The Copilot key on newer keyboards becomes Right Ctrl: hold it for shortcuts such as Copilot+C and Copilot+V. It works while FrameShell is running.

# FrameShell v1.4.3

## Added

- **Two new touchpad actions** for any three or four finger gesture (Touchpad page): **Middle mouse button click** (a three-finger tap then behaves like pressing the scroll wheel: open a link in a new tab, close a tab) and **Play or pause media** (for example a four-finger tap).

# FrameShell v1.4.2

## Changed

- **AI usage matches claude.ai.** Type the session percent, the weekly percent and the weekly reset time you see on claude.ai (Live buttons, AI usage) and FrameShell scales its allowance to match. The button shows the higher of session and week.
- **Easier AI usage flyout.** Left-click shows two bars, Current session and This week, each with "0sed", " 0.000000e+00ft" and when it resets, with Claude Code tokens and estimated cost below. Right-click adds the last 30 days and the busiest models.

## Notes

- Only Claude Code use on this PC is counted, so chats on claude.ai can make the figures drift; type the new percentages again to re-match.

# FrameShell v1.4.1

## Fixed

- **A button hidden from its right-click menu stayed hidden** after turning it back on in settings. Save and apply now clears the right-click choices (Hide this button, units, refresh), so the settings window decides.

# FrameShell v1.4

## Added

- **AI usage button** (Live buttons page). Shows how much you are using Claude Code, Codex and Antigravity, read from their log files on this PC: nothing is uploaded and no key is needed. The button can show the percent of an estimated 5-hour allowance, tokens today or estimated cost today, and turns amber and red at levels you choose. Left-click for the 5-hour window, when it resets, and today, 7-day and 30-day totals; right-click for the busiest models and tools. An optional notification appears once per 5-hour block above 90 percent.
- Settings for it: what the button shows, your Claude plan (Pro, Max 5x, Max 20x or your own allowance), the amber and red levels and the notification.

## Notes

- Allowances and costs are estimates: Anthropic does not publish token allowances, and prices come from a rough table by model family. Cursor and the Gemini CLI keep no token counts on disk, so they are not read.

# FrameShell v1.3.4

## Fixed

- **The bar and frame stayed on top of full-screen videos** in Electron and other Chromium-based browsers. FrameShell now also hides when the front window is exactly as big as its monitor, instead of relying only on the "busy" state Windows reports.

# FrameShell v1.3.3

## Changed

- **Spotlight results redesigned.** The name sits on the first line and the path under it, shortened in the middle when it is long, so nothing overlaps. Up to 10 results, 7 visible, scroll with the arrow keys or the wheel.
- **File rows show size and date.** Ctrl+Enter shows the file in Explorer.
- **Hide Windows system folders from file search** (on by default, Search and files page): results inside Windows, WindowsApps, WinSxS, ProgramData and the Recycle Bin are dropped.

# FrameShell v1.3.2

## Fixed

- **Wi-Fi networks missing** on Windows 11 24H2: when Windows hides network names because Location access is off, the Wi-Fi panel now says so and links to the Location setting.
- **Minimized windows** did not come back with the mouse wheel or the three-finger switcher. The wheel no longer skips minimized windows by default, and admin windows (such as Task Manager) are brought back with the same call Alt+Tab uses.
- **Generic icons** for Task Manager and for Store apps such as WhatsApp. Elevated System32 programs are now found by name, and a Store app without an app id gets its icon from the Apps folder.

# FrameShell v1.3.1

## Fixed

- **"fsindex.exe was not found"** when setting up the file index after updating from an older version. The settings window now downloads the helper by itself.

## Changed

- **File search is built in only.** The Everything integration, its install button and the built-in-index switch are removed; Spotlight lists files from FrameShell's own index (set up the helper once in Search and files).

# FrameShell v1.3

## Added

- **Hidden from search** page (Tools). Pick files and folders, or drag them onto the window, and they never show up in Spotlight file search. A full path hides that item and everything inside it; a plain name such as node_modules hides it everywhere. Delete a line to show it again.

# FrameShell v1.2.19

## Added

- **Built-in file index for Spotlight** (Search and files page). Type a name in Spotlight and find files anywhere on your NTFS drives, without any other app. A small helper, `fsindex.exe`, runs as administrator (one Windows prompt when you click "Set up the index helper") and keeps a live index: about 60 MB, 18 to 50 ms searches, new, renamed and deleted files show up within seconds. Off by default; FrameShell itself stays non-admin. Everything still works as a fallback.
- **Install Everything** button (Search and files page): installs the voidtools Everything app with winget. FrameShell also starts an installed Everything when Spotlight finds it closed.

## Changed

- **Settings menu reorganised** into Look, Bar, Controls, Tools and System. The bar details moved to the Bar page, button order to Buttons, download folders to Search and files, and the tray, focus timer, Do Not Disturb and calendar to a new Focus and calendar page.

## Notes

- The index is not saved between logons (a rescan takes about 3 seconds), and drives plugged in later are indexed after the next logon.
- An update cannot replace `fsindex.exe` while the helper runs; log off and on once after updating to use the new helper.

# FrameShell v1.2.18

## Fixed

- **Wi-Fi icon and panel after switching Wi-Fi off and on.** FrameShell now opens a fresh connection to the Windows Wi-Fi service on every read, and if that reports nothing useful it falls back to the network adapter list, so a connected Wi-Fi adapter shows as connected (the panel says "Connected" when the network name cannot be read).

## Added

- **Download folder layout** (General page, DOWNLOADS): choose Date, then website, or Website, then date.

# FrameShell v1.2.17

## Fixed

- **Wi-Fi icon and panel with several adapters.** A PC can list more than one Wi-Fi interface (a second card, a dongle, the Wi-Fi Direct virtual adapter). FrameShell only read the first, so it could show "Not connected" while online. It now reads all of them and uses the connected one; the Wi-Fi switch applies to every adapter.

## Added

- **Download folders** (General page, DOWNLOADS): new downloads from Chrome, Edge, Brave and Firefox move into `Downloads\Date\Site` folders, named from the page you downloaded from. Off by default; only files that appear after FrameShell starts are moved, and files without source info are left alone.

# FrameShell v1.2.16

## Added

- **Update progress window.** After you agree to an update, a small window shows the steps (downloading, unpacking, installing, restarting) with a progress bar.
- **Gradient line trail.** The line cursor trail fades from the accent colour at the pointer to the text colour at its tail (Glass page, CURSOR TRAIL; untick to keep one colour).

# FrameShell v1.2.15

## Added

- **Cursor trail styles** (Glass page, CURSOR TRAIL): choose the existing fading line, or ghost cursors, faded copies of the pointer that shrink and fade along the path. Trail length, thickness (ghost size) and colour apply to both.

# FrameShell v1.2.14

## Fixed

- **Pinned Store apps start when closed.** Apps such as WhatsApp (and any other Microsoft Store app) did nothing when clicked while not running, because Windows blocks starting them by exe path. They are now started through their package ID, which also survives app updates.

## Notes

- Run as administrator still uses the old way for these apps (Store apps do not support it).

# FrameShell v1.2.13

## Fixed

- **Updates now replace every file.** The old updater waited 2 seconds and hid copy errors, so an open settings window (or a slow exit) left the old `frameshell.exe` or `settings.exe` in place. It now closes settings, retries the copies for about 15 seconds, force-closes FrameShell if needed, and says so if it still cannot replace them. Download falls back to curl.exe and unpacking to tar.exe.

## Added

- **Clock position** (Bar page, CLOCK): end, start or centre of the bar.
- **The cursor trail follows the accent colour** (including colours picked from the wallpaper); untick the option to use its own colour.

## Notes

- Installs of v1.2.12 or older still have the old updater: copy the new exes in by hand once, then updates work.
- x64 and x86 builds are tested under emulation only.

# FrameShell v1.2.12

## Added

- **Cursor trail** (off by default): a line that fades and thins behind the pointer. Settings, Glass page, CURSOR TRAIL: on/off, length (ms), thickness (px) and colour (empty = accent). Inspired by the Simple Cursor Trail Windhawk mod.

## Notes

- A very fast diagonal flick across a large screen makes the trail window large; not measured for stutter.
- It can sit under fullscreen games and the Start menu.
- x64 and x86 builds are tested under emulation only.

# FrameShell v1.2.11

## Changed

- **Brightness gestures move 5 points a swipe** (they moved 10). A panel whose brightness levels are further apart than 5 moves one level instead.
- **A brightness popup** (icon, level bar and number, bottom centre) shows after each brightness gesture. Windows has no call that raises its own brightness popup, so this is FrameShell's own.

## Notes

- The volume gestures are unchanged: Windows shows its own popup for those.
- x64 and x86 builds are tested under emulation only.

---

# FrameShell v1.2.10

## Removed

- **Snap zones** (Shift + drag) and the Ctrl+Alt+Left/Right hotkeys, together with the **Snap to zone** gesture actions. The page list is shorter as a result.
- The short-lived **GlazeWM tiling link**. This software could not handle tiling properly, so tiling is left to dedicated tiling managers such as GlazeWM or komorebi.

## Notes

- Touchpad gestures and the window switcher are unchanged. Gesture actions saved as a snap zone action do nothing; pick another action on the **Touchpad** page.
- x64 and x86 builds are tested under emulation only.

---

# FrameShell v1.2.9

## New

- **Window switcher** for the touchpad. Choose **Window switcher** for a three-finger swipe left/right (or any other gesture) on the **Touchpad** page. With three fingers the cards follow your fingers and lifting picks the window in the middle; a tap or four-finger swipe moves one card and picks it after a short pause.
- Four looks: **card carousel**, **coverflow**, **icon strip** and **stacked deck**, with a springy slide, scale and fade over a blurred wallpaper.
- Settings: style, animation speed (slow, normal, fast), live previews on or off (icons only), and which windows to switch between (every window, one per app, or this virtual desktop only).

## Changed

- The Touchpad page has a new **Window switcher** section. New installs default the three-finger left/right swipes to it; your saved gesture choices are kept.
- The settings window has a grouped page list (Look, Bar, Controls, System) with more spacing, and long pages scroll.

## Notes

- Live finger tracking could not be tested with real swipes on the build machine. x64 and x86 builds are tested under emulation only.

---

# FrameShell v1.2.8

## New

- **Touchpad gestures** (new **Touchpad** settings page, off by default). Three and four finger swipes and taps on a Precision Touchpad run any hot-corner style action, plus snap left/right, Alt+Tab, volume and brightness. Windows' own gestures for the same finger counts are switched off while yours are on and put back afterwards.

## Fixed

- **Scrolling over the bar's app icons now switches windows when Excel (or another Office program) is in front.** FrameShell used to tap the Alt key to get focus, which Office reads as a ribbon key-tip press and swallowed the switch. It now only uses Alt as a last resort.
- **The bar no longer stays hidden after Explorer restarts.** Windows could keep reporting a full-screen app for a plain maximised window; the bar now hides only when the front window really covers the whole screen without a title bar.

## Notes

- A screen recording that captures only one window (Xbox Game Bar) never shows the bar. Use a full-screen recorder (Snipping Tool video, OBS Display Capture, ShareX).
- The Excel fix could not be tested with Excel on the ARM64 test PC. x64 and x86 builds are tested under emulation only.

---

# FrameShell v1.2.7

## New

- **Snap zones.** Hold **Shift** while dragging a window by its title bar: the zones of your layout appear over the usable screen area and the window lands in the one under the pointer when you let go. Release Shift first to cancel.
- **Ctrl+Alt+Left / Right** moves the focused window to the previous or next zone.
- New **Snap zones** settings page: on/off, six layouts (two halves, three columns, wide centre with two sides, big window plus side column, four quarters, big window plus two stacked) and the gap between zones.
- Windows line up exactly with the zone edges (their invisible resize borders are accounted for). It only watches for a window being dragged, so no global hook runs.

## Notes

- Primary monitor only. With auto-hide on, the bar reserves no space, so zones cover the whole screen.
- Not included yet: spanning several zones, a custom zone editor, restoring a window's old size when dragged out.
- x64 and x86 builds are tested under emulation only.

---

# FrameShell v1.2.6

## Fixed

- **Wallpaper transition glitch on some x64 PCs:** the old picture stayed frozen, the bar changed colour, and the new wallpaper then snapped in with no animation. The transition overlay now draws through a software bitmap, the same way the bar does, instead of a GPU window target that some graphics drivers show as nothing.

## Notes

- This fix is based on a screen recording; the glitch could not be reproduced on the ARM64 test PC. If the transition still snaps on your PC, please report it.
- x64 and x86 builds are tested under emulation only.

---

# FrameShell v1.2.5

## New

- **Four new bar buttons** (off by default; turn them on in the new **Live buttons** settings page). Each one opens a quick flyout on left-click and a details flyout on right-click:
  - **CPU and memory:** live "CPU/RAM" numbers, a one-minute graph, the busiest programs by CPU and memory, uptime, links to Task Manager and Resource Monitor.
  - **Network speed:** live download speed, an up/down graph, adapter name, IP address and data moved since start.
  - **Weather:** Open-Meteo, no account or key. The place is found from your IP address (ipwho.is) unless you type a city. Current conditions, feels-like, humidity, wind and a 3-day forecast.
  - **Quick launch:** one app of your choice (default Calculator). Right-click: run as administrator, show in folder.
- **Look of the live buttons:** icon with the number under it, icon tinted by load, or a ring gauge. Refresh every 1, 2 or 5 seconds; MB/s or Mbps; Celsius or Fahrenheit.
- Every details flyout has **Button options** (refresh rate, units, hide this button).

## Changed

- **Settings now survive updates.** The standalone app keeps `sidebar.ini` and `state.ini` in `%APPDATA%\FrameShell` instead of next to the exe. Older files next to the exe are copied there on first start. All copies of FrameShell on one PC share these settings.
- The settings window's page list is a little tighter to fit the new page.

## Notes

- x64 and x86 builds are tested under emulation only.

---

# FrameShell v1.2.4

## New

- **Icon styles for the bar and flyouts.** Pick a look: Line, Filled (solid), Duotone (outline with a soft fill), Windows glyphs, or Windows glyphs (heavy).
- **Icon weight** for the line styles: Hairline, Thin, Bold, Heavy.
- **Icon colour:** theme, accent, Colourful (each icon gets its own colour), or Neon glow.
- **Tile behind each icon** (rounded square) as an on/off switch.
- The sound, microphone, brightness and media icons in the flyouts follow the chosen style.
- **Redesigned settings window:** cleaner cards and headings, rounded controls, scrolling, mouse wheel and keyboard support.

## Notes

- An old "Bold line" setting is read as Line with Bold weight.
- "Windows glyphs (heavy)" thickens the glyph font by drawing it a few times a hair apart; the font has no true filled set.
- x64 and x86 builds are tested under emulation only.

---

# FrameShell v1.2.3

## New

- **Eject from the tray flyout:** every removable drive (pendrive, memory card) and USB hard disk is listed as "Eject <name> (X:)". It dismounts the drive and tells you when it is safe to remove, or that it is still in use.
- **Printers entry** in the tray flyout (shown when a printer is installed); it opens the Windows printer settings.
- Works in the ARM64, x64 and x86 builds.

---

# FrameShell v1.2.2

## Fixed

- **x86 and x64: middle-click now closes pinned apps, and pinned apps start again after being closed.** A pinned program and its running window were matched by exact path, so differences in case, slashes or the 32-bit view of System32 (SysWOW64) left the window without its pinned icon. Paths are now compared the way Windows sees them, with a file-name fallback.
- **x86: pinned programs that only exist in 64-bit System32** (for example Mobility Center) now start.
- **Smoother wallpaper changes with glass:** the glass picture cross-fades with the transition instead of jumping at the end, and the bar and frame redraw together.

---

# FrameShell v1.2.1

## New

- The settings window now shows the **version**, the developer's name and a clickable **Instagram link** (@itamilselvan7) under the page list.
- Refreshed README and settings screenshots, including the new Glass page and the four glass effects.

---

# FrameShell v1.2.0

## New

- **Glass effects** on the bar, frame and flyout panels: Frosted (acrylic), Clear, Liquid (Apple style) and Mica. New **Glass** settings page with blur amount, tint strength and edge highlight sliders. It shows a blurred, tinted copy of your wallpaper.
- **Colours follow the wallpaper**: background, accent and text colours are picked from the wallpaper and blend smoothly while it changes. Toggle on the Wallpaper page.
- *Grow from the pointer* is now the default wallpaper transition.

## Fixed

- **Start with Windows** did nothing (wrong registry path). It now works and applies as soon as you click the switch.

## Known limits

- Glass shows the wallpaper, not the windows behind the bar.
- Wallpaper colours react to FrameShell's own wallpaper engine (and to start/reload), not to wallpaper changes made in Windows.

---

# FrameShell v1.1.2

## Changed

- The activity glow now fills by the real percentage in **every** style (particles, progress, pulse), and runs from the top button down to the end of the clock and time.

---

# FrameShell v1.1.1

## Fixed

- The bar and frame no longer disappear while the wallpaper changes: the transition overlay was being treated as a full-screen app.

---

# FrameShell v1.1.0

## New

- **Renamed to FrameShell** (was "Hyprland_windows"). The program is now `frameshell.exe`; your startup entry is moved to it automatically and the updater removes the old `sidebar.exe`. Settings (`sidebar.ini`) are unchanged.

- **Wallpaper engine**: a folder of pictures, a change timer, and transitions (fade, wipe, grow from the pointer, slide, random). Hot corner action and tray item *Next wallpaper*.
- **General settings page**: start with Windows, restart the sidebar, check GitHub for updates.
- **Auto update from GitHub**: checks the latest release at start (can be turned off), asks first, then replaces `frameshell.exe` / `settings.exe` and restarts. **Check now** button and tray item.
- Tray menu: *Check for updates* and *Restart*.
- README: screenshots of every settings page.

---

# FrameShell (was Hyprland_windows) v1.0.0

A Caelestia-style bar and thin frame for Windows 11. Standalone (no Windhawk) for **ARM64, x64 and x86**, plus the Windhawk mod source.

By **Tamilselvan** — Instagram [@itamilselvan7](https://instagram.com/itamilselvan7)

## Download

`SidebarFrame-all-platforms.zip` → open the folder for your PC (`sidebar-x64`, `sidebar-x86` or `sidebar-arm64`) → run `sidebar.exe`. Right-click the bar for settings.

## Highlights

- **Activity glow** behind the quick-settings icons for charging, downloads, file copy and busy terminals, each with its own colour; progress fill follows the real percentage.
- **Right-click menu on app icons and on the window title**: window controls, Always on top, pin, file location, bar settings.
- **Tray apps** with a right-click menu and **Pin to bar**.
- **Sound device picker** for output and input, and **mouse-wheel** control of every flyout slider.
- **Drag and drop** programs, shortcuts, files and folders to pin them.
- Hot corners pause during screenshots.

## Fixes

- Copy progress now detects phone / network copies ("Copying…" dialogs).
- Fixed glow flicker: brief missed detections no longer restart the fill or fire a false "finished" flash.

## Known limits

- Tested on Windows on ARM64; x64 and x86 builds are less tested.
- Tray menu is the bar's own (Windows 11 does not expose the app's real tray menu).
- Windhawk mod is compile-checked only.

## Suggested GitHub release

- Tag: `v1.0.0`
- Title: `FrameShell (was Hyprland_windows) v1.0.0`
- Attach: `SidebarFrame-all-platforms.zip`
