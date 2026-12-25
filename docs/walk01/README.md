# GLIDE06 + WALK01
Experimental Black Gate visual-only walk replacement for the supplied 11 character shapes.
No gameplay clocks, callbacks, pathfinding, collision, saves or state frame numbers are edited.
The existing visual motion segment supplies the contact/passing half. Avatar uses its stock
contact ID; companions use the existing 1..4 walking sequence cursor. Frame 0 is stock when
stationary. Combat, casting, unsupported shapes, and missing/mismatched asset packs fall back to stock.
The supplied V3 pixel data is compiled back to the original exact palette indices (not nearest color).
The native reference first-contact RLE pixels are checked before loading replacement frames.
The mirrored left art is registered to native west's contact footprint to avoid a tile-sized jump.
Weapon placement still uses the logical native pose, so armed walkers may have a hand/weapon mismatch.
Variant palette remaps and outlines are retained. Serpent Isle is not enabled.
 
Use the exact working **Exult 60 FPS Glide - Copy** folder as baseline. Duplicate the folder first;
keep its original data files, config, DLLs, game paths and saves. Place Exult_GLIDE_WALK01.exe and
walk01.dat beside the existing EXE in the duplicate, then run the new executable. Rename walk01.dat
and restart to disable the visual substitution. Do not distribute the supplied private game art.
The data file is generated from the user's already supplied sprite archive and the V3 strips;
the compiler script verifies that every frame is an integer translation or mirror of supplied pixels.
 
The build recipe uses the supplied GCC 13-posix Linux x86_64 kit and exult-win-build-kit dependencies.
Host phase test: g++ -std=c++17 -I. docs/walk01/test_walk01.cpp -o walktest && ./walktest
No Windows play test was possible on the build host.
