// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "GFxLineStyle.h"
#include "gfx/GFxLoadProcess.h"

// FUNCTION: 0x009CEBD0
GFxLineStyle::GFxLineStyle()
{
    MiterSize = 1.0f;
    Width = 0;
    pComplexFill = 0;
    StyleFlags = 0;
}

// FUNCTION: 0x009CEF70
GFxLineStyle::~GFxLineStyle()
{
    delete pComplexFill;
}

// FUNCTION: 0x009CEFC0
void GFxLineStyle::Apply(GRenderer *prenderer) const
{
    prenderer->LineStyleColor(Color);
}

// FUNCTION: 0x009CFA00 GFxLineStyle::`scalar deleting destructor'

// FUNCTION: 0x009CFAF0
void GFxLineStyle::Read(GFxLoadProcess *load, GFxTagType tagType)
{
    Width = load->ReadU16();

    UInt16 flags = 0;
    if (tagType == GFxTag_DefineShape4)
    {
        flags = load->ReadU16();
        StyleFlags = flags;
        if (flags & LineJoin_Miter)
            MiterSize = static_cast<Float>(load->ReadU16()) / 256.0f;
    }

    if (flags & LineFlag_ComplexFill)
    {
        GFxFillStyle fallback;
        pComplexFill = new GFxFillStyle;
        GFxFillStyle *fill = pComplexFill ? pComplexFill : &fallback;
        fill->Read(load, tagType);
        if (fill->IsSolidFill())
            Color = fill->GetColor();
        else if (fill->IsGradientFill())
        {
            GFxGradientData *gradient = fill->GetGradientData();
            if (gradient && gradient->GetRecordCount() > 0)
                Color = (*gradient)[0].Color;
        }
    }
    else
    {
        load->ReadRgbaTag(&Color, tagType);
    }
}

// FUNCTION: 0x009D0170
GFxLineStyle::GFxLineStyle(const GFxLineStyle &other)
{
    pComplexFill = 0;
    *this = other;
}
