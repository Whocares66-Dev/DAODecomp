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

GImageInfoBase *GFxTextureGlyph::GetImageInfo(const GFxResourceBinding *bindingArg) const
{
    GFxImageResource *imageResVar = (*bindingArg)[pImage];
    return imageResVar ? imageResVar->GetImageInfo() : 0;
}

const GFxTextureGlyph &GFxTextureGlyphData::GetTextureGlyph(UInt glyphIndexArg) const
{
    if (glyphIndexArg >= TextureGlyphs.size())
    {
        static const GFxTextureGlyph dummyTextureGlyph;
        return dummyTextureGlyph;
    }
    return TextureGlyphs[glyphIndexArg];
}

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

// FUNCTION: 0x0095DD70
Float GFxTextureGlyphData::GetTextureGlyphScale() const
{
    return GFxFontPackParams::GlyphBoundBox / PackTextureConfig.NominalSize;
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

GFxFontData::GFxFontData() : GFxFont(), Name(NULL)
{
}

GFxFontData::GFxFontData(const char *nameArg, UInt fontFlagsArg) : GFxFont(fontFlagsArg), Name(NULL)
{
    Name = (char *)GALLOC(gfc_strlen(nameArg) + 1);
    if (Name)
        gfc_strcpy(Name, gfc_strlen(nameArg) + 1, nameArg);

    SetHasLayout(1);
}

GFxFontData::~GFxFontData()
{
    Glyphs.resize(0);

    if (Name)
    {
        GFREE(Name);
        Name = NULL;
    }
}

// The function below uses the older SDK shape layout (GFxShapeCharacterDef /
// GFxConstShapeNoStyles); the exe uses GFxShapeBase and its derived classes.
// Kept for reference, not compiled.
#if 0
void GFxFontData::Read(GFxLoadProcess* pArg, const GFxTagInfo& tagInfoArg)
{
    GASSERT(tagInfoArg.TagType == GFxTag_DefineFont ||
    tagInfoArg.TagType == GFxTag_DefineFont2 ||
    tagInfoArg.TagType == GFxTag_DefineFont3);

    GFxStream * inVar = pArg->GetStream();
    bool isLoadingFontShapesVar = pArg->IsLoadingFontShapes();

    if (tagInfoArg.TagType == GFxTag_DefineFont)
    {
        inVar->LogParse("reading DefineFont\n");

        int tableBaseVar = inVar->Tell();

        GTL::garray<int> offsetsVar;
        offsetsVar.push_back(inVar->ReadU16());
        inVar->LogParse("offset[0] = %d\n", offsetsVar[0]);
        int countVar = offsetsVar[0] >> 1;
        for (int iVar = 1; iVar < countVar; iVar++)
        {
            UInt16 offVar = inVar->ReadU16();
            if (offVar == 0)
            {

                isLoadingFontShapesVar = false;
                break;
            }
            offsetsVar.push_back(offVar);
            inVar->LogParse("offset[%d] = %d\n", iVar, offsetsVar[iVar]);
        }

        Glyphs.resize(countVar);

        if (isLoadingFontShapesVar)
        {

            for (int iVar = 0; iVar < countVar; iVar++)
            {

                int newPosVar = tableBaseVar + offsetsVar[iVar];
                inVar->SetPosition(newPosVar);

                SPInt shapeDataLenVar;
                if (iVar + 1 < countVar)
                shapeDataLenVar = offsetsVar[iVar + 1] - offsetsVar[iVar];
                else
                shapeDataLenVar = tagInfoArg.TagDataOffset + tagInfoArg.TagLength - newPosVar;

                GPtr<GFxConstShapeNoStyles> sVar = *new GFxConstShapeNoStyles;
                sVar->Read(pArg, GFxTag_DefineShape, (UInt)shapeDataLenVar, false);

                Glyphs[iVar] = sVar;
            }
        }
        else
        SetGlyphShapesStripped();
    }
    else if ((tagInfoArg.TagType == GFxTag_DefineFont2) || (tagInfoArg.TagType == GFxTag_DefineFont3))
    {
        if (tagInfoArg.TagType == GFxTag_DefineFont2)
        inVar->LogParse("reading DefineFont2: ");
        else
        inVar->LogParse("reading DefineFont3: ");

        bool hasLayoutVar = (inVar->ReadUInt(1) != 0);
        SetHasLayout(hasLayoutVar);

        bool shiftJisFlagVar = (inVar->ReadUInt(1) != 0);
        bool ixelAlignedCharsVar = (inVar->ReadUInt(1) != 0);
        bool ansiFlagVar = (inVar->ReadUInt(1) != 0);

        if (shiftJisFlagVar) SetCodePage(FF_CodePage_ShiftJis);
        else if (ansiFlagVar) SetCodePage(FF_CodePage_Ansi);
        else SetCodePage(FF_CodePage_Unicode);

        GUNUSED(ixelAlignedCharsVar);

        bool wideOffsetsVar = (inVar->ReadUInt(1) != 0);
        SetWideCodes(inVar->ReadUInt(1) != 0);
        SetItalic(inVar->ReadUInt(1) != 0);
        SetBold(inVar->ReadUInt(1) != 0);
        UByte langCodeVar = inVar->ReadU8();

        langCodeVar = langCodeVar;

        Name = inVar->ReadStringWithLength();

        int glyphCountVar = inVar->ReadU16();

        if (inVar->IsVerboseParse())
        {
            inVar->LogParse("  Name = %s, %d glyphs\n", Name ? Name : "(none)", glyphCountVar);

            char* codePageVar = "Unicode";
            if (GetCodePage() == FF_CodePage_ShiftJis)
            codePageVar = "ShiftJIS";
            else if (GetCodePage() == FF_CodePage_Ansi)
            codePageVar = "ANSI";

            inVar->LogParse("  HasLayout = %d, CodePage = %s, Italic = %d, Bold = %d\n",
            (int)hasLayoutVar, codePageVar, IsItalic(), IsBold());
            inVar->LogParse("  LangCode = %d\n", langCodeVar);
        }

        int tableBaseVar = inVar->Tell();

        GTL::garray<int> offsetsVar;
        int fontCodeOffsetVar;

        int offsetsCountVar = glyphCountVar;
        if (glyphCountVar > 0)
        {

            UInt off0Var = (wideOffsetsVar) ? (UInt)inVar->ReadU32() : (UInt)inVar->ReadU16();
            if (off0Var == 0)
            {

                isLoadingFontShapesVar = false;
                offsetsCountVar = 0;
            }
            else
            offsetsVar.push_back(off0Var);
        }
        if (wideOffsetsVar)
        {

            for (int iVar = 1; iVar < offsetsCountVar; iVar++)
            {
                offsetsVar.push_back(inVar->ReadU32());
            }
            fontCodeOffsetVar = inVar->ReadU32();
        }
        else
        {

            for (int iVar = 1; iVar < offsetsCountVar; iVar++)
            {
                offsetsVar.push_back(inVar->ReadU16());
            }
            fontCodeOffsetVar = inVar->ReadU16();
        }

        Glyphs.resize(glyphCountVar);

        if (isLoadingFontShapesVar)
        {
            GFxTagType fontGlyphShapeTagVar = (tagInfoArg.TagType == GFxTag_DefineFont2) ?
            GFxTag_DefineShape2 : tagInfoArg.TagType;

            if (hasLayoutVar)
            {
                AdvanceTable.resize(glyphCountVar);
            }

            for (int iVar = 0; iVar < glyphCountVar; iVar++)
            {

                int newPosVar = tableBaseVar + offsetsVar[iVar];

                GASSERT(newPosVar >= inVar->Tell());
                inVar->SetPosition(newPosVar);

                SPInt shapeDataLenVar;
                if (iVar + 1 < glyphCountVar)
                shapeDataLenVar = offsetsVar[iVar + 1] - offsetsVar[iVar];
                else
                shapeDataLenVar = fontCodeOffsetVar - offsetsVar[iVar];
                GASSERT(shapeDataLenVar >= 0);

                GPtr<GFxConstShapeNoStyles> sVar = *new GFxConstShapeNoStyles;
                sVar->Read(pArg, fontGlyphShapeTagVar, (UInt)shapeDataLenVar, false);

                Glyphs[iVar] = sVar;

                if (hasLayoutVar)
                {
                    GRectF boundsVar;
                    sVar->ComputeBound(&boundsVar);
                    AdvanceEntry& geVar = AdvanceTable[iVar];
                    if (boundsVar.IsNormal())
                    {
                        Float leftVar = boundsVar.Left;
                        Float topVar = boundsVar.Top;
                        Float wVar = boundsVar.Width();
                        Float hVar = boundsVar.Height();

                        geVar.Left = (SInt16)(leftVar * 20.f);
                        geVar.Top = (SInt16)(topVar * 20.f);
                        geVar.Width = (UInt16)(wVar * 20.f);
                        geVar.Height = (UInt16)(hVar * 20.f);
                    }
                    else
                    {
                        geVar.Left = geVar.Top = 0;
                        geVar.Width = geVar.Height = 0;
                    }
                }
            }

            int currentPositionVar = inVar->Tell();
            if (fontCodeOffsetVar + tableBaseVar != currentPositionVar)
            {

                return;
            }
        }
        else
        {

            int newPosVar = tableBaseVar + fontCodeOffsetVar;
            if (newPosVar >= inVar->GetTagEndPosition())
            {

                return;
            }

            inVar->SetPosition(newPosVar);
            SetGlyphShapesStripped();
        }

        ReadCodeTable(inVar);

        if (hasLayoutVar)
        {

            Float sfactorVar = (tagInfoArg.TagType == GFxTag_DefineFont3) ? 1.0f / 20.0f : 1.0f;

            Ascent = (Float) inVar->ReadS16() * sfactorVar;
            Descent = (Float) inVar->ReadS16() * sfactorVar;
            Leading = (Float) inVar->ReadS16() * sfactorVar;

            if (inVar->IsVerboseParse())
            {
                inVar->LogParse("  Ascent = %d, Descent = %d, Leading = %d\n",
                (int)Ascent, (int)Descent, (int)Leading);
            }

            if (AdvanceTable.size() != Glyphs.size())
            AdvanceTable.resize(Glyphs.size());
            for (UPInt iVar = 0, nVar = AdvanceTable.size(); iVar < nVar; iVar++)
            {
                AdvanceEntry& geVar = AdvanceTable[iVar];
                geVar.Advance = (Float) inVar->ReadU16() * sfactorVar;
            }

            GRectF dummyRectVar;
            {for (UPInt iVar = 0, nVar = Glyphs.size(); iVar < nVar; iVar++)
                {

                    inVar->ReadRect(&dummyRectVar);
                }}

            int kerningCountVar = inVar->ReadU16();
            if (inVar->IsVerboseParse())
            {
                inVar->LogParse("  KerningCount = %d\n", (int)kerningCountVar);
            }
            {for (int iVar = 0; iVar < kerningCountVar; iVar++)
                {
                    UInt16 char0Var, char1Var;
                    if (AreWideCodes())
                    {
                        char0Var = inVar->ReadU16();
                        char1Var = inVar->ReadU16();
                    }
                    else
                    {
                        char0Var = inVar->ReadU8();
                        char1Var = inVar->ReadU8();
                    }
                    Float adjustmentVar = (Float) inVar->ReadS16() * sfactorVar;

                    KerningPair kVar;
                    kVar.Char0 = char0Var;
                    kVar.Char1 = char1Var;

                    if (inVar->IsVerboseParse())
                    inVar->LogParse("     Pair: %d - %d,\tadj = %d\n", (int)char0Var, (int)char1Var, (int)adjustmentVar);

                    KerningPairs.add(kVar, adjustmentVar);
                }}
        }
    }
}
#endif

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

void GFxFontData::ReadCodeTable(GFxStream *inArg)
{
    inArg->LogParse("reading code table at offset %d\n", inArg->Tell());

    GASSERT(CodeTable.is_empty());

    if (AreWideCodes())
    {

        for (UPInt iVar = 0, nVar = Glyphs.size(); iVar < nVar; iVar++)
            CodeTable.add(inArg->ReadU16(), (UInt)iVar);
    }
    else
    {

        for (UPInt iVar = 0, nVar = Glyphs.size(); iVar < nVar; iVar++)
            CodeTable.add(inArg->ReadU8(), (UInt)iVar);
    }
}

int GFxFontData::GetGlyphIndex(UInt16 codeArg)
{
    UInt16 glyphIndexVar;
    if (CodeTable.get(codeArg, &glyphIndexVar))
    {
        return glyphIndexVar;
    }
    return -1;
}

GFxShapeCharacterDef *GFxFontData::GetGlyphShape(UInt indexArg, UInt)
{
    if (indexArg < Glyphs.size())
    {
        return Glyphs[indexArg].GetPtr();
    }
    else
    {
        return NULL;
    }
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

// The function below uses the older SDK shape layout (GFxShapeCharacterDef /
// GFxConstShapeNoStyles); the exe uses GFxShapeBase and its derived classes.
// Kept for reference, not compiled.
#if 0
GRectF& GFxFontData::GetGlyphBounds(UInt glyphIndexArg, GRectF* rectArg) const
{
    if (glyphIndexArg == (UInt)-1)
    {
        rectArg->Left = rectArg->Top = 0;
        rectArg->SetWidth(GetGlyphWidth(glyphIndexArg));
        rectArg->SetHeight(GetGlyphHeight(glyphIndexArg));
    }
    else if (glyphIndexArg < AdvanceTable.size())
    {
        GASSERT(glyphIndexArg != (UInt)-1 );
        const AdvanceEntry& eVar = AdvanceTable[glyphIndexArg];
        Float wVar = Float(eVar.Width)/20.f;
        if (wVar == 0)
        wVar = eVar.Advance;
        Float hVar = Float(eVar.Height)/20.f;
        rectArg->Left = Float(eVar.Left)/20.f;
        rectArg->Top = Float(eVar.Top)/20.f;
        rectArg->SetWidth(wVar);
        rectArg->SetHeight(hVar);
    }
    else
    {

        GFC_DEBUG_ERROR3((AdvanceTable.size() != 0),
        "Glyph index %d exceeds advance table (size = %d), font = %s",
        glyphIndexArg, (int)AdvanceTable.size(), GetName());

        rectArg->Left = rectArg->Top = 0;
        rectArg->SetWidth(0);
        rectArg->SetHeight(0);

        if (glyphIndexArg < Glyphs.size())
        {
            GFxShapeCharacterDef* sVar = Glyphs[glyphIndexArg];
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
#endif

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

static GFxFontResourceCreator static_inst;
GFxResourceData GFxFontData::CreateFontResourceData()
{
    return GFxResourceData(&static_inst, this);
}

// The constructors emit the class's vftable here, with its inline GetKey and
// the compiler's deleting destructor.
// FUNCTION: 0x0095EA00 GFxFontResource::GetKey
// FUNCTION: 0x00960310 GFxFontResource::`scalar deleting destructor'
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

// The function below uses the older SDK shape layout (GFxShapeCharacterDef /
// GFxConstShapeNoStyles); the exe uses GFxShapeBase and its derived classes.
// Kept for reference, not compiled.
#if 0
UInt16 GFxFontResource::calcTopBound(UInt16 codeArg)
{
    GFxShapeCharacterDef* shapeVar;
    GRectF boundsVar;

    int idxVar = pFont->GetGlyphIndex(codeArg);
    if (idxVar != -1)
    {
        shapeVar = GetGlyphShape(idxVar, 0);
        if (shapeVar)
        {
            shapeVar->ComputeBound(&boundsVar);
            return UInt16(-boundsVar.Top);
        }
    }
    return 0;
}
#endif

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

void GFxFontResource::AddDisposeHandler(DisposeHandler *handlerArg)
{
    if (pHandler)
    {
        if (!HandlerArrayFlag)
        {
            DisposeHandler *oldHandlerVar = handlerArg;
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

class GFxSystemFontResourceKey : public GRefCountBase<GFxSystemFontResourceKey>
{

    GPtr<GFxFontProvider> pFontProvider;
    GFxString FontName;
    UInt CreateFontFlags;

  public:
    GFxSystemFontResourceKey(const char *nameArg, UInt fontFlagsArg, GFxFontProvider *fontProviderArg)
    {
        SetRefCountMode(GFC_REFCOUNT_THREADSAFE);
        FontName = GFxString(nameArg).ToLower();
        CreateFontFlags = fontFlagsArg & GFxFont::FF_Style_Mask;
        pFontProvider = fontProviderArg;
    }

    // FUNCTION: 0x0095EAF0
    bool operator==(GFxSystemFontResourceKey &otherArg) const
    {
        return (FontName == otherArg.FontName && pFontProvider == otherArg.pFontProvider &&
                CreateFontFlags == otherArg.CreateFontFlags);
    }

    size_t GetHashCode() const
    {
        size_t hashCodeVar = GFxString::BernsteinHashFunctionCIS(FontName.ToCStr(), FontName.GetSize());
        return CreateFontFlags ^ hashCodeVar ^ ((size_t)pFontProvider.GetPtr()) ^
               (((size_t)pFontProvider.GetPtr()) >> 7);
    }
};

class GFxSystemFontResourceKeyInterface : public GFxResourceKey::KeyInterface
{
  public:
    typedef GFxResourceKey::KeyHandle KeyHandle;

    virtual void AddRef(KeyHandle hdataArg)
    {
        ((GFxSystemFontResourceKey *)hdataArg)->AddRef();
    }
    virtual void Release(KeyHandle hdataArg)
    {
        ((GFxSystemFontResourceKey *)hdataArg)->Release();
    }

    virtual GFxResourceKey::KeyType GetKeyType(KeyHandle hdataArg) const
    {
        GUNUSED(hdataArg);
        return GFxResourceKey::Key_None;
    }
    virtual size_t GetHashCode(KeyHandle hdataArg) const
    {
        return ((GFxSystemFontResourceKey *)hdataArg)->GetHashCode();
    }

    virtual bool KeyEquals(KeyHandle hdata, const GFxResourceKey &other);
};

static GFxSystemFontResourceKeyInterface GFxSystemFontResourceKeyInterface_Instance;

bool GFxSystemFontResourceKeyInterface::KeyEquals(KeyHandle hdataArg, const GFxResourceKey &otherArg)
{
    if (this != otherArg.GetKeyInterface())
        return 0;

    GFxSystemFontResourceKey *thisDataVar = (GFxSystemFontResourceKey *)hdataArg;
    GFxSystemFontResourceKey *otherDataVar = (GFxSystemFontResourceKey *)otherArg.GetKeyData();
    GASSERT(thisDataVar && otherDataVar);
    return (*thisDataVar == *otherDataVar);
}

// FUNCTION: 0x0095EBD0
GFxResourceKey GFxFontResource::CreateFontResourceKey(const char *nameArg, UInt fontFlagsArg,
                                                      GFxFontProvider *fontProviderArg)
{
    GPtr<GFxSystemFontResourceKey> dataVar = *new GFxSystemFontResourceKey(nameArg, fontFlagsArg, fontProviderArg);

    return GFxResourceKey(&GFxSystemFontResourceKeyInterface_Instance, (GFxResourceKey::KeyHandle)dataVar.GetPtr());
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

// FUNCTION: 0x0095E9F0 GFxFontResource::GetResourceTypeCode
// FUNCTION: 0x009624F0 std::ghash_set<GFxResourceId,GFxResourcePtr<GFxImageResource>>::add
