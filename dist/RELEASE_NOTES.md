# FrameShell v1.29.0

## New

- **macOS style.** Settings > Bar and frame > Look of the bar > *macOS style*: a menu bar along the top (logo tile, the front app's name, Search, Notes and Meetings on the left; Wi-Fi, sound, battery, date and time on the right) and your bar as the dock. Drag an empty spot of the dock to the left, bottom or right edge and it moves there. It is a separate choice: Solid and Floating islands are unchanged.
- **Stage Manager.** In the macOS style, push the pointer to the left edge of the screen and your other open windows slide in as live thumbnails; click one to bring it to the front. It does not resize your windows. A switch in the same settings page turns it off.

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
