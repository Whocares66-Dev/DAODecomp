// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxFontManager.h"
#include "gfx/GFxMovieDef.h"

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

template<> GINLINE bool GTL::ghash_set<GFxString, GFxString::NoCaseHashFunctor>::const_iterator::is_end() const
{
    return (pHash == NULL) || (pHash->pTable == NULL) || (Index > pHash->pTable->SizeMask);
}

// Formats and traces the result of a movie-definition font search.
// FUNCTION: 0x0099EF40
static __declspec(noinline) void TraceMovieDefSearch(
    GFxFontManager::FontSearchPathInfo* pinfo,
    const char* pfontName,
    UInt matchFontFlags,
    bool hasFontLib,
    const GFxMovieDefImpl::SearchInfo& resSearchInfo)
{
    if (!pinfo)
        return;

    char buf[1024];
    if (resSearchInfo.Status == 1)
    {
        gfc_sprintf(buf, sizeof(buf), "Movie resource: \"%s\" %s found.", pfontName, GetFontFlagsStr(matchFontFlags));
        Trace(pinfo, buf);
        return;
    }
    if (resSearchInfo.Status == 3)
    {
        gfc_sprintf(buf, sizeof(buf), "Movie resource: \"%s\" %s found, requires faux", pfontName, GetFontFlagsStr(matchFontFlags));
        Trace(pinfo, buf);
        return;
    }
    if (resSearchInfo.Status == 2)
    {
        gfc_sprintf(buf, sizeof(buf), "Movie resource: \"%s\" %s ref found, requires FontLib/Map/Provider.", pfontName, GetFontFlagsStr(matchFontFlags));
        Trace(pinfo, buf);
        return;
    }
    gfc_sprintf(buf, sizeof(buf), "Movie resource: \"%s\" %s not found.", pfontName, GetFontFlagsStr(matchFontFlags));
    Trace(pinfo, buf);

    if (resSearchInfo.Status != 4 && (resSearchInfo.Status != 5 || hasFontLib))
    {
        if (resSearchInfo.Status == 5)
        {
            gfc_sprintf(buf, sizeof(buf), "Imports       : \"%s\" %s import delegates to font library.", pfontName, GetFontFlagsStr(matchFontFlags));
            Trace(pinfo, buf);
            return;
        }

        gfc_sprintf(buf, sizeof(buf), "Imports       : \"%s\" %s not found.", pfontName, GetFontFlagsStr(matchFontFlags));
        Trace(pinfo, buf);

        if (resSearchInfo.ImportSearchUrls.size() > 0)
        {
            GFxString str;
            for (GTL::ghash_set<GFxString, GFxString::NoCaseHashFunctor>::const_iterator it = resSearchInfo.ImportSearchUrls.begin();
                 !it.is_end(); ++it)
            {
                if (it != resSearchInfo.ImportSearchUrls.begin())
                    str += ", ";
                str += GFxString("\"") + *it + "\"";
            }
            gfc_sprintf(buf, sizeof(buf), "              : %s.", str.ToCStr());
            Trace(pinfo, buf);
        }

        if (resSearchInfo.Status == 6)
        {
            gfc_sprintf(buf, sizeof(buf), "Exported      : \"%s\" %s found.", pfontName, GetFontFlagsStr(matchFontFlags));
            Trace(pinfo, buf);
        }
        else
        {
            gfc_sprintf(buf, sizeof(buf), "Exported      : \"%s\" %s not found.", pfontName, GetFontFlagsStr(matchFontFlags));
            Trace(pinfo, buf);
        }
    }
    else
    {
        gfc_sprintf(buf, sizeof(buf), "Imports       : \"%s\" %s found in \"%s\".", pfontName, GetFontFlagsStr(matchFontFlags), resSearchInfo.ImportSearchName.ToCStr());
        Trace(pinfo, buf);
    }
}

void EmitCall(
    GFxFontManager::FontSearchPathInfo* pinfo,
    const char* pfontName,
    UInt matchFontFlags,
    bool hasFontLib,
    const GFxMovieDefImpl::SearchInfo& resSearchInfo)
{
    TraceMovieDefSearch(pinfo, pfontName, matchFontFlags, hasFontLib, resSearchInfo);
}
