# Split/Second Rewrite

**Split/Second (Xbox 360, 2010), statically recompiled to native PC code and rewritten, step by step, onto [Any360](https://github.com/GaetanVigner/Any360).** It starts from a recompilation of the game's three code modules with ReXGlue v0.10.0: DEFAULT.XEX, a small loader, and two XEX DLLs it loads, SKIPPER.DLL and SPLITSECOND1.DLL (the game). It is the first title on Any360 whose code lives in DLL modules.

**No game data and no game binaries are here.** You need your own copy of the game (the USA/Europe disc, title 425607E7); the recompiled C++ is generated on your machine from your disc's DEFAULT.XEX, SKIPPER.DLL and SPLITSECOND1.DLL.

**Built and tested with Any360 0.1.576** ([v0.1.576](https://github.com/GaetanVigner/Any360/releases/tag/v0.1.576), 592aa81): with `--any360_gpu=true` the game runs on Any360's renderer through its menus into a race, drawn clean, at 1.0-1.3 FPS in the race (2026-12-07, 6 quiet cores). The renderer waits for the GPU after each of the race's ~130 memory exports a frame; the generic fix is in progress in Any360.

## Where the rewrite stands

<!-- progress:begin -->
[![Split/Second: rewrite progress](docs/progress/progress.svg)](docs/progress/PROGRESS.md)

| | Where it stands |
|---|---|
| **System calls** | 21 of 245 on `any360::sys`, 223 more ready in Any360 (opt-in) |
| **Graphics** | `any360::gfx`, a Vulkan renderer handling 285 of 286 Xbox 360 GPU features (opt-in) |
| **Host** | ReXGlue's loader, threads and window; Any360's own host is not started |
| **Game code** | 0 of 61,354 functions rewritten in C++ (0%) |

Updated 2026-12-07, built and tested with Any360 0.1.576 (592aa81). Every system call, module and rewritten function: [PROGRESS.md](docs/progress/PROGRESS.md). What is missing, step by step: [ROADMAP.md](docs/progress/ROADMAP.md). Function by function: [functions.csv](docs/progress/functions.csv).
<!-- progress:end -->

## What this is

The game's PowerPC executable is translated ahead of time into C++ ([ReXGlue](https://github.com/rexglue/rexglue-sdk)) and compiled for the PC, so the game's own code runs directly on the processor. Under it, something has to stand in for the console: its system calls, its GPU, the libraries the game was linked with. In a recompilation port that is an emulation layer. Here it is replaced piece by piece by native code, and the game's own functions are then rewritten in C++, each proven against the original, until the result is an ordinary portable program.

| Step | What runs under the game | State here |
|---|---|---|
| Recompiled | ReXGlue's runtime: emulated kernel, emulated GPU | the three modules fully translated, each into its own folder of `generated/` (branch targets the analyzer misses are declared in [config/](config/)) |
| System calls | `any360::sys`, native implementations of the Xbox 360 system calls | not bound yet (`--any360_sys_groups=none`): the DLL modules' imports are forwarded to the executable's; XAM module loading comes next |
| Graphics | `any360::gfx`, a Vulkan renderer fed by the game's own draw commands | opt-in, `--any360_gpu=true`: menus and races drawn clean, the race slow (see above) |
| Library functions | `any360::xdk`, host versions of the XDK functions linked into the game | not started: 24 XDK and C runtime functions found by their instructions (the D3D runtime and the CRT are linked twice, once in each DLL) |
| Game code | C++ rewritten function by function, checked against the recompiled original | not started (the count is in the table above) |

Every system call, module and function, and what is missing in order: [docs/progress/PROGRESS.md](docs/progress/PROGRESS.md), [docs/progress/ROADMAP.md](docs/progress/ROADMAP.md).

## Any360

[Any360](https://github.com/GaetanVigner/Any360) is the toolkit this rewrite is built on: a system layer, a renderer and a library of native functions written once for every Xbox 360 game, with the tools that measure how much of a game runs on them. A game is a test bench for it, not its target: what one game needed is there for the next, and each piece is checked in the games before it is trusted.

- **`any360::sys`**: the console's system calls (files, threads, memory, profile and saves, audio with a native XMA decoder, input), each tested against the reference runtime.
- **`any360::gfx`**: the Xbox 360 GPU's command stream drawn by a Vulkan renderer (resolution scale, host anti-aliasing, frame rates above the console's).
- **`any360::xdk`**: the functions games link from the XDK (the C runtime's `memcpy`, `memmove`, `memset`, the vector copy), each with a reference model, unit tests and a benchmark, and compared with the game's own code on every call in game before it is bound.

The games rewritten on it, each with the same report of where it stands:

- [Crackdown](https://github.com/GaetanVigner/CrackdownRewrite)
- [The Simpsons Game](https://github.com/GaetanVigner/TheSimpsonsGameRewrite)
- [Test Drive Unlimited](https://github.com/GaetanVigner/TDURewrite)
- [Call of Duty: Black Ops](https://github.com/GaetanVigner/CoDBoRewrite)
- [Mirror's Edge](https://github.com/GaetanVigner/MirrorsEdgeRewrite)

How it is designed and how far it is: [the project page](https://github.com/GaetanVigner/Any360), [its progress](https://github.com/GaetanVigner/Any360/blob/main/docs/progress.svg), [the rule native functions follow](https://github.com/GaetanVigner/Any360/blob/main/docs/NATIVE_FUNCTIONS.md).

## Running it on Any360

```
splitsecond.exe --any360_gpu=true --any360_sys_groups=none
```

The game reaches its menus and races on Any360's renderer. The system calls stay on the runtime (`--any360_sys_groups=none`) until Any360 loads XAM for a title made of DLL modules. The window title shows the Any360 version the game was built with.

`--any360_fps_overlay=true` draws Any360's frame counter over the top-left corner of the picture (frames per second, frame time and the slowest of the last half second, median and 10% / 1% lows of the last 512 frames, GPU time a frame): the same for every game on `any360::gfx`, off by default and free when off. The Any360Launcher's Video options switch it on. In game, Any360's keys: F2 shows or hides it, F5 saves a screenshot, F6 profiles every thread, F8 records a GPU capture (docs/GFX.md in Any360).

## Building

Windows, Visual Studio 2022 with the C++ and Clang tools, an install of the ReXGlue SDK v0.10.0 (`-Sdk`, the folder with `binexglue.exe`, `include\` and `lib\`), an [Any360](https://github.com/GaetanVigner/Any360) checkout (`-Any360`) and FFmpeg's headers for the XMA decoder (`-FFmpeg`).

1. Extract your disc into `game\` (for example with [extract-xiso](https://github.com/XboxDev/extract-xiso)), or make `game\` a junction to it, so that `game\default.xex`, `game\skipper.dll` and `game\splitsecond1.dll` exist.
2. `powershell -File codegen.ps1 -Sdk <sdk>` generates the C++ into `generated\default\`, `generated\skipper\` and `generated\splitsecond1\` (one codegen run per DLL).
3. `powershell -File build.ps1 -Sdk <sdk> -Any360 <any360> -FFmpeg <headers>` builds `outuild\splitsecond.exe` and one library per DLL module.
4. Run `outuild\splitsecond.exe`. It finds `game\` next to itself or in the repository; logs are written to `outuild\logs\`.

## Credits

- Split/Second by Black Rock Studio, published by Disney Interactive Studios (2010).
- [ReXGlue SDK](https://github.com/rexglue/rexglue-sdk), the recompiler and runtime (BSD 3-Clause).
- [Any360](https://github.com/GaetanVigner/Any360) for the system layer, the renderer and the native library functions.

## Legal and licence

An unofficial fan project, not affiliated with or endorsed by Disney or Black Rock Studio. It is not a replacement for the game: you still need to own a copy, and nothing of the game is in this repository.

AI tools (Claude Code) are used for code analysis, development, testing and documentation of this rewrite; changes are directed and tested by the maintainer.
