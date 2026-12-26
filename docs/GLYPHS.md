# Split/Second: button prompts and Any360's glyphs (study, 2026-12-25)

Static study of SPLITSECOND1.DLL (image `out/image/splitsecond1_image.bin`, base 0x88000000, and the ReXGlue output in
`generated/splitsecond1`), toward a title adapter for Any360's glyph pages (Any360 `docs/GLYPHS.md`, section 4). Not
built, not run. The scripts are in the session's scratch folder (`bind-ready-splitsecond/audit/`: `strings*.py`,
`xref.py` for lis/addi references, `func.py` for the function holding an address).

## What the prompts are

- The UI is Scaleform GFx: every screen is a `.gfx` movie (`Resident|UI/CommonUI/Prompt_Bar.gfx` for the prompt bar,
  `UI/HUD/*.gfx`, `UI/Frontend/Flash/*.gfx`), with the fonts in `UI/Fonts/Fonts_EN.gfx` (`$HudFontA`, `$HudFontB`,
  `$MessageFont`). The main menu's prompts ("(B) BACK  (A) SELECT", screenshot `F:/Split-Second/captures/
  ss_mainmenu_0.1.761_natives_off_ingame.png`) are the prompt bar's.
- The prompt bar is a movie clip per button: `main.barskew_mc.buttonLS_mc`, `buttonSTART_mc`, `buttonY_mc`,
  `buttonX_mc`, ... each with a label (`.text_txt.text`); the game fills the labels (`Menu/Menu/PromptSelect`,
  `PromptBack`, `PromptConfirm` text ids) and sets each clip's width. Each button's place is fixed: a prompt always
  names its Xbox button, so there is no title id to remap (mechanism C would only choose which clip shows).
- The button art is a bitmap in the movie's texture pack, not a font character: the movies take their images from the
  game's texture packs (`Resident|UI/CommonUI/Textures/CommonUI`, `UI/Frontend/Flash/Textures/Flash`,
  `UI/Bootup/Textures/Bootup`), through Scaleform's image loader (`img://` URLs; "Could not load user image ... -
  GFxImageLoader failed" at 0x880EFCB0, used by sub_886BDC68, which calls the loader's virtual slot 1).
- So the mechanism is **A by address**, as NFS MW: each button bitmap of the CommonUI pack becomes one whole-texture
  cell (or one cell per button if they share an atlas), redrawn with the bound control's glyph.

## Found so far

