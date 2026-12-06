// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxFontResource.h"
#include "gfx/GFxStream.h"
#include "gfx/GFxLog.h"
#include "gfx/GFxShape.h"
#include "gfx/GFxShapeCharacterDef.h"
#include "gfx/GMath.h"
#include "gfx/GStd.h"
#include "gfx/GFile.h"
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxConstShapeNoStyles.h"
#include "gfx/GFxSystemFontResourceKey.h"
#include "gfx/GContainers.h"
#include "gfx/GFxFontCompactor.h"
#include "gfx/GFxMovieDef.h"
#include "gfx/GFxShapeNoStyles.h"

GImageInfoBase *GFxTextureGlyph::GetImageInfo(const GFxResourceBinding *bindingArg) const
{
    GFxImageResource *imageResVar = (*bindingArg)[pImage];
    return imageResVar ? imageResVar->GetImageInfo() : 0;
}

// FUNCTION: 0x0095DD70
Float GFxTextureGlyphData::GetTextureGlyphScale() const
{
    return GFxFontPackParams::GlyphBoundBox / PackTextureConfig.NominalSize;
}

// FUNCTION: 0x009626C0 GFxFontData::SetTextureGlyphData
// FUNCTION: 0x009626F0 GFxFontData::HasVectorOrRasterGlyphs
// FUNCTION: 0x0095E350 GFxFont::GetCharRanges
// FUNCTION: 0x0095E3A0
GFxShapeBase *GFxFontData::GetGlyphShape(UInt indexArg, UInt)
{
    if (indexArg < Glyphs.size())
    {
        GFxShapeBase *shapeVar = Glyphs[indexArg];
        if (shapeVar)
            shapeVar->AddRef();
        return shapeVar;
    }
    else
    {
        return NULL;
    }
}

void GFxTextureGlyphData::WipeTextureGlyphs()
{

    GFxTextureGlyph defaultTgVar;
    for (UPInt iVar = 0, nVar = TextureGlyphs.size(); iVar < nVar; iVar++)
        TextureGlyphs[iVar] = defaultTgVar;
}

void GFxTextureGlyphData::VisitTextureGlyphs(TextureGlyphVisitor *visitorArg)
{
    GASSERT(visitorArg);

    for (UPInt iVar = 0, nVar = TextureGlyphs.size(); iVar < nVar; ++iVar)
        visitorArg->Visit((UInt)iVar, &TextureGlyphs[iVar]);
}

// FUNCTION: 0x0095E3D0
Float GFxFontData::GetAdvance(UInt glyphIndexArg) const
{

    if (glyphIndexArg == (UInt)-1)
        return GetDefaultGlyphWidth();

    if (AdvanceTable.size() == 0)
    {

        static bool Logged = false;
        if (Logged == false)
        {
            Logged = true;
            GFC_DEBUG_ERROR1(1, "Empty advance table in font %s", GetName());
        }

        return GetDefaultGlyphWidth();
    }

    if (glyphIndexArg < AdvanceTable.size())
    {
        GASSERT(glyphIndexArg != (UInt)-1);
        return AdvanceTable[glyphIndexArg].Advance;
    }
    else
    {

        GASSERT(0);
        return 0;
    }
}

void GFxTextureGlyphData::AddTexture(GFxResourceId textureIdArg, GFxImageResource *imageResArg)
{
    GFxResourcePtr<GFxImageResource> resVar = imageResArg;
    GlyphsTextures.set(textureIdArg, resVar);
}

void GFxTextureGlyphData::AddTexture(GFxResourceId textureIdArg, const GFxResourceHandle &rhArg)
{
    GFxResourcePtr<GFxImageResource> resVar;
    resVar.SetFromHandle(rhArg);
    GlyphsTextures.set(textureIdArg, resVar);
}

void GFxTextureGlyphData::VisitTextures(TexturesVisitor *visitorArg, GFxResourceBinding *bindingArg)
{
    GASSERT(visitorArg);

    ImageResourceHash::const_iterator iterVar = GlyphsTextures.begin();
    for (; iterVar != GlyphsTextures.end(); ++iterVar)
    {
        GFxResource *resVar = (*bindingArg)[iterVar->second];
        GASSERT(resVar->GetResourceType() == GFxResource::RT_Image);
        visitorArg->Visit(iterVar->first, (GFxImageResource *)resVar);
    }
}

// FUNCTION: 0x0095E410
Float GFxFontData::GetGlyphWidth(UInt glyphIndexArg) const
{
    if (glyphIndexArg == (UInt)-1)
        return GetDefaultGlyphWidth();

    if (glyphIndexArg < AdvanceTable.size())
    {
        GASSERT(glyphIndexArg != (UInt)-1);
        Float wVar = Float(AdvanceTable[glyphIndexArg].Width) / 20.f;
        if (wVar != 0)
            return wVar;
    }
    return GetAdvance(glyphIndexArg);
}

// FUNCTION: 0x0095E470
Float GFxFontData::GetGlyphHeight(UInt glyphIndexArg) const
{

    if (glyphIndexArg == (UInt)-1 || AdvanceTable.size() == 0)
        return GetDefaultGlyphHeight();

    if (glyphIndexArg < AdvanceTable.size())
    {
        GASSERT(glyphIndexArg != (UInt)-1);
        return Float(AdvanceTable[glyphIndexArg].Height) / 20.f;
    }
    else
    {

        GASSERT(AdvanceTable.size() == 0);
        return 0;
    }
}

