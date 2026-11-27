// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxFontCompactor.h"
#include "gfx/GFxShapeNoStyles.h"

// Builds a GFxShapeNoStyles from a compacted SWF font glyph's contour/edge data.
// FUNCTION: 0x009639B0
static GFxShapeCharacterDef* FUN_009639B0(const GFxFontDataCompactedSwf* self, UInt glyphIndex)
{
    if (glyphIndex >= self->CompactedFont.GetNumGlyphs())
        return 0;
    GFxCompactedFont<GPodBVector<UByte, 12> >::GlyphReader dec(&self->Container);
    self->CompactedFont.AcquirePath(glyphIndex, &dec);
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
            dec.ReadEdge(e);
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
        dec.NextContour();
    }
    if (!hasPath)
    {
        delete shape;
        shape = 0;
    }
    return (GFxShapeCharacterDef*)shape;
}

// Builds a GFxShapeNoStyles from a compacted GFX font glyph's contour/edge data.
// FUNCTION: 0x00963B50
static GFxShapeCharacterDef* FUN_00963B50(const GFxFontDataCompactedGfx* self, UInt glyphIndex)
{
    if (glyphIndex >= self->CompactedFont.GetNumGlyphs())
        return 0;
    GFxCompactedFont<GPodVector<UByte> >::GlyphReader dec(&self->Container);
    self->CompactedFont.AcquirePath(glyphIndex, &dec);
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
            dec.ReadEdge(e);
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
        dec.NextContour();
    }
    if (!hasPath)
    {
        delete shape;
        shape = 0;
    }
    return (GFxShapeCharacterDef*)shape;
}

// FUNCTION: 0x00964B90
GFxShapeCharacterDef* GFxFontDataCompactedSwf::GetGlyphShape(UInt glyphIndex, UInt glyphSize)
{
    GUNUSED(glyphSize);
    return FUN_009639B0(this, glyphIndex);
}

// FUNCTION: 0x00964BA0
GFxShapeCharacterDef* GFxFontDataCompactedGfx::GetGlyphShape(UInt glyphIndex, UInt glyphSize)
{
    GUNUSED(glyphSize);
    return FUN_00963B50(this, glyphIndex);
}