- sub_8864E620 (manager, id, pack path, flag) loads a texture pack: it splits the path at its last `/` or `\`, looks
  for a pack with that id among the manager's (+8: count +12, array +16, a pack's id at +140), else allocates a 160-byte
  pack record (path at +4, id at +140) and hands it to sub_8864E150. Example caller: sub_88216090 loads
  `Resident|UI/Bootup/Textures/Bootup` with the manager read from the global at 0x88ED93F0, id 4, flag 1.
- sub_8864E150 (manager, pack record, flag) opens the pack (sub_88817978 builds a 68-byte pack object, kept at the
  record's +144) and makes one 96-byte texture record for each 76-byte entry of the pack (entries: count at pack+40,
  array at pack+44; an entry's name at +0, its texture handle at +72). A texture record: +0 the entry's handle, +4 the
  Scaleform image made from it by sub_8864DEA0 (width at +32, height at +36, the game texture at +44, from the handle's
  virtual slots 12, 8 and 36), +8 a string with the entry's name, `_DXT5` and `_RAW` removed (characters inline at
  +16, up to 64). The records go in the pack record's list at +148 (count +152, array +156). So the pack keeps every
  texture's name: the button bitmaps can be recognised by name at load time, as NFS MW's by name hash.
- sub_886467C0 prints a pack's textures (" Tex %2d : C 0x%08x G 0x%08x : %s", the record's +0, +4 and name): a debug
  listing, not called in a release build as far as seen; its format is the model for the diagnostic of step 2 below.
- The CommonUI pack's path (0x880433F4) is not referenced by a lis/addi pair: it is reached through a table, still to
  find.
- The archives (`RESIDENT.ARK`, 860 MB) name their entries by hash: the pack's texture names are not readable from the
  files without the hash and the archive format.

## Done (2026-12-26)

- The texture header (glyph trace, port 40e81a4, launch on Any360 0.1.1467): a record's game texture (+4 -> +44) is
  the D3D header, its fetch constant at +0x1C (word 1: base address; word 2: width - 1, height - 1 << 13). The button
  textures are 32-bit (format 6, `_RAW`); the others DXT5.
- Release: sub_8864E3D8 (manager, pack id) gives a pack back: it finds the record whose id (+140) matches, releases
  its textures through sub_8864DCF8 (its only caller), empties and frees the record. sub_8864E150 has one caller.
- The CommonUI pack's 20 textures (names kept): Button_PS3_Start, Button_Xbox_Start, FE_Msg_Button_PS3_LTS,
  FE_Msg_Button_XBOX_LS (64x64 each), circle_buttons (128x64), FE_PromptBar_Assets (1024x256: the bar's backgrounds,
  lines and brackets, no buttons), the transition flares, the episode posters, Loading_Particles, OptionBar.
  The game ships the PlayStation art beside the Xbox art.
- The cells, from the textures' texels (`--splitsecond_glyph_dump`, launch on 0.1.1477; the files are game art, kept on
  the machine): circle_buttons is 32x32 cells, row 0 Xbox Y, B, A, X. Corrected 2026-12-26 from a shot with each cell
  replaced: the dump, taken as the records are built, read every cell one 32x32 tile (4 KB) late, so its decoding
  showed a garbled first cell and the Xbox cells one place on; the 64x64 textures' layout is not read either.
- The adapter (`src/splitsecond1_glyphs.cpp`, behind `--splitsecond_glyphs`, off by default): the Xbox cells of
  circle_buttons and Button_Xbox_Start become glyph pages when the CommonUI pack is built, and stop being pages before
  it is given back; `any360_copy_glyphs(splitsecond)` in CMakeLists.txt.

## The art's style (for Any360's glyph variants)

Read from the dumped textures (kept on the machine):
- circle_buttons, Xbox cells (32x32 each): a round button seen from the front (no tilt), a near-black glossy disc with
  a soft top highlight, a thin ring in the button's colour (A green, B red, X blue, Y yellow), the letter bold and in
  the same colour, a faint dark outer shadow; the background transparent. Coloured, slightly 3D (glossy), not flat.
- circle_buttons, PlayStation cells: a larger dark glossy bubble with a strong highlight, the symbol a thin pastel
  outline (cross blue, circle pink, square pink-violet, triangle teal).
- Button_Xbox_Start (64x64) and FE_Msg_Button_XBOX_LS (64x64): the same dark glossy look; Start a dark rounded
  pill outlined in white; the stick a dark grey sphere with a white italic letter and small red arrowheads (its
  directions). Both layouts are only partly read (their first 32x32 tile was not written when dumped).
- The prompt bar around the buttons (FE_PromptBar_Assets, FE_promptBar_*): a crimson bar with thin white lines and
  corner brackets; the glyph sits on it at 32x32, next to white text.
So the matching Any360 variant: coloured, front view, dark glossy disc with a coloured ring and letter, transparent
background, drawn at 32x32 (64x64 for Start and the stick).
## Still to do

1. FE_Msg_Button_XBOX_LS: its layout (a dump taken later, at the first prompt drawn), then its cell (the left stick,
   whole-stick form, if it is one picture).
2. Proof: a shot of the prompt bar on a planned untimed launch with `--splitsecond_glyphs=true`, a swapped binding
   (A/B) and a non-Xbox family, before the switch defaults to on. The LB/RB/LT/RT/BACK prompts, if the bar shows any,
   come from art not found yet in this pack.