// FUNCTION: 0x0095E4C0
GRectF &GFxFontData::GetGlyphBounds(UInt glyphIndexArg, GRectF *rectArg) const
{
    if (glyphIndexArg == (UInt)-1)
    {
        rectArg->Left = rectArg->Top = 0;
        rectArg->SetWidth(GetGlyphWidth(glyphIndexArg));
        rectArg->SetHeight(GetGlyphHeight(glyphIndexArg));
    }
    else if (glyphIndexArg < AdvanceTable.size())
    {
        GASSERT(glyphIndexArg != (UInt)-1);
        const AdvanceEntry &eVar = AdvanceTable[glyphIndexArg];
        Float wVar = Float(eVar.Width) / 20.f;
        if (wVar == 0)
            wVar = eVar.Advance;
        Float hVar = Float(eVar.Height) / 20.f;
        rectArg->Left = Float(eVar.Left) / 20.f;
        rectArg->Top = Float(eVar.Top) / 20.f;
        rectArg->SetWidth(wVar);
        rectArg->SetHeight(hVar);
    }
    else
    {

        GFC_DEBUG_ERROR3((AdvanceTable.size() != 0), "Glyph index %d exceeds advance table (size = %d), font = %s",
                         glyphIndexArg, (int)AdvanceTable.size(), GetName());

        rectArg->Left = rectArg->Top = 0;
        rectArg->SetWidth(0);
        rectArg->SetHeight(0);

        if (glyphIndexArg < Glyphs.size())
        {
            GFxShapeBase *sVar = Glyphs[glyphIndexArg];
            if (sVar)
            {
                GRectF boundsVar;
                sVar->ComputeBound(&boundsVar);
                if (boundsVar.IsNormal())
                {
                    Float leftVar = boundsVar.Left;
                    Float topVar = boundsVar.Top;
                    Float wVar = boundsVar.Width();
                    Float hVar = boundsVar.Height();
                    rectArg->Left = leftVar;
                    rectArg->Top = topVar;
                    rectArg->SetWidth(wVar);
                    rectArg->SetHeight(hVar);
                }
            }
        }
    }
    return *rectArg;
}

// From src/ThirdParty_Scaleform/0x0095E650_GFx_FormatCharRanges.cpp
// FUNCTION: 0x0095E650
static GFxString GFx_FormatCharRanges(const GTL::garray<GFxCharRange> &ranges)
{
    GFxString str;
    char buf[512];
    int count = 0;
    UInt16 start = 0;
    UInt i = 0;
    bool closed = true;
    for (; i < ranges.size(); ++i)
    {
        if (i == 0)
        {
            start = ranges[0].Start;
            closed = false;
        }
        else
        {
            UInt16 prevEnd = ranges[i - 1].End;
            if ((int)ranges[i].Start > (int)prevEnd + 1)
            {
                if (start == prevEnd)
                    gfc_sprintf(buf, sizeof(buf), "0x%x", start);
                else
                    gfc_sprintf(buf, sizeof(buf), "0x%x-0x%x", start, prevEnd);
                if (count != 0)
                    str += ", ";
                str += buf;
                ++count;
                closed = true;
                if (count > 4)
                    break;
                start = ranges[i].Start;
                closed = false;
            }
        }
    }
    if (!closed)
    {
        gfc_sprintf(buf, sizeof(buf), "0x%x-0x%x", start, ranges[ranges.size() - 1].End);
        if (count != 0)
            str += ", ";
        str += buf;
    }
    if (i < ranges.size())
        str += " (truncated)";
    return str;
}

// The constructors emit the class's vftable here, with its inline GetKey and
// the compiler's deleting destructor.
// FUNCTION: 0x0095EA00 GFxFontResource::GetKey
// FUNCTION: 0x00960310 GFxFontResource::`scalar deleting destructor'
// Top of a glyph's bounds, negated: 0 when the font has no glyph for the code.
// FUNCTION: 0x0095E7D0
UInt16 GFxFontResource::calcTopBound(UInt16 codeArg)
{
    int idxVar = pFont->GetGlyphIndex(codeArg);
    if (idxVar != -1)
    {
        GRectF boundsVar;
        pFont->GetGlyphBounds(idxVar, &boundsVar);
        return UInt16(-boundsVar.Top);
    }
    return 0;
}

// FUNCTION: 0x0095E830 GFxFontResource::calcLowerUpperTop

// FUNCTION: 0x0095E960
GFxFontResource::~GFxFontResource()
{
    if (HandlerArrayFlag)
    {
        for (UInt iVar = 0; iVar < pHandlerArray->size(); iVar++)
            (*pHandlerArray)[iVar]->OnDispose(this);
    }
    else if (pHandler)
    {
        pHandler->OnDispose(this);
    }
}

// FUNCTION: 0x0095E9F0 GFxFontResource::GetResourceTypeCode

// FUNCTION: 0x0095EA30 GFxSystemFontResourceKey::GFxSystemFontResourceKey

// FUNCTION: 0x0095EAF0 GFxSystemFontResourceKey::operator==
bool EmitSystemFontResourceKeyEq(GFxSystemFontResourceKey &a, GFxSystemFontResourceKey &b)
{
    return a == b;
}

static GFxSystemFontResourceKeyInterface GFxSystemFontResourceKeyInterface_Instance;

// FUNCTION: 0x0095EBD0
GFxResourceKey GFxFontResource::CreateFontResourceKey(const char *nameArg, UInt fontFlagsArg,
                                                      GFxFontProvider *fontProviderArg)
{
    GPtr<GFxSystemFontResourceKey> dataVar = *new GFxSystemFontResourceKey(nameArg, fontFlagsArg, fontProviderArg);

    return GFxResourceKey(&GFxSystemFontResourceKeyInterface_Instance, (GFxResourceKey::KeyHandle)dataVar.GetPtr());
}

// FUNCTION: 0x0095EFC0 GAlg::QuickSort<std::garray<GFxCharRange>,GFxCharRangeLess>

template <class FontType> static GFxString GFx_GetCompactedFontCharRanges(const FontType *pfont)
{
    GTL::garray<GFxCharRange> ranges;
    UInt16 first = 0;
    UInt16 last = 0;
    bool started = false;
    UInt i = 0;
    while (i < pfont->GetGlyphShapeCount())
    {
        if (!started)
        {
            first = pfont->GetGlyphCode(i);
            started = true;
        }
        else if (last != pfont->GetGlyphCode(i) - 1)
        {
            ranges.push_back(GFxCharRange(first, last));
            started = false;
            continue;
        }
        last = pfont->GetGlyphCode(i);
        ++i;
    }
    if (started)
    {
        ranges.push_back(GFxCharRange(first, last));
    }
    GAlg::QuickSort(ranges, GFxCharRangeLess());
    return GFx_FormatCharRanges(ranges);
}

// FUNCTION: 0x0095FF70 GFxTextureGlyph::operator=

// FUNCTION: 0x00AD9090 `GFxTextureGlyphData::GetTextureGlyph'::`5'::`dynamic atexit destructor for 'dummyTextureGlyph''
// FUNCTION: 0x00911600 std::garray<GFxTextureGlyph>::resize_impl
// FUNCTION: 0x00960000
const GFxTextureGlyph &GFxTextureGlyphData::GetTextureGlyph(UInt glyphIndexArg) const
{
    if (glyphIndexArg >= TextureGlyphs.size())
    {
        static const GFxTextureGlyph dummyTextureGlyph;
        return dummyTextureGlyph;
    }
    return TextureGlyphs[glyphIndexArg];
}

