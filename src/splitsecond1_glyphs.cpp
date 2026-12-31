// Split/Second's pad prompts drawn with Any360's glyph sets (Any360 docs/GLYPHS.md, section 4: this title's adapter,
// mechanism A), behind --splitsecond_glyphs (off by default until a shot shows it right). docs/GLYPHS.md here.
//
// The prompts are Scaleform GFx clips (UI/CommonUI/Prompt_Bar.gfx) whose button art comes from the texture pack
// Resident|UI/CommonUI/Textures/CommonUI. sub_8864E150 (manager, pack record, flag) builds the pack record's texture
// records once its textures are in memory; sub_8864E3D8 (manager, pack id) gives a pack back (its records, then their
// textures through sub_8864DCF8, its only caller). Both are bound here: the pack's button textures become glyph pages
// when it is built and stop being pages before it is given back, so no patch outlives the memory it names.
//
// Pack record: +12 its path (inline, up to 128 characters), +140 its id, +152 the count of its texture records, +156
// their array. Texture record: +4 its Scaleform image (+44 the game texture), +16 its name (inline, _DXT5 / _RAW
// stripped). Game texture: the D3D header, its fetch constant at +0x1C (word 1: base address; word 2: size).
//
// The cells (read from the textures' texels, kept on the machine, never in this repository):
//   circle_buttons (128x64): 32x32 cells, row 0: Xbox Y, B, A, X, as the game reads them (a shot with each cell
//   replaced, 2026-12-26; the dump had read every cell one tile late). Only the Xbox cells are listed.
//   Button_Xbox_Start (64x64): Start, the whole texture.
// FE_Msg_Button_XBOX_LS (64x64), the message boxes' left stick, waits for a shot that shows its layout.
#include <cstdint>
#include <cstring>
#include <map>
#include <mutex>
#include <string>
#include <vector>

#include <rex/cvar.h>
#include <rex/logging.h>
#include <rex/ppc.h>

#include "any360/sys/input_glyphs.h"
#include "glyph_pages_bridge.h"

#ifdef _WIN32
#include <windows.h>
#else
#include <dlfcn.h>
#endif

REXCVAR_DEFINE_BOOL(splitsecond_glyphs, false, "Kernel",
                    "Draw the pad prompts with Any360's glyph sets (the CommonUI pack's button textures)");

void SplitSecondGlyphTrace(const uint8_t* base, uint32_t pack);  // splitsecond1_glyph_trace.cpp

