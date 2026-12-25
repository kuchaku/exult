#!/usr/bin/env bash
# Run from Linux/WSL2. Toolchain and Windows dependencies are supplied separately.
set -euo pipefail
if [[ $# != 3 ]]; then echo "Usage: bash BUILD.sh /path/to/mingw-w64-gcc-linux-x86_64 /path/to/exult-win-build-kit /new/build-dir"; exit 2; fi
T=$(realpath "$1"); W=$(realpath "$2"); B=$(realpath -m "$3")
S=$(cd "$(dirname "$0")/../.." && pwd)
[[ ! -e "$B" ]] || { echo "Output already exists"; exit 2; }
mkdir -p "$B/obj" "$B/shim"
ln -s "$T/x86_64-w64-mingw32/include/windows.h" "$B/shim/Windows.h"
ln -s "$T/x86_64-w64-mingw32/include/dbghelp.h" "$B/shim/DbgHelp.h"
cd "$S"
grep -oE '\$\(CROSS\)/obj/[^[:space:]]+\.o' docs/glide06/cross-build-gcc.mk | sort -u | while IFS= read -r o; do rel=${o#\$\(CROSS\)/obj/}; mkdir -p "$B/obj/$(dirname "$rel")"; done
export PATH="$T/bin:$PATH"
make -j"${JOBS:-8}" -f docs/glide06/cross-build-gcc.mk CROSS="$B" SYSROOT="$W/deps" SHIM="$B/shim" CXX=x86_64-w64-mingw32-g++ CC=x86_64-w64-mingw32-gcc RC=x86_64-w64-mingw32-windres 2>&1 | tee "$B/build.log"
cp "$B/Exult.exe" "$B/Exult_GLIDE_WALK03.exe"
"$T/bin/x86_64-w64-mingw32-g++" -std=c++17 -O2 -municode -mwindows -static-libgcc -static-libstdc++ -Wl,-Bstatic,--whole-archive -lwinpthread -Wl,--no-whole-archive,-Bdynamic -I. docs/walk03/tuner.cpp -o "$B/WALK03_Tuner.exe" -lshell32 -luser32 -lgdi32
