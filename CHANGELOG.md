# Changelog

Changes since the DuckStation `v0.1-7371` base. Releases are tagged
`vMAJOR.MINOR.PATCH`.

## Unreleased

### Fixed
- libretro core: Internal Resolution and the other hardware renderer options
  did nothing when RetroArch's video driver was `d3d11` (the default on
  Windows) or `d3d12`, because the core silently used the software renderer.
  It now asks RetroArch to switch to OpenGL.
- libretro core: the hardware renderer works with the `vulkan` driver when
  cores are not allowed to switch the video driver.
- libretro core: a message says when the hardware renderer isn't available and
  what to change.

## 1.5.1 (2026-12-19)

### Fixed
- libretro core: runahead with a second instance no longer crashes RetroArch.
  It works with the software renderer; with a hardware renderer the frontend
  falls back to a single instance.
- libretro core: clicks in the audio with single instance runahead and
  preemptive frames.

## 1.5.0 (2026-12-04)

### New
- Checkpoints: a few seconds after a game saves to its memory card, Riverhorse
  makes a save state too, keeping the last 10 per game. They are listed under
  Checkpoints in Load State (desktop and Big Picture) and in the game list's
  Load State menu. Loading one keeps your current memory card, so later
  in-game saves are never lost. Settings → Interface (Save Checkpoints After
  In-Game Saves), on by default.
- Automatic controller setup: when a game needs a light gun or analog sticks
  and port 1 has a controller it can't use, port 1 becomes a GunCon (the left
  stick or the mouse aims) or a DualShock while the game runs, with a message
  saying how to play. Saved controller settings are not changed, and games
  with their own controller settings or input profile are left alone.
  Settings → Controllers (Global Settings), on by default. The libretro core
  keeps the port devices set in the frontend.
- Widescreen Patches and 60 FPS Patches: turn on every game's widescreen or
  60 FPS patch from the patch database at once, instead of game by game.
  Settings → Graphics (desktop) or Essentials (Big Picture). The libretro
  core's Widescreen Patch and 60 FPS Patch options use the same settings.
- Pressing both sticks in (L3 + R3) on the first controller turns fast
  forward on and off. Settings → Hotkeys.
- Automatic Runahead: runs one frame ahead in fighting, shooter and platform
  games to cut input lag, and turns itself off for the game if it can't keep
  full speed. Settings → Emulation, off by default.
- `build-dependencies-linux.sh` takes `--qt <version>` and `--sdl3 <version>`
  to build other versions, and `--system-qt` and `--system-sdl3` to use the
  distribution's.
- Game details on the desktop: a panel beside the game list shows the selected
  game's cover (or a generated title card), serial, region, genre, year, play
  time and compatibility, with Play, Resume, Load State, its two newest
  checkpoints, Game Settings and Open Folder. Drag the divider to resize it;
  View → Show Game Details hides it.
- Continue Playing on the desktop: the last four games played sit above the
  game list, each with Resume (or Play when there is no resume save). Click a
  card to select the game; Hide keeps the row folded.

### Changed
- Discs load faster: CD-ROM read and seek speedup are 2x by default. Games
  known to break with it still run at console speed.
- The game pauses when a controller with bindings is disconnected, by default.
- Existing settings move to the new defaults once: read and seek speedup left
  at 1x become 2x, pausing on controller disconnection turns on, and L3 + R3
  is bound if Toggle Fast Forward had no binding.
- The controller database is updated to the current SDL_GameControllerDB, so
  more controllers work without setup (766 mappings on Linux, up from 641).
- Controllers and SDL audio use SDL3 (3.4.20) instead of SDL2, which supports
  more and newer controllers. Saved bindings keep working. Building from
  source needs SDL3 3.2 or newer.
- Video capture works with FFmpeg 6, 7, 8 and 9 and uses whichever the system
  has; before, only FFmpeg 7 worked, so capture failed on distributions with a
  newer or older FFmpeg.
- RetroAchievements uses rcheevos 12.5, and requests to RetroAchievements name
  the rcheevos version as RetroAchievements asks.
- Qt 6.12.1 (the Flatpak uses the KDE 6.11 runtime), and updated libpng, zlib,
  zstd, libwebp, FreeType, HarfBuzz, MoltenVK, shaderc and SPIRV-Cross.
