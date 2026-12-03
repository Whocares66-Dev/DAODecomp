// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxText.h"

GASLazyClassFactory *__fastcall FUN_00939010(const GASGlobalContext *, GASString);

// Looks up a cached object and creates it if needed.
// From src/ThirdParty_Scaleform/0x00939590_FUN_00939590.cpp
// FUNCTION: 0x00939590
GASObject *GASGlobalContext::FUN_00939590(const GASString &className) const
{
    GASLazyClassFactory *pfactory = FUN_00939010(this, className);
    if (pfactory)
    {
        if (!pfactory->pOwner)
        {
            GASFunctionRef ctor = pfactory->pCreateFunc(const_cast<GASGlobalContext *>(this));
            pfactory = FUN_00939010(this, className);
            pfactory->pOwner = ctor.GetObjectPtr();
        }
        return pfactory->pOwner;
    }
    return 0;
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
