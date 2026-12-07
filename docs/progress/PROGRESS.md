# Split/Second: rewrite progress

Generated on 2026-12-07 by [Any360](https://github.com/GaetanVigner/Any360)'s `tools/title_progress.py`. Built and tested with Any360 0.1.576 (592aa81). What is still missing, step by step: [ROADMAP.md](ROADMAP.md). Every function: [functions.csv](functions.csv). Counts: [progress.json](progress.json).

![Progress](progress.svg)

## Where it stands

| Axis | Done | Of | Share | Notes |
|---|---|---|---|---|
| System calls on `any360::sys` | 21 | 245 | 8.6% | not bound yet: `--any360_sys_groups=none`; the DLL modules' imports are forwarded to the executable's (Any360 0.1.569, module import forwarding), XAM module loading is next |
| Graphics on `any360::gfx` (GPU features Any360 handles) | 285 | 286 | 100% | opt-in: `--any360_gpu=true`; menus clean, a race reached and drawn clean on Any360 0.1.576 (592aa81), at 1.0-1.3 FPS in the race on 6 quiet cores (2026-12-07) |
| Host (XEX loader, address space, threads, window, input, audio output) | 0 | 2 | 0% | ReXGlue's host runs the title; Any360 steps 13 and 14 |
| Game functions rewritten in C++ | 0 | 61,354 | 0% | 0 more verified against the original in the sandbox |
| Library functions (SDK, middleware) replaced | 0 | 954 | 0% | replaced as units, not decompiled |
| Middleware functions (third-party physics, AI, scripting, video) | - | 0 | - | kept recompiled or relinked from the vendor's library, not rewritten |
| Instructions of rewritten functions | 0 | 3,481,403 | 0% | PowerPC instructions of the original |

## System calls

The 245 kernel and XAM functions the title imports, by the group a title switches to `any360::sys` at once. **any360**: on any360::sys in this title. **ready**: native in Any360, not switched on in this title yet. **runtime**: ReXGlue's runtime. **stub**: a stub in every runtime. **missing**: provided by nothing.

| Group | any360 | ready | runtime | stub | missing | Total |
|---|---|---|---|---|---|---|
| stateless | 0 | 38 | 0 | 0 | 0 | 38 |
| files | 0 | 13 | 0 | 0 | 0 | 13 |
| objects | 0 | 21 | 0 | 0 | 0 | 21 |
| threads | 0 | 32 | 0 | 0 | 0 | 32 |
| memory | 0 | 17 | 0 | 0 | 0 | 17 |
| xam | 0 | 89 | 0 | 0 | 0 | 89 |
| input | 0 | 5 | 0 | 0 | 0 | 5 |
| audio | 0 | 7 | 0 | 0 | 0 | 7 |
| video | 21 | 0 | 0 | 0 | 0 | 21 |
| other | 0 | 1 | 0 | 1 | 0 | 2 |

<details><summary>Every call</summary>

| Group | Library | Function | State |
|---|---|---|---|
| stateless | xboxkrnl | `DbgBreakPoint` | ready |
| stateless | xboxkrnl | `DbgPrint` | ready |
| stateless | xboxkrnl | `ExGetXConfigSetting` | ready |
| stateless | xboxkrnl | `KeBugCheck` | ready |
| stateless | xboxkrnl | `KeBugCheckEx` | ready |
| stateless | xboxkrnl | `KeEnableFpuExceptions` | ready |
| stateless | xboxkrnl | `RtlCaptureContext` | ready |
| stateless | xboxkrnl | `RtlCompareMemoryUlong` | ready |
| stateless | xboxkrnl | `RtlFillMemoryUlong` | ready |
| stateless | xboxkrnl | `RtlImageXexHeaderField` | ready |
| stateless | xboxkrnl | `RtlInitAnsiString` | ready |
| stateless | xboxkrnl | `RtlMultiByteToUnicodeN` | ready |
| stateless | xboxkrnl | `RtlNtStatusToDosError` | ready |
| stateless | xboxkrnl | `RtlRaiseException` | ready |
| stateless | xboxkrnl | `RtlTimeFieldsToTime` | ready |
| stateless | xboxkrnl | `RtlTimeToTimeFields` | ready |
| stateless | xboxkrnl | `RtlUnicodeToMultiByteN` | ready |
| stateless | xboxkrnl | `RtlUnwind` | ready |
| stateless | xam | `XGetAVPack` | ready |
| stateless | xam | `XGetGameRegion` | ready |
| stateless | xam | `XGetLanguage` | ready |
| stateless | xam | `XamGetExecutionId` | ready |
| stateless | xam | `XamGetSystemVersion` | ready |
| stateless | xam | `XamVoiceClose` | ready |
| stateless | xam | `XamVoiceCreate` | ready |
| stateless | xam | `XamVoiceHeadsetPresent` | ready |
| stateless | xam | `XamVoiceSubmitPacket` | ready |
| stateless | xboxkrnl | `XeCryptBnQwBeSigVerify` | ready |
| stateless | xboxkrnl | `XeCryptRotSumSha` | ready |
| stateless | xboxkrnl | `XeCryptSha` | ready |
| stateless | xboxkrnl | `XeKeysGetKey` | ready |
| stateless | xboxkrnl | `__C_specific_handler` | ready |
| stateless | xboxkrnl | `_snwprintf` | ready |
| stateless | xboxkrnl | `_vscwprintf` | ready |
| stateless | xboxkrnl | `_vsnprintf` | ready |
| stateless | xboxkrnl | `sprintf` | ready |
| stateless | xboxkrnl | `swprintf` | ready |
| stateless | xboxkrnl | `vswprintf` | ready |
| files | xboxkrnl | `NtCreateFile` | ready |
| files | xboxkrnl | `NtFlushBuffersFile` | ready |
| files | xboxkrnl | `NtOpenFile` | ready |
| files | xboxkrnl | `NtQueryDirectoryFile` | ready |
| files | xboxkrnl | `NtQueryFullAttributesFile` | ready |
| files | xboxkrnl | `NtQueryInformationFile` | ready |
| files | xboxkrnl | `NtQueryVolumeInformationFile` | ready |
| files | xboxkrnl | `NtReadFile` | ready |
| files | xboxkrnl | `NtReadFileScatter` | ready |
| files | xboxkrnl | `NtSetInformationFile` | ready |
| files | xboxkrnl | `NtWriteFile` | ready |
| files | xboxkrnl | `ObCreateSymbolicLink` | ready |
| files | xboxkrnl | `ObDeleteSymbolicLink` | ready |
| objects | xboxkrnl | `KeResetEvent` | ready |
| objects | xboxkrnl | `KeSetEvent` | ready |
| objects | xboxkrnl | `KeWaitForMultipleObjects` | ready |
| objects | xboxkrnl | `KeWaitForSingleObject` | ready |
| objects | xboxkrnl | `NtCancelTimer` | ready |
| objects | xboxkrnl | `NtClearEvent` | ready |
| objects | xboxkrnl | `NtClose` | ready |
| objects | xboxkrnl | `NtCreateEvent` | ready |
| objects | xboxkrnl | `NtCreateMutant` | ready |
| objects | xboxkrnl | `NtCreateSemaphore` | ready |
| objects | xboxkrnl | `NtCreateTimer` | ready |
| objects | xboxkrnl | `NtDuplicateObject` | ready |
| objects | xboxkrnl | `NtReleaseMutant` | ready |
| objects | xboxkrnl | `NtReleaseSemaphore` | ready |
| objects | xboxkrnl | `NtSetEvent` | ready |
| objects | xboxkrnl | `NtSetTimerEx` | ready |
| objects | xboxkrnl | `NtWaitForMultipleObjectsEx` | ready |
| objects | xboxkrnl | `NtWaitForSingleObjectEx` | ready |
| objects | xboxkrnl | `ObDereferenceObject` | ready |
| objects | xboxkrnl | `ObReferenceObject` | ready |
| objects | xboxkrnl | `ObReferenceObjectByHandle` | ready |
| threads | xboxkrnl | `ExCreateThread` | ready |
| threads | xboxkrnl | `ExTerminateThread` | ready |
| threads | xboxkrnl | `HalReturnToFirmware` | ready |
| threads | xboxkrnl | `KeAcquireSpinLockAtRaisedIrql` | ready |
| threads | xboxkrnl | `KeDelayExecutionThread` | ready |
| threads | xboxkrnl | `KeEnterCriticalRegion` | ready |
| threads | xboxkrnl | `KeGetCurrentProcessType` | ready |
| threads | xboxkrnl | `KeInitializeApc` | ready |
| threads | xboxkrnl | `KeInitializeDpc` | ready |
| threads | xboxkrnl | `KeInsertQueueApc` | ready |
| threads | xboxkrnl | `KeLeaveCriticalRegion` | ready |
| threads | xboxkrnl | `KeQueryBasePriorityThread` | ready |
| threads | xboxkrnl | `KeQueryPerformanceFrequency` | ready |
| threads | xboxkrnl | `KeQuerySystemTime` | ready |
| threads | xboxkrnl | `KeReleaseSpinLockFromRaisedIrql` | ready |
| threads | xboxkrnl | `KeSetAffinityThread` | ready |
| threads | xboxkrnl | `KeSetBasePriorityThread` | ready |
| threads | xboxkrnl | `KeTlsAlloc` | ready |
| threads | xboxkrnl | `KeTlsFree` | ready |
| threads | xboxkrnl | `KeTlsGetValue` | ready |
| threads | xboxkrnl | `KeTlsSetValue` | ready |
| threads | xboxkrnl | `KfAcquireSpinLock` | ready |
| threads | xboxkrnl | `KfReleaseSpinLock` | ready |
| threads | xboxkrnl | `KiApcNormalRoutineNop` | ready |
| threads | xboxkrnl | `NtResumeThread` | ready |
| threads | xboxkrnl | `NtSuspendThread` | ready |
| threads | xboxkrnl | `NtYieldExecution` | ready |
| threads | xboxkrnl | `RtlEnterCriticalSection` | ready |
| threads | xboxkrnl | `RtlInitializeCriticalSection` | ready |
| threads | xboxkrnl | `RtlInitializeCriticalSectionAndSpinCount` | ready |
| threads | xboxkrnl | `RtlLeaveCriticalSection` | ready |
| threads | xboxkrnl | `RtlTryEnterCriticalSection` | ready |
| memory | xboxkrnl | `ExAllocatePoolWithTag` | ready |
| memory | xboxkrnl | `ExFreePool` | ready |
| memory | xboxkrnl | `KeLockL2` | ready |
| memory | xboxkrnl | `KeUnlockL2` | ready |
| memory | xboxkrnl | `MmAllocatePhysicalMemoryEx` | ready |
| memory | xboxkrnl | `MmFreePhysicalMemory` | ready |
| memory | xboxkrnl | `MmGetPhysicalAddress` | ready |
| memory | xboxkrnl | `MmMapIoSpace` | ready |
| memory | xboxkrnl | `MmQueryAddressProtect` | ready |
| memory | xboxkrnl | `MmQueryAllocationSize` | ready |
| memory | xboxkrnl | `MmQueryStatistics` | ready |
| memory | xboxkrnl | `MmSetAddressProtect` | ready |
| memory | xboxkrnl | `NtAllocateVirtualMemory` | ready |
| memory | xboxkrnl | `NtFreeVirtualMemory` | ready |
| memory | xboxkrnl | `NtQueryVirtualMemory` | ready |
| memory | xam | `XamAlloc` | ready |
| memory | xam | `XamFree` | ready |
| xam | xboxkrnl | `ExRegisterTitleTerminateNotification` | ready |
| xam | xam | `NetDll_WSACleanup` | ready |
| xam | xam | `NetDll_WSACloseEvent` | ready |
| xam | xam | `NetDll_WSACreateEvent` | ready |
| xam | xam | `NetDll_WSAGetLastError` | ready |
| xam | xam | `NetDll_WSAGetOverlappedResult` | ready |
| xam | xam | `NetDll_WSARecvFrom` | ready |
| xam | xam | `NetDll_WSAResetEvent` | ready |
| xam | xam | `NetDll_WSASendTo` | ready |
| xam | xam | `NetDll_WSAStartup` | ready |
| xam | xam | `NetDll_WSAWaitForMultipleEvents` | ready |
| xam | xam | `NetDll_XNetCleanup` | ready |
| xam | xam | `NetDll_XNetCreateKey` | ready |
| xam | xam | `NetDll_XNetDnsLookup` | ready |
| xam | xam | `NetDll_XNetDnsRelease` | ready |
| xam | xam | `NetDll_XNetGetEthernetLinkStatus` | ready |
| xam | xam | `NetDll_XNetGetTitleXnAddr` | ready |
| xam | xam | `NetDll_XNetQosListen` | ready |
| xam | xam | `NetDll_XNetQosLookup` | ready |
| xam | xam | `NetDll_XNetQosRelease` | ready |
| xam | xam | `NetDll_XNetRegisterKey` | ready |
| xam | xam | `NetDll_XNetSetSystemLinkPort` | ready |
| xam | xam | `NetDll_XNetStartup` | ready |
| xam | xam | `NetDll_XNetUnregisterKey` | ready |
| xam | xam | `NetDll_XNetXnAddrToInAddr` | ready |
| xam | xam | `NetDll___WSAFDIsSet` | ready |
| xam | xam | `NetDll_accept` | ready |
| xam | xam | `NetDll_bind` | ready |
| xam | xam | `NetDll_closesocket` | ready |
| xam | xam | `NetDll_connect` | ready |
| xam | xam | `NetDll_getsockname` | ready |
| xam | xam | `NetDll_inet_addr` | ready |
| xam | xam | `NetDll_ioctlsocket` | ready |
| xam | xam | `NetDll_listen` | ready |
| xam | xam | `NetDll_recv` | ready |
| xam | xam | `NetDll_recvfrom` | ready |
| xam | xam | `NetDll_select` | ready |
| xam | xam | `NetDll_send` | ready |
| xam | xam | `NetDll_sendto` | ready |
| xam | xam | `NetDll_setsockopt` | ready |
| xam | xam | `NetDll_shutdown` | ready |
| xam | xam | `NetDll_socket` | ready |
| xam | xam | `XMsgCancelIORequest` | ready |
| xam | xam | `XMsgCompleteIORequest` | ready |
| xam | xam | `XMsgInProcessCall` | ready |
| xam | xam | `XMsgStartIORequest` | ready |
| xam | xam | `XMsgStartIORequestEx` | ready |
| xam | xam | `XNotifyGetNext` | ready |
| xam | xam | `XNotifyPositionUI` | ready |
| xam | xam | `XamContentClose` | ready |
| xam | xam | `XamContentCreateEnumerator` | ready |
| xam | xam | `XamContentCreateEx` | ready |
| xam | xam | `XamContentDelete` | ready |
| xam | xam | `XamContentGetCreator` | ready |
| xam | xam | `XamContentGetDeviceData` | ready |
| xam | xam | `XamEnumerate` | ready |
| xam | xam | `XamGetOverlappedResult` | ready |
| xam | xam | `XamGetPrivateEnumStructureFromHandle` | ready |
| xam | xam | `XamLoaderTerminateTitle` | ready |
| xam | xam | `XamNotifyCreateListener` | ready |
| xam | xam | `XamSessionCreateHandle` | ready |
| xam | xam | `XamSessionRefObjByHandle` | ready |
| xam | xam | `XamShowAchievementsUI` | ready |
| xam | xam | `XamShowDeviceSelectorUI` | ready |
| xam | xam | `XamShowFriendRequestUI` | ready |
| xam | xam | `XamShowFriendsUI` | ready |
| xam | xam | `XamShowGameInviteUI` | ready |
| xam | xam | `XamShowGamerCardUIForXUID` | ready |
| xam | xam | `XamShowKeyboardUI` | ready |
| xam | xam | `XamShowMarketplaceUI` | ready |
| xam | xam | `XamShowMessageBoxUIEx` | ready |
| xam | xam | `XamShowPlayerReviewUI` | ready |
| xam | xam | `XamShowSigninUI` | ready |
| xam | xam | `XamTaskSchedule` | ready |
| xam | xam | `XamUserAreUsersFriends` | ready |
| xam | xam | `XamUserCheckPrivilege` | ready |
| xam | xam | `XamUserCreateAchievementEnumerator` | ready |
| xam | xam | `XamUserCreateStatsEnumerator` | ready |
| xam | xam | `XamUserGetName` | ready |
| xam | xam | `XamUserGetSigninInfo` | ready |
| xam | xam | `XamUserGetSigninState` | ready |
| xam | xam | `XamUserGetXUID` | ready |
| xam | xam | `XamUserReadProfileSettings` | ready |
| xam | xboxkrnl | `XexCheckExecutablePrivilege` | ready |
| xam | xboxkrnl | `XexGetModuleHandle` | ready |
| xam | xboxkrnl | `XexGetModuleSection` | ready |
| xam | xboxkrnl | `XexGetProcedureAddress` | ready |
| xam | xboxkrnl | `XexLoadImage` | ready |
| xam | xboxkrnl | `XexUnloadImage` | ready |
| input | xam | `XamInputGetCapabilities` | ready |
| input | xam | `XamInputGetKeystrokeEx` | ready |
| input | xam | `XamInputGetState` | ready |
| input | xam | `XamInputSetState` | ready |
| input | xam | `XamUserGetDeviceContext` | ready |
| audio | xboxkrnl | `XAudioGetSpeakerConfig` | ready |
| audio | xboxkrnl | `XAudioGetVoiceCategoryVolume` | ready |
| audio | xboxkrnl | `XAudioRegisterRenderDriverClient` | ready |
| audio | xboxkrnl | `XAudioSubmitRenderDriverFrame` | ready |
| audio | xboxkrnl | `XAudioUnregisterRenderDriverClient` | ready |
| audio | xboxkrnl | `XMACreateContext` | ready |
| audio | xboxkrnl | `XMAReleaseContext` | ready |
| video | xboxkrnl | `VdCallGraphicsNotificationRoutines` | any360 |
| video | xboxkrnl | `VdEnableDisableClockGating` | any360 |
| video | xboxkrnl | `VdEnableRingBufferRPtrWriteBack` | any360 |
| video | xboxkrnl | `VdGetCurrentDisplayGamma` | any360 |
| video | xboxkrnl | `VdGetCurrentDisplayInformation` | any360 |
| video | xboxkrnl | `VdGetSystemCommandBuffer` | any360 |
| video | xboxkrnl | `VdInitializeEngines` | any360 |
| video | xboxkrnl | `VdInitializeRingBuffer` | any360 |
| video | xboxkrnl | `VdInitializeScalerCommandBuffer` | any360 |
| video | xboxkrnl | `VdIsHSIOTrainingSucceeded` | any360 |
| video | xboxkrnl | `VdPersistDisplay` | any360 |
| video | xboxkrnl | `VdQueryVideoFlags` | any360 |
| video | xboxkrnl | `VdQueryVideoMode` | any360 |
| video | xboxkrnl | `VdRetrainEDRAM` | any360 |
| video | xboxkrnl | `VdRetrainEDRAMWorker` | any360 |
| video | xboxkrnl | `VdSetDisplayMode` | any360 |
| video | xboxkrnl | `VdSetGraphicsInterruptCallback` | any360 |
| video | xboxkrnl | `VdSetSystemCommandBufferGpuIdentifierAddress` | any360 |
| video | xboxkrnl | `VdShutdownEngines` | any360 |
| video | xboxkrnl | `VdSwap` | any360 |
| video | xam | `XGetVideoMode` | any360 |
| other | xboxkrnl | `MicDeviceRequest` | ready |
| other | xboxkrnl | `RmcDeviceRequest` | stub |

</details>

## Graphics

What `any360::gfx` handles of the Xbox 360 GPU (the same for every title; a title uses a part of it). In this title: opt-in: `--any360_gpu=true`; menus clean, a race reached and drawn clean on Any360 0.1.576 (592aa81), at 1.0-1.3 FPS in the race on 6 quiet cores (2026-12-07).

| Family | Native | Not yet | Total |
|---|---|---|---|
| command processor | 43 | 0 | 43 |
| primitive types | 11 | 0 | 11 |
| render features | 55 | 0 | 55 |
| render target formats | 14 | 0 | 14 |
| shader ALU scalar | 50 | 0 | 50 |
| shader ALU vector | 30 | 0 | 30 |
| shader control flow | 16 | 0 | 16 |
| shader fetch | 9 | 0 | 9 |
| texture formats | 42 | 1 | 43 |
| vertex formats | 15 | 0 | 15 |

## Game code

Every function of the executable by module (named address ranges; the rest by 1 MB area until symbol recovery names them). **native**: rewritten: bound to C++. **verified**: checked against the original in the sandbox. **library**: SDK code, replaced as a unit by Any360. **middleware**: third-party engine code (physics, AI, video ...): kept or relinked, not rewritten. **recompiled**: recompiled PowerPC, still to rewrite.

| Module | Kind | Functions | Instructions | Native | Verified | Still recompiled | Native share |
|---|---|---|---|---|---|---|---|
| SPLITSECOND1.DLL (the game) | game | 56,728 | 3,175,119 | 0 | 0 | 56,728 | 0% |
| SKIPPER.DLL | game | 4,430 | 248,271 | 0 | 0 | 4,430 | 0% |
| XDK D3D runtime (SPLITSECOND1.DLL) | library | 600 | 30,681 | 0 | 0 | 600 | 0% |
| C runtime (SPLITSECOND1.DLL) | library | 354 | 18,439 | 0 | 0 | 354 | 0% |
| DEFAULT.XEX (the loader) | game | 196 | 8,893 | 0 | 0 | 196 | 0% |

<details><summary>The 0 rewritten functions</summary>

| Address | Module | Instructions | Handler | File |
|---|---|---|---|---|

</details>

## Host

Any360's own steps towards hosting a title without ReXGlue's runtime ([Any360 README](https://github.com/GaetanVigner/Any360#state)).

| Step | What | State |
|---|---|---|
| 9 | no call reaching the runtime: every path, the raw hard drive devices, the profile defaults on `any360::sys` | done (Crackdown; the host stays ReXGlue's until step 13) |
| 10 | a second title (The Simpsons Game) on the full system binding | done (all groups, levels, saves, sound, gamepad) |
| 11 | third and fourth titles (Test Drive Unlimited, Sonic 06) | partial: Test Drive Unlimited boots to its title screen with all eight groups on `any360::sys` and no call reaching the runtime; gameplay, saves and sound not checked yet; Sonic 06 not started |
| 12 | paths no title took yet: `XMA*` decoding, STFS packages, several users, guide UIs, Live offline, xbdm | partial: 850 of 2,914 exports native with scenario tests; the reference stubs sorted ([docs/SYS_STUBS.md](https://github.com/GaetanVigner/Any360/blob/main/docs/SYS_STUBS.md)): none left to implement, all 114 Xenia stubs too answered natively (avatars, media, profile and user, content, information, Kinect, settings and others, guide screens, modules, input, network and notifications, the SMC and the last ones) (2 object and module calls, 10 content, network, callback and thread look-up calls, 9 language, memory, Xapi, IPTV and LZX decompression calls, 24 cryptography and key calls, 14 Win32 forms, 19 XAM information calls, 11 kernel calls, 16 guide and Kinect calls and 17 profile calls done), 255 debug only, 1,799 never seen |
| 13 | Any360's own host: XEX loader, address space, threads, guest dispatch, MMIO, devices | not started |
| 14 | the platform layer: window, input, audio, presenter on Windows and Linux (Steam Deck) | partial: SDL3 audio output only |
| 15 | graphics through `any360::gfx` only, no `rexgpu-xenos` | partial: three titles draw through `any360::gfx`, the GPU session's plan in [docs/GFX.md](https://github.com/GaetanVigner/Any360/blob/main/docs/GFX.md) |
| 16 | porting a new title: a converter served from GitHub (as AnyPS5) and built into the cross-platform launcher, from a XEX to a running build with no title-specific code in Any360 | not started |
