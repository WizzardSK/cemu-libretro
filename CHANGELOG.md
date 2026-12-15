# Changelog of the libretro core

What changed in the libretro core of this fork, newest first. Changes that come with a merge of upstream Cemu are in upstream's own history; a merge is noted here with the upstream version it brought in.

## December 2026

- Each game remembers the amiibo it was last tapped with (`system/Cemu/amiibo_last.txt`): when the game starts it is the selected amiibo again and a Disc Control entry, ready for Tap Amiibo, its button or Insert, without picking it again. It is not tapped by itself.
- New option Amiibo > Remove Amiibo takes the amiibo off the GamePad, as lifting the figure would, for games that wait for that; Disc Control's Eject does the same. Amiibo Hold Time has Until Removed, which leaves it on until then (or the next tap).
- Amiibo folders on a large SD card no longer hold up a game's start: only `.bin` files of an amiibo's size (532 to 572 bytes) count, so other systems' disc images are not taken for amiibo; Amiibo Folder looks at most 4 folders deep and for at most 3 seconds, and skips `Android` and hidden folders.
- Merged the original core's translation updates.

## November 2026

- GamePad presses reach games that wait for a press: the core handed the game which buttons were held, but never which were just pressed or released, and never the sticks as direction buttons, as standalone does. Text that moves on with A (Animal Crossing amiibo Festival's welcome) did not, and menus did not move with the stick.
- Controls set up for the stock Cemu core apply again: the core's internal name is back to Cemu, so RetroArch uses the same remaps, input overrides, core options and save folders as for the stock core. It still shows as Nintendo - Wii U (Cemu+Amiibo) and installs next to it as its own file.
- The Tap Amiibo Button shortcut no longer hides every button from the game while its combination is held; it only taps.
- Amiibo that were never given an owner are reported to the game as owned by the account's Mii (new option Owner for amiibo Without One, on by default; off reports an empty owner as standalone Cemu does). Animal Crossing amiibo Festival stopped on its welcome screen with the empty owner. Nothing is written to the amiibo file.
- Amiibo: new category Amiibo with Amiibo Location, Amiibo Folder, Amiibo Letter, Amiibo, Refresh Amiibo List, Tap Amiibo and Tap Amiibo Button. Amiibo are `.bin` dumps, read from `system/Cemu/amiibo/`, from a folder named `amiibo` on internal storage or an SD card (at the top or one folder down), from one next to the loaded game, or from folders listed in `system/Cemu/amiibo_paths.txt`. A folder with more amiibo than RetroArch can list at once is split by first letter, so there is no limit on how many. Picking one while a game runs taps it on the GamePad's NFC reader, the same as standalone Cemu's "Scan NFC tag from file", and the game's data is written back into the file.
- Amiibo can be picked with RetroArch's file browser: Quick Menu > Disc Control > Load New Disc, then any `.bin`; it is tapped, and the amiibo options are left as they are. Amiibo Folder lists only folders that hold amiibo.
- Log System API also logs the amiibo reader (nn_nfp, nfc): each call a title makes to it, for finding where a game waits on an amiibo.
- Amiibo on an SD card can be saved to: Android does not let RetroArch write there, and a game waiting on that write stayed stuck (Animal Crossing amiibo Festival on its welcome screen). An amiibo whose file cannot be written is now used from a copy in `system/Cemu/amiibo_saves/`, kept for next time.
- Games start much faster: the amiibo folders (internal storage, the SD card, the amiibo collection) are read once per game load and on Refresh Amiibo List, not every time the options are set up, which happens several times during a load. The RetroArch log says how long the read took.
- The version (Core Information) ends in `amiibo-<commit>`, and a message with it appears when a game starts, so one build can be told from the next. The newest Android build and its `.info` are published to the `amiibo-latest` release on every push.
- Amiibo Location lists, first, the folder picked in RetroArch's Settings > Directory > File Browser, so the amiibo folder can be chosen with RetroArch's own folder browser and <Use this directory>.
- Amiibo taps reach the game: a tap is made once the menu is closed and the game has started its amiibo reader, instead of while the menu was open, where Cemu's 1.5-second touch could run out before the game looked. New option Amiibo Hold Time (0.5 to 30 seconds, 1.5 by default as in standalone; Animal Crossing amiibo Festival wants 0.5) for how long the amiibo stays on the GamePad.
- The core is named Cemu+Amiibo (Nintendo - Wii U (Cemu+Amiibo)) and built as `cemu_amiibo_libretro`, with `cemu_amiibo_libretro.info`, so it installs next to the stock Cemu core. It keeps using `system/Cemu` and `saves/Cemu`, also when RetroArch sorts saves by core.
- Linux: the memory a game used is freed when it closes, and the rest when the core is unloaded. The console's RAM, the recompiler's lookup table and the code it recompiled stayed in memory until the frontend exited, so a frontend that keeps running between games, such as Kodi, kept about 500 MB more for every Twilight Princess HD session.
- Kodi: a title's graphic packs no longer all start switched on. Kodi answers the graphic pack options, which are declared when the game starts, with an empty value, and the core took any value but "disabled" as on, so every pack was enabled, cheats and HUD-removing mods included. An empty value now counts as unset, and each pack keeps its own default.
- Merged up to upstream Cemu 2.6-411 (b487cb70): Super Smash Bros. for Wii U's intro is in colour again (#32, upstream #2100), texture readback for Color Splash and Xenoblade Chronicles X, memcpy-style texture copies, little-endian indices, the Vulkan async pipeline race, H264 state reset and display reordering cap, nlibcurl and nsysnet rework, and guest and IOSU static data bound to their module's lifetime, so a title's system-area memory is freed when it stops. The core reports upstream's version.

## October 2026

- Linux: content loaded a second time in the same RetroArch, after closing it, no longer crashes RetroArch. The core's OpenSSL read the system's `openssl.cnf`, which loads the pkcs11 engine on many distributions; that system library stays loaded when the core is unloaded and kept pointers into the first copy of the core, so the second load crashed in it. The core's OpenSSL no longer reads the system's config.
- A crash is no longer the core's to end: Cemu's crash handlers still write their crash log to `log.txt`, and then hand the crash to the handler there was before, where they used to end RetroArch at once (`_Exit` on Linux and Android, `exit(0)` on Windows), so the system's crash report (Android's tombstone, Windows Error Reporting) is written and names the fault. Ctrl+C and SIGTERM are left to RetroArch, which the core used to end on them (sco8487).
- New options Controller > Stick Dead Zone (Player 1) and (Players 2-4), 0% to 50%, 25% by default as standalone Cemu. The GamePad's sticks had no dead zone at all, so the slightest touch, or a stick resting a hair off centre, moved the character, while a Pro Controller had Cemu's 25% (demifiend9, Smash 4); now both follow the option, and sticks that rest at the centre can go lower (NNshi).
- Merged up to upstream Cemu 2.6-372 (29f2f1fa): coreinit alarm fixes and the alarm queue functions, recompiler entry speed-up and a function-scanning fix, the GamePad (DRC) audio mix fix, a GX2 flush fix and graphic pack patch-group fixes. The core reports upstream's version.
- GamePad touch screen: a tap or click lands where it is made. The core handed games the position in screen pixels where they expect the touch panel's raw values, as standalone Cemu sends them, so every touch landed in the lower-left corner (NNshi). With a mouse, an arrow cursor now shows over the GamePad picture while it moves, and hides after 3 s without movement or a tap elsewhere; Vulkan and OpenGL (sco8487).
- With the GamePad Screen layout, the picture is handed to RetroArch at the GamePad's own size (854x480, times the Internal Resolution, or a GamePad resolution pack's size) instead of stretched to the TV's 1280x720, so RetroArch's scaling and shaders get the GamePad's pixels. The other layouts stay at the TV's size (NNshi).
- Controller > Rumble Strength goes in steps of 10% (Off, 10% to 100%) instead of 25% (NNshi).
- Vulkan: a title's pipeline cache (`shaderCache/transferable/<title>_vkpipeline.bin`) is closed when the title is closed, instead of when the next one starts, so it is no longer left locked on Windows (NNshi).
- New option Core > Audio Thread (Restart), off by default: RetroArch takes the audio on its own thread and the Wii U's audio runs by the clock, as in standalone Cemu, so it no longer breaks up while a frame is late, during loading or shader compilation (NNshi). With it on, Vertical Sync rather than Audio Sync paces the frames, and RetroArch's audio statistics stay empty.
- Vulkan: no crash when a game's shader finished compiling in the middle of a run of draws. The first draw had skipped while it compiled (Async Shader Compile), and the next one found no descriptor sets and stopped the core on an assert; it now makes them (NNshi, The Wonderful 101).
- Core options rearranged (NNshi): categories System, Graphics, Controller, Title Manager, Core, Logging, then Graphic Packs and Cheats. Video and Shaders are now Graphics, Screen is Controller (with Rumble Strength and GamePad Motion), Content and Convert to WUA are Title Manager, the accounts are under System, and the core's own options (Internal Resolution, Render Ahead One Frame, Reduce BC1 Texture Memory) are under Core. Every option that applies only once the game is started again says (Restart) in its name; Graphic Packs and Cheats say it in the category's.
- CPU Mode, Accurate Shader Multiplication and Precompiled Shaders follow the game profile on Auto, as standalone: Auto used to override the profiles, which set the CPU mode for 27 games and turn accurate multiplication off for Super Mario 3D World, Captain Toad and Xenoblade Chronicles X. Accurate Shader Multiplication now has Auto, the default.
- New option Graphics > Accurate Barriers (Vulkan), standalone's, on by default.
- The Skylanders, Disney Infinity and LEGO Dimensions add-on options are shown only while one of their games is loaded, below all categories.
- Graphics is Graphics (Restart): its options apply once the game is started again, except GX2DrawDone Sync and Accurate Barriers, whose help says they can be toggled during gameplay. An option for one graphics API says which in its name: Precompiled Shaders (OpenGL), Async Shader Compile (Vulkan), Accurate Barriers (Vulkan) (NNshi).
- Vulkan is the default graphics API, as in standalone Cemu (NNshi).
- Upscale Filter and Downscale Filter removed: they acted only on the GamePad picture in the composite screen layouts, never on the TV picture RetroArch scales (NNshi).
- Frame Wait removed: each run waits the whole frame time for the game's frame, as the default did. Waiting 72 % of it made no measurable difference on a PC or a phone (NNshi, sco8487).
- Internal Resolution is no longer hidden while a resolution graphic pack is on (NNshi).
- Show Game FPS is under Core, at the bottom: it shows the game's own frame rate where RetroArch's counter does not (NNshi).
- Options the core hides (the screen layout slots above Number of Screen Layouts) are hidden again right after the options are declared anew, which happens at a game's start; they showed in the menu until another option was changed (NNshi).
- Start Conversion to WUA is also offered for a `.wua` that lacks an installed update or DLC, or has an older version of one: a new `.wua` is written with them. Its help text says which of the three cases it is: the game alone, the game with its update and DLC, or a `.wua` to add them to. An existing file is never replaced; a taken name gets a number after it, where the conversion used to overwrite a `.wua` of the same name (sco8487).
- Sound: each frame hands RetroArch one frame's worth of audio, as other cores do, and more only to work off a backlog. It handed over whatever the game had made by the end of the frame, a different amount every frame, so RetroArch's audio buffer swung between blocking and running dry without settling (NNshi).
- Sound: the game's audio frames are made at the console's pace, one every 3 ms, and faster only to catch up. At 30 fps each frame's 33 ms of audio was made in a 19 ms burst followed by a 14 ms gap, so streaming voices were fed unevenly, with pops and crackles standalone Cemu does not have (NNshi, Wind Waker HD).
### Upstream

