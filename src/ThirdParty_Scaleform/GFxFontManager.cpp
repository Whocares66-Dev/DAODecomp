// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxFontManager.h"
#include "GFxFontManagerStates.h"
#include "gfx/GFxMovieDef.h"

// FUNCTION: 0x009204C0 GFxFontHandle::GFxFontHandle

// FUNCTION: 0x00924950 GFxFontHandle::Release

// FUNCTION: 0x0094DDF0 [thunk]:GFxFontManagerStates::`vector deleting destructor'

GFxFontManagerStates::GFxFontManagerStates()
{
}

// The compiler-generated destructor is 0x0094DE00 (called by the deleting
// destructors 0x0094F260 and 0x0094DDF0): four of the states, last first, then
// the bases.
// FUNCTION: 0x0094DE00 GFxFontManagerStates::~GFxFontManagerStates

// From src/ThirdParty_Scaleform/0x00990800_FUN_00990800.cpp
// FUNCTION: 0x00990800 GFxFontManager::CreateFontHandle
GFxFontHandle *GFxFontManager::CreateFontHandle(const char *fontNameArg, bool boldArg, bool italicArg, bool deviceArg,
                                                bool allowListOfFonts, FontSearchPathInfo *psearchInfo)
{
    UInt matchFontFlagsVar = ((boldArg) ? GFxFont::FF_Bold : 0) | ((italicArg) ? GFxFont::FF_Italic : 0) |
                             ((deviceArg) ? GFxFont::FF_DeviceFont : 0);
    return CreateFontHandle(fontNameArg, matchFontFlagsVar, allowListOfFonts, psearchInfo);
}

extern const char *g_gfxFontStyleNone;

extern const char *g_gfxFontStyleBold;

extern const char *g_gfxFontStyleItalic;

extern const char *g_gfxFontStyleBoldItalic;

extern const char *g_gfxFontStyleDevice;

extern const char *g_gfxFontStyleBoldDevice;

extern const char *g_gfxFontStyleItalicDevice;

extern const char *g_gfxFontStyleBoldItalicDevice;

// FUNCTION: 0x0099DE20
static __declspec(noinline) const char *GetFontFlagsStr(UInt flags)
{
    if (flags != 0)
    {
        if (flags & GFxFont::FF_DeviceFont)
        {
            if ((flags & GFxFont::FF_BoldItalic) == GFxFont::FF_BoldItalic)
                return g_gfxFontStyleBoldItalicDevice;
            if (flags & GFxFont::FF_Bold)
                return g_gfxFontStyleBoldDevice;
            if (flags & GFxFont::FF_Italic)
                return g_gfxFontStyleItalicDevice;
            return g_gfxFontStyleDevice;
        }
        if ((flags & GFxFont::FF_BoldItalic) == GFxFont::FF_BoldItalic)
            return g_gfxFontStyleBoldItalic;
        if (flags & GFxFont::FF_Bold)
            return g_gfxFontStyleBold;
        if (flags & GFxFont::FF_Italic)
            return g_gfxFontStyleItalic;
    }
    return g_gfxFontStyleNone;
}

// FUNCTION: 0x0099DE80 GFxFontHandle::GFxFontHandle

// Compares two font handle wrapper nodes by pointer identity, flags, and
// case-insensitive name.
// FUNCTION: 0x0099DEE0 GFxFontManager::NodePtr::operator==

// Returns a cached state, or delegates to the underlying state provider.
// The secondary vftable's slot 0 (0x0041F060, shared with the other functions that return the pointer at +0x14).
GFxSharedState *GFxFontManagerStates::GetSharedImpl() const
{
    return pDelegate;
}

// FUNCTION: 0x0099DF80 GFxFontManager::NodePtr::operator==

// FUNCTION: 0x0099E000 GFxFontManager::NodePtrHashOp::operator()

