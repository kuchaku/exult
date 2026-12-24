NORMAL BUILD REPRODUCTION
=========================
This package is source-only. It is not a new gameplay build. In particular,
never install a new executable over the already working runtime just because
it compiled successfully.

The original Windows x64 EXE was built using GCC 13 POSIX MinGW-w64 from the
existing user-supplied offline exult-build-kit directory, and development
headers/libraries from exult-win-build-kit/deps. This compile uses SDL3,
static C++ runtime/Winpthread and bundled MIDI options; FluidSynth is not
included in this particular compile because its development libs were not
available. The code does not remove FluidSynth from upstream builds.

Extract both original offline build kits separately on an x86_64 Linux/WSL2
filesystem (preserve permissions and symlinks). Use paths without spaces.
From this directory, in bash, run:

  bash BUILD_EXACT_SOURCE.sh /path/to/exult-build-kit /path/to/exult-win-build-kit /path/to/new-build

The script refuses to overwrite existing output. It uses the supplied exact
engine snapshot and ten actual generated resource headers. It creates a
fresh source copy and invokes the regular compiler/linker. It does not
patch a PE executable, disable security software, download anything, or
install files into the real game folder. The output has its own build log.
Timestamps and compiler/linker metadata can change even with identical code.

For reproducing play conditions, the reference is the complete uploaded ZIP,
including the specific glide06.cfg, SDL3.dll, libiconv-2.dll, additional DLLs,
three Exult FLX data archives, and your own game installation. Do not replace
these with guessed defaults. REFERENCE_RUNTIME_SHA256.txt records runtime
identities, not personal saves or commercial game-file contents. No actual
runtime package is redistributed here. The working user-supplied ZIP remains
unchanged. The source on GitHub should be the engine patch, not this private
runtime reference or the game files.
