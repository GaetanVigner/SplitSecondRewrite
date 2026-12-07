# Split/Second: roadmap

Generated on 2026-12-07 with [PROGRESS.md](PROGRESS.md). The rewrite is done when nothing of the Xbox 360 or of ReXGlue's runtime is left under the game: every system call on `any360::sys`, graphics on `any360::gfx`, Any360 as the host, and the game's code as portable C++. Steps are in working order; each lists what it still needs.

## 1. System calls on any360::sys

21 of 245 imports run on `any360::sys`; 224 do not yet.

| Group | Calls to switch | Of which Any360 already has | Missing in Any360 |
|---|---|---|---|
| stateless | 38 | 38 | 0 |
| files | 13 | 13 | 0 |
| objects | 21 | 21 | 0 |
| threads | 32 | 32 | 0 |
| memory | 17 | 17 | 0 |
| xam | 89 | 89 | 0 |
| input | 5 | 5 | 0 |
| audio | 7 | 7 | 0 |
| other | 2 | 1 | 1 |

<details><summary>stateless: 38 calls</summary>

`DbgBreakPoint` `DbgPrint` `ExGetXConfigSetting` `KeBugCheck` `KeBugCheckEx` `KeEnableFpuExceptions` `RtlCaptureContext` `RtlCompareMemoryUlong` `RtlFillMemoryUlong` `RtlImageXexHeaderField` `RtlInitAnsiString` `RtlMultiByteToUnicodeN` `RtlNtStatusToDosError` `RtlRaiseException` `RtlTimeFieldsToTime` `RtlTimeToTimeFields` `RtlUnicodeToMultiByteN` `RtlUnwind` `XGetAVPack` `XGetGameRegion` `XGetLanguage` `XamGetExecutionId` `XamGetSystemVersion` `XamVoiceClose` `XamVoiceCreate` `XamVoiceHeadsetPresent` `XamVoiceSubmitPacket` `XeCryptBnQwBeSigVerify` `XeCryptRotSumSha` `XeCryptSha` `XeKeysGetKey` `__C_specific_handler` `_snwprintf` `_vscwprintf` `_vsnprintf` `sprintf` `swprintf` `vswprintf`

</details>

<details><summary>files: 13 calls</summary>

`NtCreateFile` `NtFlushBuffersFile` `NtOpenFile` `NtQueryDirectoryFile` `NtQueryFullAttributesFile` `NtQueryInformationFile` `NtQueryVolumeInformationFile` `NtReadFile` `NtReadFileScatter` `NtSetInformationFile` `NtWriteFile` `ObCreateSymbolicLink` `ObDeleteSymbolicLink`

</details>

<details><summary>objects: 21 calls</summary>

`KeResetEvent` `KeSetEvent` `KeWaitForMultipleObjects` `KeWaitForSingleObject` `NtCancelTimer` `NtClearEvent` `NtClose` `NtCreateEvent` `NtCreateMutant` `NtCreateSemaphore` `NtCreateTimer` `NtDuplicateObject` `NtReleaseMutant` `NtReleaseSemaphore` `NtSetEvent` `NtSetTimerEx` `NtWaitForMultipleObjectsEx` `NtWaitForSingleObjectEx` `ObDereferenceObject` `ObReferenceObject` `ObReferenceObjectByHandle`

</details>

<details><summary>threads: 32 calls</summary>

`ExCreateThread` `ExTerminateThread` `HalReturnToFirmware` `KeAcquireSpinLockAtRaisedIrql` `KeDelayExecutionThread` `KeEnterCriticalRegion` `KeGetCurrentProcessType` `KeInitializeApc` `KeInitializeDpc` `KeInsertQueueApc` `KeLeaveCriticalRegion` `KeQueryBasePriorityThread` `KeQueryPerformanceFrequency` `KeQuerySystemTime` `KeReleaseSpinLockFromRaisedIrql` `KeSetAffinityThread` `KeSetBasePriorityThread` `KeTlsAlloc` `KeTlsFree` `KeTlsGetValue` `KeTlsSetValue` `KfAcquireSpinLock` `KfReleaseSpinLock` `KiApcNormalRoutineNop` `NtResumeThread` `NtSuspendThread` `NtYieldExecution` `RtlEnterCriticalSection` `RtlInitializeCriticalSection` `RtlInitializeCriticalSectionAndSpinCount` `RtlLeaveCriticalSection` `RtlTryEnterCriticalSection`

</details>

<details><summary>memory: 17 calls</summary>

`ExAllocatePoolWithTag` `ExFreePool` `KeLockL2` `KeUnlockL2` `MmAllocatePhysicalMemoryEx` `MmFreePhysicalMemory` `MmGetPhysicalAddress` `MmMapIoSpace` `MmQueryAddressProtect` `MmQueryAllocationSize` `MmQueryStatistics` `MmSetAddressProtect` `NtAllocateVirtualMemory` `NtFreeVirtualMemory` `NtQueryVirtualMemory` `XamAlloc` `XamFree`

</details>

<details><summary>xam: 89 calls</summary>

