# Cemu Libretro (Cemu+Amiibo)

Cemu (Wii U emulator) as a libretro core for RetroArch, with amiibo support in the core options. It shows up in RetroArch as **Nintendo - Wii U (Cemu+Amiibo)** and is built as `cemu_amiibo_libretro`, so it installs next to the stock Cemu core rather than replacing it. Its internal name is the stock core's, `Cemu`, so RetroArch gives both the same remaps, input overrides, core options and folders: keys, games, saves and controls are shared.

## Download (Android)

The newest Android build of this branch, and its `.info`, are always at the same place, no sign-in needed:

- core: https://github.com/TryTheSauceBoss/cemu-libretro/releases/download/amiibo-latest/cemu_amiibo_libretro_android.so
- info: https://github.com/TryTheSauceBoss/cemu-libretro/releases/download/amiibo-latest/cemu_amiibo_libretro.info

Every build has the same file name, so check which one is running: **Quick Menu → Information → Core Information** shows a version ending in `amiibo-<commit>`, and a message with it appears when a game starts.

## Amiibo

Amiibo are `.bin` NTAG215 dumps (540 bytes; 532-byte dumps work too). The amiibo keys are built in, so no `key_retail.bin` is needed.

**Where the core looks** (each one found becomes a choice in **Amiibo Location**):

- the folder picked in RetroArch's **Settings → Directory → File Browser** (browse to it, then **<Use this directory>**). This is listed first, so it is the default. To keep it from changing where Load Content starts for other cores, save it as a core override (**Quick Menu → Overrides → Save Core Overrides**) while the game is running.
- `system/Cemu/amiibo/` (created on first run)
- a folder named `amiibo` or `amiibos` (any capitalisation) at the top of internal storage or of an SD card, or one folder down, such as `ROMs/amiibo` (Android: `/storage/emulated/0` and every volume under `/storage`; elsewhere: the home folder)
- an `amiibo` folder next to the loaded game, or next to the game's folder
- every folder listed in `system/Cemu/amiibo_paths.txt`, one full path per line (lines starting with `#` are skipped)

```
SD card/
└── amiibo/
    ├── Mario.bin
    └── Zelda/              (subfolders are fine)
        ├── Link.bin
        └── Wolf Link.bin
```

**Core Options → Amiibo**:

- **Amiibo Location**, then **Amiibo Folder** (the top folder, or any subfolder at any depth that holds amiibo, shown as its path), then **Amiibo**. Picking one while a game runs taps it on the GamePad.
- RetroArch lists at most 128 values in an option, so a folder with more than 126 amiibo gets **Amiibo Letter**: pick the first letter, and Amiibo lists those. A letter with more than 126 is split into parts. There is no limit on the total.
- **Quick Menu → Disc Control → Load New Disc** opens RetroArch's file browser: go to any `.bin` and pick it, and it is tapped on the GamePad. The amiibo options are left as they are. Amiibo picked this way stay in Disc Control's list, so **Current Disc Index** switches between them (Eject, pick the index, Insert to tap). `.bin` is a supported extension only for this: loaded as content, it says to pick it through Disc Control instead.
- A tap is made once the menu is closed and the game has started its amiibo reader (it waits up to 20 seconds for that, so an amiibo can be picked before the game asks). **Amiibo Hold Time** is how long it then stays on the GamePad: 1.5 seconds by default, as in standalone Cemu, from 0.5 (Animal Crossing amiibo Festival wants a quick tap) to 30.
- **Refresh Amiibo List** reads everything again, for files copied or an SD card put in after the game was loaded.
- Each game remembers its last amiibo (`system/Cemu/amiibo_last.txt`): when the game starts again it is selected and in Disc Control's list, so **Tap Amiibo** taps it without picking it again.
- **Remove Amiibo**, or Disc Control's **Eject**, takes the amiibo off the GamePad, for games that wait for the figure to be lifted. **Amiibo Hold Time → Until Removed** leaves it on until then.
- Only `.bin` files of an amiibo's size (532 to 572 bytes) are listed, and Amiibo Folder looks at most 4 folders deep below the location, for at most 3 seconds: pick a location close to the amiibo, not the top of a large SD card.
- **Tap Amiibo** taps the selected figure again, for when the game asks a second time. **Tap Amiibo Button** puts that on Select + L, R, L2 or R2 (off by default).
- The game writes its data back into the `.bin`, as it would to a real figure, so keep a copy of dumps you care about. When the file cannot be written (Android does not let RetroArch write to an SD card), the amiibo is used from a copy in `system/Cemu/amiibo_saves/`, made the first time and used from then on, and the game saves there.

