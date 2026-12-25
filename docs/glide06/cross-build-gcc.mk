CROSS ?= $(abspath ../cross)
TOOLCHAIN ?= $(CROSS)/llvm-mingw-20261215-ucrt-ubuntu-22.04-x86_64
SYSROOT ?= $(CROSS)/sysroot/clang64
CXX := $(TOOLCHAIN)/bin/x86_64-w64-mingw32-clang++
CC := $(TOOLCHAIN)/bin/x86_64-w64-mingw32-clang
RC := $(TOOLCHAIN)/bin/x86_64-w64-mingw32-windres
CPPFLAGS := -DVERSION=\"1.13.1git-GLIDE06-TARGET-CADENCE\" -DEXULT_DATADIR=\"data\" -DNOMINMAX=1 -D_USE_MATH_DEFINES -DHAVE_NETDB_H=0 -DHAVE_SYS_TYPES_H=1 -DHAVE_SYS_TIME_H=1 -DHAVE_SYS_SOCKET_H=0 -DHAVE_SNPRINTF -DUSE_FMOPL_MIDI -DUSE_MT32EMU_MIDI -DUSE_TIMIDITY_MIDI -DUSE_EXULTSTUDIO -DHAVE_PNG_H -DHAVE_ZIP_SUPPORT -DHAVE_GETOPT_LONG -DUSE_HQ2X_SCALER -DUSE_HQ3X_SCALER -DUSE_HQ4X_SCALER -DUSE_XBR_SCALER -I. -Iaudio -Iaudio/midi_drivers -Iconf -Idata -Ifiles -Ifiles/zip -Igamemgr -Igumps -Iheaders -Iimagewin -Iios/include -Iobjs -Ipathfinder -Iserver -Ishapes -Itools -Iusecode -Itools/compiler -Itools/ucxt/include -Imapedit -Ishapes/shapeinf -I$(SHIM) -isystem $(SYSROOT)/include
CXXFLAGS := -std=c++17 -O2 -MMD -MP -march=x86-64 -mms-bitfields
CFLAGS := -O2 -MMD -MP
LIBS := -L$(SYSROOT)/lib -lmingw32 -lSDL3 -lmt32emu -lpng -lz -lvorbisfile -lvorbis -logg -ldsound -luuid -lole32 -lwinmm -lws2_32 -ldbghelp -lpsapi -lshlwapi -lshell32 -lversion -luser32 -lgdi32 -static-libgcc -static-libstdc++ -Wl,-Bstatic,--whole-archive -lwinpthread -Wl,--no-whole-archive,-Bdynamic -mwindows
OBJS := $(CROSS)/obj/actions.o $(CROSS)/obj/actorio.o $(CROSS)/obj/actors.o $(CROSS)/obj/args.o $(CROSS)/obj/browser.o $(CROSS)/obj/cheat.o $(CROSS)/obj/cheat_screen.o $(CROSS)/obj/cheat_screen_actors.o $(CROSS)/obj/combat.o $(CROSS)/obj/dir.o $(CROSS)/obj/drag.o $(CROSS)/obj/effects.o $(CROSS)/obj/exult.o $(CROSS)/obj/exultmenu.o $(CROSS)/obj/game.o $(CROSS)/obj/gameclk.o $(CROSS)/obj/gamedat.o $(CROSS)/obj/gamemap.o $(CROSS)/obj/gamerend.o $(CROSS)/obj/gamewin.o $(CROSS)/obj/istring.o $(CROSS)/obj/keys.o $(CROSS)/obj/keyactions.o $(CROSS)/obj/menulist.o $(CROSS)/obj/monsters.o $(CROSS)/obj/mouse.o $(CROSS)/obj/npcnear.o $(CROSS)/obj/npctime.o $(CROSS)/obj/palette.o $(CROSS)/obj/party.o $(CROSS)/obj/perf.o $(CROSS)/obj/paths.o $(CROSS)/obj/playscene.o $(CROSS)/obj/readnpcs.o $(CROSS)/obj/schedule.o $(CROSS)/obj/shapeid.o $(CROSS)/obj/touchui.o $(CROSS)/obj/tqueue.o $(CROSS)/obj/txtscroll.o $(CROSS)/obj/verify.o $(CROSS)/obj/version.o $(CROSS)/obj/pathfinder/Astar.o $(CROSS)/obj/pathfinder/path.o $(CROSS)/obj/pathfinder/PathFinder.o $(CROSS)/obj/pathfinder/Zombie.o $(CROSS)/obj/conf/Configuration.o $(CROSS)/obj/conf/XMLEntity.o $(CROSS)/obj/audio/Audio.o $(CROSS)/obj/audio/conv.o $(CROSS)/obj/audio/Midi.o $(CROSS)/obj/audio/soundtest.o $(CROSS)/obj/audio/AudioChannel.o $(CROSS)/obj/audio/AudioMixer.o $(CROSS)/obj/audio/AudioSample.o $(CROSS)/obj/audio/OggAudioSample.o $(CROSS)/obj/audio/RawAudioSample.o $(CROSS)/obj/audio/VocAudioSample.o $(CROSS)/obj/audio/WavAudioSample.o $(CROSS)/obj/audio/midi_drivers/ALSAMidiDriver.o $(CROSS)/obj/audio/midi_drivers/CoreAudioMidiDriver.o $(CROSS)/obj/audio/midi_drivers/CoreMidiDriver.o $(CROSS)/obj/audio/midi_drivers/UnixSeqMidiDriver.o $(CROSS)/obj/audio/midi_drivers/FluidSynthMidiDriver.o $(CROSS)/obj/audio/midi_drivers/fmopl.o $(CROSS)/obj/audio/midi_drivers/FMOplMidiDriver.o $(CROSS)/obj/audio/midi_drivers/LowLevelMidiDriver.o $(CROSS)/obj/audio/midi_drivers/MidiDriver.o $(CROSS)/obj/audio/midi_drivers/MT32EmuMidiDriver.o $(CROSS)/obj/audio/midi_drivers/TimidityMidiDriver.o $(CROSS)/obj/audio/midi_drivers/WindowsMidiDriver.o $(CROSS)/obj/audio/midi_drivers/XMidiEventList.o $(CROSS)/obj/audio/midi_drivers/XMidiFile.o $(CROSS)/obj/audio/midi_drivers/XMidiSequence.o $(CROSS)/obj/audio/midi_drivers/timidity/timidity.o $(CROSS)/obj/audio/midi_drivers/timidity/timidity_common.o $(CROSS)/obj/audio/midi_drivers/timidity/timidity_controls.o $(CROSS)/obj/audio/midi_drivers/timidity/timidity_filter.o $(CROSS)/obj/audio/midi_drivers/timidity/timidity_instrum.o $(CROSS)/obj/audio/midi_drivers/timidity/timidity_mix.o $(CROSS)/obj/audio/midi_drivers/timidity/timidity_output.o $(CROSS)/obj/audio/midi_drivers/timidity/timidity_playmidi.o $(CROSS)/obj/audio/midi_drivers/timidity/timidity_readmidi.o $(CROSS)/obj/audio/midi_drivers/timidity/timidity_resample.o $(CROSS)/obj/audio/midi_drivers/timidity/timidity_sdl_a.o $(CROSS)/obj/audio/midi_drivers/timidity/timidity_sdl_c.o $(CROSS)/obj/audio/midi_drivers/timidity/timidity_tables.o $(CROSS)/obj/flic/playfli.o $(CROSS)/obj/files/crc.o $(CROSS)/obj/files/Flat.o $(CROSS)/obj/files/Flex.o $(CROSS)/obj/files/IFF.o $(CROSS)/obj/files/listfiles.o $(CROSS)/obj/files/msgfile.o $(CROSS)/obj/files/Table.o $(CROSS)/obj/files/U7file.o $(CROSS)/obj/files/U7fileman.o $(CROSS)/obj/files/U7obj.o $(CROSS)/obj/files/utils.o $(CROSS)/obj/files/sha1/sha1.o $(CROSS)/obj/files/sdlrwopsstreambuf.o $(CROSS)/obj/files/sdlrwopsistream.o $(CROSS)/obj/files/sdlrwopsostream.o $(CROSS)/obj/gamemgr/bggame.o $(CROSS)/obj/gamemgr/devgame.o $(CROSS)/obj/gamemgr/modmgr.o $(CROSS)/obj/gamemgr/sigame.o $(CROSS)/obj/gumps/Actor_gump.o $(CROSS)/obj/gumps/AudioOptions_gump.o $(CROSS)/obj/gumps/Book_gump.o $(CROSS)/obj/gumps/GameEngineOptions_gump.o $(CROSS)/obj/gumps/CombatStats_gump.o $(CROSS)/obj/gumps/Dynamic_container_gump.o $(CROSS)/obj/gumps/Dynamic_button.o $(CROSS)/obj/gumps/Dynamic_text_widget.o $(CROSS)/obj/gumps/Dynamic_shape_widget.o $(CROSS)/obj/gumps/Dynamic_slider.o $(CROSS)/obj/gumps/Enabled_button.o $(CROSS)/obj/gumps/Face_button.o $(CROSS)/obj/gumps/Face_stats.o $(CROSS)/obj/gumps/File_gump.o $(CROSS)/obj/gumps/Gamemenu_gump.o $(CROSS)/obj/gumps/GameDisplayOptions_gump.o $(CROSS)/obj/gumps/Mixer_gump.o $(CROSS)/obj/gumps/Modal_gump.o $(CROSS)/obj/gumps/Gump.o $(CROSS)/obj/gumps/Gump_button.o $(CROSS)/obj/gumps/Gump_manager.o $(CROSS)/obj/gumps/Gump_widget.o $(CROSS)/obj/gumps/Gump_ToggleButton.o $(CROSS)/obj/gumps/ShortcutBar_gump.o $(CROSS)/obj/gumps/ItemMenu_gump.o $(CROSS)/obj/gumps/Jawbone_gump.o $(CROSS)/obj/gumps/misc_buttons.o $(CROSS)/obj/gumps/Newfile_gump.o $(CROSS)/obj/gumps/Notebook_gump.o $(CROSS)/obj/gumps/Paperdoll_gump.o $(CROSS)/obj/gumps/Scroll_gump.o $(CROSS)/obj/gumps/Sign_gump.o $(CROSS)/obj/gumps/Slider_gump.o $(CROSS)/obj/gumps/Slider_widget.o $(CROSS)/obj/gumps/Spellbook_gump.o $(CROSS)/obj/gumps/Stats_gump.o $(CROSS)/obj/gumps/Text_button.o $(CROSS)/obj/gumps/Text_gump.o $(CROSS)/obj/gumps/InputOptions_gump.o $(CROSS)/obj/gumps/UIOptions_gump.o $(CROSS)/obj/gumps/VideoOptions_gump.o $(CROSS)/obj/gumps/Yesno_gump.o $(CROSS)/obj/gumps/StringList_widget.o $(CROSS)/obj/gumps/AdvancedOptions_gump.o $(CROSS)/obj/gumps/ConfigSetting_widget.o $(CROSS)/obj/gumps/DropDown_widget.o $(CROSS)/obj/gumps/Scrollable_widget.o $(CROSS)/obj/objs/animate.o $(CROSS)/obj/objs/barge.o $(CROSS)/obj/objs/chunks.o $(CROSS)/obj/objs/chunkter.o $(CROSS)/obj/objs/contain.o $(CROSS)/obj/objs/egg.o $(CROSS)/obj/objs/iregobjs.o $(CROSS)/obj/objs/jawbone.o $(CROSS)/obj/objs/mappatch.o $(CROSS)/obj/objs/objnames.o $(CROSS)/obj/objs/objs.o $(CROSS)/obj/objs/spellbook.o $(CROSS)/obj/objs/virstone.o $(CROSS)/obj/shapes/font.o $(CROSS)/obj/shapes/font_map.o $(CROSS)/obj/shapes/fontvga.o $(CROSS)/obj/shapes/items.o $(CROSS)/obj/shapes/miscinf.o $(CROSS)/obj/shapes/shapeinf.o $(CROSS)/obj/shapes/shapevga.o $(CROSS)/obj/shapes/u7drag.o $(CROSS)/obj/shapes/vgafile.o $(CROSS)/obj/shapes/shapeinf/ammoinf.o $(CROSS)/obj/shapes/shapeinf/aniinf.o $(CROSS)/obj/shapes/shapeinf/armorinf.o $(CROSS)/obj/shapes/shapeinf/bodyinf.o $(CROSS)/obj/shapes/shapeinf/continf.o $(CROSS)/obj/shapes/shapeinf/effhpinf.o $(CROSS)/obj/shapes/shapeinf/expinf.o $(CROSS)/obj/shapes/shapeinf/frnameinf.o $(CROSS)/obj/shapes/shapeinf/frflags.o $(CROSS)/obj/shapes/shapeinf/frusefun.o $(CROSS)/obj/shapes/shapeinf/gumpinf.o $(CROSS)/obj/shapes/shapeinf/lightinf.o $(CROSS)/obj/shapes/shapeinf/monstinf.o $(CROSS)/obj/shapes/shapeinf/npcdollinf.o $(CROSS)/obj/shapes/shapeinf/objdollinf.o $(CROSS)/obj/shapes/shapeinf/sfxinf.o $(CROSS)/obj/shapes/shapeinf/warminf.o $(CROSS)/obj/shapes/shapeinf/weaponinf.o $(CROSS)/obj/imagewin/ibuf8.o $(CROSS)/obj/imagewin/imagebuf.o $(CROSS)/obj/imagewin/imagewin.o $(CROSS)/obj/imagewin/iwin8.o $(CROSS)/obj/imagewin/save_screenshot.o $(CROSS)/obj/imagewin/scale_2x.o $(CROSS)/obj/imagewin/scale_2xSaI.o $(CROSS)/obj/imagewin/scale_bilinear.o $(CROSS)/obj/imagewin/scale_hq2x.o $(CROSS)/obj/imagewin/scale_hq3x.o $(CROSS)/obj/imagewin/scale_hq4x.o $(CROSS)/obj/imagewin/scale_xbr.o $(CROSS)/obj/imagewin/scale_interlace.o $(CROSS)/obj/imagewin/scale_point.o $(CROSS)/obj/imagewin/BilinearScaler.o $(CROSS)/obj/imagewin/BilinearScalerInternal_2x.o $(CROSS)/obj/imagewin/BilinearScalerInternal_Arb.o $(CROSS)/obj/imagewin/BilinearScalerInternal_X1Y12.o $(CROSS)/obj/imagewin/BilinearScalerInternal_X2Y24.o $(CROSS)/obj/imagewin/PointScaler.o $(CROSS)/obj/usecode/debugserver.o $(CROSS)/obj/usecode/ucdebugging.o $(CROSS)/obj/usecode/ucserial.o $(CROSS)/obj/usecode/conversation.o $(CROSS)/obj/usecode/intrinsics.o $(CROSS)/obj/usecode/keyring.o $(CROSS)/obj/usecode/stackframe.o $(CROSS)/obj/usecode/ucdisasm.o $(CROSS)/obj/usecode/ucfunction.o $(CROSS)/obj/usecode/ucinternal.o $(CROSS)/obj/usecode/ucmachine.o $(CROSS)/obj/usecode/ucsched.o $(CROSS)/obj/usecode/ucsymtbl.o $(CROSS)/obj/usecode/useval.o $(CROSS)/obj/files/zip/zip.o $(CROSS)/obj/files/zip/unzip.o $(CROSS)/obj/server/objserial.o $(CROSS)/obj/server/servemsg.o $(CROSS)/obj/server/server.o $(CROSS)/obj/server/servewin32.o $(CROSS)/obj/exultico.o $(CROSS)/obj/win32/crash.o
.PHONY: all
all: $(CROSS)/Exult.exe
$(CROSS)/Exult.exe: $(OBJS)
	$(CXX) -o $@ $(OBJS) $(LIBS)