// FUNCTION: 0x0099E070 GFxFontManagerStates::GetStateAddRef
GFxState *GFxFontManagerStates::GetStateAddRef(GFxState::StateType type) const
{
    if (type == 0x12)
    {
        GFxState *p = pFontLib;
        if (p)
            p->pRefCountImpl->pAddRef(p);
        return pFontLib;
    }
    if (type == 0x14)
    {
        GFxState *p = pFontMap;
        if (p)
            p->pRefCountImpl->pAddRef(p);
        return pFontMap;
    }
    if (type == 0x13)
    {
        GFxState *p = pFontProvider;
        if (p)
            p->pRefCountImpl->pAddRef(p);
        return pFontProvider;
    }
    if (type == 3)
    {
        GFxState *p = pTranslator;
        if (p)
            p->pRefCountImpl->pAddRef(p);
        return pTranslator;
    }
    return pDelegate->GetStateAddRef(type);
}

// FUNCTION: 0x0099E0F0
UByte __thiscall GFxFontManager::UpdateFontStates(GFxFontManagerStates *states, GFxFontLib *lib, GFxFontMap *map,
                                                  GFxFontProvider *provider, GFxTranslator *translator)
{
    UByte changes = 0;
    if (states->pFontLib != lib)
    {
        states->pFontLib = lib;
    }
    if (states->pFontMap != map)
    {
        changes = 1;
        states->pFontMap = map;
    }
    if (states->pFontProvider != provider)
    {
        changes |= 2;
        states->pFontProvider = provider;
    }
    if (states->pTranslator != translator)
    {
        changes |= 3;
        states->pTranslator = translator;
    }
    return changes;
}

// Appends an indented line to the font search log.
// FUNCTION: 0x0099E1B0
static __declspec(noinline) void Trace(GFxFontManager::FontSearchPathInfo *pinfo, const GFxString &line)
{
    if (pinfo)
    {
        GFxString indent("   ");
        for (int i = 0; i < pinfo->Indent; ++i)
            pinfo->Info += indent;
        pinfo->Info += line + "\n";
    }
}

// FUNCTION: 0x0099E250
static __declspec(noinline) void TraceCString(GFxFontManager::FontSearchPathInfo *pinfo, const char *line)
{
    Trace(pinfo, GFxString(line));
}

// FUNCTION: 0x0099E290
static __declspec(noinline) void Trace(GFxFontManager::FontSearchPathInfo *pinfo, const char *s1, const char *s2,
                                       const char *s3)
{
    if (pinfo)
        Trace(pinfo, GFxString(s1) + GFxString(s2) + GFxString(s3));
}

const char *g_gfxFontStyleNone = "";

const char *g_gfxFontStyleBold = "[Bold]";

const char *g_gfxFontStyleItalic = "[Italic]";

const char *g_gfxFontStyleBoldItalic = "[Bold,Italic]";

const char *g_gfxFontStyleDevice = "[Device]";

const char *g_gfxFontStyleBoldDevice = "[Bold,Device]";

const char *g_gfxFontStyleItalicDevice = "[Italic,Device]";

const char *g_gfxFontStyleBoldItalicDevice = "[Bold,Italic,Device]";

// FUNCTION: 0x0099E380
static __declspec(noinline) void Trace(GFxFontManager::FontSearchPathInfo *pinfo, const char *s1, const char *s2,
                                       const char *s3, UInt flags, const char *s4)
{
    if (pinfo)
        Trace(pinfo, GFxString(s1) + GFxString(s2) + GFxString(s3) + GFxString(GetFontFlagsStr(flags)) + GFxString(s4));
}

// FUNCTION: 0x0099E510
static __declspec(noinline) void Trace(GFxFontManager::FontSearchPathInfo *pinfo, const char *s1, const char *s2,
                                       const char *s3, UInt flags1, const char *s4, const char *s5, const char *s6,
                                       UInt flags2)
{
    if (pinfo)
        Trace(pinfo, GFxString(s1) + GFxString(s2) + GFxString(s3) + GFxString(GetFontFlagsStr(flags1)) +
                         GFxString(s4) + GFxString(s5) + GFxString(s6) + GFxString(GetFontFlagsStr(flags2)));
}

