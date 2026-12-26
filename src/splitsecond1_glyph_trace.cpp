// The textures of each UI texture pack the game opens, written to the log when --splitsecond_glyph_trace is set (off
// by default): the pack's path, then for each texture its name, size, game texture and that texture's first 0x60
// bytes. docs/GLYPHS.md, step 2: it names the button bitmaps of the CommonUI pack and shows where their D3D headers
// sit, for the glyph adapter.
//
// With --splitsecond_glyph_dump too (off by default), the CommonUI pack's button and prompt-bar textures' memory (the
// fetch constant's base, tiled 32-bit texels padded to 32x32) goes to the logs folder as glyph_<name>_<w>x<h>.bin,
// for the adapter's cells (kept on the machine: game art). The texture header: its fetch constant at +0x1C.
//
// sub_8864E150 (manager, pack record, flag) builds the pack record's texture records: the record's path at +12
// (inline, up to 128 characters), its list of texture records at +148 (count +152, array +156). A texture record:
// +4 its Scaleform image (width +32, height +36, game texture +44), +16 its name (inline, up to 64 characters).
#include <cstdint>
#include <cstring>
#include <cstdio>
#include <string>

#include <rex/cvar.h>
#include <rex/logging.h>
#include <rex/ppc.h>
#include <rex/runtime.h>

REXCVAR_DEFINE_BOOL(splitsecond_glyph_trace, false, "Kernel",
                    "Log the textures of each UI texture pack the game opens (name, size, game texture)");
REXCVAR_DEFINE_BOOL(splitsecond_glyph_dump, false, "Kernel",
                    "With splitsecond_glyph_trace: write the CommonUI button textures' memory to the logs folder");

namespace {

uint32_t U32(const uint8_t* base, uint32_t address) {
  uint32_t v;
  std::memcpy(&v, base + address, 4);
  return __builtin_bswap32(v);
}

std::string Text(const uint8_t* base, uint32_t address, size_t limit) {
  std::string s;
  for (size_t i = 0; i < limit; ++i) {
    const char c = char(base[address + i]);
    if (!c) break;
    s.push_back(c >= 0x20 && c < 0x7F ? c : '?');
  }
  return s;
}

bool Plausible(uint32_t address) { return address >= 0x40000000u && address < 0xF0000000u; }

bool DumpWanted(const std::string& path, const std::string& name) {
  if (path.find("CommonUI") == std::string::npos) return false;
  return name.find("Button") != std::string::npos || name.find("PromptBar_Assets") != std::string::npos ||
         name.find("circle_buttons") != std::string::npos;
}

// The texture's memory as the GPU reads it: 32-bit texels (format 6), tiled, padded to 32x32 texels.
void Dump(const uint8_t* base, uint32_t texture, const std::string& name) {
  const uint32_t word1 = U32(base, texture + 0x1C + 4), word2 = U32(base, texture + 0x1C + 8);
  const uint32_t width = (word2 & 0x1FFF) + 1, height = ((word2 >> 13) & 0x1FFF) + 1;
  if ((word1 & 0x3F) != 6 || width > 2048 || height > 2048) return;
  rex::Runtime* runtime = rex::Runtime::instance();
  if (!runtime || !runtime->memory()) return;
  const uint32_t size = ((width + 31) & ~31u) * ((height + 31) & ~31u) * 4;
  const uint8_t* at = runtime->memory()->TranslatePhysical<uint8_t*>((word1 & 0xFFFFF000u) & 0x1FFFFFFFu);
  const std::string file = fmt::format("logs/glyph_{}_{}x{}.bin", name, width, height);
  if (FILE* f = std::fopen(file.c_str(), "wb")) {
    std::fwrite(at, 1, size, f);
    std::fclose(f);
    REXLOG_INFO("Split/Second glyph trace: wrote {} ({} bytes, base {:08X})", file, size, word1 & 0xFFFFF000u);
  }
}

}  // namespace

extern "C" void __imp__sub_8864E150(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_8864E150(PPCContext& __restrict ctx, uint8_t* base) {
  const uint32_t pack = ctx.r4.u32;
  __imp__sub_8864E150(ctx, base);
  if (!REXCVAR_GET(splitsecond_glyph_trace) || !Plausible(pack)) return;
  const std::string path = Text(base, pack + 12, 128);
  if (path.find("UI") == std::string::npos) return;
  const uint32_t count = U32(base, pack + 152), list = U32(base, pack + 156);
  REXLOG_INFO("Split/Second glyph trace: pack {} ({} textures, record {:08X})", path, count, pack);
  if (!Plausible(list) || count > 4096) return;
  for (uint32_t i = 0; i < count; ++i) {
    const uint32_t record = U32(base, list + 4 * i);
    if (!Plausible(record)) continue;
    const uint32_t image = U32(base, record + 4);
    const uint32_t width = Plausible(image) ? U32(base, image + 32) : 0;
    const uint32_t height = Plausible(image) ? U32(base, image + 36) : 0;
    const uint32_t texture = Plausible(image) ? U32(base, image + 44) : 0;
    std::string words;
    if (Plausible(texture)) {
      for (uint32_t w = 0; w < 0x60; w += 4) words += fmt::format(" {:08X}", U32(base, texture + w));
    }
    const std::string name = Text(base, record + 16, 64);
    REXLOG_INFO("Split/Second glyph trace: {:3} {} {}x{} image {:08X} texture {:08X}:{}", i, name, width, height, image,
                texture, words);
    if (REXCVAR_GET(splitsecond_glyph_dump) && Plausible(texture) && DumpWanted(path, name)) Dump(base, texture, name);
  }
}