namespace {

using any360::sys::XboxControl;

constexpr uint32_t kPackPath = 12, kPackId = 140, kPackCount = 152, kPackList = 156;
constexpr uint32_t kRecordImage = 4, kRecordName = 16, kImageTexture = 44, kTextureFetch = 0x1C;

uint32_t U32(const uint8_t* base, uint32_t address) {
  uint32_t v;
  std::memcpy(&v, base + address, 4);
  return __builtin_bswap32(v);
}

std::string Text(const uint8_t* base, uint32_t address, size_t limit) {
  std::string s;
  for (size_t i = 0; i < limit && base[address + i]; ++i) s.push_back(char(base[address + i]));
  return s;
}

bool Plausible(uint32_t address) { return address >= 0x40000000u && address < 0xF0000000u; }

struct Cell {
  uint32_t x, y, width, height;
  XboxControl control;
};
struct ButtonTexture {
  const char* name;
  uint32_t width, height;
  std::vector<Cell> cells;
};
const ButtonTexture kButtons[] = {
    {"circle_buttons", 128, 64,
     {{0, 0, 32, 32, XboxControl::kY},
      {32, 0, 32, 32, XboxControl::kB},
      {64, 0, 32, 32, XboxControl::kA},
      {96, 0, 32, 32, XboxControl::kX}}},
    {"Button_Xbox_Start", 64, 64, {{0, 0, 64, 64, XboxControl::kStart}}},
};

struct Pack {
  uint32_t manager = 0, id = 0;
  std::vector<SplitSecondGlyphPage> pages;
};

std::mutex g_mutex;
std::map<uint32_t, Pack> g_packs;  // the CommonUI pack records built and not given back, by record

// The executable's glyph pages bridge (glyph_pages_bridge.h), found once by name.
SplitSecondSetGlyphPagesFn SetPagesFn() {
#ifdef _WIN32
  static const auto fn = reinterpret_cast<SplitSecondSetGlyphPagesFn>(
      reinterpret_cast<void*>(GetProcAddress(GetModuleHandleW(nullptr), kSplitSecondSetGlyphPages)));
  return fn;
#else
  static const auto fn = reinterpret_cast<SplitSecondSetGlyphPagesFn>(dlsym(RTLD_DEFAULT, kSplitSecondSetGlyphPages));
  return fn;
#endif
}

void Publish() {
  std::vector<SplitSecondGlyphPage> pages;
  for (const auto& [record, pack] : g_packs) pages.insert(pages.end(), pack.pages.begin(), pack.pages.end());
  const SplitSecondSetGlyphPagesFn set = SetPagesFn();
  REXLOG_INFO("Split/Second glyphs: {} button textures{}", pages.size(), set ? "" : " (no glyph pages bridge in the executable)");
  if (set) set(pages.data(), uint32_t(pages.size()));
}

// The pack's button textures as glyph pages: each texture found by name, its fetch constant giving its base and the
// size the cells were read at (any other size: not the art they were read from, left alone).
std::vector<SplitSecondGlyphPage> ReadPages(const uint8_t* base, uint32_t pack) {
  std::vector<SplitSecondGlyphPage> pages;
  const uint32_t count = U32(base, pack + kPackCount), list = U32(base, pack + kPackList);
  if (!Plausible(list) || count > 4096) return pages;
  for (uint32_t i = 0; i < count; ++i) {
    const uint32_t record = U32(base, list + 4 * i);
    if (!Plausible(record)) continue;
    const std::string name = Text(base, record + kRecordName, 64);
    const ButtonTexture* button = nullptr;
    for (const ButtonTexture& b : kButtons) button = name == b.name ? &b : button;
    if (!button) continue;
    const uint32_t image = U32(base, record + kRecordImage);
    const uint32_t texture = Plausible(image) ? U32(base, image + kImageTexture) : 0;
    if (!Plausible(texture)) continue;
    const uint32_t word1 = U32(base, texture + kTextureFetch + 4), word2 = U32(base, texture + kTextureFetch + 8);
    const uint32_t width = (word2 & 0x1FFF) + 1, height = ((word2 >> 13) & 0x1FFF) + 1;
    if (width != button->width || height != button->height || !(word1 & 0xFFFFF000u)) continue;
    SplitSecondGlyphPage page{word1 & 0xFFFFF000u, width, height, 0, {}};
    for (const Cell& c : button->cells) {
      if (page.cell_count < 4) page.cells[page.cell_count++] = {c.x, c.y, c.width, c.height, uint32_t(c.control)};
    }
    pages.push_back(page);
  }
  return pages;
}

void Built(const uint8_t* base, uint32_t manager, uint32_t pack) {
  if (!REXCVAR_GET(splitsecond_glyphs) || !Plausible(pack)) return;
  if (Text(base, pack + kPackPath, 128).find("UI/CommonUI/Textures/CommonUI") == std::string::npos) return;
  std::vector<SplitSecondGlyphPage> pages = ReadPages(base, pack);
  std::lock_guard lock(g_mutex);
  g_packs[pack] = {manager, U32(base, pack + kPackId), std::move(pages)};
  Publish();
}

void Released(uint32_t manager, uint32_t id) {
  std::lock_guard lock(g_mutex);
  bool changed = false;
  for (auto it = g_packs.begin(); it != g_packs.end();) {
    if (it->second.manager == manager && it->second.id == id) {
      it = g_packs.erase(it);
      changed = true;
    } else {
      ++it;
    }
  }
  if (changed) Publish();
}

}  // namespace

// A pack's texture records built (r3 the manager, r4 the pack record): the title's own code, then the glyph trace
// (--splitsecond_glyph_trace) and the CommonUI pack's button textures added as glyph pages.
extern "C" void __imp__sub_8864E150(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_8864E150(PPCContext& __restrict ctx, uint8_t* base) {
  const uint32_t manager = ctx.r3.u32, pack = ctx.r4.u32;
  __imp__sub_8864E150(ctx, base);
  SplitSecondGlyphTrace(base, pack);
  Built(base, manager, pack);
}

// A pack given back (r3 the manager, r4 the pack's id): its glyph pages removed, then the title's own code.
extern "C" void __imp__sub_8864E3D8(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_8864E3D8(PPCContext& __restrict ctx, uint8_t* base) {
  Released(ctx.r3.u32, ctx.r4.u32);
  __imp__sub_8864E3D8(ctx, base);
}
