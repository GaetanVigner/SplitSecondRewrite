# Split/Second: roadmap

Generated on 2026-12-25 with [PROGRESS.md](PROGRESS.md). The rewrite is done when nothing of the Xbox 360 or of ReXGlue's runtime is left under the game: every system call on `any360::sys`, graphics on `any360::gfx`, Any360 as the host, and the game's code as portable C++. Steps are in working order; each lists what it still needs.

## 1. System calls on any360::sys

232 of 245 imports run on `any360::sys`; 13 do not yet.

| Group | Calls to switch | Opt-in | Ready in Any360 | In Any360, not bound | Missing in Any360 |
|---|---|---|---|---|---|
| xam | 2 | 0 | 0 | 0 | 2 |
| video | 11 | 0 | 0 | 11 | 0 |

<details><summary>xam: 2 calls</summary>

`NetDll_XNetRegisterKey` (stub) `NetDll_XNetUnregisterKey` (stub)

</details>

<details><summary>video: 11 calls</summary>

`VdEnableDisableClockGating` (unbound) `VdGetCurrentDisplayGamma` (unbound) `VdGetCurrentDisplayInformation` (unbound) `VdIsHSIOTrainingSucceeded` (unbound) `VdPersistDisplay` (unbound) `VdQueryVideoFlags` (unbound) `VdQueryVideoMode` (unbound) `VdRetrainEDRAM` (unbound) `VdRetrainEDRAMWorker` (unbound) `VdSetDisplayMode` (unbound) `XGetVideoMode` (unbound)

</details>

## 2. Graphics on any360::gfx

The title draws through `any360::gfx`: by default (`--any360_gpu=false` for ReXGlue's GPU); menus and the first race drawn through `any360::gfx` (Any360 0.1.1391: the recorded race route, 240 s, into the race).

GPU features `any360::gfx` does not handle yet (1 of 286; none stops this title today, each is one a title may need):

| Family | Features |
|---|---|
| texture formats | k_1_REVERSE |

## 3. Any360 as the host

Shared by every title (Any360's own roadmap); the title follows once they land.

| Any360 step | What | State |
|---|---|---|
| 11 | third and fourth titles (Test Drive Unlimited, Sonic 06) | partial: Test Drive Unlimited boots to its title screen with all eight groups on `any360::sys` and no call reaching the runtime; gameplay, saves and sound not checked yet; Sonic 06 not started |
| 12 | paths no title took yet: `XMA*` decoding, STFS packages, several users, guide UIs, Live offline, xbdm | partial: 850 of 2,914 exports native with scenario tests; the reference stubs sorted ([docs/SYS_STUBS.md](https://github.com/GaetanVigner/Any360/blob/main/docs/SYS_STUBS.md)): none left to implement, all 114 Xenia stubs too answered natively (avatars, media, profile and user, content, information, Kinect, settings and others, guide screens, modules, input, network and notifications, the SMC and the last ones) (2 object and module calls, 10 content, network, callback and thread look-up calls, 9 language, memory, Xapi, IPTV and LZX decompression calls, 24 cryptography and key calls, 14 Win32 forms, 19 XAM information calls, 11 kernel calls, 16 guide and Kinect calls and 17 profile calls done), 255 debug only, 1,799 never seen |
| 13 | Any360's own host: XEX loader, address space, threads, guest dispatch, MMIO, devices | not started |
| 14 | the platform layer: window, input, audio, presenter on Windows and Linux (Steam Deck) | partial: SDL3 audio output only |
| 15 | graphics through `any360::gfx` only, no `rexgpu-xenos` | partial: three titles draw through `any360::gfx`, the GPU session's plan in [docs/GFX.md](https://github.com/GaetanVigner/Any360/blob/main/docs/GFX.md) |
| 16 | porting a new title: a converter served from GitHub (as AnyPS5) and built into the cross-platform launcher, from a XEX to a running build with no title-specific code in Any360 | not started |

## 4. Library and middleware code

SDK code linked into the executable is not decompiled: Any360 provides the same service natively and the whole range goes.

| Library range | Functions | Instructions | Replaced | Verified in the sandbox | Left |
|---|---|---|---|---|---|
| XDK D3DX and XGraphics (shader compiler) | 4,308 | 514,681 | 0 | 0 | 4,308 |
| XDK audio (XAudio, XMA) | 1,831 | 121,813 | 0 | 0 | 1,831 |
| XDK D3D runtime | 1,231 | 69,792 | 13 | 0 | 1,218 |
| C runtime (CRT) | 861 | 54,794 | 6 | 0 | 855 |
| libpng 1.2.35 | 307 | 21,867 | 0 | 0 | 307 |
| XAPI (Win32 layer over the kernel and XAM) | 373 | 20,434 | 2 | 0 | 371 |
| XDK Xbox Live and voice (XOnline, XHV) | 257 | 16,586 | 0 | 0 | 257 |
| zlib 1.2.3 | 109 | 14,376 | 0 | 0 | 109 |
| library functions among the game code | 6 | 669 | 0 | 0 | 6 |

Third-party middleware the game links (physics, AI, scripting, video and the like) is neither the game's own code nor something Any360 provides. It is not rewritten function by function: it stays recompiled, or is replaced by the vendor's library for the target platform (or an open implementation) once the game's code around it is portable.

| Middleware | Functions | Instructions |
|---|---|---|
| Havok Physics 5.5.0 | 4,515 | 291,769 |
| FMOD Ex 4.28.00 | 2,541 | 211,387 |
| Quazal Net-Z | 2,873 | 119,242 |
| Bink video | 132 | 15,918 |

## 5. Game code as portable C++

42,964 of 42,964 game functions are still recompiled PowerPC. The list, function by function, is [functions.csv](functions.csv) (state `recompiled` or `verified`). By module, largest first:

| Module | Functions left | Instructions left | Rewritten | Verified |
|---|---|---|---|---|
| SPLITSECOND1.DLL (the game) | 40,323 | 1,881,342 | 0 | 0 |
| SKIPPER.DLL | 2,611 | 125,870 | 0 | 0 |
| DEFAULT.XEX (the loader) | 30 | 863 | 0 | 0 |

Order of work: symbol recovery and library recognition first (they shrink this list), then leaf functions (no calls: each is checked alone), then their callers, module by module; every rewrite is bound over the recompiled function and proven equal in the guest sandbox before it replaces it (Any360's `pipeline/any360.py <title> select | decompile | bind | verify`).

## 6. This title

- Pad prompts on Any360's glyph sets: the button bitmaps of the CommonUI texture pack (docs/GLYPHS.md in the port), named by a trace launch, then the adapter behind a switch.
- The FPS targets (render scale x2, MSAA 4x, 1% lows): a 2+2 A/B per change on one GPU, the full both-GPU bench after the batch.
- Bind the 11 video calls any360::sys has once Any360's opt-in binding include (F95) lands.

## Known problems

- The capped verify run sat near 63 FPS in the race: whether the game has its own frame limiter is checked by the first uncapped bench.
- Runtime fix pending upstream (patch in the Crackdown repo): the 0x90000000-0x9FFFFFFF xex range gets its own backing pages and a module's function table is allocated in the heap that owns its address (SKIPPER.DLL at 0x98000000 and SPLITSECOND1.DLL at 0x88000000 no longer overlap; DEFAULT.XEX at 0x92000000 starts).
- Runtime fix pending upstream: re-initializing the GPU ring buffer (the loader module shuts its D3D down, the game module starts its own) resets the write pointer too; before, the command processor ran the new empty ring up to the old write pointer.
