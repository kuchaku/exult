# GLIDE06 + WALK02
WALK02 is a strictly presentation-side cadence change to WALK01. It uses the same
private walk01.dat asset pack, the same 44 V3 cycles, native shape validation,
direction mapping, palette handling, combat/casting exclusions, and stock fallback.
No game speed, queue delay, coordinates, logical frames, collision, pathfinding,
party-following or save code changed. The existing GLIDE motion and camera
interpolation are untouched.

## Cadence
WALK01 took two poses per accepted movement callback. Actual game callbacks are
not the display FPS and can run much faster than the configured game FPS. The
source's game-speed choices are 2/4/5/6/8/10/15/20 FPS, with mouse-band callback
delays based on 200 * (1000 / fps) / {100,200,400} and a 10 ms visual heartbeat
rounding. A regular flat tile is 8 px cardinal, 8*sqrt(2) px diagonal;
batched and early-retargeted segments may travel farther.

For one GLIDE segment with unrounded residual destination displacement (dx,dy)
and actual finalized duration T milliseconds, the total pose phase advance is:

    A = min(hypot(dx,dy) / 8, T / 100)
    phase(t) = phase_at_segment_start + A * clamp(t/T,0,1)
    pose = floor(phase) mod 4

A retarget commits only the elapsed fraction of the old segment before beginning
the next; same-tick changes do not advance it. The phase integrates visual
distance, while increasing effective stride length above 80 px/s so sustained
pose cadence does not exceed 10 changes/s. No second clock or display-frame
counter is involved. Native movement still uses its original precise offset.
At slow walking speeds 4 poses span 32 unscaled screen pixels; at running
speeds the effective stride increases rather than cycling the tiny sprites
excessively. This is an experimental aesthetic choice, not measured footfalls.
A one-heartbeat hold bridges short scheduling gaps while GLIDE is still active;
after inactivity or a snap the original stock pose is used. The final GLIDE
endpoint render draws stock when the scene is no longer moving.

## Testing
Run from source root:
    g++ -std=c++17 -O2 -I. docs/walk02/test_walk02.cpp -o /tmp/walk02test
    /tmp/walk02test
The test drives the actual Visual_motion class through 96 source-derived
straight/diagonal, one/two-tile and mouse-band combinations at 60 presentations
per second, confirms precise position and sequential pose transitions, and
checks retargets, batching, direction change, canceled motion, duration changes,
tick wrap, snap, and eligibility. The adjacent cadence audit shows calculated
WALK01 rates versus observed simulation WALK02 rates (not a live game capture).
The original GLIDE host suite is also run.
For compilation use docs/walk02/BUILD.sh with the existing GCC toolchain and
Windows dependency kit. The old docs/walk01 are retained as historical baseline.

Install the new executable alongside the existing Exult_GLIDE_WALK01.exe in
the working GLIDE folder; keep walk01.dat beside both. The new build uses the
same asset pack unchanged. Black Gate only; Serpent Isle unchanged. Weapon
attachment still uses the logical native frame. No live Windows play test
was performed; compare movement and the subjective cadence on the target PC.
