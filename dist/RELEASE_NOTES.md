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
