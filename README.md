<!-- title_readme:header begin 21ac2e1c -->
# Split/Second (Xbox 360) — native PC recompilation (static recomp) on Any360

**Split/Second on PC, as native code.** This is an Xbox 360 recompilation: the game's PowerPC executable is statically recompiled (a recomp, not an emulator) into a native PC port, then moved step by step onto [Any360](https://github.com/GaetanVigner/Any360), native Xbox 360 system calls and a Vulkan renderer, for Windows desktops, Linux and the Steam Deck. Unlike an Xbox 360 decompilation, the original game code runs from the first day. It starts from a recompilation of the game's three code modules with ReXGlue v0.10.0: DEFAULT.XEX, a small loader, and two XEX DLLs it loads, SKIPPER.DLL and SPLITSECOND1.DLL (the game). It is the first title on Any360 whose code lives in DLL modules.

<!-- title_readme:header end -->
**Status: Beta.** Boots through the menus into the first race on Windows and the race plays (Any360 0.1.1391, 2026-12-25: a 240 s run of the recorded race route, no crash; the in-game check of the bound XDK library functions, counted per address, 0 different, with 10 bound addresses the route never calls; the D3D self-test, 13 cases, 0 different). Known issue: races were slow at the last benchmark (median 26 FPS, uncapped, Any360 0.1.728; a newer one is pending). Natives not bound or not proven yet are listed in Any360's `docs/NATIVES_TRACKING.md`.

