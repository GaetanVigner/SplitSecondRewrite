# Moving Split/Second's SDK patches into Any360

Split/Second still runs on a modified ReXGlue runtime (`patches/rexglue-sdk`, built by `tools/build-rexglue-sdk.ps1`).
For each patch, the Any360 home of the behaviour, so the port can run on a stock SDK once each piece is native.
This is the list only; nothing here is migrated yet. Most patches are Crackdown's (shared with every port that uses
its patch set), so their migration is generic Any360 work, not Split/Second's. GuestPageRecovery (0059, 0065) comes
from that shared set; only 0200-0202 are Split/Second's own.

`any360::sys` homes name the header in `layer/sys/include/any360/sys`. GPU-backend work belongs in `any360::gfx`
(native renderer), translated-code helpers in `any360::cpu`; they are listed as such rather than forced into sys.

| Patch | Behaviour | Any360 home |
|---|---|---|
| 0001 | XamTileToTexture-style tile/untile copy as an Any360 export | xam.h |
| 0003 | physical heap Release order (parent heap last, callbacks first) | memory.h |
| 0004 | excluded audio channels in the mixer | audio.h |
| 0005 | vpkd3d128 with source == destination (translated-code helper) | any360::cpu |
| 0006 | d3d12 occlusion query results | any360::gfx |
| 0007 | XMA context sync fixes | xma.h |
| 0008 | stopping title threads at exit | stop_signals.h / threading.h |
| 0009 | renderdoc detect loaded only | any360::gfx |
| 0010 | d3d12 adapter preference | any360::gfx |
| 0011 | vulkan device preference | any360::gfx |
| 0012 | msaa 2x host log | any360::gfx |
| 0013 | spirv texture exp adjust | any360::gfx |
| 0014 | cache vulkan swapchain paint pipeline | any360::gfx |
| 0015 | timer queue blocking wait | threading.h |
| 0016 | performance counter batching | scheduler.h |
| 0017 | vblank thread sleeps until due | video.h |
| 0018 | vblank thread priority | video.h |
| 0019 | command processor waits | any360::gfx |
| 0020 | wait reg mem vblank wake | any360::gfx |
| 0021 | high-resolution sleep on Windows | threading.h |
| 0023 | UI repaint paced by guest frames | video.h |
| 0024 | gpu register write bulk path | any360::gfx |
| 0025 | gpu draw path | any360::gfx |
| 0026 | critical-section idle spin | spin_pacer.h / threading.h |
| 0027 | Linux command-thread wait without the alertable flag | threading.h |
| 0028 | POSIX wait-multiple under contention | threading.h / objects.h |
| 0030 | render target transfer performance | any360::gfx |
| 0031 | render target stencil regions | any360::gfx |
| 0032 | edram dump dirty tiles | any360::gfx |
| 0033 | guest fence wake | any360::gfx |
| 0034 | d3d12 submissions | any360::gfx |
| 0035 | d3d12 render target transfers | any360::gfx |
| 0036 | d3d12 stencil regions | any360::gfx |
| 0037 | d3d12 edram dump dirty tiles | any360::gfx |
| 0038 | vulkan submissions and occlusion | any360::gfx |
| 0039 | vulkan render target transfers | any360::gfx |
| 0040 | vulkan edram dump dirty tiles | any360::gfx |
| 0041 | resolve copy into textures | any360::gfx |
| 0042 | d3d12 resolve copy into textures | any360::gfx |
| 0043 | vulkan resolve copy into textures | any360::gfx |
| 0044 | resolve deferred writeback | any360::gfx |
| 0045 | d3d12 resolve deferred writeback | any360::gfx |
| 0046 | vulkan resolve deferred writeback | any360::gfx |
| 0047 | internal render scale | any360::gfx |
| 0048 | d3d12 internal render scale | any360::gfx |
| 0049 | vulkan internal render scale | any360::gfx |
| 0050 | XMA context loop layout, acquire loads | xma.h |
| 0051 | audio callback pacing | audio.h |
| 0052 | vrsqrtefp bit-exact estimate | any360::cpu |
| 0053 | vulkan occlusion query results | any360::gfx |
| 0054 | mouse-and-keyboard keystrokes from keybinds | input.h / input_bindings.h |
| 0055 | mouse-look speed | input.h / input_bindings.h |
| 0056 | readback resolve max bytes | any360::gfx |
| 0057 | d3d12 readback resolve max bytes | any360::gfx |
| 0058 | vulkan readback resolve max bytes | any360::gfx |
| 0059 | GuestPageRecovery: lazy zero page for save-load read faults | memory.h |
| 0060 | XAM enumerate returns zero items on error | xam.h |
| 0061 | Ke floating-point stubs log once | exports.h |
| 0062 | resolve sample select log once | any360::gfx |
| 0063 | guest fault region diagnostic | memory.h / guest.h |
| 0064 | invalid texture fetch log once | any360::gfx |
| 0065 | GuestPageRecovery refuses stack and guard-page faults | memory.h |
| 0066 | expected file-probe misses stay quiet | files.h |
| 0067 | SDL video failure guidance on Linux | video.h |
| 0068 | lock-free guest clock | scheduler.h |
| 0069 | command processor progress wake | any360::gfx |
| 0070 | VFS host lookup work | files.h |
| 0073 | d3d12 occlusion query index reuse | any360::gfx |
| 0078 | gpu shared memory lock free validity | any360::gfx |
| 0079 | gpu side effect free register ranges | any360::gfx |
| 0080 | gpu draw state memo | any360::gfx |
| 0081 | d3d12 async submission | any360::gfx |
| 0082 | d3d12 draw state memo | any360::gfx |
| 0083 | host threads avoid CPU 0 | processors.h / threading.h |
| 0084 | ImGui mouse cursors | Any360 overlay (host UI) |
| 0085 | detach the log file sink | Any360 logging |
| 0086 | XamLaunchTitle owning path | xam.h |
| 0087 | RtlCompareStringN lengths | rtl.h |
| 0088 | uninitialised slice size fix; goes away with the D3D12 code | none |
| 0089 | signed compare fix; goes away with the code | none |
| 0090 | unused counters; none | none |
| 0091 | warning cleanup; none | none |
| 0092 | warning cleanup; none | none |
| 0093 | unused locals; none | none |
| 0094 | input activity callback | activity.h / input.h |
| 0095 | fused vector multiply-add | any360::cpu |
| 0096 | XMA context stall guards | xma.h |
| 0097 | inline bit-scan-forward | any360::cpu |
| 0098 | GPU plugin ThinLTO (build setting); none | none |
| 0099 | d3d12 unchanged constant writes | any360::gfx |
| 0100 | texture cache resolve target index | any360::gfx |
| 0101 | d3d12 per draw loops | any360::gfx |
| 0102 | GPU plugin PGO (build setting); none | none |
| 0103 | present latency wait | video.h |
| 0104 | XEX patch path | files.h / instance.h |
| 0105 | profiling in Debug only (build setting); none | none |
| 0106 | memoize texture layout extents | any360::gfx |
| 0107 | gpu frame stats | any360::gfx |
| 0108 | gpu draw trace | any360::gfx |
| 0109 | cached indirect buffers | any360::gfx |
| 0110 | draw identity memo | any360::gfx |
| 0111 | fetch constant caches | any360::gfx |
| 0112 | edram bookkeeping memo | any360::gfx |
| 0113 | gpu draw trace resolve data | any360::gfx |
| 0114 | vulkan backend on windows | any360::gfx |
| 0115 | vulkan async submission | any360::gfx |
| 0116 | vulkan issue draw timers | any360::gfx |
| 0117 | vulkan per draw costs | any360::gfx |
| 0118 | gpu ab windows | any360::gfx |
| 0119 | vulkan reuse texture descriptors | any360::gfx |
| 0120 | vulkan unchanged constant writes | any360::gfx |
| 0121 | vulkan update bindings timers | any360::gfx |
| 0122 | vulkan dynamic constant buffers | any360::gfx |
| 0123 | vulkan submission timers | any360::gfx |
| 0124 | portable rdtsc include; none | none |
| 0125 | vulkan constant copies and load stats | any360::gfx |
| 0126 | vulkan gpu time by category | any360::gfx |
| 0127 | vulkan render pass end reasons | any360::gfx |
| 0128 | vulkan occlusion queries in render pass | any360::gfx |
| 0129 | hle frame record channel | any360::gfx |
| 0131 | shared skip unchanged constants cvar | any360::gfx |
| 0135 | shared-memory object unlinked at creation (Linux) | memory.h |
| 0200 | guest address-space layout: 0x90000000 heap at host offset 0x90000000 | memory.h |
| 0201 | function table allocated in the heap owning its address | dispatch_table.h / memory.h |
| 0202 | ring re-initialisation resets both pointers | graphics.h (VdInitializeRingBuffer) + any360::gfx |
