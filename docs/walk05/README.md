# GLIDE WALK05 — shared party sprite support in Serpent Isle
WALK05 is a renderer-only follow-up to WALK04. Formation, queue, movement,
collision, timing, depth, GLIDE, and all WALK03 settings and weapon
attachment behavior are unchanged. No new data files or DLLs.

Previously the custom party PNG loader was explicitly restricted to BG.
SI could only use automatic NPC-style generated gait. Now it can identify
a supplied reference cycle by comparing actual native graphics, including
both walking contacts and both copies of the standing/passing pose.

- The original shape number is preferred only if that graphic matches.
  A uniquely matching graphic can also be at a different shape number.
- Match tight occupied pixels, ignoring canvas padding and registration.
  Require matching transparency and exact indexed or RGB identity for
  each pose. The left reference is compared against mirrored native east.
  Ambiguous/different sprites fall back to ordinary automatic NPC gait.
- Read SI's static day palette (including any patch palette), not the
  changing screen palette. Preserve exact native indices for unchanged
  artwork, including duplicate RGB colors and palette changes. Map new
  edited colors to SI's palette. Reference fallback uses native indices.
- The existing 4/8-frame strip loading, per-direction layouts, weapon
  attachments, hot reload, and master toggle remain. Disabling automatic
  NPC gait does not disable a matched custom party cycle.
- BG keeps its original shape ID and fingerprint behavior.
- Graphics caches are separated/reset when switching games.

Install: extract the executable into the existing working WALK04 folder,
using the same walk03/ graphics and settings directory and tuner. Launch
the new executable. For matched SI sprites the stdout log will show
`WALK05: SI party <name> <direction> <count> poses (PNG) shape <number>`.
SI-exclusive or differently drawn characters continue to use the existing
native NPC automatic cycle if eligible; incompatible sprites stay stock.

Verification: test_si_match.cpp runs on all 176 supplied reference poses
using simulated relocated/reindexed native rasters, mirrored left poses,
different palette RGB, and changed pixels/transparency. This is NOT a
comparison against the actual installed SI game data, which is unavailable
in the build environment. Actual SI sprite matches and armed animation
must be checked on the user's installation. To build from source:
`bash docs/walk05/BUILD.sh TOOLCHAIN_DIR BUILD_KIT_DIR NEW_BUILD_DIR`.
