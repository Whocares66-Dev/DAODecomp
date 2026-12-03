// The original translation unit of the object 0x00000000..0xFFFFFFFF (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxDrawingContext.h"
#include "gfx/GFxDisplayContext.h"

// FUNCTION: 0x00947A50 std::garray<GFxPathPacker::Edge>::resize_impl

// FUNCTION: 0x009DB760
void GFxDrawingContext::SetNoLine()
{
    PathPacker.SetLine(0);
    FreshLineStyle = false;
}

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

// Resets the path packer and starts over with a fresh, empty shape.
// FUNCTION: 0x009DB820
void GFxDrawingContext::Clear()
{
    PathPacker.Reset();
    Shapes = *new GFxShapeWithStyles(0x1fe2);
    NewShapeFlag = false;
}

// FUNCTION: 0x009DB870
bool GFxDrawingContext::SameLineStyle(Float lineWidth, UInt rgba, bool hinting, GFxLineStyle::LineStyle scaling,
                                      GFxLineStyle::LineStyle caps, GFxLineStyle::LineStyle joins,
                                      Float miterLimit) const
{
    if (Shapes->LineStyles.size() == 0)
        return false;
    if (PathPacker.GetLine() == 0)
        return false;
    GFxLineStyle &style = Shapes->LineStyles[Shapes->LineStyles.size() - 1];
    if (style.HasComplexFill())
        return false;
    return style.GetColor().Raw == rgba && style.GetWidth() == UInt(lineWidth) && style.GetStrokeHinting() == hinting &&
           (style.GetStyle() & GFxLineStyle::LineScaling_Mask) == UInt(scaling) &&
           (style.GetStyle() & GFxLineStyle::LineCap_Mask) == UInt(caps) &&
           (style.GetStyle() & GFxLineStyle::LineJoin_Mask) == UInt(joins) && style.GetMiterSize() == miterLimit;
}

// FUNCTION: 0x009DB930
bool GFxDrawingContext::HasNoLine() const
{
    return Shapes->LineStyles.size() == 0 || PathPacker.GetLine() == 0;
}

// From src/ThirdParty_Scaleform/0x009DB950_FUN_009DB950.cpp
// FUNCTION: 0x009DB950
void GFxDrawingContext::SetNonZeroFill(bool fill)
{
    if (fill)
        Shapes->Flags2C |= 8;
    else
        Shapes->Flags2C &= ~8;
}

// FUNCTION: 0x009DB970
void GFxDrawingContext::AddPath()
{
    Shapes->AddPath(&PathPacker);
}

// FUNCTION: 0x009DB990
void GFxDrawingContext::SetLineStyle(Float width, UInt rgba, bool hinting, GFxLineStyle::LineStyle scaling,
                                     GFxLineStyle::LineStyle caps, GFxLineStyle::LineStyle joins, Float miterLimit)
{
    LineStyle.SetWidth(static_cast<UInt16>(width));
    LineStyle.SetColor(GColor(rgba));
    LineStyle.SetHinting(hinting);
    LineStyle.SetScaling(scaling);
    LineStyle.SetCaps(caps);
    LineStyle.SetJoin(joins);
    LineStyle.SetMiterSize(miterLimit);

    GFxShapeWithStyles *shape = Shapes;
    shape->LineStyles.push_back(LineStyle);
    PathPacker.SetLine(shape->LineStyles.size());
    FreshLineStyle = true;
}

// FUNCTION: 0x009DBA80
GFxFillStyle *GFxDrawingContext::SetNewFill()
{
    FillStyle.SetFillType(GFxFill_Solid);
    FillStyle.SetColor(0);
    GFxShapeWithStyles *shape = Shapes;
    shape->FillStyles.push_back(FillStyle);
    PathPacker.SetFill0(shape->FillStyles.size());
    PathPacker.SetFill1(0);
    return &Shapes->FillStyles[Shapes->FillStyles.size() - 1];
}

// Makes sure the current line style is in the shape, then gives it a complex fill.
// FUNCTION: 0x009DBAF0
GFxFillStyle *GFxDrawingContext::CreateLineComplexFill()
{
    if (!FreshLineStyle)
    {
        GFxShapeWithStyles *shape = Shapes;
        shape->LineStyles.push_back(LineStyle);
        PathPacker.SetLine(shape->LineStyles.size());
    }
    return Shapes->LineStyles[Shapes->LineStyles.size() - 1].CreateComplexFill();
}

// FUNCTION: 0x009DBB50
void GFxDrawingContext::SetFill(UInt rgba)
{
    FillStyle.SetFillType(GFxFill_Solid);
    FillStyle.SetColor(rgba);
    GFxShapeWithStyles *shape = Shapes;
    shape->FillStyles.push_back(FillStyle);
    PathPacker.SetFill0(shape->FillStyles.size());
    PathPacker.SetFill1(0);
}

// FUNCTION: 0x009DBBB0
void GFxDrawingContext::SetBitmapFill(GFxFillType fillType, GFxImageResource *pimageRes, const Matrix &mtx)
{
    GFxFillStyle *fill = SetNewFill();
    if (fill)
        fill->SetImageFill(fillType, pimageRes, mtx);
}

// FUNCTION: 0x009DBBD0
GFxDrawingContext::GFxDrawingContext()
    : Shapes(*new GFxShapeWithStyles(0x1fe2)), NewShapeFlag(false), FreshLineStyle(false)
{
}

// FUNCTION: 0x009DBC30
void GFxShapeNoStyles::StartNewShape()
{
    GFxPathPacker p;
    p.SetNewShape();
    p.Pack(&PathAllocator, &Paths);
}

// FUNCTION: 0x009DBC80
bool GFxDrawingContext::AcquirePath(bool newShapeFlag)
{
    if (!PathPacker.IsEmpty())
    {
        if (PathPacker.GetFill0() != 0)
            PathPacker.ClosePath();
        if (NewShapeFlag)
            Shapes->StartNewShape();
        Shapes->AddPath(&PathPacker);
        Shapes->ResetCache();
        Shapes->SetValidBoundsFlag(false);
        PathPacker.ResetEdges();
        PathPacker.SetMoveToLastVertex();
        NewShapeFlag = newShapeFlag;
        return true;
    }
    return false;
}

// FUNCTION: 0x009DBD10
void GFxDrawingContext::ComputeBound(GRectF *pRect) const
{
    const_cast<GFxDrawingContext *>(this)->AcquirePath(true);
    Shapes->ComputeBound(pRect);
}

// FUNCTION: 0x009DBD30
void GFxDrawingContext::Display(GFxDisplayContext &context, const Matrix &matrix, const Cxform &cxform, BlendType blend,
                                bool edgeAADisabled)
{
    AcquirePath(false);
    if (Shapes->HasStyles())
    {
        GFxShapeBase *shape = Shapes;
        if (!(shape->Flags2C & GFxShapeBase::Flags_ValidBounds))
        {
            GRectF bounds;
            shape->ComputeBound(&bounds);
            Shapes->Bound = bounds;
            Shapes->SetValidBoundsFlag();
        }

        GFxDisplayParams params(context, matrix, cxform, blend);
        Shapes->vf12_009445C0(&params);
        Shapes->Display(params, edgeAADisabled, NULL);
    }
}

// FUNCTION: 0x009DBE40
bool GFxDrawingContext::DefPointTestLocal(const GPointF &pt, bool testShape, const GFxCharacter *pinst) const
{
    const_cast<GFxDrawingContext *>(this)->AcquirePath(true);
    return Shapes->DefPointTestLocal(pt, testShape, pinst);
}