## Getting the core

Through RetroArch: **Online Updater → Core Downloader → Cemu**. The libretro buildbot builds the `libretro` branch nightly for Windows x64, Linux x64 and arm64, macOS x64 and arm64, and Android arm64-v8a and x86_64, so the downloadable core is always the current tree. The CI also builds iOS, tvOS and webOS. There are no releases here on purpose: one more place to download from is one more place to be out of date.

Build it yourself for anything else, or to test a change.

## Build

```bash
# Install dependencies (Ubuntu/Debian)
sudo apt install -y cmake gcc g++ ninja-build nasm libpulse-dev \
  libsecret-1-dev libgcrypt20-dev libsystemd-dev freeglut3-dev

# Clone with submodules - vcpkg and the community graphic packs live in them,
# and configure fails with "Could not find toolchain file
# .../dependencies/vcpkg/..." without them. On an existing clone:
# git submodule update --init --recursive
git clone --recursive https://github.com/WizzardSK/cemu-libretro.git
cd cemu-libretro

# Configure (vcpkg handles dependencies automatically)
cmake -S . -B build -DCMAKE_BUILD_TYPE=release \
  -DCMAKE_C_COMPILER=/usr/bin/gcc -DCMAKE_CXX_COMPILER=/usr/bin/g++ \
  -G Ninja

# On arm64, vcpkg needs VCPKG_FORCE_SYSTEM_BINARIES=1, and
# VCPKG_MAX_CONCURRENCY is worth capping on low-memory boards.

# Build
cmake --build build --target cemu_libretro

# Result: bin/cemu_amiibo_libretro.so
```

## Install

```bash
cp bin/cemu_amiibo_libretro.so ~/.config/retroarch/cores/
cp cemu_amiibo_libretro.info ~/.config/retroarch/info/
```

## Setup

Everything the core reads lives under `Cemu/` in RetroArch's system directory (`<system>`), except the emulated NAND, which is in the save directory.

