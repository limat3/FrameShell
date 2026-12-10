# FrameShell v1.23.2

## New

- **Sound themes.** Soft, Glass or Retro sounds for the switcher (a tick as each card passes), the overview opening and closing, and the focus timer, with a volume setting. An optional typewriter mode clicks with every key. The sounds are made in code and played on their own thread. They are off by default and use nothing at rest.
- **Text snippets.** Type a key such as ;sig anywhere and it becomes your saved text, line breaks included. The list is snippets.txt (Settings > Quick tools > Edit snippets), and changes count as soon as the file is saved.
- **Quick notes from Spotlight.** Type `note` followed by any text, then press Enter, and it is added to your quick notes, even while the notes window is open.

## Smoother

- **The little traveller glides.** It moves once per screen refresh (60 steps a second, evenly spaced) with a precise clock, instead of 25 uneven steps a second, so it no longer stutters. Each step repaints and sends only a small box around it, not the whole bar, so the bar uses about a quarter less CPU while it is on.
- **Traveller speed is now Slow, Medium or Fast** instead of a pixels-per-second slider. Medium is the default.
