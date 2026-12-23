// SPLITSECOND1.DLL's XDK library functions bound on Any360's natives (natives in guest DLL modules,
// docs/NATIVE_FUNCTIONS.md "In a guest DLL module"), beside the C runtime functions the CMake helper finds on its own
// (CMakeLists.txt). Each binding keeps the module's own code as its fallback; --any360_xdk_natives=false runs the
// module's own code alone. Each address is one Any360's db/xdk.json lists for this title (titles/splitsecond/
// d3d_names.json for the D3D runtime, 0x888D19C0-0x888FA3E0 in titles/splitsecond/modules.json).
#include "any360/host/d3d_cases.h"
#include "any360/host/d3d_draw.h"
#include "any360/host/d3d_selftest.h"
#include "any360/host/module_imports.h"
#include "d3d_layout.h"

#define KIND(name) D3dState<::any360::host::rexglue::xdk::d3d_state::name>
#define FIELD(name) D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::name>>
#define GUEST(address) extern "C" void sub_##address(PPCContext& __restrict ctx, uint8_t* base);
GUEST(888D92D0) GUEST(888E3F80) GUEST(888BC0D0)

// The module's D3D device layout (src/d3d_layout.h, from Any360's titles/splitsecond/d3d_layout.json), the function
// D3DResource_Release calls on a resource whose count reached 0, and DrawVerticesUP's BeginVertices and its copy of
// the vertices (the module's memcpy).
[[maybe_unused]] static const bool kModuleD3d = [] {
  namespace xdk = ::any360::host::rexglue::xdk;
  xdk::SetD3dLayout(splitsecond_d3d::kLayout);
  ::any360::host::rexglue::d3d_draw::g_runtime.destroy_resource = &sub_888D92D0;
  xdk::d3d_state::g_begin_vertices = &sub_888E3F80;
  xdk::d3d_state::g_vertex_copy = &sub_888BC0D0;
  return true;
}();

// The C runtime and XAPI.
ANY360_XDK_BIND(888C5DC0, CrtGetExp)
ANY360_XDK_BIND(888BE8B0, CrtIsnan)
ANY360_XDK_BIND(888CEDC8, CrtMbtowc)
ANY360_XDK_BIND(888BF930, CrtStrchr)
ANY360_XDK_BIND(888BD660, CrtStrrchr)
ANY360_XDK_BIND(888BDB30, CrtWcslen)
ANY360_XDK_BIND(888FD588, XapiGetLastError)
ANY360_XDK_BIND(888FD538, XapiSetLastError)

// The D3D runtime: render state setters through the device fields of the module's layout (state_dirty, vte_control,
// clip_control, the blend words, reset_index, depth_word, index_buffer), the dirty words' upload at command_cursor,
// DrawPrimitiveUP's body, resources' type, reference counts and unlock, the format block table, texture dimensions.
ANY360_XDK_BIND(888D4070, KIND(BlendEnable))
ANY360_XDK_BIND(888D4400, KIND(SeparateAlphaBlend))
ANY360_XDK_BIND(888D5208, KIND(ViewportEnable))
ANY360_XDK_BIND(888D55C8, FIELD(kPrimitiveResetIndex))
ANY360_XDK_BIND(888D5828, FIELD(kHiZControlByte1))
// SetIndices (r3 the device) also names the device to the D3D self-test (--any360_d3d_selftest).
extern "C" void __imp__sub_888DBC78(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_888DBC78(PPCContext& __restrict ctx, uint8_t* base) {
  ::any360::host::rexglue::d3d::SawDevice(ctx, base, ctx.r3.u32);
  ::any360::host::rexglue::xdk::KIND(SetIndices)(ctx, base, &__imp__sub_888DBC78);
}
ANY360_XDK_BIND_WITH(888EF190, D3dDirtyWords, splitsecond_d3d::kLayout.command_cursor)
ANY360_XDK_BIND(888E4418, KIND(DrawVerticesUp))
ANY360_XDK_BIND(888D8428, KIND(ResourceType))
ANY360_XDK_BIND(888D88C8, KIND(VertexBufferUnlock))
ANY360_XDK_BIND(888D1B28, KIND(FormatBlock))
ANY360_XDK_BIND(888D19C0, KIND(TextureDimensions))
ANY360_D3D_BIND(888D8720, ResourceAddRefOrOriginal)
ANY360_D3D_BIND(888D9838, ResourceReleaseOrOriginal)

// The D3D self-test's cases (--any360_d3d_selftest): each function against the module's own code on generated inputs.
namespace splitsecond_selftest {
namespace xs = ::any360::host::rexglue::xdk::d3d_state;
namespace cs = ::any360::host::rexglue::d3d::state;
}  // namespace splitsecond_selftest
ANY360_D3D_CASE(resource_addref, "Resource AddRef", __imp__sub_888D8720, state::ResourceRefCountCase<false>);
ANY360_D3D_CASE(resource_release, "Resource Release", __imp__sub_888D9838, state::ResourceRefCountCase<true>);
ANY360_D3D_CASE(draw_vertices_up, "DrawVerticesUP", __imp__sub_888E4418,
                State<splitsecond_selftest::xs::DrawVerticesUp, splitsecond_selftest::cs::DrawUps>);
