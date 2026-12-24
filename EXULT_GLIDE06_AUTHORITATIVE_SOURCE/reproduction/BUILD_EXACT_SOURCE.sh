#!/usr/bin/env bash
# Linux x86_64 / WSL2. Normal compile and link; never edits the reference EXE.
set -euo pipefail
if [[ $# -ne 3 ]]; then
  printf 'Usage: %s /path/to/exult-build-kit /path/to/exult-win-build-kit /new/output-directory\n' "$0" >&2
  exit 2
fi
here=$(cd "$(dirname "$0")" && pwd)
kit=$(realpath "$1")
win=$(realpath "$2")
out=$(realpath -m "$3")
source_dir=$(realpath "$here/../source")
for p in "$kit" "$win" "$out" "$source_dir"; do
  case "$p" in *[[:space:]]*) echo 'Use paths without spaces for the offline kit.' >&2; exit 2;; esac
done
[[ ! -e "$out" ]] || { echo 'Output already exists; refusing overwrite.' >&2; exit 2; }
tc="$kit/toolchain/usr/bin"
deps="$win/deps"
shim="$kit/buildcfg/shim"
for p in "$tc/x86_64-w64-mingw32-g++-posix" "$tc/x86_64-w64-mingw32-gcc-posix" "$tc/x86_64-w64-mingw32-windres"; do
  [[ -x "$p" ]] || { echo "Missing executable tool: $p" >&2; exit 2; }
done
[[ -f "$deps/include/SDL3/SDL.h" && -d "$deps/lib" && -d "$shim" ]] || { echo 'The original two offline build kits are required.' >&2; exit 2; }
# Use a fresh source copy so no generated files touch the supplied snapshot.
mkdir -p "$out/build/obj" "$out/work"
cp -a "$source_dir/." "$out/work/"
cp -a "$here/generated/." "$out/work/"
recipe="$out/work/docs/glide06/cross-build-gcc.mk"
# The original recipe expects these object directories to already exist.
grep -oE '\$\(CROSS\)/obj/[^[:space:]]+\.o' "$recipe" | sort -u | while IFS= read -r o; do
  rel=${o#\$\(CROSS\)/obj/}
  mkdir -p "$out/build/obj/$(dirname "$rel")"
done
cd "$out/work"
export PATH="$tc:$PATH"
make -j"${JOBS:-4}" -f "$recipe" CROSS="$out/build" SYSROOT="$deps" SHIM="$shim" \
  CXX=x86_64-w64-mingw32-g++-posix CC=x86_64-w64-mingw32-gcc-posix RC=x86_64-w64-mingw32-windres \
  2>&1 | tee "$out/BUILD.log"
sha256sum "$out/build/Exult.exe" | tee "$out/EXE_SHA256.txt"
echo 'Compile/link completed; executable has NOT been play-tested. Retain your reference package intact.'