- **Keys:** `keys.txt` in `<system>/Cemu/`. Encrypted `.wud`/`.wux` images and NUS titles need it; a disc image's key can also be kept beside it, with the same name and the extension `.key` (`game.wux`, `game.key`), 16 bytes or 32 hex digits.
- **Games:** `.wua`, `.wud`, `.wux`, `.iso`, `.rpx`, `.elf`, or `title.tmd` of an unpacked NUS title.
- **Updates and DLC:** put them in `<system>/Cemu/titles/`, one folder per update or DLC, either as downloaded (`.app`/`.h3` next to `title.tmd` and `title.tik`) or unpacked (`code`/`content`/`meta`). They are found by title id and used without being copied.
- **Graphic packs:** the community packs are built into the core and unpacked to `<system>/Cemu/graphicPacks/` when content loads. They are refreshed whenever the core is a newer build, so don't edit them there: your own packs, and changed copies of the built-in ones, go in `<system>/Cemu/customGraphicPacks/`. A pack there at the same path as a built-in one (the folder with its `rules.txt`) replaces it, and survives core updates. Each pack the loaded game has shows up under **Graphic Packs** in the core options, with an Enabled switch and its presets. Changes take effect the next time the game is loaded.
- **Shared fonts:** `CafeStd.ttf`, `CafeCn.ttf`, `CafeKr.ttf` and `CafeTw.ttf` in `<system>/Cemu/resources/sharedFonts/`. Games need them for Japanese and other CJK text.
- **NAND (mlc01):** `<save>/Cemu/mlc01/`, created with the default folders on first start, as standalone Cemu does.
- **Account names:** System > Rename Active Account opens a name entry over the game: with a pad, Up and Down change the last character, Right adds one, Left removes one, Start accepts and Select cancels; a keyboard types the name (Enter accepts, Escape cancels). A core option cannot hold free text, so the accounts also take their names from `<system>/Cemu/account_name.txt`. The core writes the file itself the first time a title starts, with one line per account, `<id> = <name>`; change a name there (up to the console's ten characters) and the account has it the next time a title starts. The file is written again at each start and whenever an account is made or removed in **System**, so it always lists the accounts there are.
- **Logs:** `<system>/Cemu/log.txt`. Its first lines name the build it came from, so please attach it, with the RetroArch log, to bug reports.

## Controls

Port 1 is the Wii U GamePad by default; ports 2-4 start with nothing plugged in. Pick a device type per port in **Quick Menu → Controls → Port N Controls → Device Type**:

| Port | Device types |
|---|---|
| 1 | Wii U GamePad, Wii U GamePad + Wii Remote, Wii U GamePad + Wii Remote (sideways), Wii U Pro Controller |
| 2-4 | None, Wii Remote, Wii Remote (sideways), Wii U Pro Controller, Classic Controller |

- **Touch screen:** the mouse or a touchscreen acts as the GamePad's touch screen. In the layouts that show both screens, only touches on the GamePad's part count. A mouse gets an arrow cursor over the GamePad picture while it moves.
- **Motion:** **Controller → GamePad Motion** (off by default) gives the GamePad's gyroscope and accelerometer from the sensors RetroArch reads on port 1: a phone's or tablet's own, or a controller's. The log says "GamePad Motion: on" when RetroArch has them. On Linux with the **udev** controller driver, a DualSense or DualShock 4 has its sensors on a second input device ("... Motion Sensors") that a user cannot read by default; a rule such as `SUBSYSTEM=="input", KERNEL=="event*", ATTRS{name}=="*Motion Sensors", TAG+="uaccess"` in `/etc/udev/rules.d/`, then `sudo udevadm control --reload && sudo udevadm trigger`, makes it readable. RetroArch's SDL driver hands the sensors over with swapped axes, so aiming is skewed there; use udev.
- **Rumble:** the GamePad, Wii Remote and Pro Controller motors go to the frontend's rumble, scaled by **Controller → Rumble Strength** (100% by default).
- **Stick dead zone:** **Controller → Stick Dead Zone (Player 1)** for the GamePad or the controller on port 1, and **(Players 2-4)** for the rest; 25% by default, as in standalone Cemu.
- **Screens:** **Controller → Number of Screen Layouts** and **Layout 1-5** choose which layouts to cycle through (Default Screen, GamePad Screen, Side by Side, Top Bottom, Picture in Picture). **Next Screen Layout** picks the button combination that switches between them.
- **Portals:** Skylanders, Disney Infinity and LEGO Dimensions portals are emulated: the option for each (Emulate Skylanders Portal of Power, Emulate Infinity Base, Emulate Dimensions Toy Pad) is at the bottom of the core options, shown only while one of its games is loaded.

## Status (2026-10-23)

Games boot and run on Vulkan and on OpenGL, with sound, controllers, both screens and graphic packs. The core is synced with upstream Cemu (see below), and its options are translated through libretro's Crowdin.

Known issues:

- **Some games crash or misrender**, as in standalone Cemu, and some only in the core. Reports with `log.txt` and the RetroArch log are welcome on the issue tracker.
- **No save states.** Cemu cannot serialize its state, so `retro_serialize_size` returns 0.
- **The core stays loaded between games.** RetroArch unloads it, but the library itself stays in memory (on Linux on purpose, see `-z nodelete` below). Any state Cemu keeps for the whole process can leak from one game into the next. The known cases (DLC list, graphic pack module list, controller callbacks) are fixed.
- **OpenGL on Wayland renders black.** Use Vulkan there; OpenGL works on X11 (GLX).

Planned: output above 60 fps for games with high frame rate packs. The Cheats graphic packs have their own category, and games, updates and DLC are installed from the core options (Title Manager).

## Architecture

- Vulkan renders on the frontend's device (`RETRO_HW_CONTEXT_VULKAN` with the context negotiation interface) and hands RetroArch each finished image. OpenGL uses a 4.5 Core Profile HW context, plus a shared context for Cemu's GPU thread (GLX on X11, EGL elsewhere).
- The Vulkan device belongs to the frontend, so the core asks it for the extensions and features standalone Cemu enables, and the renderer then uses only what was actually enabled. An extension the GPU advertises is not necessarily enabled on a device RetroArch created, and `vkGetDeviceProcAddr` then returns null.
- `cache_context = true` keeps the Vulkan context across fullscreen toggles and video driver reinits, the present path asks the frontend for its render interface every frame, and the GPU thread parks at a command boundary while the frontend rebuilds its driver.
- Audio goes through `LibretroAudioAPI`, a lock-free ring buffer paced by the frames the frontend asks for.
- Input: libretro joypads drive VPAD (GamePad) and WPAD/KPAD (Wii Remote, Pro Controller, Classic Controller); pointer input is the GamePad touch screen.
- When the emulated process exits, `CafePPCProcessExit` only records it; `RETRO_ENVIRONMENT_SHUTDOWN` goes out from `retro_run`, because the callback fires on the emulated PPC thread.
- RetroArch calls the core's Vulkan `destroy_device` after `dlclose`, so on Linux the core is linked with `-z nodelete`.
- The standalone's GUI, input and audio backends are removed, and `.upstream-excluded` keeps them from coming back with an upstream merge.

### Key files

- `src/libretro/CemuLibretro.cpp` - the libretro core: `retro_*` exports, GL/Vulkan context negotiation, input, video pipeline
- `src/libretro/libretro_core_options.h` - core option definitions (translations in `libretro_core_options_intl.h`, generated from Crowdin)
- `src/audio/LibretroAudioAPI.{h,cpp}` - audio backend
- `src/libretro/LibretroWindowSystem.cpp` - WindowSystem without wxWidgets
- `src/Cafe/OS/libs/vpad/vpad.cpp`, `src/Cafe/OS/libs/padscore/padscore.cpp` - GamePad and Wii Remote/Pro Controller input

## Syncing with upstream Cemu

Upstream is [cemu-project/Cemu](https://github.com/cemu-project/Cemu) and its
branch is `main`, not `master`:

```sh
git remote add cemuup https://github.com/cemu-project/Cemu.git   # once
git fetch cemuup main
git merge cemuup/main
```

Last sync: upstream `b487cb70` (merged 10 Nov 2026). The core reports its version as `git describe --tags --match v2.6 cemuup/main` (`2.6-411-gb487cb70`), set in `retro_get_system_info` and `cemu_amiibo_libretro.info`; update both, and the version at the top of this README, on every sync.

The fork has no `main` of its own: upstream is merged straight into `libretro`,
the only long-lived branch here.

What tends to break on a sync, none of which the conflict resolution shows:

- **Precompiled headers.** Upstream force-includes `precompiled.h` per target
  via `cemu_use_precompiled_header()`. Targets this fork adds (`cemu_libretro`,
  `CemuHeadlessGui`) have to call it too, or they lose `uint32`, `std::span`
  and the `_mm_pause` shim.
- **Copied functions drifting.** The libretro `VulkanRenderer` constructor is a
  copy of upstream's adapted for the shared device; upstream keeps changing the
  original underneath it.
- **Extension gating.** See Architecture above - upstream adds calls guarded by
  device extension flags, and those flags cannot be trusted on a device the
  frontend created.
- **File access.** Upstream code that opens files with `FileStream` has to go
  through `VFSFileStream` here, otherwise the frontend's VFS (and Android SAF)
  is bypassed.

Debugging a crash on aarch64: `backtrace()` cannot unwind past the signal frame,
so the posix handler also records `fault/pc/lr/sp` into `<system>/Cemu/log.txt`.
Convert `lr` with the module base from that log's `cemu_amiibo_libretro.so(+0xOFFSET)
[0xABSOLUTE]` line and run `addr2line -Cfie bin/cemu_amiibo_libretro.so <offset>`.
