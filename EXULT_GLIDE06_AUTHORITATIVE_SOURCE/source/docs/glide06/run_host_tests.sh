#!/usr/bin/env bash
# Host-side regression checks; run on Linux.
set -euo pipefail
cd "$(dirname "$0")/../.."
out=$(mktemp -d)
trap 'rm -rf "$out"' EXIT
cxx="${CXX:-g++}"
for test in test_visual_motion test_presentation_clock test_one test_sync_policy test_formation_follow_distance test_glide_video_layout test_carpet_lift test_visual_raster; do
  echo "=== $test ==="
  "$cxx" -std=c++17 -O2 -Wall -Wextra -I. -Iheaders -Iimagewin -Iusecode "docs/glide06/tests/$test.cpp" -o "$out/$test"
  "$out/$test"
done
python3 docs/glide06/tests/test_barge_cadence.py objs/barge.cc
if [[ -n "${SDL3_INCLUDE:-}" ]]; then
  sdl_flags=(-I"$SDL3_INCLUDE")
elif command -v pkg-config >/dev/null && pkg-config --exists sdl3; then
  read -ra sdl_flags <<< "$(pkg-config --cflags sdl3)"
else
  echo 'SKIPPED: actual Time_queue test (set SDL3_INCLUDE or install SDL3 dev package).'
  exit 0
fi
"$cxx" -std=c++17 -O1 -ffunction-sections -fdata-sections -Wl,--gc-sections \
  -I. -Iheaders -Iaudio -Iconf -Idata -Ifiles -Igamemgr -Igumps -Iimagewin \
  -Iobjs -Ipathfinder -Ishapes -Iusecode -Iserver -Ishapes/shapeinf \
  "${sdl_flags[@]}" docs/glide06/tests/test_manual_walk_timing.cpp tqueue.cc -o "$out/test_manual_walk_timing"
"$out/test_manual_walk_timing"
