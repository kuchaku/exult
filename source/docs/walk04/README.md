# GLIDE WALK04 — native formation traversal audit

This is a small WALK03 successor. WALK03 sprite strips, tuner, configuration,
weapon alignment, NPC animation, phase, GLIDE camera and presentation clock
are unchanged. Use the new executable in your existing working WALK03 folder.
The source is GPL Exult, not the copyrighted game data.

## Historical baseline and audit

The shipped GLIDE06_AUTHORITATIVE.patch was reverse-applied successfully to
the exact GLIDE06 source archive, reconstructing the documented upstream
snapshot 2d5a9a245055f950e33119ddef3ac03a2280189a. The original party.cc and
schedule.cc are unchanged in WALK03; the original actions.cc has the same
party invocation in WALK03. The earlier GLIDE06 distance-only anti-ballet
helper changed Actor::follow but did not change the competing traversal
paths. The original source contains both the compact-index mismatch and
independent destination-based follow calls. These are concrete source defects,
not evidence that every observed symptom has been reproduced.

1. Original Party_manager::get_followers compacted the list including temporarily
   queued members, then used permanent party IDs to index that compact list.
   This can drop or rearrange followers. WALK04 uses the original left/right
   table, identical offsets, and a consistent compact roster. Temporary queue
   status no longer changes roster membership; queued actors do not take an
   additional formation step. They remain the same parent for descendants.
   Dead, disabled, scripted, combat, wait, loiter and different-map members
   are excluded from ordinary formation movement.
2. Original Main_actor::get_followers is called when a short path completes,
   as well as other movement entry/exit points. Actor::follow normally aims
   toward the leader's route endpoint; the old distance-only guard attempted
   to prevent the resulting ballet. That helper has been removed. Nearby
   formation members now retain native step traversal; genuinely separated
   members use Exult's native A* targeting the original triangle slot. The
   actual parent's distance is used to avoid reassigning a member when the
   triangle bends around corners. Only a tagged native recovery action is
   retargeted when stale; no scripted/non-formation action is replaced.
   Recovery uses 75% of the existing leader's interval, never zero; original
   far-offscreen and traditional-follow behavior remain, with a positive-delay
   safety bound. The native blocked step may request a slot path; no new
   movement timer, collision model, route solver or teleport has been added.
3. Mouse double-click pathfinding now explicitly opts into the same original
   formation traversal when formation mode is selected, instead of switching
   to the endpoint chase. The Avatar's own route and cadence are unchanged.
4. The native one-tile formation step now uses wrapped tile deltas. Direct
   party steps and native swaps publish their visual interval from the Avatar's
   actual callback speed, rather than a guessed NPC standard interval.
5. The render path adds a temporary dependency ordering for overlapping,
   same-lift, standing/walking party members: Avatar, then party order on top.
   It does not edit the world's collision/dependency data. It refuses any
   override that would introduce a cycle via a wall, object or other existing
   dependency. It uses sampled visual screen positions, not logical tile
   positions, and is disabled with the WALK03 master animation switch.
   The ordinary render path remains authoritative for different lifts, combat,
   transport, special poses and environmental occlusion.

## Build and verification

Use the existing supplied MinGW and exult-win-build-kit. From the extracted
source root run `bash docs/walk04/BUILD.sh TOOLCHAIN_DIR BUILD_KIT_DIR NEW_BUILD_DIR`.
The script reuses the exact WALK03 build recipe; only the new executable is
needed, and no new dependency DLL is introduced.

Host tests: `bash docs/glide06/run_host_tests.sh` (set SDL3_INCLUDE to the
build kit's deps/include for the actual timed-queue test), and compile
`docs/walk04/test_formation.cpp` with C++17 and -I. -Iheaders.
The test enumerates 6,560 active/queued roster combinations, original
formation geometry, wrap, positive recovery interval across 24 speed/band
combinations, and dependency ordering including an environmental conflict.
This is a focused logic test, not a full interactive Exult simulation.
WALK01/02/03 regression tests are also retained.

Actual Windows gameplay is not available in the build environment. In BG and
SI, test full and partial parties in open ground at 8, 15 and 20 game FPS
with the fast pointer, sharp reversals, release/restart, double-click routing,
doorways and stairs, party overlap, weapon poses and settings toggle.
Compare on the same save and speed with the WALK03 executable. Environmental
occlusion intentionally wins over party rank if they conflict.

A new recovery action receives a positive deadline in the existing time queue;
retargeting preserves its pending callback. If native A* fails for a genuine
blocked schedule, that schedule may still use its original fallback.
