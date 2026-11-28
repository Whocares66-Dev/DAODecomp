// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxDrawingContext.h"

// FUNCTION: 0x00947A50 std::garray<GFxPathPacker::Edge>::resize_impl

// Clears both fill styles on the drawing context's path packer.
// FUNCTION: 0x009DB770
void GFxDrawingContext::SetNoFill()
{
    PathPacker.SetFill0(0);
    PathPacker.SetFill1(0);
}

// FUNCTION: 0x009DB780
void GFxDrawingContext::MoveTo(Float x, Float y)
{
    PathPacker.SetMoveTo(SInt(x), SInt(y));
}

// FUNCTION: 0x009DB7B0
void GFxDrawingContext::LineTo(Float x, Float y)
{
    SInt iy = SInt(y);
    SInt ix = SInt(x);
    PathPacker.LineToAbs(ix, iy);
    FreshLineStyle = false;
}

// FUNCTION: 0x009DB7E0
void GFxDrawingContext::CurveTo(Float cx, Float cy, Float ax, Float ay)
{
    SInt icx = SInt(cx);
    SInt icy = SInt(cy);
    SInt iax = SInt(ax);
    SInt iay = SInt(ay);
    PathPacker.CurveToAbs(icx, icy, iax, iay);
    FreshLineStyle = false;
}

// FUNCTION: 0x009DBBD0
GFxDrawingContext::GFxDrawingContext()
    : Shapes(*new GFxShapeWithStyles(0x1fe2)), NewShapeFlag(false), FreshLineStyle(false)
{
}