// FUNCTION: 0x00960270
GFxFontResource::GFxFontResource(GFxFont *fontArg, GFxResourceBinding *bindingArg) : pBinding(bindingArg)
{
    pFont = fontArg;
    pTGData = fontArg ? fontArg->GetTextureGlyphData() : 0;
    HandlerArrayFlag = 0;
    pHandler = 0;
    LowerCaseTop = 0;
    UpperCaseTop = 0;
}

void GFxFontResource::calcLowerUpperTop(GFxLog *logArg)
{
    SInt16 lowerCaseTopVar = 0;
    SInt16 upperCaseTopVar = 0;
    if (pFont && LowerCaseTop == 0 && UpperCaseTop == 0)
    {
        const UByte upperCaseCandidatesVar[] = "HEFTUVWXZ";
        const UByte lowerCaseCandidatesVar[] = "zxvwy";

        const UByte *pVar;
        for (pVar = upperCaseCandidatesVar; *pVar; ++pVar)
        {
            upperCaseTopVar = calcTopBound(*pVar);
            if (upperCaseTopVar)
                break;
        }

        if (upperCaseTopVar)
        {
            for (pVar = lowerCaseCandidatesVar; *pVar; ++pVar)
            {
                lowerCaseTopVar = calcTopBound(*pVar);
                if (lowerCaseTopVar)
                    break;
            }
        }
    }
    if (lowerCaseTopVar && upperCaseTopVar)
    {
        LowerCaseTop = lowerCaseTopVar;
        UpperCaseTop = upperCaseTopVar;
    }
    else
    {
        if (logArg)
            logArg->LogWarning("Warning: Font '%s%s%s': No hinting chars "
                               "(any of 'HEFTUVWXZ' and 'zxvwy'). Auto-Hinting is disabled\n",
                               GetName(), IsBold() ? " Bold" : "", IsItalic() ? " Italic" : "");
        LowerCaseTop = -1;
        UpperCaseTop = -1;
    }
}

// FUNCTION: 0x00960330
GFxFontResource::GFxFontResource(GFxFont *fontArg, const GFxResourceKey &keyArg) : pBinding(0)
{
    pFont = fontArg;
    pTGData = fontArg ? fontArg->GetTextureGlyphData() : 0;
    HandlerArrayFlag = 0;
    pHandler = 0;
    FontKey = keyArg;
    LowerCaseTop = 0;
    UpperCaseTop = 0;
}

// FUNCTION: 0x00960450
GFxFontResource *GFxFontResource::CreateFontResource(const char *nameArg, UInt fontFlagsArg,
                                                     GFxFontProvider *providerArg, GFxResourceWeakLib *libArg)
{
    GASSERT(nameArg && providerArg && libArg);

    GFxResourceKey fontKeyVar = CreateFontResourceKey(nameArg, fontFlagsArg, providerArg);
    GFxResourceLib::BindHandle bhVar;
    GFxFontResource *fontResVar = 0;

    if (libArg->BindResourceKey(&bhVar, fontKeyVar) == GFxResourceLib::RS_NeedsResolve)
    {

        GPtr<GFxFont> externalFontVar = *providerArg->CreateFont(nameArg, fontFlagsArg);
        if (externalFontVar)
            fontResVar = new GFxFontResource(externalFontVar, fontKeyVar);

        if (fontResVar)
        {
            bhVar.ResolveResource(fontResVar);
        }
        else
        {
            bhVar.CancelResolve("");
        }
    }
    else
    {

        fontResVar = (GFxFontResource *)bhVar.WaitForResolve();
        GASSERT(fontResVar->GetResourceType() == RT_Font);
    }

    return fontResVar;
}

// FUNCTION: 0x00960580 std::garray<GPtr<GFxShapeBase> >::resize_impl

// FUNCTION: 0x00960650 std::garray<GFxFontData::AdvanceEntry>::resize_impl

// FUNCTION: 0x00960910 GFxResourceBinding::operator[]<GFxImageResource>

// FUNCTION: 0x00960E10 std::ghash_set<std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> >,std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> >::node_hashf,std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> >::node_althashf,std::ghashset_entry<std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> >,std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> >::node_hashf> >::find_index_core<unsigned short>

bool GFxFont::IsCJK(UInt16 codeArg)
{
    static const UInt16 ranges[] = {0x1100, 0x11FF,

                                    0x2E80, 0x2FDF,

                                    0x2FF0, 0x4DB5,

                                    0x4DC0, 0x9FBB,

                                    0xAC00, 0xD7A3,

                                    0xF900, 0xFAFF,

                                    0xFF62, 0xFFDC,

                                    0,      0};
    for (UInt iVar = 0; ranges[iVar]; iVar += 2)
    {
        if (codeArg >= ranges[iVar] && codeArg <= ranges[iVar + 1])
            return true;
    }
    return false;
}

// FUNCTION: 0x00960E70 GFxTextureGlyph::GetImageInfo

// FUNCTION: 0x009617F0 std::ghash_set<std::ghash_node<GFxFontData::KerningPair,float,std::gfixed_size_hash<GFxFontData::KerningPair> >,std::ghash_node<GFxFontData::KerningPair,float,std::gfixed_size_hash<GFxFontData::KerningPair> >::node_hashf,std::ghash_node<GFxFontData::KerningPair,float,std::gfixed_size_hash<GFxFontData::KerningPair> >::node_althashf,std::ghashset_entry<std::ghash_node<GFxFontData::KerningPair,float,std::gfixed_size_hash<GFxFontData::KerningPair> >,std::ghash_node<GFxFontData::KerningPair,float,std::gfixed_size_hash<GFxFontData::KerningPair> >::node_hashf> >::find_index_core<GFxFontData::KerningPair>

// FUNCTION: 0x009619B0
void GFxTextureGlyphData::AddTextureGlyph(UInt glyphIndexArg, const GFxTextureGlyph &glyphArg)
{
    GASSERT(glyphIndexArg != (UInt)-1);

    if (TextureGlyphs.size() <= glyphIndexArg)
    {
        TextureGlyphs.resize(glyphIndexArg + 1);
        if (TextureGlyphs.size() <= glyphIndexArg)
            return;
    }

    GASSERT(glyphArg.HasImageResource());
    GASSERT(TextureGlyphs[glyphIndexArg].HasImageResource() == false);
    TextureGlyphs[glyphIndexArg] = glyphArg;
}