- The desktop Settings sidebar is split into General, System, Video and Audio,
  and More; Save Sync and Folders are under General.
- The desktop toolbar has smaller icons with labels beside them, and while a
  game runs it shows game actions (Power Off, Reset, Pause, Change Disc,
  Cheats, Screenshot, Load and Save State, Fullscreen) instead of the start
  buttons. The search box comes first in the game list's filter row, and the
  last game played is selected when the list loads.

## 1.4.0 (2026-11-26)

### New
- Rewind timeline: a strip of rewind snapshots with thumbnails over the paused
  game. Scrub with left and right to see each moment, then continue from it or
  cancel back to where you were. Pause menu → Rewind Timeline, System → Rewind
  Timeline, or the Open Rewind Timeline hotkey; needs rewind turned on.
- Big Picture home screen: games without cover art get a title card in their
  own colour, the last played game gets a large card with play time and
  Resume, covers lift when selected over a background tinted by the selected
  game, and the top bar shows battery charge and connected controllers. The
  game list grid uses the same title cards.
- While hosting netplay, Big Picture's pause menu shows the session code
  players join with.
- Netplay lobby, on the desktop (Netplay in the toolbar, System → Netplay
  Lobby) and in Big Picture (Netplay on the home screen, or Start Game → Join
  Netplay): listed sessions with the game's cover, host, players and password,
  refreshed every 10 seconds; sessions for games you don't have are marked.
  Join with one press (a password is asked for when needed), host a game from
  your library, join by code, and set listing, join approval and your
  nickname. The desktop Join Netplay Session dialog now takes a session code
  or address; the session list moved to the lobby.
- During netplay, the pause menu says the game keeps running while it is open.

### Fixed
- Hovering over settings in the desktop Settings window could crash Riverhorse
  (1.3.0).
- Power Off (and other confirmations) during netplay froze the desktop window:
  it waited for the game to pause, which netplay never does.
- Leaving a netplay session as a joined player waited 3 seconds for
  connections that were already closed, and on Wayland the loading screen it
  drew while waiting could crash Riverhorse.

### Changed
- Riverhorse identifies itself to web services as `Riverhorse/<version> (<OS> <CPU>)`,
  the form RetroAchievements asks emulators to use.
- The default netplay relay is `relay.riverhorse.app`.
- New website at https://riverhorse.app, with downloads, documentation, the
  privacy policy and the licences of everything Riverhorse ships.

## 1.3.0 (2026-11-25)

### New
- Save sync: memory cards, save states and per-game settings stay the same on
  every device, through a folder another program syncs (Syncthing, Dropbox,
  Nextcloud) or a WebDAV server. Syncs at startup, before a game boots and
  after it closes, so a game closed on one device resumes on another. A save
  changed on two devices is kept twice, the older copy named after its device;
  files a sync replaces or removes are kept for 30 days. Settings → Save Sync,
  or Big Picture's Memory Cards page.
- Frameskip setting (Emulation settings and Big Picture, on by default): when
  the system can't keep up, up to three frames in a row go undisplayed instead
  of one, and it can now be turned off.
- Controller lights dim while the DualShock they play as is in digital mode
  (SDL controllers with a light, such as DualShock 4 and DualSense; set in the
  controller LED settings). The libretro core sends the same state to
  RetroArch's LED interface.
- libretro core:
  - Native cheats: the cheat database's codes for the loaded game are core
    options in a Cheats category, and work alongside RetroArch's cheats.
  - Riverhorse's notices (disc changes, applied patches, memory card saves,
    warnings) show as RetroArch notifications; On-Screen Messages turns them off.
  - Frameskip option (Auto by default): leaves up to three frames in a row out
    while RetroArch's audio buffer runs low, for slow devices. While
    fast-forwarding, the core sends no more frames than the display shows.
  - Options from the standalone app: Disable Interlacing, Force NTSC Timings,
    Chroma Smoothing (24-Bit), PGXP Vertex Cache, PGXP Geometry Tolerance,
    Enable 8 MB RAM, and Memory Cards (per game or shared).
  - The DualShock's analog light is sent to RetroArch's LED interface.
