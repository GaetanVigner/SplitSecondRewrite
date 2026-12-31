// The glyph pages SPLITSECOND1.DLL's adapter (splitsecond1_glyphs.cpp) hands to the executable, which owns Any360's
// graphics binding (glyph_pages_bridge.cpp): a guest DLL module reaches only what Any360's module bridge forwards, and
// SetGlyphPages is not among it. Plain data across the module boundary; the module finds the executable's exported
// function by name.
#pragma once

#include <cstdint>

// Exported by name from the executable, on every platform.
#ifdef _WIN32
#define SPLITSECOND_EXPORT __declspec(dllexport)
#else
#define SPLITSECOND_EXPORT __attribute__((visibility("default")))
#endif

struct SplitSecondGlyphCell {
  uint32_t x, y, width, height;
  uint32_t control;  // any360::sys::XboxControl
};

struct SplitSecondGlyphPage {
  uint32_t base, width, height;
  uint32_t cell_count;
  SplitSecondGlyphCell cells[4];
};

// Exported by splitsecond.exe: replaces the glyph pages (count 0: none).
using SplitSecondSetGlyphPagesFn = void (*)(const SplitSecondGlyphPage* pages, uint32_t count);
inline constexpr const char* kSplitSecondSetGlyphPages = "splitsecond_set_glyph_pages";
