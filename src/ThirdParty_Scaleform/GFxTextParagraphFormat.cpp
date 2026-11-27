// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/Text/GFxTextCore.h"
#include <new>

#pragma inline_depth(0)
void ConstructGFxTextParagraphFormat(void* storage)
{
    ::new (storage) GFxTextParagraphFormat;
}
#pragma inline_depth()

// FUNCTION: 0x00920570 GFxTextParagraphFormat::GFxTextParagraphFormat
// FUNCTION: 0x009205B0 GFxTextParagraphFormat::~GFxTextParagraphFormat

// FUNCTION: 0x009A0710
GFxTextParagraphFormat& GFxTextParagraphFormat::operator=(const GFxTextParagraphFormat& other)
{
    BlockIndent = other.BlockIndent;
    Indent = other.Indent;
    Leading = other.Leading;
    LeftMargin = other.LeftMargin;
    RightMargin = other.RightMargin;
    Align = other.Align;
    Bullet = other.Bullet;
    Display = other.Display;
    PresentMask = other.PresentMask;
    CopyTabStops(other.pTabStops);
    return *this;
}