- libretro core for 32-bit ARM: Android armeabi-v7a and Linux armhf, with the
  ARMv7 recompiler.
- `-netplayevents` prints netplay events on stdout (hosting, players joining
  and leaving, stopped) for frontends to read, also for sessions started from
  the menus. The line format is in the README.
- Public session list: riverhorse-relay serves the sessions hosts chose to
  list as JSON at `http://<relay>:<relay port>/v1/sessions` (TCP, same port
  number as the relay), optionally `?version=<Riverhorse version>`, so any
  frontend can show open games; see the README. `-netplaypublic` lists a
  session started from the command line.
- Your own patches: Game Properties > Patches has Add Patch, Edit and Remove.
  Patches you add are kept per game in the new `patches` folder (same code
  format as cheats) and are ticked on and off like the built-in ones.
- Sync To Host Refresh Rate also syncs on displays at two, three or four times
  the console's refresh rate (such as 120 Hz for 60 Hz games), showing each
  frame that many times. At exactly twice the rate (such as 120 Hz for 60 Hz
  games), Black Frame Insertion shows a black frame between frames for sharper
  motion.
- A ticked widescreen patch now shows the game at 16:9 by itself while the
  aspect ratio is Auto.
- libretro core: Widescreen Patch and 60 FPS Patch options apply the game's
  patch from Riverhorse's patch database (the first one of that kind for the
  game), so RetroArch users get the database too.
- libretro core: options are grouped (Video, PGXP, Patches, Console, CD-ROM,
  Input, Memory Cards) in frontends that support option categories.
- libretro core: PPF Patches option (on by default) applies a .ppf patch with
  the same name as the disc image, such as a fan translation. RetroArch's own
  softpatching can't be used, as the core reads discs from their files.
- Texture filters: MMPX (Pixel Art), which keeps the look of pixel art while
  smoothing its diagonals at higher resolutions, and Cubic, a sharper
  alternative to bilinear that doesn't overshoot at edges. Also in the
  libretro core's Texture Filtering option.
- libretro core for Windows (x64), Android (arm64-v8a, x86_64), macOS (arm64,
  x86_64) and Linux arm64 on every release, built from the bundled
  dependencies. The core is also submitted to libretro's buildbot, so
  RetroArch's Core Downloader can offer it once it is accepted.
- libretro core: controller rumble through the frontend's rumble interface
  (both DualShock motors).
- libretro core: NeGcon, GunCon, Justifier and PlayStation Mouse controller
  types, and a Multitap core option for up to 8 players (users 3 to 5 on
  port 1's Multitap, 6 to 8 on port 2's). Light guns aim with the frontend's
  light gun input; shooting off-screen reloads.
- libretro core: Light Gun Crosshair option (on by default) draws where each
  GunCon or Justifier is aiming, and DualShock Analog Button sets a button
  combination (L3 + R3, or Select + L1 + R1) for the Analog button.
- libretro core: describes the console's RAM and scratchpad to the frontend
  as memory maps, so RetroAchievements can read the scratchpad too.
- libretro core: the Crop option's new default, Frontend Setting, follows the
  frontend's Crop Overscan setting (RetroArch crops by default, as before).

### Changes
- Hosted sessions are only listed when the host turns on "List in the
  session browser" (or List Hosted Sessions in Big Picture); it used to be on
  by default. Listings now carry the host's Riverhorse version.

### Fixes
- PGXP CPU mode: instructions that write to the zero register no longer give it
  precise coordinates, which later copies from it could carry into geometry.
- 32-bit ARM builds: the recompiler crashed on its first far call (its
  trampoline area was never set up), and the GPU assembly and flash cartridge
  code didn't build.
- A missing libEGL no longer crashes on startup.
- Netplay started from the command line uses the Nickname setting when
  `-netplaynick` isn't given, instead of "Player".
- libretro core: frontends' default controller (RetroPad) is now the DualShock;
  it used to be the digital pad, so analog sticks and rumble did nothing until
  DualShock was picked. Digital Controller is still in the list.
- libretro core: starts in RetroArch for Windows, and its recompiler no
  longer crashes there.
