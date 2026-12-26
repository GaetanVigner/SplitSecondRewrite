// splitsecond.exe's side of the glyph pages bridge (glyph_pages_bridge.h): the pages SPLITSECOND1.DLL's adapter reads
// become Any360's glyph pages (any360::host::rexglue::SetGlyphPages).
#include "glyph_pages_bridge.h"

#include <vector>

#include "any360/gfx/glyph_pages.h"
#include "any360/host/rexglue.h"

extern "C" __declspec(dllexport) void splitsecond_set_glyph_pages(const SplitSecondGlyphPage* pages, uint32_t count) {
  std::vector<any360::gfx::GlyphPage> out;
  out.reserve(count);
  for (uint32_t i = 0; i < count; ++i) {
    const SplitSecondGlyphPage& p = pages[i];
    any360::gfx::GlyphPage page;
    page.base = p.base;
    page.width = p.width;
    page.height = p.height;
    for (uint32_t c = 0; c < p.cell_count && c < 4; ++c) {
      const SplitSecondGlyphCell& cell = p.cells[c];
      page.cells.push_back({cell.x, cell.y, cell.width, cell.height, 0, any360::sys::XboxControl(cell.control)});
    }
    out.push_back(std::move(page));
  }
  any360::host::rexglue::SetGlyphPages(std::move(out));
}
