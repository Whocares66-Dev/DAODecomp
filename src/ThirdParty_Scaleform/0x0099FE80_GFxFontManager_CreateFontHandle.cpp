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

static __declspec(noinline) void Trace(GFxFontManager::FontSearchPathInfo* pinfo, const char* s1, const char* s2, const char* s3)
{
    if (pinfo)
        Trace(pinfo, GFxString(s1) + GFxString(s2) + GFxString(s3));
}

static __declspec(noinline) void Trace(GFxFontManager::FontSearchPathInfo* pinfo, const char* s1, const char* s2, const char* s3, UInt flags, const char* s4)
{
    if (pinfo)
        Trace(pinfo, GFxString(s1) + GFxString(s2) + GFxString(s3) + GFxString(GetFontFlagsStr(flags)) + GFxString(s4));
}

static __declspec(noinline) void Trace(GFxFontManager::FontSearchPathInfo* pinfo,
    const char* s1, const char* s2, const char* s3, UInt flags1,
    const char* s4, const char* s5, const char* s6, UInt flags2)
{
    if (pinfo)
        Trace(pinfo, GFxString(s1) + GFxString(s2) + GFxString(s3) + GFxString(GetFontFlagsStr(flags1))
            + GFxString(s4) + GFxString(s5) + GFxString(s6) + GFxString(GetFontFlagsStr(flags2)));
}

// FUNCTION: 0x0099FE80
GFxFontHandle* GFxFontManager::CreateFontHandle(const char* pfontName, UInt matchFontFlags, FontSearchPathInfo* psearchInfo)
{
    int prevIndent = 0;
    if (psearchInfo)
    {
        prevIndent = psearchInfo->Indent;
        Trace(psearchInfo, "Searching for font: \"", pfontName, "\" ", matchFontFlags, "");
    }
    GFxFontResource* pfoundFont = 0;
    GFxFontHandle* phandle = FindOrCreateHandle(pfontName, matchFontFlags, &pfoundFont, psearchInfo);
    if (!phandle)
    {
        UInt fauxFlags = matchFontFlags & GFxFont::FF_BoldItalic;
        if (fauxFlags)
        {
            UInt newFlags = matchFontFlags & ~GFxFont::FF_BoldItalic;
            if (psearchInfo)
            {
                psearchInfo->Indent++;
                Trace(psearchInfo, "Searching for font: \"", pfontName, "\" ", newFlags, "");
            }
            GFxFontHandle* phandle2 = FindOrCreateHandle(pfontName, newFlags, 0, psearchInfo);
            if (phandle2)
            {
                phandle = new GFxFontHandle(*phandle2);
                phandle->OverridenFontFlags |= fauxFlags;
                if (!psearchInfo)
                    CreatedFonts.add(phandle);
                else
                    Trace(psearchInfo, "Font \"", pfontName, "\" ", matchFontFlags, " will be generated from \"", pfontName, "\"", newFlags);
                phandle2->Release();
            }
        }
    }
    if (psearchInfo)
        psearchInfo->Indent = prevIndent;

    if (!phandle)
    {
        GFxFontResource* pemptyFont = pfoundFont;
        if (pemptyFont)
        {
            Trace(psearchInfo, "Empty font: \"", pfontName, "\" is created");
            phandle = new GFxFontHandle(psearchInfo ? 0 : this, pemptyFont, pfontName);
            if (!psearchInfo)
                CreatedFonts.add(phandle);
        }
        if (!phandle)
        {
            Trace(psearchInfo, GFxString("Font not found."));
        }
    }
    return phandle;
}
