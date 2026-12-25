# GLIDE WALK07 — native gait fallback and world Y/X presentation depth

## Gait
WALK06 already admits all valid native and imported shape IDs; the
remaining down-facing issue was not a numeric shape cap. On the supplied
blond male Avatar down reference, exact indexed head matches score
0.4421 (standing) and 0.4368 (second contact), below the old 0.45 gate.
If SI's native graphics did not pass exact custom matching, such a
weak score could suppress the synthesized cycle in that direction.

All compatible humanoid/native Avatar walking triplets now use the
existing head registration when confident and bounded (±3px) upper
silhouette matching otherwise. The old fixed minimum frame count is
removed: the actual native standing and both contact frames are checked.
If a custom PNG match fails, compatible native synthesis is allowed in
either game. Selectable Avatar skins are recognized even if copied
shape metadata fails the ordinary human-class flag. Nonhuman special
poses, missing/incompatible native frames and invalid weapon grips still
have stock fallbacks. The supplied custom PNG is used when it matches;
different SI graphics get the synthesized cycle, not transplanted art.
The same registration and directional passing biases apply to eligible
party and NPC walking. User timing, stationary frames and weapon
attachment behavior are unchanged.

## Depth — world sprites, not party rank
Exult's original Game_object::compare uses all three physical axes and
explicit structural/elevation occlusion. For ordinary same-plane sprites,
WALK07 orders by the *sampled screen ground anchor*: increasing Y from back
to front, increasing X (right in front) when Y is equal. At identical X/Y
use the original native sequence. This covers all eligible world sprites:
actors, loose weapons, loose objects. A held weapon remains rendered
with its owner's body. Flat draggable items take part in the world sort;
flat terrain remains the ground layer.

This is a single temporary render queue over the existing visible-chunk
roots and native dependency closure, not an actor overlay. Multi-tile and
occluding structures, significant vertical extents and different lifts
retain existing hard native dependencies. Independent structures still
enter the queue with Y/X priority. A linear Y/X chain per lift establishes
ordinary sprite ordering. A prioritized topological traversal preserves
hard dependencies; soft Y/X order yields if it conflicts with structural
occlusion. Existing unavoidable native cycles use the original traversal's
postorder. No pairwise all-object comparisons or world dependency mutation.
Transport, map editing and the master-off mode retain vanilla draw order.
Native click selection and all simulation logic are unchanged; the live
installation should be checked for picking where overlapping objects now
draw in a different order.

## Verification / installation
Cross-compiled x64 with the supplied MinGW; identical DLL import list to
WALK06. Test results include 88 real reference head alignments (14 weak
matches recovered), the 176-pose matching regression, extended shape
ranges, 6,560 formation cases, all 24 speed combinations, WALK03 settings
and attachment tests, Y/X order and hard dependency tests, and 11,000
synthetic nodes. No real Windows gameplay or installed SI graphics were
available for verification. The reference score is a confirmed defect in
the fallback gate; the actual SI sprite match remains unverified.

Extract into your working WALK06 directory. Run Exult_GLIDE_WALK07.exe.
Keep the same walk03/ PNGs, settings, tuner, game data, DLLs and older EXEs.
There is no change to traversal, simulation timing, gameplay or saves.
Test down-facing unarmed and armed Avatar, NPCs, reversing overlapping
characters, loose objects, tables, walls, stairs, roofs and clicking
overlaps. The master toggle still reverts WALK rendering to the GLIDE
baseline.

Build from the source root:
`bash docs/walk07/BUILD.sh TOOLCHAIN_DIR BUILD_KIT_DIR NEW_BUILD_DIR`