// FUNCTION: 0x00961B90 std::ghash_set<std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >,std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >::node_hashf,std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >::node_althashf,std::ghashset_entry<std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >,std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >::node_hashf> >::find_index_core<std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >::node_ref>

// FUNCTION: 0x00961D70 std::ghash_set<std::ghash_node<GFxFontData::KerningPair,float,std::gfixed_size_hash<GFxFontData::KerningPair> >,std::ghash_node<GFxFontData::KerningPair,float,std::gfixed_size_hash<GFxFontData::KerningPair> >::node_hashf,std::ghash_node<GFxFontData::KerningPair,float,std::gfixed_size_hash<GFxFontData::KerningPair> >::node_althashf,std::ghashset_entry<std::ghash_node<GFxFontData::KerningPair,float,std::gfixed_size_hash<GFxFontData::KerningPair> >,std::ghash_node<GFxFontData::KerningPair,float,std::gfixed_size_hash<GFxFontData::KerningPair> >::node_hashf> >::find_index_alt<GFxFontData::KerningPair>

// FUNCTION: 0x00961DC0 std::ghash_set<std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >,std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >::node_hashf,std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >::node_althashf,std::ghashset_entry<std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >,std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >::node_hashf> >::set_raw_capacity

// FUNCTION: 0x00962080 GFx_GetCompactedFontCharRanges<GFxFontDataCompactedSwf>

// FUNCTION: 0x00962250 GFx_GetCompactedFontCharRanges<GFxFontDataCompactedGfx>

// FUNCTION: 0x00962380 std::ghash_set<std::ghash_node<GFxFontData::KerningPair,float,std::gfixed_size_hash<GFxFontData::KerningPair> > >::add<std::ghash_node<GFxFontData::KerningPair,float,std::gfixed_size_hash<GFxFontData::KerningPair> >::node_ref>

// FUNCTION: 0x009624F0 std::ghash_set<GFxResourceId,GFxResourcePtr<GFxImageResource>>::add

// FUNCTION: 0x00962660
GFxFontData::GFxFontData() : GFxFont(), Name(NULL)
{
}

// FUNCTION: 0x00962710
GFxFontData::GFxFontData(const char *nameArg, UInt fontFlagsArg) : GFxFont(fontFlagsArg), Name(NULL)
{
    Name = (char *)GALLOC(gfc_strlen(nameArg) + 1);
    if (Name)
        gfc_strcpy(Name, gfc_strlen(nameArg) + 1, nameArg);

    SetHasLayout(1);
}

// FUNCTION: 0x009627C0
GFxFontData::~GFxFontData()
{
    Glyphs.resize(0);

    if (Name)
    {
        GFREE(Name);
        Name = NULL;
    }
}

// FUNCTION: 0x00962840
int GFxFontData::GetGlyphIndex(UInt16 codeArg)
{
    UInt16 glyphIndexVar;
    if (CodeTable.get(codeArg, &glyphIndexVar))
    {
        return glyphIndexVar;
    }
    return -1;
}

// FUNCTION: 0x00962880
GFxString GFxFontData::GetCharRanges() const
{
    UInt16 last = 0;
    GTL::garray<GFxCharRange> ranges;
    GTL::ghash_identity<UInt16, UInt16>::const_iterator it = CodeTable.begin();
    UInt first = 0;
    bool started = false;
    while (!it.is_end())
    {
        UInt16 c = it->first;
        if (!started)
        {
            first = c;
            started = true;
        }
        else if (last != c - 1)
        {
            ranges.push_back(GFxCharRange((UInt16)first, last));
            started = false;
            continue;
        }
        last = c;
        ++it;
    }
    if (started)
    {
        ranges.push_back(GFxCharRange((UInt16)first, last));
    }
    GAlg::QuickSort(ranges, GFxCharRangeLess());
    return GFx_FormatCharRanges(ranges);
}

static __forceinline SInt16 CompactCoordinate(Float coordinate, UInt nominalSize)
{
    return SInt16(coordinate * Float(nominalSize) * 0.0009765625);
}

