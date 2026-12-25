# GLIDE06 + WALK03
WALK03 builds on WALK02. It adds a visual pose/weapon attachment pair,
external RGB/RGBA party graphic loading, compatible NPC animation, live
configuration and a separate native Windows tuner. The gameplay frame ID,
movement, pathfinding, queue, collision, camera interpolation, saves and
map state are unchanged. No gameplay action reads the stride phase.

## Install and use
Extract the Windows package into a copy of your known working GLIDE/WALK02
directory. Keep its game data, DLLs and configuration. Run
Exult_GLIDE_WALK03.exe. Launch WALK03_Tuner.exe beside it while Exult is
running (windowed or alt-tab). The tuner auto-saves valid fields, and the
game re-reads settings approximately every 250 ms during presentation.
The effect is applied on the next movement segment; the phase is not
reset in the middle of a stride. The master checkbox disables all WALK
sprite and weapon substitutions and retains the existing GLIDE smoothing.
The NPC checkbox disables automatic generation but retains the party art.

## Graphics
walk03/party has 11 separately named character directories. The initial
44 PNG strips are exact copies of the supplied V3 RGBA files. Each strip
is a horizontal row of 4 equal-sized cells, initially 64x64 each. PNG
cells can be resized to at most 256x256; leave all cells equally sized.
No resampling is performed. Preserve transparent alpha (binary in game).
Any RGB color outside the native palette is mapped to the closest ordinary
palette entry; exact original pixels retain their original palette indices.
The PNG itself remains RGBA and is never overwritten by the engine.

Centered transparent padding is automatically accounted for: 64x64 cells
can be padded, e.g. to 80x80 with 8 pixels on every side, without moving the
body or weapon. Add asymmetric padding through the layout's origin line:
positive origin x/y moves the logical anchor right/down relative to the
default center. Each pose line is
    pose INDEX BODY_DX BODY_DY WEAPON_DX WEAPON_DY
Positive dx/dy means right/down. Body offsets also move the weapon.
Weapon offsets alone fine tune the grip. Pose indexes are zero-based;
contact A=0, passing A=1, contact B=2, passing B=3.
Save a PNG, then click Reload graphics in the tuner; no game restart.
If a PNG cannot be decoded, the validated reference is used when possible;
invalid/empty cycles or incompatible native shapes fall back to stock.
Retain reference.dat and palette.rgb.

To add 8 frames later, save the same name with _strip8.png instead of
_strip4.png; the 8-frame file takes precedence. The full stride duration
is preserved, so it plays twice as many visual poses per stride.
Order: contact A, intermediate, passing A, intermediate, contact B,
intermediate, passing B, intermediate. The native attachment bases are
A,A,stand,stand,B,B,stand,stand. Use the layout's eight pose entries to
adjust custom hand/weapon placement, especially new hand-drawn frames.

## Weapon alignment
Engine native actor/weapon attachment metadata is read for the *visual*
source frame. Passing uses native standing frame. Apply the same
translation as the displayed body, and reflect the actor's hand position
when the supplied left strip mirrors native east (not the weapon grip).
The original weapon frame orientation is preserved. The old logical
weapon math is still used for unmodified actors and poses. A missing
visual grip that would hide an otherwise visible stock weapon triggers
stock fallback for that pose. A future hand-drawn pose may require its
layout weapon correction; arbitrary new hand locations cannot be inferred.

## NPCs and safety
Both Black Gate and Serpent Isle attempt automatic native humanoid cycles.
The supplied party PNGs apply in Black Gate only and only if native shape
fingerprints match. For compatible human-class shapes, synthesize the
four poses in memory from existing native contact/standing frames, register
the upper silhouette, and apply the directional one-pixel rules: up contact
higher, down passing higher, horizontal contact forward and lower. No
new external NPC art is written. Incompatible / nonhuman / weakly matched
shapes, combat, casting, special poses, distant snaps and transport motion
fall back to original rendering. Accepted actor walking segments are
tagged separately from arbitrary transport, so formation party members
do not need to report an active path action to animate.

## Timing
The same distance-derived WALK02 defaults are displayed for the 8
simulation FPS settings and slow/medium/fast movement bands. The user
rate is a nominal straight-line pose-frequency target, scaling WALK02's
actual displacement-based speed. Native diagonals and batching retain the
distance dependence; extreme override rates are capped at 20 four-frame
equivalent changes/s to avoid skipping in ordinary 60 Hz rendering.
The original defaults are exact; the 4- or 8-frame cycle uses one common
continuous phase, not another clock. Settings can alternatively be
edited in walk03/settings.ini; preserve all rows. Set enabled=0 to turn
WALK off and npcs=0 for party-only art. Increment reload to reload art.

## Verification
- 96 WALK02 cadence cases across all configured speeds, movement bands,
  cardinal/diagonal and batched travel; all original GLIDE host tests.
- WALK03 settings/round trip/reload, transport and walking tags, 4/8 phase,
  geometry, head alignment, translation and horizontal reflection tests.
- 44 input PNGs / 176 frames / 720,896 pixels mapped exactly back to source indices.
- Host libpng simplified RGBA decoder yielded identical bytes for all 44 PNGs.
- Both x64 Windows programs cross-compiled using the supplied MinGW and
  checked for PE format and imports; no additional third-party runtime DLL
  needed beyond the known working GLIDE SDL3.dll.
- Actual gameplay, NPC coverage and weapons on a live Windows installation
  remain to be tested. All artwork belongs to the user's local game data;
  source archive contains no private sprite data.

Use docs/walk03/BUILD.sh with the prior toolchain and deps kit to reproduce
both executables. To run host tests, see docs/walk03/test_walk03.cpp and
test_assets.py, docs/walk02/test_walk02.cpp, and docs/glide06/run_host_tests.sh.

WALK05 supersedes the Black Gate-only limitation above; see docs/walk05/README.md.