<!-- title_readme:badges begin 8ac253e4 -->
[![Latest release](https://img.shields.io/github/v/release/GaetanVigner/SplitSecondRewrite?label=release)](https://github.com/GaetanVigner/SplitSecondRewrite/releases/latest) [![Any360](https://img.shields.io/badge/Any360-0.1.1553-blue)](https://github.com/GaetanVigner/Any360) ![Platform](https://img.shields.io/badge/platform-Windows%20%7C%20Linux-lightgrey) [![Listed on PlayPorted](https://playported.com/badge.svg)](https://playported.com/ports/4097-split-second/)

<!-- title_readme:badges end -->
<!-- title_readme:screenshots begin 1db64154 -->
## Screenshots

<p align="center">
<img src="docs/screenshots/race-briefing-any360.jpg" width="49%" alt="Split/Second Xbox 360 recompiled PC screenshot – race briefing"/>
<img src="docs/screenshots/car-select-any360.jpg" width="49%" alt="Split/Second Xbox 360 recompiled PC screenshot – car select"/>
</p>

Drawn by Any360's Vulkan renderer from our own runs of the recompiled game.

<!-- title_readme:screenshots end -->
<!-- title_readme:play begin 6006b4f3 -->
## Play it

1. Download the latest release: [https://github.com/GaetanVigner/SplitSecondRewrite/releases/latest](https://github.com/GaetanVigner/SplitSecondRewrite/releases/latest) (Windows x64; no game data in it).
2. Dump your own copy of the game (see below) next to the executable, in `game\`.
3. Launch it through [Any360Launcher](https://github.com/GaetanVigner/Any360Launcher), which finds your games, sets the options (resolution scale, frame rate, anti-aliasing, controls) and starts the port; or run the executable directly.

**No game data and no game binaries are here.** You need your own copy of the game (the USA/Europe disc, title 425607E7); the recompiled C++ is generated on your machine from your disc's DEFAULT.XEX, SKIPPER.DLL and SPLITSECOND1.DLL.

<!-- title_readme:play end -->
<!-- title_readme:benchmark begin 2ee44769 -->
## Benchmark

Frame rate uncapped, the same route every launch (recorded controller replay from boot into the first race; only launches that reach the race are counted); Windows 11, NVIDIA GPU, game on 8 cores (affinity 0xFF). Each column is one Any360 version, newest on the right; older columns are kept as measured. The lows are the frame rates of the 90th and 99th percentile frame times: the stutter an average hides.

| | Any360 0.1.728 (2026-12-13) |
|---|---:|
| Average FPS | **23.6** |
| Median FPS | **26.0** |
| 10% low FPS | **18.2** |
| 1% low FPS | **11.1** |
| CPU (% of one core) | **303%** |
| GPU busy | **80%** |
| Private memory | **7.1 GB** |
| Render resolution | **2560x1344 (2x)** |
| Launches | **7** |
| Raw runs | [logs](docs/perf/2026-12-13-bench-0.1.728/README.md) |

- Any360 0.1.728: uncapped; 7 of 12 launches reached the race (the input replay falls out of step with uncapped menus)

<!-- title_readme:benchmark end -->
<!-- title_readme:progress begin 0d460403 -->
## Progress

<!-- title_readme:progress end -->
<!-- progress:begin -->
[![Split/Second: rewrite progress](docs/progress/progress.svg)](docs/progress/PROGRESS.md)

| | Where it stands |
|---|---|
| **System calls** | 232 of 245 on `any360::sys`, 11 more in Any360 but not bound yet (ReXGlue answers them), 2 stubs |
| **Graphics** | `any360::gfx`, a Vulkan renderer handling 285 of 286 Xbox 360 GPU features |
| **Host** | ReXGlue's loader, threads and window; Any360's own host is not started |
| **Game code** | 0 of 42,964 functions rewritten in C++ (0%) |

Updated 2026-12-25, built and tested with Any360 0.1.1391 (20f18942). Every system call, module and rewritten function: [PROGRESS.md](docs/progress/PROGRESS.md). What is missing, step by step: [ROADMAP.md](docs/progress/ROADMAP.md). Function by function: [functions.csv](docs/progress/functions.csv).
<!-- progress:end -->

### XDK library functions on Any360's natives (Any360 0.1.1391, 2026-12-25)

- Bound: the C runtime functions Any360 recognises in all three modules (`any360_bind_xdk_crt`: 17 in SPLITSECOND1.DLL,
  7 in SKIPPER.DLL, 3 in the executable), and in SPLITSECOND1.DLL `_get_exp`, `_isnan`, `strchr`, `strrchr`, `wcslen`,
  XAPI's `GetLastError` / `SetLastError`, 13 D3D runtime functions on the module's device layout
  (`src/splitsecond1_xdk_natives.cpp`; the device layout is written at build time from Any360's
  `titles/splitsecond/d3d_layout.json`), and both modules' D3D GPU wait step.
- In-game check (`--any360_xdk_verify=true --any360_xdk_unchecked=true`, race route, 240 s, into the race, Any360
  0.1.1391, 2026-12-25), counted per bound address: **0 different** at every address the route calls, among them memcpy
  (38 M calls at 0x888BC0D0), memset, memmove, `_stricmp`, `exp`, u64-to-double, four character classes, three strtol
  entries, the D3D blend and state-field setters, and the D3D dirty words (21 M calls, after their 0.1.1391 change).
  Not called on the route, so still unproven: SKIPPER.DLL's `atoi` (0x980C79D0), `_stricmp` (0x980C9AA0), `exp`
  (0x980C8898), two character classes and two strtol addresses, plus one character class (0x888C0840) and two strtol
  addresses (0x88C7AEA8, 0x888BFB10) in SPLITSECOND1.DLL, and `strlen_words`. Each has a row in Any360's
  `docs/NATIVES_TRACKING.md`; the proofs are in its `db/native_proofs.json` (0.1.1415).
- D3D self-test (`--any360_d3d_selftest=true`, the module's cases on a copy of its device, Any360 0.1.1391): 13 cases,
  3,000 calls each, 0 declined, **0 different**, nothing allocated: AddRef 3.99x and Release 2.62x the module's own
  code, the dirty words 4.93x, VertexBuffer Unlock 6.96x, format block 1.99x, texture dimensions 1.20x, GetType 1.25x,
  the two blend setters 1.75x, and ViewportEnable, PrimitiveResetIndex, HiZ control byte 1 and SetIndices at 1.00x.
- Left out: `mbtowc` (not called on the
  route, so not checked in game), SetPredication, RingMakeSpace, BlockUntilIdle (device fields not read yet in this
  title's layout), UpdateShaderControl (no handler of its own), DrawVerticesUP (0x888E4418: declines while verified,
  and the D3D self-test's case does not fit this device yet; on branch `work/drawverticesup-selftest` until it does),
  D3D_LinkShaders (0x888EFE28: its arguments and its byte-8 test match Any360's native by reading, but neither the
  in-game check nor Any360's test covers it yet; unbound until proven against this build's code), the sampler min and
  mag filter setters (0x888D5878 / 0x888D5A20: proven only on Any360's next device layout).

### What still runs on ReXGlue (offline audit, 2026-12-25, port dc5ebf6 against Any360 671eb481)

- Every system call group is on `any360::sys` (`SetDefaultSystemGroups("all")`), controller input included, with
  Any360's own input lock (the port's lock was removed in dc5ebf6).
- 234 of the three modules' 245 named imports are bound to Any360. The other 11 exist in `any360::sys` but no binding
  include binds them yet (Any360's fn-handler item F95), so the reference runtime still answers them:
  VdEnableDisableClockGating, VdGetCurrentDisplayGamma, VdGetCurrentDisplayInformation, VdIsHSIOTrainingSucceeded,
  VdPersistDisplay, VdQueryVideoFlags, VdQueryVideoMode, VdRetrainEDRAM, VdRetrainEDRAMWorker, VdSetDisplayMode
  (SKIPPER.DLL and SPLITSECOND1.DLL) and XGetVideoMode (SPLITSECOND1.DLL). No import is missing from Any360.
- Button prompts: still the game's own art, not on Any360's glyphs yet (study in progress).
- By design: the runtime's base (the recompiled code's context and memory, startup, logging, settings).

<!-- title_readme:stages begin a20ba983 -->
The game's PowerPC executable is translated ahead of time into C++ ([ReXGlue](https://github.com/rexglue/rexglue-sdk)) and compiled for the PC, so the game's own code runs directly on the processor. Under it, something has to stand in for the console: its system calls, its GPU, the libraries the game was linked with. In a recompilation port that is an emulation layer. Here it is replaced piece by piece by native code, and the game's own functions are then rewritten in C++, each proven against the original, until the result is an ordinary portable program.

| Step | What runs under the game | State here |
|---|---|---|
| Recompiled | ReXGlue's runtime: emulated kernel, emulated GPU | the three modules fully translated, each into its own folder of `generated/` (branch targets the analyzer misses are declared in [config/](config/)) |
| System calls | `any360::sys`, native implementations of the Xbox 360 system calls | all eight groups, by default (`--any360_sys_groups=none` for ReXGlue's kernel); the DLL modules' imports are forwarded to the executable's; the controller calls under Any360's input lock |
| Graphics | `any360::gfx`, a Vulkan renderer fed by the game's own draw commands | by default (`--any360_gpu=false` for ReXGlue's GPU); menus and the first race drawn through `any360::gfx` (Any360 0.1.1391: the recorded race route, 240 s, into the race) |
| Library functions | `any360::xdk`, host versions of the XDK functions linked into the game | not started: 24 XDK and C runtime functions found by their instructions (the D3D runtime and the CRT are linked twice, once in each DLL) |
| Game code | C++ rewritten function by function, checked against the recompiled original | not started (the count is in the table above) |

Every system call, module and function, and what is missing in order: [docs/progress/PROGRESS.md](docs/progress/PROGRESS.md), [docs/progress/ROADMAP.md](docs/progress/ROADMAP.md).

<!-- title_readme:stages end -->
<!-- title_readme:built-on begin 454c019c -->
## Built on

- **[Any360](https://github.com/GaetanVigner/Any360)**, the runtime: a system layer, a Vulkan renderer and a library of native functions written once for every Xbox 360 game, with the tools that measure how much of a game runs on them. A game is a test bench for it, not its target: what one game needed is there for the next.
  - **`any360::sys`**: the console's system calls (files, threads, memory, profile and saves, audio with a native XMA decoder, input), each tested against the reference runtime.
  - **`any360::gfx`**: the Xbox 360 GPU's command stream drawn by a Vulkan renderer (resolution scale, host anti-aliasing, frame rates above the console's).
  - **`any360::xdk`**: the functions games link from the XDK, each with a reference model, unit tests and a benchmark, compared with the game's own code in game before it is bound.
- **[Any360Launcher](https://github.com/GaetanVigner/Any360Launcher)**, the launcher: one place to find, configure and start every Any360 game.

The other Xbox 360 games recompiled on Any360, each with the same report:

- [Crackdown](https://github.com/GaetanVigner/CrackdownRewrite)
- [The Simpsons Game](https://github.com/GaetanVigner/TheSimpsonsGameRewrite)
- [Test Drive Unlimited](https://github.com/GaetanVigner/TDURewrite)
- [Call of Duty: Black Ops](https://github.com/GaetanVigner/CoDBoRewrite)
- [Mirror's Edge](https://github.com/GaetanVigner/MirrorsEdgeRewrite)
- [WWE SmackDown vs. Raw 2009](https://github.com/GaetanVigner/SvR2009Rewrite)
- [Split/Second](https://github.com/GaetanVigner/SplitSecondRewrite) (this repository)
- [Far Cry 3](https://github.com/GaetanVigner/FarCry3Rewrite)
- [Forza Motorsport 2](https://github.com/GaetanVigner/Forza2Rewrite)
- [Fable II](https://github.com/GaetanVigner/Fable2Rewrite)
- [Grand Theft Auto IV](https://github.com/GaetanVigner/GTA4Rewrite)
- [Burnout Paradise](https://github.com/GaetanVigner/BurnoutParadiseRewrite)

How Any360 is designed and how far it is: [the project page](https://github.com/GaetanVigner/Any360), [its progress](https://github.com/GaetanVigner/Any360/blob/main/docs/progress.svg), [the rule native functions follow](https://github.com/GaetanVigner/Any360/blob/main/docs/NATIVE_FUNCTIONS.md).

<!-- title_readme:built-on end -->
<!-- title_readme:running begin 3924311f -->
## Running it

Both bindings are on by default: the game's DLL modules load through Any360, the system calls are on `any360::sys`, but for the video calls that no Any360 binding has yet (ReXGlue's runtime answers them), and the GPU on `any360::gfx` (Vulkan). Menus and races play; races are still slow (see the benchmark).

```
splitsecond.exe
```

`--any360_gpu=false` draws the game through ReXGlue's GPU instead of `any360::gfx`; `--any360_sys_groups=none` puts the Xbox system calls back on ReXGlue's kernel; `--any360_gpu_scale=2` renders at twice the console's resolution (1440p).

`--any360_fps_overlay=true` draws Any360's frame counter over the top-left corner of the picture (frames per second, frame time and the slowest of the last half second, median and 10% / 1% lows of the last 512 frames, GPU time a frame): the same for every game on `any360::gfx`, off by default and free when off. The Any360Launcher's Video options switch it on. In game, Any360's keys: F2 shows or hides it, F5 saves a screenshot, F6 profiles every thread, F8 records a GPU capture (docs/GFX.md in Any360).

<!-- title_readme:running end -->
<!-- title_readme:building begin 02710bc2 -->
## Building it yourself

Windows, Visual Studio 2022 with the C++ and Clang tools, an install of the ReXGlue SDK v0.10.0 with this port's runtime and Any360's patched code generator (`-Sdk`, the folder with `bin\rexglue.exe`, `include\` and `lib\`; see "The SDK" below), an [Any360](https://github.com/GaetanVigner/Any360) checkout (`-Any360`) and FFmpeg's headers for the XMA decoder (`-FFmpeg`).

The SDK. The public `rexglue.exe` must not be used: it rounds the fused vector multiply-adds twice and mistranslates some vector packs. Build the install from the public v0.10.0 one:

- `powershell -File tools\build-rexglue-sdk.ps1 -BaseInstall <public SDK> -Install <runtime SDK> -WorkDir <build folder>` builds this port's runtime (the patches in [patches/rexglue-sdk](patches/rexglue-sdk)).
- In the Any360 checkout, `powershell -File sdk\build-rexglue.ps1 -Base <runtime SDK> -Shared <folder>` builds `rexglue.exe` with Any360's patch series ([sdk/rexglue-sdk/patches](https://github.com/GaetanVigner/Any360/tree/main/sdk/rexglue-sdk/patches)). `<folder>\win-amd64` is the `<sdk>` below; `codegen.ps1` and `build.ps1` stop on any other generator.

1. Extract your disc into `game\` (for example with [extract-xiso](https://github.com/XboxDev/extract-xiso)), or make `game\` a junction to it, so that `game\default.xex`, `game\skipper.dll` and `game\splitsecond1.dll` exist.
2. `powershell -File codegen.ps1 -Sdk <sdk>` generates the C++ into `generated\default\`, `generated\skipper\` and `generated\splitsecond1\` (one codegen run per DLL).
3. `powershell -File build.ps1 -Sdk <sdk> -Any360 <any360> -FFmpeg <headers>` builds `out\build\splitsecond.exe` and one library per DLL module.
4. Run `out\build\splitsecond.exe`. It finds `game\` next to itself or in the repository; logs are written to `out\build\logs\`.

<!-- title_readme:building end -->
<!-- title_readme:fork begin da39a3ee -->
<!-- title_readme:fork end -->
<!-- title_readme:credits begin 93b75081 -->
## Credits

- Split/Second by Black Rock Studio, published by Disney Interactive Studios (2010).
- [ReXGlue SDK](https://github.com/rexglue/rexglue-sdk), the recompiler and runtime (BSD 3-Clause).
- [Any360](https://github.com/GaetanVigner/Any360) for the system layer, the renderer and the native library functions.

<!-- title_readme:credits end -->
<!-- title_readme:legal begin 7e5b483a -->
## Legal and licence

An unofficial fan project, not affiliated with or endorsed by Disney or Black Rock Studio. It is not a replacement for the game: you still need to own a copy, and nothing of the game is in this repository.

License: [GNU Affero General Public License v3.0](LICENSE) for this project's own code. Third-party components keep their own licences; the game's data and assets belong to their owners and are not included.

No game data, no game binaries and no keys are in this repository or its releases: you need your own copy of the game.

AI tools (Claude Code) are used for code analysis, development, testing and documentation of this rewrite; changes are directed and tested by the maintainer.

<!-- title_readme:legal end -->