$(CROSS)/obj/actions.o: actions.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/actorio.o: actorio.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/actors.o: actors.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/args.o: args.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/browser.o: browser.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/cheat.o: cheat.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/cheat_screen.o: cheat_screen.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/cheat_screen_actors.o: cheat_screen_actors.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/combat.o: combat.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/dir.o: dir.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/drag.o: drag.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/effects.o: effects.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/exult.o: exult.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/exultmenu.o: exultmenu.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/game.o: game.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gameclk.o: gameclk.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gamedat.o: gamedat.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gamemap.o: gamemap.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gamerend.o: gamerend.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gamewin.o: gamewin.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/istring.o: istring.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/keys.o: keys.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/keyactions.o: keyactions.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/menulist.o: menulist.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/monsters.o: monsters.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/mouse.o: mouse.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/npcnear.o: npcnear.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/npctime.o: npctime.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/palette.o: palette.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/party.o: party.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/perf.o: perf.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/paths.o: paths.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/playscene.o: playscene.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/readnpcs.o: readnpcs.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/schedule.o: schedule.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/shapeid.o: shapeid.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/touchui.o: touchui.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/tqueue.o: tqueue.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/txtscroll.o: txtscroll.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/verify.o: verify.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/version.o: version.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/pathfinder/Astar.o: pathfinder/Astar.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/pathfinder/path.o: pathfinder/path.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/pathfinder/PathFinder.o: pathfinder/PathFinder.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/pathfinder/Zombie.o: pathfinder/Zombie.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/conf/Configuration.o: conf/Configuration.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/conf/XMLEntity.o: conf/XMLEntity.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/audio/Audio.o: audio/Audio.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/audio/conv.o: audio/conv.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/audio/Midi.o: audio/Midi.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/audio/soundtest.o: audio/soundtest.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/audio/AudioChannel.o: audio/AudioChannel.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/audio/AudioMixer.o: audio/AudioMixer.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/audio/AudioSample.o: audio/AudioSample.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/audio/OggAudioSample.o: audio/OggAudioSample.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/audio/RawAudioSample.o: audio/RawAudioSample.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/audio/VocAudioSample.o: audio/VocAudioSample.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/audio/WavAudioSample.o: audio/WavAudioSample.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/audio/midi_drivers/ALSAMidiDriver.o: audio/midi_drivers/ALSAMidiDriver.cpp
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/audio/midi_drivers/CoreAudioMidiDriver.o: audio/midi_drivers/CoreAudioMidiDriver.cpp
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/audio/midi_drivers/CoreMidiDriver.o: audio/midi_drivers/CoreMidiDriver.cpp
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/audio/midi_drivers/UnixSeqMidiDriver.o: audio/midi_drivers/UnixSeqMidiDriver.cpp
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/audio/midi_drivers/FluidSynthMidiDriver.o: audio/midi_drivers/FluidSynthMidiDriver.cpp
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/audio/midi_drivers/fmopl.o: audio/midi_drivers/fmopl.cpp
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/audio/midi_drivers/FMOplMidiDriver.o: audio/midi_drivers/FMOplMidiDriver.cpp
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/audio/midi_drivers/LowLevelMidiDriver.o: audio/midi_drivers/LowLevelMidiDriver.cpp
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/audio/midi_drivers/MidiDriver.o: audio/midi_drivers/MidiDriver.cpp
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/audio/midi_drivers/MT32EmuMidiDriver.o: audio/midi_drivers/MT32EmuMidiDriver.cpp
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/audio/midi_drivers/TimidityMidiDriver.o: audio/midi_drivers/TimidityMidiDriver.cpp
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/audio/midi_drivers/WindowsMidiDriver.o: audio/midi_drivers/WindowsMidiDriver.cpp
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/audio/midi_drivers/XMidiEventList.o: audio/midi_drivers/XMidiEventList.cpp
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/audio/midi_drivers/XMidiFile.o: audio/midi_drivers/XMidiFile.cpp
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/audio/midi_drivers/XMidiSequence.o: audio/midi_drivers/XMidiSequence.cpp
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/audio/midi_drivers/timidity/timidity.o: audio/midi_drivers/timidity/timidity.cpp
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/audio/midi_drivers/timidity/timidity_common.o: audio/midi_drivers/timidity/timidity_common.cpp
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/audio/midi_drivers/timidity/timidity_controls.o: audio/midi_drivers/timidity/timidity_controls.cpp
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/audio/midi_drivers/timidity/timidity_filter.o: audio/midi_drivers/timidity/timidity_filter.cpp
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/audio/midi_drivers/timidity/timidity_instrum.o: audio/midi_drivers/timidity/timidity_instrum.cpp
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/audio/midi_drivers/timidity/timidity_mix.o: audio/midi_drivers/timidity/timidity_mix.cpp
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/audio/midi_drivers/timidity/timidity_output.o: audio/midi_drivers/timidity/timidity_output.cpp
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/audio/midi_drivers/timidity/timidity_playmidi.o: audio/midi_drivers/timidity/timidity_playmidi.cpp
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/audio/midi_drivers/timidity/timidity_readmidi.o: audio/midi_drivers/timidity/timidity_readmidi.cpp
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/audio/midi_drivers/timidity/timidity_resample.o: audio/midi_drivers/timidity/timidity_resample.cpp
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/audio/midi_drivers/timidity/timidity_sdl_a.o: audio/midi_drivers/timidity/timidity_sdl_a.cpp
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/audio/midi_drivers/timidity/timidity_sdl_c.o: audio/midi_drivers/timidity/timidity_sdl_c.cpp
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/audio/midi_drivers/timidity/timidity_tables.o: audio/midi_drivers/timidity/timidity_tables.cpp
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/flic/playfli.o: flic/playfli.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/files/crc.o: files/crc.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/files/Flat.o: files/Flat.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/files/Flex.o: files/Flex.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/files/IFF.o: files/IFF.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/files/listfiles.o: files/listfiles.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/files/msgfile.o: files/msgfile.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/files/Table.o: files/Table.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/files/U7file.o: files/U7file.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/files/U7fileman.o: files/U7fileman.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/files/U7obj.o: files/U7obj.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/files/utils.o: files/utils.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/files/sha1/sha1.o: files/sha1/sha1.cpp
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/files/sdlrwopsstreambuf.o: files/sdlrwopsstreambuf.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/files/sdlrwopsistream.o: files/sdlrwopsistream.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/files/sdlrwopsostream.o: files/sdlrwopsostream.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gamemgr/bggame.o: gamemgr/bggame.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gamemgr/devgame.o: gamemgr/devgame.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gamemgr/modmgr.o: gamemgr/modmgr.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gamemgr/sigame.o: gamemgr/sigame.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gumps/Actor_gump.o: gumps/Actor_gump.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gumps/AudioOptions_gump.o: gumps/AudioOptions_gump.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gumps/Book_gump.o: gumps/Book_gump.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gumps/GameEngineOptions_gump.o: gumps/GameEngineOptions_gump.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gumps/CombatStats_gump.o: gumps/CombatStats_gump.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gumps/Dynamic_container_gump.o: gumps/Dynamic_container_gump.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gumps/Dynamic_button.o: gumps/Dynamic_button.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gumps/Dynamic_text_widget.o: gumps/Dynamic_text_widget.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gumps/Dynamic_shape_widget.o: gumps/Dynamic_shape_widget.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gumps/Dynamic_slider.o: gumps/Dynamic_slider.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gumps/Enabled_button.o: gumps/Enabled_button.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gumps/Face_button.o: gumps/Face_button.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gumps/Face_stats.o: gumps/Face_stats.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gumps/File_gump.o: gumps/File_gump.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gumps/Gamemenu_gump.o: gumps/Gamemenu_gump.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gumps/GameDisplayOptions_gump.o: gumps/GameDisplayOptions_gump.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gumps/Mixer_gump.o: gumps/Mixer_gump.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gumps/Modal_gump.o: gumps/Modal_gump.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gumps/Gump.o: gumps/Gump.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gumps/Gump_button.o: gumps/Gump_button.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gumps/Gump_manager.o: gumps/Gump_manager.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gumps/Gump_widget.o: gumps/Gump_widget.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gumps/Gump_ToggleButton.o: gumps/Gump_ToggleButton.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gumps/ShortcutBar_gump.o: gumps/ShortcutBar_gump.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gumps/ItemMenu_gump.o: gumps/ItemMenu_gump.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gumps/Jawbone_gump.o: gumps/Jawbone_gump.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gumps/misc_buttons.o: gumps/misc_buttons.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gumps/Newfile_gump.o: gumps/Newfile_gump.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gumps/Notebook_gump.o: gumps/Notebook_gump.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gumps/Paperdoll_gump.o: gumps/Paperdoll_gump.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gumps/Scroll_gump.o: gumps/Scroll_gump.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gumps/Sign_gump.o: gumps/Sign_gump.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gumps/Slider_gump.o: gumps/Slider_gump.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gumps/Slider_widget.o: gumps/Slider_widget.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gumps/Spellbook_gump.o: gumps/Spellbook_gump.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gumps/Stats_gump.o: gumps/Stats_gump.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gumps/Text_button.o: gumps/Text_button.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gumps/Text_gump.o: gumps/Text_gump.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gumps/InputOptions_gump.o: gumps/InputOptions_gump.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gumps/UIOptions_gump.o: gumps/UIOptions_gump.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gumps/VideoOptions_gump.o: gumps/VideoOptions_gump.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gumps/Yesno_gump.o: gumps/Yesno_gump.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gumps/StringList_widget.o: gumps/StringList_widget.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gumps/AdvancedOptions_gump.o: gumps/AdvancedOptions_gump.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gumps/ConfigSetting_widget.o: gumps/ConfigSetting_widget.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gumps/DropDown_widget.o: gumps/DropDown_widget.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/gumps/Scrollable_widget.o: gumps/Scrollable_widget.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/objs/animate.o: objs/animate.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/objs/barge.o: objs/barge.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/objs/chunks.o: objs/chunks.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/objs/chunkter.o: objs/chunkter.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/objs/contain.o: objs/contain.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/objs/egg.o: objs/egg.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/objs/iregobjs.o: objs/iregobjs.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/objs/jawbone.o: objs/jawbone.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/objs/mappatch.o: objs/mappatch.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/objs/objnames.o: objs/objnames.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/objs/objs.o: objs/objs.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/objs/spellbook.o: objs/spellbook.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/objs/virstone.o: objs/virstone.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/shapes/font.o: shapes/font.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/shapes/font_map.o: shapes/font_map.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/shapes/fontvga.o: shapes/fontvga.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/shapes/items.o: shapes/items.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/shapes/miscinf.o: shapes/miscinf.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/shapes/shapeinf.o: shapes/shapeinf.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/shapes/shapevga.o: shapes/shapevga.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/shapes/u7drag.o: shapes/u7drag.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/shapes/vgafile.o: shapes/vgafile.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/shapes/shapeinf/ammoinf.o: shapes/shapeinf/ammoinf.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/shapes/shapeinf/aniinf.o: shapes/shapeinf/aniinf.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/shapes/shapeinf/armorinf.o: shapes/shapeinf/armorinf.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/shapes/shapeinf/bodyinf.o: shapes/shapeinf/bodyinf.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/shapes/shapeinf/continf.o: shapes/shapeinf/continf.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/shapes/shapeinf/effhpinf.o: shapes/shapeinf/effhpinf.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/shapes/shapeinf/expinf.o: shapes/shapeinf/expinf.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/shapes/shapeinf/frnameinf.o: shapes/shapeinf/frnameinf.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/shapes/shapeinf/frflags.o: shapes/shapeinf/frflags.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/shapes/shapeinf/frusefun.o: shapes/shapeinf/frusefun.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/shapes/shapeinf/gumpinf.o: shapes/shapeinf/gumpinf.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/shapes/shapeinf/lightinf.o: shapes/shapeinf/lightinf.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/shapes/shapeinf/monstinf.o: shapes/shapeinf/monstinf.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/shapes/shapeinf/npcdollinf.o: shapes/shapeinf/npcdollinf.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/shapes/shapeinf/objdollinf.o: shapes/shapeinf/objdollinf.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/shapes/shapeinf/sfxinf.o: shapes/shapeinf/sfxinf.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/shapes/shapeinf/warminf.o: shapes/shapeinf/warminf.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/shapes/shapeinf/weaponinf.o: shapes/shapeinf/weaponinf.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/imagewin/ibuf8.o: imagewin/ibuf8.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/imagewin/imagebuf.o: imagewin/imagebuf.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/imagewin/imagewin.o: imagewin/imagewin.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/imagewin/iwin8.o: imagewin/iwin8.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/imagewin/save_screenshot.o: imagewin/save_screenshot.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/imagewin/scale_2x.o: imagewin/scale_2x.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/imagewin/scale_2xSaI.o: imagewin/scale_2xSaI.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/imagewin/scale_bilinear.o: imagewin/scale_bilinear.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/imagewin/scale_hq2x.o: imagewin/scale_hq2x.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/imagewin/scale_hq3x.o: imagewin/scale_hq3x.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/imagewin/scale_hq4x.o: imagewin/scale_hq4x.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/imagewin/scale_xbr.o: imagewin/scale_xbr.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/imagewin/scale_interlace.o: imagewin/scale_interlace.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/imagewin/scale_point.o: imagewin/scale_point.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/imagewin/BilinearScaler.o: imagewin/BilinearScaler.cpp
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/imagewin/BilinearScalerInternal_2x.o: imagewin/BilinearScalerInternal_2x.cpp
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/imagewin/BilinearScalerInternal_Arb.o: imagewin/BilinearScalerInternal_Arb.cpp
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/imagewin/BilinearScalerInternal_X1Y12.o: imagewin/BilinearScalerInternal_X1Y12.cpp
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/imagewin/BilinearScalerInternal_X2Y24.o: imagewin/BilinearScalerInternal_X2Y24.cpp
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/imagewin/PointScaler.o: imagewin/PointScaler.cpp
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/usecode/debugserver.o: usecode/debugserver.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/usecode/ucdebugging.o: usecode/ucdebugging.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/usecode/ucserial.o: usecode/ucserial.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/usecode/conversation.o: usecode/conversation.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/usecode/intrinsics.o: usecode/intrinsics.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/usecode/keyring.o: usecode/keyring.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/usecode/stackframe.o: usecode/stackframe.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/usecode/ucdisasm.o: usecode/ucdisasm.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/usecode/ucfunction.o: usecode/ucfunction.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/usecode/ucinternal.o: usecode/ucinternal.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/usecode/ucmachine.o: usecode/ucmachine.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/usecode/ucsched.o: usecode/ucsched.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/usecode/ucsymtbl.o: usecode/ucsymtbl.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/usecode/useval.o: usecode/useval.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/files/zip/zip.o: files/zip/zip.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/files/zip/unzip.o: files/zip/unzip.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/server/objserial.o: server/objserial.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/server/servemsg.o: server/servemsg.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/server/server.o: server/server.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/server/servewin32.o: server/servewin32.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
$(CROSS)/obj/exultico.o: win32/exultico.rc win32/exult.ico win32/exult.exe.manifest
	$(RC) --include-dir win32 --preprocessor=$(CC) --preprocessor-arg=-E --preprocessor-arg=-xc --preprocessor-arg=-DRC_INVOKED win32/exultico.rc $@
$(CROSS)/obj/win32/crash.o: win32/crash.cc
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@
-include $(OBJS:.o=.d)

$(CROSS)/obj/files/utils.o: CPPFLAGS += -DPORTABLE_EXULT_WIN32
