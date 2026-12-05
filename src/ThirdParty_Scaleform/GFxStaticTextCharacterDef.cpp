// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxText.h"
#include "gfx/GFxStream.h"
#include "gfx/GFxStaticTextCharacter.h"
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxTagLoaders.h"

// FUNCTION: 0x009431F0
Float GFxStaticTextRecord::GetCumulativeAdvance() const
{
    Float total = 0.0f;
    for (UInt i = 0, n = (UInt)Glyphs.size(); i < n; i++)
        total += Glyphs[i].GlyphAdvance;
    return total;
}

// FUNCTION: 0x00943280
bool GFxStaticTextCharacterDef::DefPointTestLocal(const GPointF &point, bool, const GFxCharacter *) const
{
    return point.x <= TextRect.Right && point.x >= TextRect.Left && point.y <= TextRect.Bottom &&
           point.y >= TextRect.Top;
}

// FUNCTION: 0x00943420
void GFxStaticTextRecord::Read(GFxStream *in, int glyphCount, int glyphBits, int advanceBits)
{
    Glyphs.resize(glyphCount);
    for (int i = 0; i < glyphCount; i++)
    {
        Glyphs[i].GlyphIndex = in->ReadUInt(glyphBits);
        Glyphs[i].GlyphAdvance = (Float)in->ReadSInt(advanceBits);
    }
}

// FUNCTION: 0x00943CF0
GFxCharacter *GFxStaticTextCharacterDef::CreateCharacterInstance(GFxASCharacter *parent, GFxResourceId id,
                                                                 GFxMovieDefImpl *binding)
{
    return new GFxStaticTextCharacter(this, binding, parent, id);
}

// FUNCTION: 0x00943D40
GFxStaticTextRecord::GFxStaticTextRecord() : Offset(0.0f), TextHeight(1.0f), FontId(0)
{
}

#pragma inline_depth(0)
UInt EmitGFxStaticTextCharacterDef_GetResourceTypeCode(const GFxStaticTextCharacterDef *p)
{
    return p->GFxStaticTextCharacterDef::GetResourceTypeCode();
}

#pragma inline_depth()
// FUNCTION: 0x00943D70
GFxStaticTextRecord *GFxStaticTextRecordList::AddRecord()
{
    GFxStaticTextRecord *precord = new GFxStaticTextRecord;
    if (precord)
        Records.push_back(precord);
    return precord;
}

// Reads text bounds, a transform and style changes, then appends each glyph run.
// From src/ThirdParty_Scaleform/0x00943DB0_FUN_00943DB0.cpp
// FUNCTION: 0x00943DB0
void GFxStaticTextCharacterDef::Read(GFxLoadProcess *p, GFxTagType tagType)
{
    GFxStream *in = p->GetStream();

    in->ReadRect(&TextRect);
    in->LogParse("  TextRect = { l: %f, t: %f, r: %f, b: %f }\n", (double)TextRect.Left, (double)TextRect.Top,
                 (double)TextRect.Right, (double)TextRect.Bottom);
    in->ReadMatrix(&MatrixPriv);
    in->LogParse("  mat:\n");
    in->LogParseClass(MatrixPriv);

    unsigned glyphBits = in->ReadU8(), advanceBits = in->ReadU8();
    in->LogParse("begin text records\n");

    bool lastRecordWasStyleChange = false;
    Float textHeight = 0;
    unsigned fontId = 0;
    GPointF offset;
    offset.y = 0;
    GFxResourcePtr<GFxFontResource> pfont;
    offset.x = 0;
    GColor color;

    for (;;)
    {
        int firstByte = in->ReadU8();
        if (!firstByte)
            break;

        if (!lastRecordWasStyleChange)
        {
            lastRecordWasStyleChange = true;
            bool hasFont = (firstByte >> 3) & 1, hasColor = (firstByte >> 2) & 1;
            bool hasYOffset = (firstByte >> 1) & 1, hasXOffset = firstByte & 1;
            in->LogParse("  text style change\n");

            if (hasFont)
            {
                short raw = in->ReadU16();
                unsigned key = (unsigned short)raw;
                fontId = raw & 0xffff;
                in->LogParse("  HasFont: font id = %d\n", key);

                GFxResourceHandle rh;
                p->GetLoadTaskData()->GetResourceHandle(&rh, GFxResourceId(key));
                pfont.SetFromHandle(rh);
            }
            if (hasColor)
            {
                if (tagType == GFxTag_DefineText)
                    in->ReadRgb(&color);
                else
                    in->ReadRgba(&color);
                in->LogParse("  HasColor\n");
            }
            if (hasXOffset)
            {
                offset.x = (short)in->ReadU16();
                in->LogParse("  XOffset = %g\n", (double)offset.x);
            }
            if (hasYOffset)
            {
                offset.y = (short)in->ReadU16();
                in->LogParse("  YOffset = %g\n", (double)offset.y);
            }
            if (hasFont)
            {
                textHeight = in->ReadU16();
                in->LogParse("  TextHeight = %g\n", (double)textHeight);
            }
        }
        else
        {
            lastRecordWasStyleChange = false;
            GFxStaticTextRecord *prec = TextRecords.AddRecord();
            if (prec)
            {
                prec->Offset = offset;
                prec->pFont = pfont;
                (volatile Float &)prec->TextHeight = textHeight;
                prec->Color = color;
                (volatile UInt16 &)prec->FontId = (UInt16)fontId;
                prec->Read(in, firstByte, glyphBits, advanceBits);
                offset.x += prec->GetCumulativeAdvance();
            }
            in->LogParse("  GlyphRecords: count = %d\n", firstByte);
        }
    }

    in->LogParse("end text records\n");
}

// Deletes every record, then empties the array.
// FUNCTION: 0x00944220
void GFxStaticTextRecordList::Clear()
{
    UInt countVar = (UInt)Records.size();
    for (UInt iVar = 0; iVar < countVar; ++iVar)
    {
        if (Records[iVar])
            delete Records[iVar];
    }
    Records.clear();
}

// Constructs an empty static text definition with an identity matrix.
// FUNCTION: 0x009442C0
GFxStaticTextCharacterDef::GFxStaticTextCharacterDef() : Flags(0)
{
}

// Returns MakeTypeCode(RT_TextDef) (0x8200) for GFxStaticTextCharacterDef.
// FUNCTION: 0x00944300 GFxStaticTextCharacterDef::GetResourceTypeCode

// The bounds slot is emitted with the vftable stored by the constructor above.
// FUNCTION: 0x00944310 GFxStaticTextCharacterDef::GetBoundsLocal

// FUNCTION: 0x00944330
void GSTDCALL GFx_DefineTextLoader(GFxLoadProcess *p, const GFxTagInfo &tagInfo)
{
    UInt16 characterId = p->ReadU16();
    GFxStaticTextCharacterDef *ch = new GFxStaticTextCharacterDef;
    p->LogParse("TextCharacter, id = %d\n", characterId);
    ch->Read(p, tagInfo.TagType);
    p->AddResource(GFxResourceId(characterId), ch);
    if (ch)
        ch->Release();
}
