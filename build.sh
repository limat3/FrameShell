#!/bin/bash
# Builds frameshell.exe (native ARM64) with clang from the mod source; no Visual Studio needed.
set -e
cd "$(dirname "$0")"
src=yasbelestia-sidebar.wh.cpp; [ -f "$src" ] || src=../yasbelestia-sidebar.wh.cpp
n=$(grep -n "^// Windhawk tool mod boilerplate" $src | cut -d: -f1)
head -n $((n-2)) $src > mod_body.cpp
sed -n '/==WindhawkModSettings==/,/==\/WindhawkModSettings==/p' $src | grep -E '^- ' | grep -v '\[' \
  | sed -E 's/^- ([A-Za-z0-9]+): "?([^"]*)"?$/{L"\1", L"\2"},/' > defaults.inc
awk -f whatsnew.awk CHANGELOG.md > whatsnew.inc
libs=$(grep '@compilerOptions' $src | sed 's/.*@compilerOptions//')
WINRT="${WINRT_INC:-$HOME/buildtools/cppwinrt/inc}"  # C++/WinRT headers (cppwinrt.exe -in local -out inc), only needed without Windhawk's compiler
C="/c/Program Files/Windhawk/Compiler"  # Windhawk's clang, else LLVM-MinGW from winget
[ -x "$C/bin/clang++.exe" ] || C=$(ls -d "$HOME"/AppData/Local/Microsoft/WinGet/Packages/MartinStorsjo.LLVM-MinGW*/llvm-mingw-* 2>/dev/null | head -1)
RESO="$(mktemp -d)/icon.o"  # the app icon (frameshell.ico) as a linkable resource
"$C/bin/llvm-windres.exe" --target=${ARCH:-aarch64}-w64-mingw32 -O coff icon.rc "$RESO"
"$C/bin/llvm-windres.exe" --target=${ARCH:-aarch64}-w64-mingw32 -O coff fonts.rc "$RESO.fonts.o"
"$C/bin/clang++.exe" --target=${ARCH:-aarch64}-w64-mingw32 -std=c++23 -O2 -s -mwindows -municode -static \
  -I"$WINRT" -DWINVER=0x0A00 -D_WIN32_WINNT=0x0A00 -DSTANDALONE $EXTRA -ffile-prefix-map="$(cygpath -m "$HOME")=." -DUNICODE -D_UNICODE -DWH_MOD_ID=L\"standalone\" \
  -Wno-unknown-pragmas main.cpp "$RESO" "$RESO.fonts.o" -o "${OUT:-.}/frameshell.exe" $libs -lshell32 -ladvapi32
ls -la "${OUT:-.}"/*.exe
"$C/bin/clang++.exe" --target=${ARCH:-aarch64}-w64-mingw32 -std=c++23 -O2 -s -mwindows -municode -static \
  -DWINVER=0x0A00 -D_WIN32_WINNT=0x0A00 -DUNICODE -D_UNICODE \
  settings_main.cpp "$RESO" -o "${OUT:-.}/settings.exe" -lgdi32 -luser32 -lshell32 -ladvapi32 -ldwmapi -lole32 -luuid -lshlwapi -lgdiplus -lcomdlg32 -luxtheme -ld2d1 -ldwrite

"$C/bin/clang++.exe" --target=${ARCH:-aarch64}-w64-mingw32 -std=c++20 -O2 -s -mwindows -municode -static \
  fsindex.cpp -o "${OUT:-.}/fsindex.exe" -ladvapi32
