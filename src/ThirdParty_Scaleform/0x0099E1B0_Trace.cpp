// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxFontManager.h"

// Appends an indented trace line to a font search path log.
// FUNCTION: 0x0099E1B0
static __declspec(noinline) void Trace(GFxFontManager::FontSearchPathInfo* pinfo, const GFxString& line)
{
    if (pinfo)
    {
        GFxString indent("   ");
        for (int i = 0; i < pinfo->Indent; ++i)
            pinfo->Info += indent;
        pinfo->Info += line + "\n";
    }
}

void EmitCall(GFxFontManager::FontSearchPathInfo* pinfo, const GFxString& line)
{
    Trace(pinfo, line);
}
