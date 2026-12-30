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
