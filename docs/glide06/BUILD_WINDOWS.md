# Build Exult on Windows (MSYS2 UCRT64)

Use a genuine git checkout, not a bare source ZIP, because the upstream
makefile generates gitinfo.h from the repository metadata.

1. Install MSYS2 from https://www.msys2.org/ and open **MSYS2 UCRT64**
   from the Start menu (not the plain MSYS shell).
2. Run `pacman -Syu`. If asked to close the shell, reopen UCRT64 and run
   the command again.
3. Install the build dependencies, following the package list in the
   pinned upstream README.windows and ci-windows.yml. In UCRT64:

```sh
pacman -S --needed base-devel git make zip bison flex dos2unix \
  ${MINGW_PACKAGE_PREFIX}-toolchain \
  ${MINGW_PACKAGE_PREFIX}-binutils \
  ${MINGW_PACKAGE_PREFIX}-ntldd \
  ${MINGW_PACKAGE_PREFIX}-pkgconf \
  ${MINGW_PACKAGE_PREFIX}-sdl3 \
  ${MINGW_PACKAGE_PREFIX}-fluidsynth \
  ${MINGW_PACKAGE_PREFIX}-libtimidity \
  ${MINGW_PACKAGE_PREFIX}-libogg \
  ${MINGW_PACKAGE_PREFIX}-libvorbis \
  ${MINGW_PACKAGE_PREFIX}-munt-mt32emu \
  ${MINGW_PACKAGE_PREFIX}-libpng \
  ${MINGW_PACKAGE_PREFIX}-zlib \
  ${MINGW_PACKAGE_PREFIX}-sdl3-image \
  ${MINGW_PACKAGE_PREFIX}-gtk3 \
  ${MINGW_PACKAGE_PREFIX}-libxml2 \
  ${MINGW_PACKAGE_PREFIX}-freetype \
  ${MINGW_PACKAGE_PREFIX}-icu
```

Accept the default compiler group selection when prompted. Exult Studio's
headers are included because the game makefile also enables its engine
integration; this command does not build Studio or GIMP.

4. From the source repository root build and install the executable and
   its data files and DLLs in a dedicated test folder.

```sh
make -j4 -f Makefile.mingw U7PATH=C:/ExultCompare/GLIDE06-test install
```

Use the same UCRT64 setup to compile the comparison pull request so
toolchain and linked features match. Do not install over the original
working Exult. The source EXE reports the normal upstream version by
default; pass `VERSION=1.13.1git-GLIDE06-TARGET-CADENCE` to make if
you want a distinct version label for ours.

This is the build method documented in the checked-in Exult source;
this exact native MSYS2 invocation has not been run on the build host.
The previous live-tested binary used a successful offline Linux
cross-build instead.

## Pull request #1119 for comparison

```sh
mkdir -p /c/ExultCompare
cd /c/ExultCompare
git clone https://github.com/exult/exult.git pr1119-src
cd pr1119-src
git fetch origin pull/1119/head:pr-1119
git switch pr-1119
git rev-parse HEAD
make -j4 -f Makefile.mingw U7PATH=C:/ExultCompare/PR1119-test install
```

Run the resulting `C:/ExultCompare/PR1119-test/Exult.exe` in its own
folder. Copy your legally owned Black Gate and Serpent Isle installation
folders into each test directory (or configure their absolute paths).
For PR1119, run `Exult.exe -p` to request portable configuration if that
option is supported by the revision. Keep separate save/config copies
and back them up before starting. Do not distribute any game data.

The PR URL was provided by the tester. Its live source could not be
fetched in the current build environment. These commands check out the
PR's head from GitHub on your PC; the actual revision and success of its
build must be verified there.
