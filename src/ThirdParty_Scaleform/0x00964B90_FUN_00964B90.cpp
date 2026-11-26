// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxFontCompactor.h"
#include "gfx/GFxShapeNoStyles.h"

extern void __fastcall FUN_00960A10(const void* compacted, void*, UInt glyphIndex, void* dec);
extern void __fastcall FUN_00960A50(void* dec, void*, SInt* edge);
extern void __fastcall FUN_0095E000(void* dec);

static GFxShapeCharacterDef* FUN_009639B0(const GFxFontDataCompactedSwf* self, UInt glyphIndex)
{
    if (glyphIndex >= self->CompactedFont.GetNumGlyphs())
        return 0;
    struct Decoder {
        const GPodBVector<UByte, 12>* pContainer;
        UInt pad04[3];
        SInt x, y;
        UInt contours;
        UInt edges;
    } dec;
    dec.pContainer = &self->Container;
    FUN_00960A10(&self->CompactedFont, 0, glyphIndex, &dec);
    SInt nominal = (SInt)self->CompactedFont.GetNominalSize();
    GFxShapeNoStyles* shape = new GFxShapeNoStyles(0xF2);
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
            FUN_00960A50(&dec, 0, e);
            if (e[0] == 2)
                path.LineToAbs((e[1] << 10) / nominal, (e[2] << 10) / nominal);
            else
                path.CurveToAbs((e[1] << 10) / nominal, (e[2] << 10) / nominal,
                                (e[3] << 10) / nominal, (e[4] << 10) / nominal);
        }
        if (!path.IsEmpty())
        {
            path.ClosePath();
            shape->AddPath(&path);
            hasPath = true;
        }
        --dec.contours;
        FUN_0095E000(&dec);
    }
    if (!hasPath)
    {
        delete shape;
        shape = 0;
    }
    return (GFxShapeCharacterDef*)shape;
}

// Returns the glyph shape for the given glyph index in this compacted SWF font.
// FUNCTION: 0x00964B90
GFxShapeCharacterDef* GFxFontDataCompactedSwf::GetGlyphShape(UInt glyphIndex, UInt glyphSize)
{
    GUNUSED(glyphSize);
    return FUN_009639B0(this, glyphIndex);
}