// Formats and appends a 6-part font search trace message ending with font
// flags.
// FUNCTION: 0x0099E780
static __declspec(noinline) void Trace(GFxFontManager::FontSearchPathInfo *pinfo, const char *s1, const char *s2,
                                       const char *s3, const char *s4, const char *s5, UInt flags)
{
    if (pinfo)
        Trace(pinfo, GFxString(s1) + GFxString(s2) + GFxString(s3) + GFxString(s4) + GFxString(s5) +
                         GFxString(GetFontFlagsStr(flags)));
}

// The font used when no other matches, with a reference for the caller.
// FUNCTION: 0x0099E950
GFxFontHandle *GFxFontManager::GetEmptyFont()
{
    pEmptyFont->AddRef();
    return pEmptyFont;
}

void EmitFontSearchCStringTrace(GFxFontManager::FontSearchPathInfo *pinfo, const char *line)
{
    TraceCString(pinfo, line);
}

// FUNCTION: 0x0099E960 std::ghash_set<NodePtr>::clear

// FUNCTION: 0x0099E9A0 std::ghash_set::const_iterator::operator++
template void GTL::ghash_set<GFxFontManager::NodePtr, GFxFontManager::NodePtrHashOp>::const_iterator::operator++();

// FUNCTION: 0x0099E9F0 std::ghash_set::remove_alt
template void GTL::ghash_set<GFxFontManager::NodePtr, GFxFontManager::NodePtrHashOp>::remove_alt<GFxFontHandle *>(
    GFxFontHandle *const &);

template <> GINLINE bool GTL::ghash_set<GFxString, GFxString::NoCaseHashFunctor>::const_iterator::is_end() const
{
    return (pHash == NULL) || (pHash->pTable == NULL) || (Index > pHash->pTable->SizeMask);
}

// FUNCTION: 0x0099EAD0 std::ghash_set<NodePtr>::find_index_core<FontKey>

void EmitCall(GFxFontManager::FontSearchPathInfo *pinfo, const char *s1, const char *s2, const char *s3, const char *s4,
              const char *s5, UInt flags)
{
    Trace(pinfo, s1, s2, s3, s4, s5, flags);
}

// FUNCTION: 0x0099EB30 std::ghash_set<GFxFontManager::NodePtr,GFxFontManager::NodePtrHashOp,GFxFontManager::NodePtrHashOp,std::ghashset_cached_entry<GFxFontManager::NodePtr,GFxFontManager::NodePtrHashOp> >::find_index_alt<GFxFontManager::FontKey>

// FUNCTION: 0x0099EB90 std::ghash_set<NodePtr>::set_raw_capacity

// FUNCTION: 0x0099ED30
void GFxFontManager::RemoveFontHandle(GFxFontHandle *phandle)
{
    if (phandle != pEmptyFont)
        CreatedFonts.remove(phandle);
}

// Detaches every created handle from this manager and forgets them.
// FUNCTION: 0x0099ED50
void GFxFontManager::CleanCache()
{
    for (FontSet::iterator it = CreatedFonts.begin(); it != CreatedFonts.end(); ++it)
        it->pNode->pFontManager = 0;
    CreatedFonts.clear();
}

// FUNCTION: 0x0099EE00 std::ghash_set<GFxString,GFxString::NoCaseHashFunctor,GFxString::NoCaseHashFunctor,std::ghashset_cached_entry<GFxString,GFxString::NoCaseHashFunctor> >::begin

// FUNCTION: 0x0099EE40 std::ghash_set<GFxFontManager::NodePtr,GFxFontManager::NodePtrHashOp,GFxFontManager::NodePtrHashOp,std::ghashset_cached_entry<GFxFontManager::NodePtr,GFxFontManager::NodePtrHashOp> >::add<GFxFontManager::NodePtr>

