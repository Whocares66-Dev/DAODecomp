// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxGlyphParam.h"

// FUNCTION: 0x00943A50 GFxTextFieldParam::LoadFromTextFilter
extern void (GFxTextFieldParam::*const LoadTextFilter)(const GFxTextFilter &) =
    &GFxTextFieldParam::LoadFromTextFilter;