// Builds compact outlines and metrics from a DefineFont2 or DefineFont3 tag.
// FUNCTION: 0x009629C0
void GFxFontDataCompactedSwf::Read(GFxLoadProcess *load, const GFxTagInfo &tag)
{
    GFxStream *in = load->GetStream();
    bool hasShapes = true;
    GFxTagType tagType = tag.TagType;
    if (tagType != GFxTag_DefineFont2 && tagType != GFxTag_DefineFont3)
        return;

    GFxLoadProcess *loadProcess = load;
    const GFxMovieDefBindStates *bindStates = loadProcess->GetBindStates();
    const GFxFontCompactorParams *params =
        static_cast<const GFxFontCompactorParams *>(bindStates->pFontCompactorParams.GetPtr());
    UInt nominalSize = params->NominalSize;
    bool mergeContours = params->MergeContours;
    GFxFontDataCompactedSwf *self = this;
    GFxFontCompactor::ContainerType *container = &self->Container;
    GFxFontCompactor compactor(container);
    const GFxTagInfo *tagInfo = &tag;
    if (tagInfo->TagType == GFxTag_DefineFont2)
        in->LogParse("reading DefineFont2: ");
    else
        in->LogParse("reading DefineFont3: ");
    UInt hasLayoutBit = in->ReadUInt(1);
    bool layout = hasLayoutBit != 0;
    SetHasLayout(layout);
    UInt shiftJisBit = in->ReadUInt(1);
    bool shiftJis = shiftJisBit != 0;
    in->ReadUInt(1);
    UInt ansiBit = in->ReadUInt(1);
    bool ansi = ansiBit != 0;
    if (shiftJis)
        SetCodePage(FF_CodePage_ShiftJis);
    else if (ansi)
        SetCodePage(FF_CodePage_Ansi);
    else
        SetCodePage(FF_CodePage_Unicode);
    UInt wideOffsetsBit = in->ReadUInt(1);
    bool wideOffsets = wideOffsetsBit != 0;
    UInt wideCodesBit = in->ReadUInt(1);
    SetWideCodes(wideCodesBit != 0);
    UInt italicBit = in->ReadUInt(1);
    SetItalic(italicBit != 0);
    UInt boldBit = in->ReadUInt(1);
    SetBold(boldBit != 0);
    UByte language = in->ReadU8();
    char *name = in->ReadStringWithLength();
    UInt16 glyphCount = in->ReadU16();
    GlyphCount = glyphCount;
    const char *displayName;
    if (in->IsVerboseParse())
    {
        displayName = name ? name : "(none)";
        in->LogParse("  Name = %s, %d glyphs\n", displayName, GlyphCount);
        const char *page = "Unicode";
        if (GetCodePage() == FF_CodePage_ShiftJis)
            page = "ShiftJIS";
        else if (GetCodePage() == FF_CodePage_Ansi)
            page = "ANSI";
        in->LogParse("  HasLayout = %d, CodePage = %s, Italic = %d, Bold = %d\n", layout, page, IsItalic(), IsBold());
        in->LogParse("  LangCode = %d\n", language);
    }

    int base = in->Tell();
    GTL::garray<UInt> offsets;
    int numOffsets = GlyphCount;
    if (GlyphCount > 0)
    {
        UInt first = wideOffsets ? in->ReadU32() : in->ReadU16();
        if (!first)
        {
            hasShapes = false;
            numOffsets = 0;
        }
        else
        {
            offsets.push_back(first);
        }
    }
    UInt codeOffset;
    if (wideOffsets)
    {
        for (int i = 1; i < numOffsets; ++i)
            offsets.push_back(in->ReadU32());
        codeOffset = in->ReadU32();
    }
    else
    {
        for (int i = 1; i < numOffsets; ++i)
            offsets.push_back(in->ReadU16());
        codeOffset = in->ReadU16();
    }

    compactor.StartFont(name, GetFontFlags(), nominalSize, 0, 0, 0);
    GMemory::Free(name);
    if (hasShapes)
    {
        GFxTagType shapeTag = tag.TagType == GFxTag_DefineFont2 ? GFxTag_DefineShape2 : tag.TagType;
        for (UInt i = 0; i < GlyphCount; ++i)
        {
            in->SetPosition(base + offsets[i]);
            UInt bytes;
            if (i + 1 < GlyphCount)
                bytes = offsets[i + 1] - offsets[i];
            else
                bytes = codeOffset - offsets[i];
            compactor.StartGlyph();
            GFxPathAllocator allocator(0x1fe2);
            GFxConstShapeNoStyles shape;
            shape.Read(load, shapeTag, bytes, false, &allocator);
            GFxSwfPathData::PathsIterator paths = shape.GetNativePathsIterator();
            while (!paths.IsFinished())
            {
                if (paths.IsNewShape())
                {
                    paths.Skip();
                    continue;
                }
                GFxSwfPathData::EdgesIterator edges = paths.GetEdgesIterator();
                GPointF move;
                edges.GetMoveXY(&move.x, &move.y);
                compactor.MoveTo(CompactCoordinate(move.x, nominalSize), CompactCoordinate(move.y, nominalSize));
                while (!edges.IsFinished())
                {
                    GFxSwfPathData::EdgesIterator::Edge edge;
                    edges.GetEdge(&edge);
                    if (edge.Curve)
                    {
                        compactor.QuadTo(
                            CompactCoordinate(edge.Cx, nominalSize), CompactCoordinate(edge.Cy, nominalSize),
                            CompactCoordinate(edge.Ax, nominalSize), CompactCoordinate(edge.Ay, nominalSize));
                    }
                    else
                    {
                        compactor.LineTo(CompactCoordinate(edge.Ax, nominalSize),
                                         CompactCoordinate(edge.Ay, nominalSize));
                    }
                }
            }
            compactor.EndGlyph(mergeContours);
        }
        if (int(base + codeOffset) != in->Tell())
            return;
    }
    else
    {
        int pos = base + codeOffset;
        if (pos >= in->GetTagEndPosition())
            return;
        in->SetPosition(pos);
        SetGlyphShapesStripped();
    }

    in->LogParse("reading code table at offset %d\n", in->Tell());
    if (AreWideCodes())
    {
        for (UInt i = 0, count = GlyphCount; i < count; ++i)
            compactor.AssignGlyphCode(i, in->ReadU16());
    }
    else
    {
        for (UInt i = 0, count = GlyphCount; i < count; ++i)
            compactor.AssignGlyphCode(i, in->ReadU8());
    }
    if (layout)
    {
        Float scale = tag.TagType == GFxTag_DefineFont3 ? 0.05f : 1.0f;
        Ascent = in->ReadS16() * scale;
        Descent = in->ReadS16() * scale;
        Leading = in->ReadS16() * scale;
        compactor.SetFontMetrics(SInt(Ascent) * SInt(nominalSize) / 1024, SInt(Descent) * SInt(nominalSize) / 1024,
                                 SInt(Leading) * SInt(nominalSize) / 1024);
        if (in->IsVerboseParse())
            in->LogParse("  Ascent = %d, Descent = %d, Leading = %d\n", (int)Ascent, (int)Descent, (int)Leading);
        for (UInt i = 0, n = GlyphCount; i < n; ++i)
        {
            int advance = int(in->ReadU16() * scale) * int(nominalSize) / 1024;
            compactor.SetAdvance(i, SInt16(advance));
        }
        GRectF bounds;
        for (UInt i = 0, n = GlyphCount; i < n; ++i)
            in->ReadRect(&bounds);
        const int pairs = in->ReadU16();
        if (in->IsVerboseParse())
            in->LogParse("  KerningCount = %d\n", pairs);
        for (int i = 0; i < pairs; ++i)
        {
            UInt16 left, right;
            if (AreWideCodes())
            {
                left = in->ReadU16();
                right = in->ReadU16();
            }
            else
            {
                left = in->ReadU8();
                right = in->ReadU8();
            }
            Float adjustment = in->ReadS16() * scale;
            if (in->IsVerboseParse())
                in->LogParse("     Pair: %d - %d,\tadj = %d\n", left, right, int(adjustment));
            compactor.AddKerningPair(left, right, int(adjustment) * int(nominalSize) / 1024);
        }
    }
    compactor.EndFont();
    CompactedFont.AcquireFont(0);
}

// FUNCTION: 0x009635C0
GFxString GFxFontDataCompactedSwf::GetCharRanges() const
{
    return GFx_GetCompactedFontCharRanges(this);
}

