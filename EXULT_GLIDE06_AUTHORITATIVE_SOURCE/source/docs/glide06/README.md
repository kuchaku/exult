# GLIDE06 TARGET — experimental motion presentation branch

This is the engine source corresponding to John’s designated working
GLIDE06 TARGET runtime, supplied on 2026-12-24. The reference executable
SHA-256 is `646d40cb08be55e0053fea3e04ccee1a81512cd0d8e8d71cce2b68b1aac5724a`.
It is the normal GCC-built executable, not a binary patch. Architecture proposed by John
Wiley; implementation with ChatGPT. Based on Exult upstream revision
`2d5a9a245055f950e33119ddef3ac03a2280189a` as identified in the supplied
upstream snapshot and earlier build records. The independently reconstructed
pre-GLIDE source matched that snapshot byte-for-byte, apart from generated
data. The patch was checked against this snapshot, not a live upstream clone.

## Goals and design

- Preserve the original grid-based world and accepted movement steps. Use
  timestamped visual motion segments for presentation between committed steps.
- Sample the camera and moving objects at the same presentation timestamp.
  Smooth position changes once; do not add a second camera smoother.
- Own physical presentation once, using positive D3D11/DXGI swap intervals
  when available, or a mutually exclusive software pacing fallback. The
  independent original 10 ms game-queue phase stays on the gameplay side.
- Keep the original target-selection and spell effects; reconcile blocking UI
  redraw and modal presentation ownership. The original spellbook gump,
  spellbook object and usecode intrinsics are byte-identical to upstream.

### Review map

| Subsystem | Important files |
|---|---|
| Presentation clock, sync selection | `presentation_clock.h`, `sync_policy.h`, `exult.cc` |
| Accepted motion segments | `visual_motion.h`, `objs/objs.{h,cc}`, `actors.cc`, `effects.{h,cc}`, `objs/animate.cc`, `objs/barge.cc` |
| Shared camera and draw coordinate space | `gamewin.{h,cc}`, `gamerend.cc` |
| Raster, output layout and pointer mapping | `imagewin/visual_raster.h`, `imagewin/glide_video_layout.h`, `imagewin/ibuf8.{h,cc}`, `imagewin/imagewin.{h,cc}`, `imagewin/iwin8.{h,cc}`, `mouse.{h,cc}` |
| Display options and UI handoff | `gumps/GameDisplayOptions_gump.{h,cc}`, `gumps/VideoOptions_gump.{h,cc}`, `gumps/Gump_manager.cc`, `gumps/Gump_ToggleButton.cc`, `palette.cc`, `exult.cc` |
| Follow-distance and manual walk repairs | `formation_follow_distance.h`, `manual_walk_timing.h`, `actors.cc`, `gamewin.cc`, `tqueue.{h,cc}` |
| Scripted barge vertical presentation | `usecode/lift_presentation_delay.h`, `usecode/ucsched.cc`, `objs/barge.{h,cc}` |

### Important scope limitation

This is an experimental cumulative branch, **not** an isolated renderer-only
hook or proposed production-ready merge. It also includes earlier changes
to the game-loop scheduling/presentation boundary, formation following,
manual movement deadlines and time-queue resume ordering, video/UI
configuration, and vehicle cadence. The source is intentionally the exact
player-tested version, rather than a new refactor. The last fix distinguishes
short-path exhaustion from a blocked step in `Barge_object::handle_event`:
a completed one-tile path must not bypass the existing travel interval on
the held-input restart. No actual collision test or spell logic is removed.

## Build and reproduce

See [BUILD_WINDOWS.md](BUILD_WINDOWS.md). Upstream license and project
resources are retained. No original commercial Ultima VII installation,
saves, config, game data, generated build files or binaries are part of
the GLIDE patch. Modified engine files in this handoff match the tested
source byte-for-byte.

The most recent Windows test executable was built with the user-supplied
offline GCC 13 MinGW-w64 toolchain and SDL3 development kit. FluidSynth was
not available in that kit; other MIDI options were retained. The source
itself does not remove FluidSynth. The standard upstream MSYS2 build can
use full dependencies. Earlier experimental EXE binary patches are not
part of this branch. Do not use them. The original GCC build recipe is
`cross-build-gcc.mk`; see also the separate private reproduction data
provided with the source handoff. A native MSYS2 build can differ in
compiler, linked features and runtime dependencies.

## Verification and limitations

The regression tests are small host-side tests and do not constitute a
complete integration or gameplay suite. All ten included tests passed on
Linux on the source in this package; the previously compiled Win64
candidate also linked successfully. John reports that the exact reference runtime has working carpet movement
and spellbook interaction and no currently known gameplay bugs. A later
repackaging of the same EXE regressed carpet motion; the reference
configuration and DLL set differ from that repackaging. Do not substitute
a default configuration or claim the cause is established. No full
playthrough or broad device validation has been completed.

Use `bash docs/glide06/run_host_tests.sh` from a Linux host with g++ and
Python 3. For the actual time-queue test supply SDL3 development headers
with `SDL3_INCLUDE=/path/to/include` or install an SDL3 pkg-config entry.
For the carpet-only test:
```sh
python3 docs/glide06/tests/test_barge_cadence.py objs/barge.cc
```

At a 200 ms requested travel interval with 10 ms input polling, the
short-path regression harness reproduced a 10 ms minimum movement gap
before the fix and 210 ms after it. Longer paths retain the original
two-step batches; collisions and release terminate movement. This is
a controlled test, not a measured real-world frame rate.

For a fair A/B comparison, use the same PC, refresh rate, viewport, scaler,
game speed, save state and actions on both builds. Log actual Git commits
and dependencies. Test (1) walking straight and diagonally, start/stop
and turns; (2) party following in towns; (3) wind/rain, NPCs and spells;
(4) carpet/boats including short cursor distances, turns, lifts and landing;
(5) modal gumps, spellbook and targeted spells; (6) fullscreen, windowed,
alt-tab; (7) load/save in disposable copies. Note gameplay regressions
separately from visual smoothness and input latency.