- Merged up to upstream Cemu 2.6-356 (aa20e2f8), after the merge of 3 October (32e6628a, Latte shader and texture fixes). The core reports upstream's version.

### Sound and pads

- GamePad Motion option (System, off by default as in standalone): the GamePad's gyroscope and accelerometer come from the sensors RetroArch reads on port 1, for games that aim or steer by tilting the GamePad. On Linux with the udev controller driver, a DualSense or DualShock 4 needs its motion sensors device made readable; the README has the rule (tested by Shoegzer, Splatoon with a DualSense).
- Audio Channels (System): Mono, Stereo or Surround 5.1 - what the console reports for the TV and AX mixes for. 5.1 goes to RetroArch's multi-channel output.
- Rumble through RetroArch's rumble interface, and a Pro Controller on port 1.

### Picture

- Internal Resolution as multiples of the game's own resolution (0.25x to 3x), with 16:9 render targets kept 16:9. The largest picture RetroArch is told to expect grows with it.
- The frame rate is always the graphic packs'; there is no Frame Rate option.
- A 30 fps game is reported to RetroArch as 30 fps: the core follows the game's own swap interval (GX2SetSwapInterval) once it has held for a second, where it reported 60 and showed every frame twice, unevenly (NNshi, Wind Waker HD).
- New option Video > Frame Wait: how long each run waits for the game's frame. Whole Frame, the default, gives the GPU the whole frame time as standalone Cemu does; Most of a Frame waits 72 % of it, as the core did before.
- New option Video > Render Ahead One Frame (off by default): the GPU draws the next frame while RetroArch presents the last, for one frame more latency, as standalone Cemu's swapchain has.
- Vulkan: a frame is handed to RetroArch only once its copy has been submitted; before, RetroArch could show the previous frame again (a repeated and a dropped frame, NNshi, Mario Kart 8).
- The Wii U's software keyboard (Wind Waker HD's name, for one) is typed into with RetroArch's keyboard (Game Focus on), the text shown in RetroArch's notifications; Start on the pad accepts, with the account's name when nothing was typed. Before, the game waited on a keyboard nobody could see.
- The pipeline cache keeps every pipeline compiled before the game was closed; the last ones were lost and compiled again at every start (NNshi, the same stutters in BotW and Mario Kart 8 each session).
- OpenGL shows both screens in the composite layouts.
- Android: Taiko's Don is drawn on Qualcomm's driver.