// Formats and traces the result of a movie-definition font search.
// FUNCTION: 0x0099EF40
static __declspec(noinline) void TraceMovieDefSearch(GFxFontManager::FontSearchPathInfo *pinfo, const char *pfontName,
                                                     UInt matchFontFlags, bool hasFontLib,
                                                     const GFxMovieDefImpl::SearchInfo &resSearchInfo)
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
        gfc_sprintf(buf, sizeof(buf), "Movie resource: \"%s\" %s found, requires faux", pfontName,
                    GetFontFlagsStr(matchFontFlags));
        Trace(pinfo, buf);
        return;
    }
    if (resSearchInfo.Status == 2)
    {
        gfc_sprintf(buf, sizeof(buf), "Movie resource: \"%s\" %s ref found, requires FontLib/Map/Provider.", pfontName,
                    GetFontFlagsStr(matchFontFlags));
        Trace(pinfo, buf);
        return;
    }
    gfc_sprintf(buf, sizeof(buf), "Movie resource: \"%s\" %s not found.", pfontName, GetFontFlagsStr(matchFontFlags));
    Trace(pinfo, buf);

    if (resSearchInfo.Status != 4 && (resSearchInfo.Status != 5 || hasFontLib))
    {
        if (resSearchInfo.Status == 5)
        {
            gfc_sprintf(buf, sizeof(buf), "Imports       : \"%s\" %s import delegates to font library.", pfontName,
                        GetFontFlagsStr(matchFontFlags));
            Trace(pinfo, buf);
            return;
        }

        gfc_sprintf(buf, sizeof(buf), "Imports       : \"%s\" %s not found.", pfontName,
                    GetFontFlagsStr(matchFontFlags));
        Trace(pinfo, buf);

        if (resSearchInfo.ImportSearchUrls.size() > 0)
        {
            GFxString str;
            for (GTL::ghash_set<GFxString, GFxString::NoCaseHashFunctor>::const_iterator it =
                     resSearchInfo.ImportSearchUrls.begin();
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
            gfc_sprintf(buf, sizeof(buf), "Exported      : \"%s\" %s found.", pfontName,
                        GetFontFlagsStr(matchFontFlags));
            Trace(pinfo, buf);
        }
        else
        {
            gfc_sprintf(buf, sizeof(buf), "Exported      : \"%s\" %s not found.", pfontName,
                        GetFontFlagsStr(matchFontFlags));
            Trace(pinfo, buf);
        }
    }
    else
    {
        gfc_sprintf(buf, sizeof(buf), "Imports       : \"%s\" %s found in \"%s\".", pfontName,
                    GetFontFlagsStr(matchFontFlags), resSearchInfo.ImportSearchName.ToCStr());
        Trace(pinfo, buf);
    }
}

// FUNCTION: 0x0099F3F0 std::ghash_set<GFxFontManager::NodePtr,GFxFontManager::NodePtrHashOp,GFxFontManager::NodePtrHashOp,std::ghashset_cached_entry<GFxFontManager::NodePtr,GFxFontManager::NodePtrHashOp> >::add<GFxFontHandle *>

// FUNCTION: 0x0099F4F0 std::ghash_set<GFxFontManager::NodePtr,GFxFontManager::NodePtrHashOp,GFxFontManager::NodePtrHashOp,std::ghashset_cached_entry<GFxFontManager::NodePtr,GFxFontManager::NodePtrHashOp> >::add<GFxFontHandle *>

void EmitCall(GFxFontManager::FontSearchPathInfo *pinfo, const char *pfontName, UInt matchFontFlags, bool hasFontLib,
              const GFxMovieDefImpl::SearchInfo &resSearchInfo)
{
    TraceMovieDefSearch(pinfo, pfontName, matchFontFlags, hasFontLib, resSearchInfo);
}