`ExRegisterTitleTerminateNotification` `NetDll_WSACleanup` `NetDll_WSACloseEvent` `NetDll_WSACreateEvent` `NetDll_WSAGetLastError` `NetDll_WSAGetOverlappedResult` `NetDll_WSARecvFrom` `NetDll_WSAResetEvent` `NetDll_WSASendTo` `NetDll_WSAStartup` `NetDll_WSAWaitForMultipleEvents` `NetDll_XNetCleanup` `NetDll_XNetCreateKey` `NetDll_XNetDnsLookup` `NetDll_XNetDnsRelease` `NetDll_XNetGetEthernetLinkStatus` `NetDll_XNetGetTitleXnAddr` `NetDll_XNetQosListen` `NetDll_XNetQosLookup` `NetDll_XNetQosRelease` `NetDll_XNetRegisterKey` `NetDll_XNetSetSystemLinkPort` `NetDll_XNetStartup` `NetDll_XNetUnregisterKey` `NetDll_XNetXnAddrToInAddr` `NetDll___WSAFDIsSet` `NetDll_accept` `NetDll_bind` `NetDll_closesocket` `NetDll_connect` `NetDll_getsockname` `NetDll_inet_addr` `NetDll_ioctlsocket` `NetDll_listen` `NetDll_recv` `NetDll_recvfrom` `NetDll_select` `NetDll_send` `NetDll_sendto` `NetDll_setsockopt` `NetDll_shutdown` `NetDll_socket` `XMsgCancelIORequest` `XMsgCompleteIORequest` `XMsgInProcessCall` `XMsgStartIORequest` `XMsgStartIORequestEx` `XNotifyGetNext` `XNotifyPositionUI` `XamContentClose` `XamContentCreateEnumerator` `XamContentCreateEx` `XamContentDelete` `XamContentGetCreator` `XamContentGetDeviceData` `XamEnumerate` `XamGetOverlappedResult` `XamGetPrivateEnumStructureFromHandle` `XamLoaderTerminateTitle` `XamNotifyCreateListener` `XamSessionCreateHandle` `XamSessionRefObjByHandle` `XamShowAchievementsUI` `XamShowDeviceSelectorUI` `XamShowFriendRequestUI` `XamShowFriendsUI` `XamShowGameInviteUI` `XamShowGamerCardUIForXUID` `XamShowKeyboardUI` `XamShowMarketplaceUI` `XamShowMessageBoxUIEx` `XamShowPlayerReviewUI` `XamShowSigninUI` `XamTaskSchedule` `XamUserAreUsersFriends` `XamUserCheckPrivilege` `XamUserCreateAchievementEnumerator` `XamUserCreateStatsEnumerator` `XamUserGetName` `XamUserGetSigninInfo` `XamUserGetSigninState` `XamUserGetXUID` `XamUserReadProfileSettings` `XexCheckExecutablePrivilege` `XexGetModuleHandle` `XexGetModuleSection` `XexGetProcedureAddress` `XexLoadImage` `XexUnloadImage`

</details>

<details><summary>input: 5 calls</summary>

`XamInputGetCapabilities` `XamInputGetKeystrokeEx` `XamInputGetState` `XamInputSetState` `XamUserGetDeviceContext`

</details>

<details><summary>audio: 7 calls</summary>

`XAudioGetSpeakerConfig` `XAudioGetVoiceCategoryVolume` `XAudioRegisterRenderDriverClient` `XAudioSubmitRenderDriverFrame` `XAudioUnregisterRenderDriverClient` `XMACreateContext` `XMAReleaseContext`

</details>

<details><summary>other: 2 calls</summary>

`MicDeviceRequest` `RmcDeviceRequest` (stub)

</details>

## 2. Graphics on any360::gfx

The title draws through `any360::gfx`: opt-in: `--any360_gpu=true`; menus clean, a race reached and drawn clean on Any360 0.1.576 (592aa81), at 1.0-1.3 FPS in the race on 6 quiet cores (2026-12-07).

Still to do: make it the default renderer (today ReXGlue's Xenos emulation is), then drop the emulated GPU from the build.

- memexport: about 130 exports a frame, each one flushed and waited for (about 130 GPU idles a frame); the generic fix (exports of a batch together, read back at its end, kept in video memory for later draws) is in progress, measured on bench v2 exports-stream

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
| XDK D3D runtime (SPLITSECOND1.DLL) | 600 | 30,681 | 0 | 0 | 600 |
| C runtime (SPLITSECOND1.DLL) | 354 | 18,439 | 0 | 0 | 354 |

## 5. Game code as portable C++

61,354 of 61,354 game functions are still recompiled PowerPC. The list, function by function, is [functions.csv](functions.csv) (state `recompiled` or `verified`). By module, largest first:

| Module | Functions left | Instructions left | Rewritten | Verified |
|---|---|---|---|---|
| SPLITSECOND1.DLL (the game) | 56,728 | 3,175,119 | 0 | 0 |
| SKIPPER.DLL | 4,430 | 248,271 | 0 | 0 |
| DEFAULT.XEX (the loader) | 196 | 8,893 | 0 | 0 |

Order of work: symbol recovery and library recognition first (they shrink this list), then leaf functions (no calls: each is checked alone), then their callers, module by module; every rewrite is bound over the recompiled function and proven equal in the guest sandbox before it replaces it (Any360's `pipeline/any360.py <title> select | decompile | bind | verify`).

## 6. This title

- Retest the race on the Any360 release with the memexport fix; then a 5-launch FPS baseline (average, median, 1%/10% lows).
- Any360: load XAM through the module loader so `--any360_sys_groups` can include `xam` for a title made of DLL modules.
- Bind the system calls (`--any360_sys_groups`) group by group once the race runs at speed.

## Known problems

- A hang once while loading a race on Any360 0.1.572 (command processor waiting on a memory fence, game threads spinning); not reproduced since.
- Runtime fix pending upstream (patch in the Crackdown repo): the 0x90000000-0x9FFFFFFF xex range gets its own backing pages and a module's function table is allocated in the heap that owns its address (SKIPPER.DLL at 0x98000000 and SPLITSECOND1.DLL at 0x88000000 no longer overlap; DEFAULT.XEX at 0x92000000 starts).
- Runtime fix pending upstream: re-initializing the GPU ring buffer (the loader module shuts its D3D down, the game module starts its own) resets the write pointer too; before, the command processor ran the new empty ring up to the old write pointer.
