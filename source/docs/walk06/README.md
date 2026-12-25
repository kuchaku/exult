# GLIDE WALK06 — extended Avatar shape fix
WALK05 had a leftover live shape gate of 0..1023. Stock Serpent Isle
data/si/avatar_data.txt maps the blonde male Avatar to 1028 and blonde
female Avatar to 1029; other selectable/naked skins use 1024..1035.
Those IDs were rejected BEFORE either custom matching or automatic
cycle synthesis. In WALK06, the loaded Exult shape file's real shape
count and import table are authoritative. Invalid/missing frames still
fall back safely. Cache keys use the complete (shape, direction) pair.

Compatible SI sprites can now use the exact WALK05 custom matcher,
including equivalent graphics at different shape IDs. If the live
sprite differs, eligible humanoid party members use a synthesized
four-pose gait even if the general automatic NPC option is switched off.
The master toggle still disables all WALK visual substitutions.
Polymorphs, incompatible native frames and invalid weapon grips retain
the existing stock fallback. BG's custom match and weapon alignment
are unchanged; no changes to movement, formation, timing or collision.

Tested against SI's source-defined shape IDs, imported shape ranges,
invalid IDs, 16,384 distinct cache keys, party versus NPC options, and
the previous 176-pose matching regression. Cross-compiled using the
supplied MinGW; no new dependencies. Actual SI gameplay and exact
sprite matches still require a live installation test.

Extract into the existing working WALK05/04 folder. Retain walk03/,
the tuner, game data and DLLs. Start Exult_GLIDE_WALK06.exe.
The log will show WALK05: SI party Avatar_male ... shape 1028 when
the custom cycle loads; otherwise WALK06: SI party shape 1028/...
uses native synthesized cycle (or explicit stock fallback).