// FUNCTION: 0x0099F520
GFxFontHandle *GFxFontManager::FindOrCreateHandle(const char *pfontName, UInt matchFontFlags,
                                                  GFxFontResource **ppfoundFont, FontSearchPathInfo *psearchInfo)
{
    FontKey key(pfontName, matchFontFlags);
    GFxFontHandle *pfontHandle = 0;
    GFxFontManagerStates *pstates = pFontStates;
    GFxFontLib *pfontLib = static_cast<GFxFontLib *>(pstates->pFontLib.GetPtr());
    GFxFontProvider *pfontProvider = static_cast<GFxFontProvider *>(pstates->pFontProvider.GetPtr());
    GFxFontMap *pfontMap = static_cast<GFxFontMap *>(pstates->pFontMap.GetPtr());

    int indent = 0;
    GFxMovieDefImpl::SearchInfo resSearchInfo;
    GFxMovieDefImpl::SearchInfo *presSearchInfo = 0;
    bool secondLoop = false;

    if (pUnk30 && GFxString::CompareNoCase(pUnk30->GetFontName(), pfontName) == 0)
    {
        pUnk30->AddRef();
        return pUnk30;
    }

    for (;;)
    {
        if (psearchInfo)
        {
            ++indent;
            ++psearchInfo->Indent;
            presSearchInfo = &resSearchInfo;
        }
        else
        {
            const NodePtr *pnode = CreatedFonts.get_alt(key);
            if (pnode)
            {
                pnode->pNode->AddRef();
                return pnode->pNode;
            }
        }

        GFxFontResource *pfont = pDefImpl ? pDefImpl->GetFontResource(pfontName, matchFontFlags, presSearchInfo) : 0;
        TraceMovieDefSearch(psearchInfo, pfontName, matchFontFlags, pFontStates->pFontLib.GetPtr() != 0, resSearchInfo);

        if (pfont && ((((UByte) ~(pfont->GetFont()->GetFontFlags() >> 6)) & 1) != 0))
        {
            if ((matchFontFlags & GFxFont::FF_BoldItalic) && !pfont->GetFont()->HasVectorOrRasterGlyphs())
            {
                if (ppfoundFont)
                    *ppfoundFont = pfont;
                return 0;
            }
            pfontHandle = new GFxFontHandle(psearchInfo ? 0 : this, pfont, pfontName);
        }

        Float scaleFactor = 1.0f;
        const char *plookupFontName = pfontName;
        UInt lookupFlags = matchFontFlags;

        if (!pfontHandle)
        {
            if (pfontMap && pfontMap->GetFontMapping(&FontMapEntry, plookupFontName))
            {
                plookupFontName = FontMapEntry.Name.ToCStr();
                lookupFlags = FontMapEntry.UpdateFontFlags(matchFontFlags);
                scaleFactor = FontMapEntry.ScaleFactor;

                if (psearchInfo)
                {
                    Trace(psearchInfo, "Applying GFxFontMap: \"", pfontName, "\"  mapped to \"", plookupFontName, "\"",
                          lookupFlags);
                }
                else
                {
                    FontKey key1(plookupFontName, lookupFlags);
                    const NodePtr *pnode = CreatedFonts.get_alt(key1);
                    if (pnode)
                    {
                        if (pnode->pNode->FontScaleFactor == scaleFactor)
                        {
                            pnode->pNode->AddRef();
                            return pnode->pNode;
                        }
                        pfontHandle = new GFxFontHandle(this, pnode->pNode->pFont, pfontName, matchFontFlags,
                                                        pnode->pNode->pSourceMovieDef);
                        pfontHandle->FontScaleFactor = scaleFactor;
                    }

                    FontKey key2(pfontName, lookupFlags);
                    pnode = CreatedFonts.get_alt(key2);
                    if (pnode)
                    {
                        if (pnode->pNode->FontScaleFactor == scaleFactor)
                        {
                            pnode->pNode->AddRef();
                            return pnode->pNode;
                        }
                        pfontHandle = new GFxFontHandle(this, pnode->pNode->pFont, pfontName, matchFontFlags,
                                                        pnode->pNode->pSourceMovieDef);
                        // HACK(0x0099F520): phantom compare with identical arms. The optimiser cannot decide it, so
                        // both arms reach register allocation and raise lookupFlags' priority; afterwards the arms are
                        // cross-jumped and the compare disappears (no bytes).
                        if (plookupFontName == (const char *)lookupFlags) // HACK(0x0099F520): phantom compare
                            pfontHandle->FontScaleFactor = scaleFactor;
                        else // HACK(0x0099F520): identical arm, merged after colouring
                            pfontHandle->FontScaleFactor = scaleFactor;
                    }
                }
            }

            if (!pfontHandle && pfontLib)
            {
                GFxFontLib::FontResult fr;
                if (pfontLib->FindFont(&fr, plookupFontName, lookupFlags, pDefImpl, pFontStates))
                {
                    pfontHandle =
                        new GFxFontHandle(psearchInfo ? 0 : this, fr.GetFontResource(), pfontName, 0, fr.GetMovieDef());
                    pfontHandle->FontScaleFactor = scaleFactor;
                }
                Trace(psearchInfo, "Searching GFxFontLib: \"", plookupFontName, "\" ", lookupFlags,
                      pfontHandle ? " found." : " not found.");
            }
        }

        if (!secondLoop && psearchInfo && !pfontHandle && !pfontLib && resSearchInfo.Status == 2)
        {
            TraceCString(psearchInfo, "GFxFontLib not installed.");
        }

        if (!pfontHandle && pfontProvider)
        {
            GPtr<GFxFontResource> pfont = *GFxFontResource::CreateFontResource(
                plookupFontName, lookupFlags, pfontProvider,
                pDefImpl ? pDefImpl->GetWeakLib() : static_cast<GFxResourceWeakLib *>(pUnk18));
            if (pfont)
            {
                Trace(psearchInfo, "Searching GFxFontProvider: \"", plookupFontName, "\" ", lookupFlags, " found.");
                pfontHandle = new GFxFontHandle(psearchInfo ? 0 : this, pfont, pfontName);
                pfontHandle->FontScaleFactor = scaleFactor;
            }
            else
            {
                // HACK(0x0099F520): phantom compares with three identical copies of the Trace call. The copies
                // reach register allocation (lookupFlags then outranks pfont and takes EBX first, plookupFontName
                // gets ESI for the search part) and are merged into one call afterwards. The `||` gives each
                // copy two predecessors, so the copies are merged whole instead of hoisted, which keeps the
                // exe's argument order.
                if ((plookupFontName == (const char *)lookupFlags) ||
                    ((UPInt)psearchInfo == (UPInt)lookupFlags)) // HACK(0x0099F520): phantom compare
                    Trace(psearchInfo, "Searching GFxFontProvider: \"", plookupFontName, "\" ", lookupFlags,
                          " not found.");
                else if (((UPInt)g_gfxFontStyleNone == (UPInt)lookupFlags) ||
                         ((UPInt)g_gfxFontStyleBold == (UPInt)lookupFlags)) // HACK(0x0099F520): phantom compare
                    Trace(psearchInfo, "Searching GFxFontProvider: \"", plookupFontName, "\" ", lookupFlags,
                          " not found."); // HACK(0x0099F520): identical copy
                else                      // HACK(0x0099F520): identical copy
                    Trace(psearchInfo, "Searching GFxFontProvider: \"", plookupFontName, "\" ", lookupFlags,
                          " not found.");
            }
        }

        if (!secondLoop && psearchInfo && !pfontHandle && !pfontProvider && resSearchInfo.Status == 2)
        {
            TraceCString(psearchInfo, "GFxFontProvider not installed.");
        }

        if (!pfontHandle && pfontLib && (lookupFlags & GFxFont::FF_DeviceFont))
        {
            GFxFontLib::FontResult fr;
            lookupFlags &= ~GFxFont::FF_DeviceFont;
            if (pfontLib->FindFont(&fr, plookupFontName, lookupFlags, pDefImpl, pFontStates))
            {
                pfontHandle = new GFxFontHandle(psearchInfo ? 0 : this, fr.GetFontResource(), pfontName,
                                                GFxFont::FF_DeviceFont, fr.GetMovieDef());
                pfontHandle->FontScaleFactor = scaleFactor;
            }
            Trace(psearchInfo, "Searching GFxFontLib without [Device] flag: \"", plookupFontName, "\" ", lookupFlags,
                  pfontHandle ? " found." : " not found.");
        }

        if (pfontHandle)
        {
            if (psearchInfo)
                psearchInfo->Indent -= indent;
            else
                CreatedFonts.add(pfontHandle);
            return pfontHandle;
        }

        if (!(matchFontFlags & GFxFont::FF_DeviceFont))
        {
            if (psearchInfo)
                psearchInfo->Indent -= indent;
            return 0;
        }

        Trace(psearchInfo, GFxString("Searching again without [Device] flag:"));
        matchFontFlags &= ~GFxFont::FF_DeviceFont;
        key.FontStyle = matchFontFlags;
        pfontProvider = 0;
        pfontLib = 0;
        secondLoop = true;
    }
}

