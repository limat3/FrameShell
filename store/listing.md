# Store listing: FrameShell tabs

For Microsoft Edge Add-ons and the Chrome Web Store (Chrome and Helium install from there).

Upload: `frameshell-tabs-1.1.zip` (made by `node tools/store-pack.mjs`). Logo: `logo-300.png`. Images: `screenshot-1.png`, `screenshot-2.png` (1280x800), `promo-440x280.png`.

**Category:** Productivity
**Language:** English
**Website and support:** https://limat3.github.io/FrameShell/
**Privacy policy:** https://github.com/limat3/FrameShell#browser-tabs-on-the-bar

## Order

1. Upload the package as a draft in each store and copy the extension's ID (32 letters).
2. Put the IDs in `version.h` (`FS_TAB_EDGE`, `FS_TAB_CHROME`) and release FrameShell. It accepts only the IDs it knows.
3. Then send the drafts in for review.

## Description

See and control your browser's tabs from the FrameShell bar.

- Each tab shows its site's icon, its title and an X
- Click a tab to open it, middle-click or X to close it, + for a new one
- Tabs get narrower as you open more, then scroll with the mouse wheel

This extension needs FrameShell 2.1.17 or later, a free bar for Windows 11: https://limat3.github.io/FrameShell/. In FrameShell's settings, open Mouse and Touch, then Mouse and corners, and turn on "Your browser's tabs on the bar". On its own the extension does nothing.

Titles and icons go to FrameShell on the same PC and nowhere else. Web addresses are not passed on, and private windows are left out.

## Search terms

FrameShell, tabs, tab bar, taskbar, desktop bar, Windows 11

## Single purpose

Shows the browser's open tabs on the FrameShell desktop bar and lets the user switch, close and open tabs from there.

## Permission reasons

- **tabs:** reads the title, icon and order of the front window's tabs, to show them on the bar.
- **favicon:** gets each tab's site icon from the browser's own cache.
- **nativeMessaging:** passes the titles and icons to the FrameShell program on the same PC, and receives the clicks made on the bar.
- **alarms:** looks once a minute whether FrameShell has started, when it was not running.
- **Remote code:** none. All code is in the package.

## Notes for certification

1. Install FrameShell 2.1.17 or later from https://github.com/limat3/FrameShell/releases/latest and start `frameshell.exe`.
2. Right-click its tray icon, open Settings, Mouse and Touch, Mouse and corners, turn on "Your browser's tabs on the bar" and save.
3. The open tabs appear beside the browser's icon on the bar within a minute. Click a tab, its X, or the +.

No account is needed. A click on the toolbar button opens the FrameShell website.

## Data use

The extension reads tab titles and icons and hands them to a program on the same PC. The developer receives nothing. Read each store's data questions and answer and certify them yourself; for Chrome, "Web history" is the type that covers tab titles.