- libretro core: works with RetroArch builds that only have OpenGL ES (such
  as on ARM handhelds) instead of rendering on the CPU, and uses its software
  renderer when the frontend has no hardware renderer at all.
- macOS 10.15 builds no longer need a macOS 11 feature in the cover
  downloader.
- Finding the BIOS no longer reads every BIOS-sized file in the BIOS folder on
  each start: their hashes are kept in `cache/bios.cache` until a file
  changes, so only the chosen image is read (about 40 MB less reading with a
  full BIOS folder on a handheld).
- Slang shader presets showed a black picture with the Vulkan renderer.
- The recompiler's lookup tables for the KUSEG and KSEG1 address mirrors are
  only filled when code actually runs there, about 9 MB less memory written
  at every reset.
- PGXP uses about 30 MB less memory with the console's 2 MB of RAM: a reset
  cleared memory for the 8 MB development RAM.
- libretro core: no longer starts every Vulkan driver at load. On frontends
  with a hardware renderer it doesn't look for Vulkan at all, and without one
  it ignores CPU Vulkan drivers such as llvmpipe, which also kept Mesa's LLVM
  in memory (around 40 MB on ARM handhelds).

## 1.2.0 (2026-11-24)

### New
- Netplay for up to four players. Players 3 and 4 need a multitap in the
  host's controller settings; players take the slots in the order they join.
- Netplay through a relay server: the host is shown a session code and the
  others join with it, without forwarding a port. The relay introduces the
  players and they connect directly when their routers allow it (also
  players behind the same router, over their LAN), so most sessions put
  almost no load on the relay and play with the shortest ping. A default
  relay is used; Settings > Essentials > Netplay and the host and join
  dialogs can turn it off or set your own, which is a separate program,
  `riverhorse-relay` (build with `-DBUILD_RELAY_SERVER=ON`). When the relay
  can't be reached, the host is told and players join with the host's
  address and port. `-netplayjoin` takes a session code as well as
  `host:port`.
- Session browser: hosted sessions are listed on the relay with the game,
  the host's nickname and the player count, and the join dialog (and Join
  Netplay in Big Picture) shows the ones this version can join, so players
  pick one instead of typing a code. "List in the session browser" in the
  host dialog (List Hosted Sessions in Big Picture) turns it off.
- Ask Before Players Join (host dialog and Big Picture): each join request
  shows an Accept/Decline prompt to the host; off by default, so players join
  straight away. A declined player is told so, and the joining side waits up
  to 90 seconds for an answer.
- Joining a session from a different Riverhorse version is refused with a
  message instead of failing while loading the host's state. A full session,
  a wrong password and a declined request are named instead of shown as an
  error code.
- Slang shader presets (`.slangp`, the libretro format) as post-processing
  shaders: put a preset and its shaders anywhere under the `shaders` folder,
  for example a copy of the libretro slang-shaders collection, and pick it
  in Settings > Post-Processing. Multiple passes, scale types, float
  framebuffers, lookup textures, aliases, frame history, pass feedback and
  `#pragma parameter` options are supported; mipmapped inputs and sRGB
  framebuffers are treated as plain ones.
- Border overlays (Settings > Graphics > Display > Border Overlay, also in
  Big Picture): a PNG image, such as a console or TV bezel, drawn around the
  game. The game is shown in the transparent middle of the image, found
  automatically, and mouse aiming follows it. Screenshots and video capture
  show the game without the overlay.
- Change Discs Automatically (Settings > Console > CD-ROM, also in Big
  Picture; on by default): when a multi-disc game stops the disc and keeps
  polling the drive, as it does while asking for a disc, the next disc of
  its playlist, multi-disc PBP or merged disc set is inserted, going back to
  disc 1 after the last. If the game rejects that disc and asks again within
  30 seconds, the following one is tried, until every disc has been tried.
  Not used during netplay.

### Changes
- Netplay sessions run the CPU on the cached interpreter. With the
  recompilers, players who rolled back drifted out of sync.
- Spyro 2 and Spyro 3 always use 1x CD-ROM read speedup: with speedup on,
  cutscene sound drops out or the cutscene stops loading.
- Gran Turismo 1 turns the widescreen hack off: it has no effect there and the
  picture was only stretched.