### Games and content

- New option Accounts > Rename Active Account: the account's name is entered inside the core, with a pad (Up and Down change the last character, Right adds one, Left removes one, Start accepts, Select cancels) or a keyboard, and shown as the frontend's status message while it is typed. `account_name.txt` is written with the new name. It needs the frontend's on-screen notifications on (Shoegzer, #28).
- Accounts can be named: `system/Cemu/account_name.txt` has a line per account, `<id> = <name>`, up to ten characters; the core writes the file with the accounts there are (at each title start and when an account is made or removed), each takes its name from it when a title starts, and the account lists in the options show it (Shoegzer #28, NNshi).
- Manage Content: Install Game and Uninstall Game, for the running game, into mlc01. Updates and DLC are installed from `system/Cemu/titles`, and installed content can be removed.
- Disc images have their keys beside them (`<image>.key`).
- Graphic packs: an Enabled switch per pack, with preset groups shown as standalone does.

### Stability

- Linux: the core no longer links libGL and libX11, so it loads on a system without X11. The GLX functions it shares RetroArch's OpenGL context with on an X11 session are found at run time, in RetroArch's own libraries.
- RetroArch can unload the core: the audio API and the graphic pack loading run on joined threads, the GPU thread ends properly on Windows, and unloaded modules are forgotten by the graphic packs, padscore and the DLC list.

### Options and logging

- Log Thread CPU Time: how busy each emulated core's thread, the GPU thread and the frontend's thread were, once a second; on Linux and Android also each core's clock against its maximum.
- A Dump Shaders option. Logging is the last category.
- Options that need a restart say so at the end of their description.

## September 2026

### Upstream and the repository

- Merged upstream Cemu of 12 September, a month of texture correctness fixes.
- The repository builds the core only: the wx GUI application, the standalone's input, audio and other backends and its GitHub workflows are removed.
- The core option texts are translated through libretro's Crowdin project.

### Graphic packs

- The community graphic packs ship inside the core, and the loaded game's packs are offered as core options, only those for the running title. A resolution pack decides the render scale and the size the picture is presented at.
- `settings.xml` is not read.

### Picture

- The frontend decides when a frame happens: the emulated cores and the GPU thread stop with the frame, and retro_run stays at 60 Hz whatever the title renders at.
- Screen layouts for the TV and the GamePad, with a button or key that steps through them, and Picture in Picture.
- Internal Resolution changes the internal resolution, down to below 720p.
- BC textures are decoded where the device has no BC formats, in integers, optionally into 16 bits.
- The shader cache's loading progress is shown by RetroArch.

### Sound

- Audio is paced by what RetroArch asks for, and the game's frame rate can be shown.

### Pads

- Ports 2 to 4 can be a Wii Remote, a Wii Remote held sideways, a Pro Controller or a Classic Controller. Stick clicks reach the GamePad.

### Games and content

- A title can be converted to `.wua` from a menu, written through RetroArch's file system, while the title keeps running.
- A place to put updates and DLC; the default mlc01 folders and files are created as standalone Cemu does.
- Paths are read as UTF-8 on Windows.

### Stability

- Closing content stops the title's threads, the GPU thread, the IOSU services, the shader and pipeline compilers and the cache writers, and a second title can be loaded after the first.
- Reset is a reset.
- The core stays mapped when RetroArch unloads it.

### Builds

- Cores for iOS, tvOS and webOS.

## August 2026

- The core on libretro's buildbot: Linux x64, Windows (MinGW) and Android.
- Content and Wii U archives are read through RetroArch's VFS.
- Vulkan: the frontend's context is kept across a video driver rebuild, the frontend's queue lock is taken when submitting, and the first draw no longer crashes on the frontend's device. Vulkan is the default where the core has no OpenGL backend.
- Android: the core builds and starts, with fibers without ucontext, EGL and an Android Vulkan surface.
- Windows: the core builds, with a WGL path.
- Wii Remotes are driven from libretro pads.
- Closing content returns from retro_unload_game instead of ending the process, and the title is shut down first so saves reach disk; mlc01 is kept where RetroArch puts saves.
- A missing disc key is reported, and the title stops.
- A multi-core interpreter CPU mode.
- Logging options for system APIs, thread synchronisation, file access and a Wii U thread snapshot.

## March to July 2026

- Linux support for the core, and Vulkan through RetroArch's hardware render interface.
- The GamePad's display modes on Linux, composed into the Vulkan picture.
- A Linux aarch64 build; `.tmd` accepted as content; the core info file.

## December 2025

- libretro core support, and reading files through libretro's VFS, by danprice142: the original port this fork builds on.
