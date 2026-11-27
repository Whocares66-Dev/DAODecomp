// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxGlyphParam.h"

// FUNCTION: 0x009724F0 GFxGlyphParam::operator==
#pragma inline_depth(0)
bool GlyphParamsEqual(const GFxGlyphParam& first, const GFxGlyphParam& second)
{
    return first == second;
}
#pragma inline_depth()