// FUNCTION: 0x0099FD60
void GFxFontManager::CommonInit()
{
    GPtr<GFxFontData> pfontData = *new GFxFontData;
    GPtr<GFxFontResource> pfont = *new GFxFontResource(pfontData, 0);
    pEmptyFont = *new GFxFontHandle(0, pfont);
}

// FUNCTION: 0x0099FE30
GFxFontManager::~GFxFontManager()
{
}

// FUNCTION: 0x0099FE80
GFxFontHandle *GFxFontManager::CreateFontHandle(const char *pfontName, UInt matchFontFlags,
                                                FontSearchPathInfo *psearchInfo)
{
    int prevIndent = 0;
    if (psearchInfo)
    {
        prevIndent = psearchInfo->Indent;
        Trace(psearchInfo, "Searching for font: \"", pfontName, "\" ", matchFontFlags, "");
    }
    GFxFontResource *pfoundFont = 0;
    GFxFontHandle *phandle = FindOrCreateHandle(pfontName, matchFontFlags, &pfoundFont, psearchInfo);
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
            GFxFontHandle *phandle2 = FindOrCreateHandle(pfontName, newFlags, 0, psearchInfo);
            if (phandle2)
            {
                phandle = new GFxFontHandle(*phandle2);
                phandle->OverridenFontFlags |= fauxFlags;
                if (!psearchInfo)
                    CreatedFonts.add(phandle);
                else
                    Trace(psearchInfo, "Font \"", pfontName, "\" ", matchFontFlags, " will be generated from \"",
                          pfontName, "\"", newFlags);
                phandle2->Release();
            }
        }
    }
    if (psearchInfo)
        psearchInfo->Indent = prevIndent;

    if (!phandle)
    {
        GFxFontResource *pemptyFont = pfoundFont;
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

// FUNCTION: 0x009A0070
GFxFontManager::GFxFontManager(GFxMovieDefImpl *pdefImpl, GFxFontManagerStates *pstates)
{
    pDefImpl = pdefImpl;
    pFontStates = pstates;
    pUnk18 = 0;
    CommonInit();
}

// FUNCTION: 0x009A00F0
GFxFontHandle *GFxFontManager::CreateFontHandle(const char *__restrict name, UInt flags, bool allowListOfFonts,
                                                FontSearchPathInfo *__restrict info)
{
    char buffer[128];
    if (!allowListOfFonts)
        return CreateFontHandle(name, flags, info);

    GFxFontHandle *result = 0;
    const char *comma;
    do
    {
        comma = strchr(name, ',');
        const char *part;
        if (comma)
        {
            UInt length = UInt(comma - name);
            if (length > 127)
                continue;
            strncpy_s(buffer, 127, name, length);
            buffer[length] = 0;
            part = buffer;
            name += length + 1;
        }
        else
            part = name;

        result = CreateFontHandle(part, flags, info);
        if (result)
            break;
    } while (comma);
    return result;
}
