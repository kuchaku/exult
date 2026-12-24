EXULT GLIDE06 — AUTHORITATIVE SOURCE HANDOFF (2026-12-24)
========================================================
Use exactly the uploaded working runtime named:
  Exult 60 FPS Glide - Copy.zip
Do not replace it with any earlier executable, repackaged distribution,
or binary-patched candidate. The uploaded executable is identical to the
normal GCC source build from which this source snapshot was recovered.
Its SHA-256 begins 646d40cb08be55e0. See reproduction/REFERENCE_RUNTIME_SHA256.txt
for complete hashes. The full ZIP is the authoritative gameplay baseline,
not just the EXE. Keep its existing DLLs, data files and glide06.cfg.
The user reported that spellbook and carpet work and no other bugs are known.
The later repackaging had a different configuration and DLL set. The cause
of the regression has not been isolated; no gameplay changes are made here.

WHAT TO UPLOAD TO GITHUB
Only apply GLIDE06_AUTHORITATIVE.patch to your Exult fork's pinned upstream
revision. The source/ directory is the full Exult engine source for review
and is already patched. Do not apply the patch to that directory. Do not
upload your working runtime ZIP, proprietary Ultima game assets, saves,
DLLs, or unrelated experimental builds. No executables are in this handoff.

1. On GitHub visit https://github.com/exult/exult and click Fork.
2. Extract THIS source ZIP to C:\ExultCompare\handoff (the patch should
   be directly inside that folder). Open Git Bash. Replace YOUR_USERNAME:

   mkdir -p /c/ExultCompare
   cd /c/ExultCompare
   git clone https://github.com/YOUR_USERNAME/exult.git glide06-authoritative-src
   cd glide06-authoritative-src
   git switch -c glide06-authoritative 2d5a9a245055f950e33119ddef3ac03a2280189a
   git apply --check /c/ExultCompare/handoff/GLIDE06_AUTHORITATIVE.patch
   git apply /c/ExultCompare/handoff/GLIDE06_AUTHORITATIVE.patch
   git status --short
   git add -A
   git commit -m "Experimental GLIDE06 motion presentation and carpet cadence"
   git push -u origin glide06-authoritative

   Stop if the pinned commit or patch check fails. Do not force apply.
   Share https://github.com/YOUR_USERNAME/exult/tree/glide06-authoritative
   with the Exult developers. This is a cumulative experimental branch,
   not a claim that the patch is merge-ready or presentation-hook-only.
   The upstream revision came from the supplied snapshot and build records;
   the patch is checked against that snapshot, not a live upstream checkout.

BUILD FROM SOURCE (OPTIONAL; NO NEED TO REBUILD THE WORKING GAME)
The actual GCC build recipe is included in source/docs/glide06/cross-build-gcc.mk.
For a normal source rebuild matching its compiler/dependency choices, use
reproduction/BUILD_EXACT_SOURCE.sh on Linux x86_64/WSL2 with the same existing
exult-build-kit and exult-win-build-kit, extracted separately. See
reproduction/README.txt. The standard Windows MSYS2 method is described in
source/docs/glide06/BUILD_WINDOWS.md; that is a different toolchain/build.

COMPARE THE OTHER DEVELOPER'S PR #1119 (OPTIONAL)
Use the existing working runtime for GLIDE06. For PR1119 only, install
MSYS2, open the UCRT64 shell, run pacman -Syu until up to date, and run:
    bash /c/ExultCompare/handoff/BUILD_PR1119.sh
It builds to a separate C:\ExultCompare\PR1119-test folder; it does not
modify the working version. The PR build could not be executed here.
Keep separate, backed-up game/save folders and equal settings for comparison.

No GitHub repository has been modified or published by this handoff.