- The game list's save icons come from the game's own save, found by its
  product code on any memory card the game uses, shared cards included.
  Before, only the first save on a per-game card in slot 1 was used,
  whichever game it belonged to.

### Fixes
- Multitap slots now use the controllers set up for them. Before, with a
  multitap on port 1 the controller configured as "Port 1B" played as slot C
  and port 2 took the "Port 1D" controller; with "Port 2 only", slots 2B-2D
  had no controller.
- Netplay desyncs: a peer that had loaded a state saved one more timing event
  than the others, so states compared as different.
- A third netplay player no longer crashes on joining.
- Netplay desyncs when a game used the memory card around a rollback (Ape
  Escape desynced every session): the card backup was taken after the card
  had already started the transfer, and cards behind a multitap were never
  backed up at all.
- Netplay desyncs with the hardware renderer: save states could hold a
  palette the readback renderer hadn't finished loading.
- The Linux AppImage starts again without `RIVERHORSE_X11=1`: it failed with
  "Could not find the Qt platform plugin" unless forced onto X11. It now runs
  on Wayland when the session has it and falls back to X11 otherwise.
- SIGTERM and Ctrl+C in a terminal shut down without the "Confirm Shutdown"
  dialog. Before, the dialog waited for a click, so `kill` or a session
  manager stopping Riverhorse hung, and with `-nogui` the dialog was never
  visible. The resume state is still saved when Save State On Exit is on.

## 1.1.0 (2026-11-22)

### New
- Riverhorse Dark and Riverhorse Light themes for the desktop window
  (Settings > Theme), using the same colours as the fullscreen interface.
  Riverhorse Dark is the default for new installs.
- Automatic cover art (Settings > Game List > Fetch Missing Cover Art, also
  asked in the setup wizard; off by default): box art for games without a
  cover is downloaded from the libretro-thumbnails collection when they are
  shown in the game list, the grid or Big Picture, and saved to the covers
  folder.
- Cover column with box-art thumbnails in the game list, shown by default
  when cover fetching is on.
- Xplorer/Xploder cheat cartridge on the parallel port (Settings > BIOS >
  Parallel Port, also in Big Picture): loads a flash dump, emulates its
  flash chip, SRAM, bank switching and I/O ports, and writes changes back
  to the dump when "Allow Image Writes" is on. Tested with Unirom flashed
  and booted from the emulated cartridge.

### Changes
- The updater offers the newest release and compares version tags, instead
  of following a fixed `latest` release; the update channel setting is
  gone. Copies of 1.0.0 still find this release through `latest`.
- The recompiler's lookup tables take about 17 MB instead of 200 MB, which
  matters on 1 GB handhelds.
- About 120 MB less memory while a game runs: the memory handler table
  takes about 2 MB instead of 96 MB, and only the part of the recompiler's
  code buffer in use takes memory, instead of all 48 MB.
- Code in the parallel port area is now fetched (open bus with no device)
  instead of raising a bus error, and parallel port accesses take the time
  set in the memory control registers.
- The toolbar is shown by default, and new windows open large enough for
  all of it.
- A multi-disc game is listed once: discs named in an `.m3u` playlist are
  hidden, and a playlist whose discs already form a merged entry is hidden.
- Games start on double-click or Enter only.
- Purple cover placeholder, smaller settings sidebar icons, and track
  columns in Game Properties that fit their text.
- Third-party notices rewritten: contents list, wrapped text, a Riverhorse
  copyright line, and the components that were missing (ENet, GGPO, psx_gpu,
  glad, minizip, libretro API, Vulkan Headers, libbacktrace, libwebp,
  libcurl, Qt, RAInterface, WinPixEventRuntime, Inter, Roboto Mono,
  Font Awesome, Remix Icon).

### Fixes
- COP0 data breakpoints never triggered, so cheat cartridge firmware that
  boots through one (such as Unirom on an Xplorer) fell through to the BIOS.
- On KDE, a single click or a right-click on a game started it.
- The window and taskbar icon was missing on Wayland.
- Help menu icons and About box links were hard to read in dark themes.

## 1.0.0 (2026-11-21)

