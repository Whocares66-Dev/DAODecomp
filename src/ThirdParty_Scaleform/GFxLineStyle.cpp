#include "../../include/GFxLineStyle.h"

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
void GFxLineStyle::Apply(GRenderer* prenderer) const
{
    prenderer->LineStyleColor(Color);
}

// FUNCTION: 0x009D0170
GFxLineStyle::GFxLineStyle(const GFxLineStyle& other)
{
    pComplexFill = 0;
    *this = other;
}

// FUNCTION: 0x009CFA00 GFxLineStyle::`scalar deleting destructor'