// FUNCTION: 0x009635E0
GFxString GFxFontDataCompactedGfx::GetCharRanges() const
{
    return GFx_GetCompactedFontCharRanges(this);
}

// FUNCTION: 0x00963600 std::ghash_set<std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >,std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >::node_hashf,std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >::node_althashf,std::ghashset_entry<std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >,std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >::node_hashf> >::add<std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >::node_ref>

// FUNCTION: 0x009637A0
void GFxFontData::ReadCodeTable(GFxStream *inArg)
{
    inArg->LogParse("reading code table at offset %d\n", inArg->Tell());

    GASSERT(CodeTable.is_empty());

    if (AreWideCodes())
    {
        for (UPInt iVar = 0, nVar = Glyphs.size(); iVar < nVar; iVar++)
            CodeTable.add(inArg->ReadU16(), (UInt16)iVar);
    }
    else
    {
        for (UPInt iVar = 0, nVar = Glyphs.size(); iVar < nVar; iVar++)
            CodeTable.add(inArg->ReadU8(), (UInt16)iVar);
    }
}

GFxString EmitCharRangeQuickSort(GTL::garray<GFxCharRange> &ranges)
{
    GAlg::QuickSort(ranges, GFxCharRangeLess());
    return GFx_FormatCharRanges(ranges);
}

// FUNCTION: 0x009638E0
Float GFxFontData::GetKerningAdjustment(UInt lastCodeArg, UInt codeArg) const
{
    Float adjustmentVar;
    KerningPair kVar;
    kVar.Char0 = (UInt16)lastCodeArg;
    kVar.Char1 = (UInt16)codeArg;
    if (KerningPairs.get(kVar, &adjustmentVar))
    {
        return adjustmentVar;
    }
    return 0;
}

// FUNCTION: 0x00963930
void GFxFontResource::AddDisposeHandler(DisposeHandler *handlerArg)
{
    if (pHandler)
    {
        if (!HandlerArrayFlag)
        {
            DisposeHandler *oldHandlerVar = pHandler;
            if ((pHandlerArray = new GTL::garray<DisposeHandler *>) != 0)
            {
                pHandlerArray->push_back(oldHandlerVar);
                HandlerArrayFlag = 1;
            }
            else
                return;
        }
        pHandlerArray->push_back(handlerArg);
        return;
    }

    pHandler = handlerArg;
}

// Builds a GFxShapeNoStyles from a compacted SWF font glyph's contour/edge
// data.
// FUNCTION: 0x009639B0
static GFxShapeBase *FUN_009639B0(const GFxFontDataCompactedSwf *self, UInt glyphIndex)
{
    if (glyphIndex >= self->CompactedFont.GetNumGlyphs())
        return 0;
    GFxCompactedFont<GPodBVector<UByte, 12> >::GlyphReader dec(&self->Container);
    self->CompactedFont.AcquirePath(glyphIndex, &dec);
    SInt nominal = (SInt)self->CompactedFont.GetNominalSize();
    GFxShapeNoStyles *shape = new GFxShapeNoStyles(0xF2);
    GFxPathPacker path;
    bool hasPath = false;
    while (dec.contours != 0)
    {
        path.Reset();
        path.SetFill0(1);
        path.SetFill1(0);
        path.SetMoveTo((dec.x << 10) / nominal, (dec.y << 10) / nominal, 0);
        while (dec.edges != 0)
        {
            SInt e[5];
            dec.ReadEdge(e);
            if (e[0] == 2)
                path.LineToAbs((e[1] << 10) / nominal, (e[2] << 10) / nominal);
            else
                path.CurveToAbs((e[1] << 10) / nominal, (e[2] << 10) / nominal, (e[3] << 10) / nominal,
                                (e[4] << 10) / nominal);
        }
        if (!path.IsEmpty())
        {
            path.ClosePath();
            shape->AddPath(&path);
            hasPath = true;
        }
        --dec.contours;
        dec.NextContour();
    }
    if (!hasPath)
    {
        delete shape;
        shape = 0;
    }
    return shape;
}

// Builds a GFxShapeNoStyles from a compacted GFX font glyph's contour/edge
// data.
// FUNCTION: 0x00963B50
static GFxShapeBase *FUN_00963B50(const GFxFontDataCompactedGfx *self, UInt glyphIndex)
{
    if (glyphIndex >= self->CompactedFont.GetNumGlyphs())
        return 0;
    GFxCompactedFont<GPodVector<UByte> >::GlyphReader dec(&self->Container);
    self->CompactedFont.AcquirePath(glyphIndex, &dec);
    SInt nominal = (SInt)self->CompactedFont.GetNominalSize();
    GFxShapeNoStyles *shape = new GFxShapeNoStyles(0xF2);
    GFxPathPacker path;
    bool hasPath = false;
    while (dec.contours != 0)
    {
        path.Reset();
        path.SetFill0(1);
        path.SetFill1(0);
        path.SetMoveTo((dec.x << 10) / nominal, (dec.y << 10) / nominal, 0);
        while (dec.edges != 0)
        {
            SInt e[5];
            dec.ReadEdge(e);
            if (e[0] == 2)
                path.LineToAbs((e[1] << 10) / nominal, (e[2] << 10) / nominal);
            else
                path.CurveToAbs((e[1] << 10) / nominal, (e[2] << 10) / nominal, (e[3] << 10) / nominal,
                                (e[4] << 10) / nominal);
        }
        if (!path.IsEmpty())
        {
            path.ClosePath();
            shape->AddPath(&path);
            hasPath = true;
        }
        --dec.contours;
        dec.NextContour();
    }
    if (!hasPath)
    {
        delete shape;
        shape = 0;
    }
    return shape;
}

// FUNCTION: 0x00963CF0 std::ghash_set<std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >,std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >::node_hashf,std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >::node_althashf,std::ghashset_entry<std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >,std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >::node_hashf> >::set<std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >::node_ref>