### New
- libretro core (`riverhorse_libretro.so`) for RetroArch and other
  frontends: software renderer, OpenGL and Vulkan hardware rendering in
  the frontend's own context, core options, DualShock and digital pads,
  disc control for multi-disc games, cheats, save states, RetroAchievements
  memory access. Built as a single shared library with the game database,
  cheats, patches and shaders inside, so nothing goes in the system
  directory except BIOS images.
- Threaded hardware renderer (Settings > Graphics > Threaded Hardware
  Rendering) with asynchronous presentation.
- Fast software rasterizer option (psx_gpu), aimed at ARM handhelds.
- Cheat codes that replace instructions without writing RAM (cheat register
  sub-types E1-E3), for games that check their own code.
- Relaxed VSync option.
- New fullscreen interface look: Riverhorse themes (dark, light, high
  contrast) loaded from `resources/themes/*.ini`, the Inter font, a home
  screen with "Continue Playing" and library cover shelves, an in-game side
  panel with quick graphics toggles, an Essentials settings page, an
  Interface Size option with a Handheld preset, and touch swiping.
- Rollback netplay for two players and up to four spectators over UDP
  (ENet and GGPO), ported from an unmerged 2023 DuckStation pull request:
  host from System > Host Netplay Session or the in-game panel, join from
  System > Join Netplay Session or Start Game > Join Netplay, or start with
  `-netplayhost <port>` / `-netplayjoin <host:port>`. The host's emulation
  settings, BIOS and patches are applied to every player; analog sticks
  are synced; a desync makes the host resend its state.
- Regression runner `-rollbacktest <frames>`: replays frames after loading
  memory states and reports the first byte that differs.
- Patch database (`patches.txt`): widescreen, 60 FPS and fix patches chosen
  per game from Game Properties > Patches; they start once the BIOS kernel
  has initialised.
- Cheats and patches from libretro-database: 65,900 cheats and 23 patches
  for about 1,930 games, 346 of which had none before.
- Maximum CD-ROM read speedup, fast forward while loading, and normal-speed
  reads while the MDEC decodes video.
- Right stick as shoulder and trigger buttons; Densha de Go! digital
  controller variant.
- CloneCD images, WAVE files in cue sheets, MODE1 and cooked-sector images,
  LibCrypt subchannel files in a `subchannels` folder.
- Regression runner options: save state round trips, threaded renderer,
  runahead, cheats.

### Emulation accuracy
- CD-ROM drive timing modelled on hardware measurements: seeks, track
  jump-back, Pause, SeekL, speed changes, motor spin-up and braking,
  command replacement, invalid commands, CD audio reports and auto pause.
- GPU timing and status as the v2 GPU: GP1(00h) restart, VBlank at Y1/Y2,
  scanline lengths, interlaced fields, GPUSTAT.13/31, measured drawing
  costs, 16-word FIFO, DMA request holds, odd VRAM reads, rectangle flips.
- Timers: wrap and target compares, exact IRQ scheduling, toggle mode,
  sync modes, gated reads.
- SPU: transfer timing interleaved with samples, key on timing, interpolation
  precision, ADPCM filters, noise clock, volume sweeps, unused registers.
- DMA, MDEC, memory cards, controller and serial ports, GTE command
  aliases and timing, CPU exceptions, coprocessor branches, KUSEG mirrors.
- PGXP precision through shifts, masks, halfword carries, unaligned loads
  and stores, GTE GPF/GPL and light/colour MVMVA; depth normalisation.

### Fixes
- Cheats and patches stored under a second block for the same game, or
  under a serial with extra letters (`SCUS-94244CE`) or a shortened one
  (`SLP-86219`), are offered again.
- OpenGL and Vulkan start on hybrid NVIDIA laptops (EGL config matching the
  X11 window visual; the discrete GPU is preferred).
- Save state loading checks lengths and value ranges and resets on failure.
- Display texture dumps are no longer upside down on OpenGL.
- Unhandled crashes are passed to the previous handler instead of being
  hidden by the fault handler.

### Changes
- Rewind saves every 0.5 seconds by default.
- Renamed to Riverhorse, with its own application ID, Discord application and
  UI fonts for Japanese, Korean and Chinese.
