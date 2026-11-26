// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxFontManager.h"

static __declspec(noinline) const char* GetFontFlagsStr(UInt flags)
{
    static const char* pstr[2][4] = {
        { "", "[Bold]", "[Italic]", "[Bold,Italic]" },
        { "[Device]", "[Bold,Device]", "[Italic,Device]", "[Bold,Italic,Device]" }
    };
    if (!flags)
        return pstr[0][0];
    if (flags & GFxFont::FF_DeviceFont)
    {
        if ((flags & GFxFont::FF_BoldItalic) == GFxFont::FF_BoldItalic)
            return pstr[1][3];
        if (flags & GFxFont::FF_Bold)
            return pstr[1][1];
        if (flags & GFxFont::FF_Italic)
            return pstr[1][2];
        return pstr[1][0];
    }
    if ((flags & GFxFont::FF_BoldItalic) == GFxFont::FF_BoldItalic)
        return pstr[0][3];
    if (flags & GFxFont::FF_Bold)
        return pstr[0][1];
    if (flags & GFxFont::FF_Italic)
        return pstr[0][2];
    return pstr[0][0];
}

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

// Formats and appends an 8-part font search trace message with two font flag strings.
// FUNCTION: 0x0099E510
static __declspec(noinline) void Trace(GFxFontManager::FontSearchPathInfo* pinfo, const char* s1, const char* s2, const char* s3, UInt flags1, const char* s4, const char* s5, const char* s6, UInt flags2)
{
    if (pinfo)
        Trace(pinfo, GFxString(s1) + GFxString(s2) + GFxString(s3) + GFxString(GetFontFlagsStr(flags1)) + GFxString(s4) + GFxString(s5) + GFxString(s6) + GFxString(GetFontFlagsStr(flags2)));
}

void EmitCall(GFxFontManager::FontSearchPathInfo* pinfo, const char* s1, const char* s2, const char* s3, UInt flags1, const char* s4, const char* s5, const char* s6, UInt flags2)
{
    Trace(pinfo, s1, s2, s3, flags1, s4, s5, s6, flags2);
}
