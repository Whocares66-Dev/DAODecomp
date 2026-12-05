// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxGlyphParam.h"

// FUNCTION: 0x00943A50 GFxTextFieldParam::LoadFromTextFilter
void (GFxTextFieldParam::*LoadTextFilter())(const GFxTextFilter &)
{
    return &GFxTextFieldParam::LoadFromTextFilter;
}