// Reads glyph shapes, code points and optional layout data from a font tag.
// FUNCTION: 0x00963DA0
void GFxFontData::Read(GFxLoadProcess *load, const GFxTagInfo &tag)
{
    GFxStream *in = load->GetStream();
    bool hasShapes = load->IsLoadingFontShapes();

    if (tag.TagType == GFxTag_DefineFont)
    {
        in->LogParse("reading DefineFont\n");

        int offsetTableStart = in->Tell();

        GTL::garray<int> offsets;
        offsets.push_back(in->ReadU16());
        in->LogParse("offset[0] = %d\n", offsets[0]);
        int count = offsets[0] >> 1;
        for (int i = 1; i < count; i++)
        {
            UInt16 offset = in->ReadU16();
            if (offset == 0)
            {
                hasShapes = false;
                break;
            }
            offsets.push_back(offset);
            in->LogParse("offset[%d] = %d\n", i, offsets[i]);
        }

        Glyphs.resize(count);

        if (hasShapes)
        {
            for (int i = 0; i < count; i++)
            {
                int position = offsetTableStart + offsets[i];
                in->SetPosition(position);

                SPInt shapeLength;
                if (i + 1 < count)
                    shapeLength = offsets[i + 1] - offsets[i];
                else
                    shapeLength = tag.TagDataOffset + tag.TagLength - position;

                GPtr<GFxConstShapeNoStyles> shape = *new GFxConstShapeNoStyles;
                shape->Read(load, GFxTag_DefineShape, (UInt)shapeLength, false);

                Glyphs[i] = shape;
            }
        }
        else
            SetGlyphShapesStripped();
    }
    else if ((tag.TagType == GFxTag_DefineFont2) || (tag.TagType == GFxTag_DefineFont3))
    {
        if (tag.TagType == GFxTag_DefineFont2)
            in->LogParse("reading DefineFont2: ");
        else
            in->LogParse("reading DefineFont3: ");

        bool hasLayout = (in->ReadUInt(1) != 0);
        SetHasLayout(hasLayout);

        bool shiftJis = (in->ReadUInt(1) != 0);
        in->ReadUInt(1); // Pixel-alignment flag is unused here.
        bool ansi = (in->ReadUInt(1) != 0);

        if (shiftJis)
            SetCodePage(FF_CodePage_ShiftJis);
        else if (ansi)
            SetCodePage(FF_CodePage_Ansi);
        else
            SetCodePage(FF_CodePage_Unicode);

        bool wideOffsets = (in->ReadUInt(1) != 0);
        SetWideCodes(in->ReadUInt(1) != 0);
        SetItalic(in->ReadUInt(1) != 0);
        SetBold(in->ReadUInt(1) != 0);
        UByte language = in->ReadU8();

        Name = in->ReadStringWithLength();

        int glyphCount = in->ReadU16();

        if (in->IsVerboseParse())
        {
            in->LogParse("  Name = %s, %d glyphs\n", Name ? Name : "(none)", glyphCount);

            const char *codePage = "Unicode";
            if (GetCodePage() == FF_CodePage_ShiftJis)
                codePage = "ShiftJIS";
            else if (GetCodePage() == FF_CodePage_Ansi)
                codePage = "ANSI";

            in->LogParse("  HasLayout = %d, CodePage = %s, Italic = %d, Bold = %d\n", (int)hasLayout, codePage,
                         IsItalic(), IsBold());
            in->LogParse("  LangCode = %d\n", language);
        }

        int offsetTableStart = in->Tell();

        GTL::garray<int> offsets;
        int codeTableOffset;

        int offsetCount = glyphCount;
        if (glyphCount > 0)
        {
            UInt firstOffset = (wideOffsets) ? (UInt)in->ReadU32() : (UInt)in->ReadU16();
            if (firstOffset == 0)
            {
                hasShapes = false;
                offsetCount = 0;
            }
            else
                offsets.push_back(firstOffset);
        }
        if (wideOffsets)
        {
            for (int i = 1; i < offsetCount; i++)
            {
                offsets.push_back(in->ReadU32());
            }
            codeTableOffset = in->ReadU32();
        }
        else
        {
            for (int i = 1; i < offsetCount; i++)
            {
                offsets.push_back(in->ReadU16());
            }
            codeTableOffset = in->ReadU16();
        }

        Glyphs.resize(glyphCount);

        if (hasShapes)
        {
            GFxTagType shapeTag = (tag.TagType == GFxTag_DefineFont2) ? GFxTag_DefineShape2 : tag.TagType;

            if (hasLayout)
            {
                AdvanceTable.resize(glyphCount);
            }

            for (int i = 0; i < glyphCount; i++)
            {
                int position = offsetTableStart + offsets[i];

                in->SetPosition(position);

                SPInt shapeLength;
                if (i + 1 < glyphCount)
                    shapeLength = offsets[i + 1] - offsets[i];
                else
                    shapeLength = codeTableOffset - offsets[i];

                GPtr<GFxConstShapeNoStyles> shape = *new GFxConstShapeNoStyles;
                shape->Read(load, shapeTag, (UInt)shapeLength, false);

                Glyphs[i] = shape;

                if (hasLayout)
                {
                    GRectF bounds;
                    shape->ComputeBound(&bounds);
                    AdvanceEntry &entry = AdvanceTable[i];
                    if (bounds.IsNormal())
                    {
                        Float left = bounds.Left;
                        Float top = bounds.Top;
                        Float width = bounds.Width();
                        Float height = bounds.Height();

                        entry.Left = (SInt16)(left * 20.f);
                        entry.Top = (SInt16)(top * 20.f);
                        entry.Width = (UInt16)(width * 20.f);
                        entry.Height = (UInt16)(height * 20.f);
                    }
                    else
                    {
                        entry.Left = entry.Top = 0;
                        entry.Width = entry.Height = 0;
                    }
                }
            }

            int streamPosition = in->Tell();
            if (codeTableOffset + offsetTableStart != streamPosition)
            {
                return;
            }
        }
        else
        {
            int position = offsetTableStart + codeTableOffset;
            if (position >= in->GetTagEndPosition())
            {
                return;
            }

            in->SetPosition(position);
            SetGlyphShapesStripped();
        }

        ReadCodeTable(in);

        if (hasLayout)
        {
            Float scale = (tag.TagType == GFxTag_DefineFont3) ? 1.0f / 20.0f : 1.0f;

            Ascent = (Float)in->ReadS16() * scale;
            Descent = (Float)in->ReadS16() * scale;
            Leading = (Float)in->ReadS16() * scale;

            if (in->IsVerboseParse())
            {
                in->LogParse("  Ascent = %d, Descent = %d, Leading = %d\n", (int)Ascent, (int)Descent, (int)Leading);
            }

            if (AdvanceTable.size() != Glyphs.size())
                AdvanceTable.resize(Glyphs.size());
            for (UPInt i = 0, n = AdvanceTable.size(); i < n; i++)
            {
                AdvanceEntry &entry = AdvanceTable[i];
                entry.Advance = (Float)in->ReadU16() * scale;
            }

            GRectF ignoredBounds;
            for (UPInt i = 0, n = Glyphs.size(); i < n; i++)
            {
                in->ReadRect(&ignoredBounds);
            }

            int pairCount = in->ReadU16();
            if (in->IsVerboseParse())
            {
                in->LogParse("  KerningCount = %d\n", (int)pairCount);
            }
            for (int i = 0; i < pairCount; i++)
            {
                UInt16 firstChar, secondChar;
                if (AreWideCodes())
                {
                    firstChar = in->ReadU16();
                    secondChar = in->ReadU16();
                }
                else
                {
                    firstChar = in->ReadU8();
                    secondChar = in->ReadU8();
                }
                Float adjustment = (Float)in->ReadS16() * scale;

                KerningPair pair;
                pair.Char0 = firstChar;
                pair.Char1 = secondChar;

                if (in->IsVerboseParse())
                    in->LogParse("     Pair: %d - %d,\tadj = %d\n", (int)firstChar, (int)secondChar, (int)adjustment);

                KerningPairs.add(pair, adjustment);
            }
        }
    }
}

