#!/usr/bin/env bash
# Run in MSYS2 UCRT64 after the initial pacman -Syu update.
# No game data is installed; all build output is isolated in C:/ExultCompare.
set -euo pipefail
if [[ "${MSYSTEM:-}" != UCRT64 ]]; then
  echo 'Open MSYS2 UCRT64 from the Windows Start menu, then run this script.'
  exit 1
fi
root=/c/ExultCompare
src="$root/pr1119-src"
dest="$root/PR1119-test"
mkdir -p "$root"
if [[ -e "$src" || -e "$dest" ]]; then
  echo "Refusing to overwrite $src or $dest. Rename the existing test folders first."
  exit 1
fi
prefix="${MINGW_PACKAGE_PREFIX:?Use the MSYS2 UCRT64 shell}"
pacman -S --needed base-devel git make zip bison flex dos2unix \
  "$prefix-toolchain" "$prefix-binutils" "$prefix-ntldd" "$prefix-pkgconf" \
  "$prefix-sdl3" "$prefix-fluidsynth" "$prefix-libtimidity" \
  "$prefix-libogg" "$prefix-libvorbis" "$prefix-munt-mt32emu" \
  "$prefix-libpng" "$prefix-zlib" "$prefix-sdl3-image" \
  "$prefix-gtk3" "$prefix-libxml2" "$prefix-freetype" "$prefix-icu"
git clone https://github.com/exult/exult.git "$src"
cd "$src"
git fetch origin pull/1119/head:pr-1119
git switch pr-1119
git rev-parse HEAD | tee "$root/PR1119-revision.txt"
if [[ ! -f Makefile.mingw ]]; then
  echo 'This PR has a different build setup. Review its README.windows.'
  exit 1
fi
make -j4 -f Makefile.mingw U7PATH=C:/ExultCompare/PR1119-test install 2>&1 | tee "$root/PR1119-build.log"
test -f "$dest/Exult.exe"
echo 'Done: C:/ExultCompare/PR1119-test/Exult.exe'
echo 'Use your own copied game data and different save/config folders.'
