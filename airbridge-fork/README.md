# AirBridge, FrameShell build

A small fork of AirBridge's Windows app (AGPL-3.0, like the original) that lets the FrameShell bar show your phone.
It changes only the Windows app. The Android APK, the iPhone app and the protocol are untouched, so the stock apps pair
and work with it exactly as before.

What it adds: `windows/AirBridge/Phone/FrameShellFeed.cs`, which keeps `%LOCALAPPDATA%\AirBridge\frameshell.json`
current (devices and their batteries, calls, the latest phone notifications, file transfers, a `ts` that moves every
write). Two one-line hooks: `App.xaml.cs` starts it, `PhoneNotifHub.cs` exposes the calls in progress.

Build (ARM64; use win-x64 or win-x86 for those PCs):

    cd windows\AirBridge
    dotnet publish -c Release -p:Platform=ARM64 -r win-arm64 --self-contained true -p:PublishSingleFile=true -p:PublishReadyToRun=false -o ..\..\build-arm64

Run `build-arm64\AirBridge.exe` instead of the stock one, pair your phone as usual, then turn on
"Phone button" in FrameShell's settings (Live buttons).

## Files here

- `FrameShellFeed.cs` goes in `windows/AirBridge/Phone/` of AirBridge's source.
- `hooks.patch` is the two small changes to existing files (`git apply hooks.patch`, from the repo root).
- AirBridge is GNU AGPL v3; these files are offered under the same licence.
- The JSON the bar reads (`frameshell.json`): `ts` (unix seconds, moves every write), `devices[]` (name, platform, pct, charging),
  `pc` (pct, charging), `calls[]` (phone, state, who), `notifs[]` (phone, app, title, text, id), `transfers[]` (peer, label, in, pct, state, waiting).