// FUNCTION: 0x009649E0
void GFxFontData::ReadFontInfo(GFxStream *inArg, GFxTagType tagTypeArg)
{
    if (Name)
    {
        GFREE(Name);
        Name = NULL;
    }

    Name = inArg->ReadStringWithLength();

    UByte flagsVar = inArg->ReadU8();

    UByte langCodeVar = 0;
    if (tagTypeArg == GFxTag_DefineFontInfo2)
    {
        langCodeVar = inArg->ReadU8();
        langCodeVar = langCodeVar;
    }

    bool ixelAlignedCharsVar = ((flagsVar & 0x20) != 0);
    bool shiftJisFlagVar = ((flagsVar & 0x10) != 0);
    bool ansiFlagVar = ((flagsVar & 0x08) != 0);

    if (shiftJisFlagVar)
        SetCodePage(FF_CodePage_ShiftJis);
    else if (ansiFlagVar)
        SetCodePage(FF_CodePage_Ansi);
    else
        SetCodePage(FF_CodePage_Unicode);
    GUNUSED(ixelAlignedCharsVar);

    SetItalic((flagsVar & 0x04) != 0);
    SetBold((flagsVar & 0x02) != 0);
    SetWideCodes((flagsVar & 0x01) != 0);

    if (inArg->IsVerboseParse())
    {
        if (tagTypeArg == GFxTag_DefineFontInfo)
            inArg->LogParse("reading DefineFontInfo\n");
        else
            inArg->LogParse("reading DefineFontInfo2\n");
        inArg->LogParse("  Name = %s\n", Name ? Name : "(none)");

        char *codePageVar = "Unicode";
        if (GetCodePage() == FF_CodePage_ShiftJis)
            codePageVar = "ShiftJIS";
        else if (GetCodePage() == FF_CodePage_Ansi)
            codePageVar = "ANSI";

        inArg->LogParse("  CodePage = %s, Italic = %d, Bold = %d\n", codePageVar, IsItalic(), IsBold());
        if (tagTypeArg == GFxTag_DefineFontInfo2)
            inArg->LogParse("  LangCode = %d\n", langCodeVar);
    }

    ReadCodeTable(inArg);
}

// FUNCTION: 0x00964B90
GFxShapeBase *GFxFontDataCompactedSwf::GetGlyphShape(UInt glyphIndex, UInt glyphSize)
{
    GUNUSED(glyphSize);
    return FUN_009639B0(this, glyphIndex);
}

// FUNCTION: 0x00964BA0
GFxShapeBase *GFxFontDataCompactedGfx::GetGlyphShape(UInt glyphIndex, UInt glyphSize)
{
    GUNUSED(glyphSize);
    return FUN_00963B50(this, glyphIndex);
}

// FUNCTION: 0x00964BB0
void GFxFontResource::RemoveDisposeHandler(DisposeHandler *handlerArg)
{
    if (HandlerArrayFlag)
    {
        for (UInt iVar = 0; iVar < pHandlerArray->size(); iVar++)
        {
            if ((*pHandlerArray)[iVar] == handlerArg)
            {

                pHandlerArray->remove(iVar);
                if (pHandlerArray->size() == 1)
                {
                    DisposeHandler *oldHandlerVar = (*pHandlerArray)[0];
                    delete pHandlerArray;
                    pHandler = oldHandlerVar;
                    HandlerArrayFlag = 0;
                    return;
                }
            }
        }
    }
    else if (pHandler == handlerArg)
    {
        pHandler = 0;
    }
}

// FUNCTION: 0x00964CA0 GFxTextureGlyphData::AddTexture

// FUNCTION: 0x00964D00 GFxTextureGlyphData::AddTexture

// FUNCTION: 0x009618A0 std::ghash_set<std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> >,std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> >::node_hashf,std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> >::node_althashf,std::ghashset_entry<std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> >,std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> >::node_hashf> >::add<std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> > >

// FUNCTION: 0x00961C40 std::ghash_set<std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> >,std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> >::node_hashf,std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> >::node_althashf,std::ghashset_entry<std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> >,std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> >::node_hashf> >::add<std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> >::node_ref>

// FUNCTION: 0x00961F30 std::ghash_set<std::ghash_node<GFxFontData::KerningPair,float,std::gfixed_size_hash<GFxFontData::KerningPair> >,std::ghash_node<GFxFontData::KerningPair,float,std::gfixed_size_hash<GFxFontData::KerningPair> >::node_hashf,std::ghash_node<GFxFontData::KerningPair,float,std::gfixed_size_hash<GFxFontData::KerningPair> >::node_althashf,std::ghashset_entry<std::ghash_node<GFxFontData::KerningPair,float,std::gfixed_size_hash<GFxFontData::KerningPair> >,std::ghash_node<GFxFontData::KerningPair,float,std::gfixed_size_hash<GFxFontData::KerningPair> >::node_hashf> >::add<std::ghash_node<GFxFontData::KerningPair,float,std::gfixed_size_hash<GFxFontData::KerningPair> > >

// FUNCTION: 0x00960CE0 std::ghash_set::set_raw_capacity

// FUNCTION: 0x009616A0 std::ghash_set::set_raw_capacity
