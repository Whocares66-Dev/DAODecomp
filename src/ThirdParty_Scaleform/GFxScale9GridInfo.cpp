// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxScale9Grid.h"
#include "gfx/GMath2D.h"
#include "gfx/GCompoundShape.h"
#include "gfx/GRenderer.h"
#include "gfx/GFxStyles.h"
#include "gfx/GFxDisplayContext.h"

// === FROM GFxScale9GridInfo.cpp ===

static __forceinline void TransformPoint(const GMatrix2D &m, Float x, Float y, Float *ox, Float *oy)
{
    *ox = m.M_[0][0] * x + m.M_[0][1] * y + m.M_[0][2];
    *oy = m.M_[1][0] * x + m.M_[1][1] * y + m.M_[1][2];
}

// Computes the nine-slice matrices and inverse transform for a scale-9 grid.
// FUNCTION: 0x00944440 GFxScale9GridInfo::MakeKey
// Keep the inline key writer emitted in the same unit as the grid
// implementation.
void (GFxScale9GridInfo::*GFxScale9GridInfoMakeKey())(Float *) const
{
    return &GFxScale9GridInfo::MakeKey;
}

extern const UByte g_gfxFontStyleMap[16];

static __forceinline void ApplyMatrix(const GMatrix2D *m, Float *x, Float *y)
{
    Float a = *x, b = *y;
    *x = b * m->M_[0][1] + a * m->M_[0][0] + m->M_[0][2];
    *y = b * m->M_[1][1] + m->M_[1][0] * a + m->M_[1][2];
}

// Transforms a point through three affine matrices, selecting the middle matrix by region.
// From src/ThirdParty_Scaleform/0x009D42A0_FUN_009D42A0.cpp
// FUNCTION: 0x009D42A0
void GFxScale9GridInfo::Transform(Float *x, Float *y) const
{
    ApplyMatrix(&ShapeMatrix, x, y);
    int c1 = *x > ResultingGrid.Right;
    int c2 = ResultingGrid.Bottom < *y;
    int c3 = *x < ResultingGrid.Left;
    int c4 = *y < ResultingGrid.Top;
    UInt i = (((c4 * 2 | c3) * 2 | c2) * 2 | c1);
    ApplyMatrix(&ResultingMatrices[g_gfxFontStyleMap[i]], x, y);
    ApplyMatrix(&InverseMatrix, x, y);
}

// FUNCTION: 0x009D43F0
void GFxScale9GridInfo::Compute()
{
    CanUseTiling = (ShapeMatrix.M_[0][0] == 1.0f && ShapeMatrix.M_[0][1] == 0.0f && ShapeMatrix.M_[1][0] == 0.0f &&
                    ShapeMatrix.M_[1][1] == 1.0f);

    InverseMatrix = S9gMatrix.GetInverse();
    InverseMatrix.Append(ShapeMatrix.GetInverse());

    Float x1 = Scale9Grid.x;
    Float y1 = Scale9Grid.y;
    Float x2 = Scale9Grid.x + Scale9Grid.w;
    Float y2 = Scale9Grid.y + Scale9Grid.h;

    Float bx1 = Bounds.Left;
    Float by1 = Bounds.Top;
    Float bx2 = Bounds.Right;
    Float by2 = Bounds.Bottom;

    Float p1x, p1y, p2x, p2y, p3x, p3y, p4x, p4y;
    TransformPoint(S9gMatrix, bx1, by1, &p1x, &p1y);
    TransformPoint(S9gMatrix, bx2, by1, &p2x, &p2y);
    TransformPoint(S9gMatrix, bx2, by2, &p3x, &p3y);
    TransformPoint(S9gMatrix, bx1, by2, &p4x, &p4y);

    Float dx = GMath2D::CalcDistance(p1x, p1y, p2x, p2y);
    Float dy = GMath2D::CalcDistance(p2x, p2y, p3x, p3y);

    Float k1 = (x1 - bx1) / dx;
    Float k2 = (y1 - by1) / dy;
    Float k3 = (bx2 - x2) / dx;
    Float k4 = (by2 - y2) / dy;

    Float s = k1 + k3;
    if (s > 1.0f)
    {
        s += 0.05f;
        k1 /= s;
        k3 /= s;
    }

    s = k2 + k4;
    if (s > 1.0f)
    {
        s += 0.05f;
        k2 /= s;
        k4 /= s;
    }

    Float q1x = p1x + (p2x - p1x) * k1;
    Float q1y = p1y + (p2y - p1y) * k1;
    Float q2x = p2x - (p2x - p1x) * k3;
    Float q2y = p2y - (p2y - p1y) * k3;
    Float q3x = p2x + (p3x - p2x) * k2;
    Float q3y = p2y + (p3y - p2y) * k2;
    Float q4x = p3x - (p3x - p2x) * k4;
    Float q4y = p3y - (p3y - p2y) * k4;
    Float q5x = p4x - (p4x - p1x) * k4;
    Float q5y = p4y - (p4y - p1y) * k4;
    Float q6x = p1x + (p4x - p1x) * k2;
    Float q6y = p1y + (p4y - p1y) * k2;

    Float m1x = q6x + (p2x - p1x) * k1;
    Float m1y = q6y + (p2y - p1y) * k1;
    Float m2x = q3x - (p2x - p1x) * k3;
    Float m2y = q3y - (p2y - p1y) * k3;
    Float m3x = q4x - (p3x - p4x) * k3;
    Float m3y = q4y - (p3y - p4y) * k3;
    Float m4x = q5x + (p3x - p4x) * k1;
    Float m4y = q5y + (p3y - p4y) * k1;

    Float parl[6];

    parl[0] = p1x;
    parl[1] = p1y;
    parl[2] = q1x;
    parl[3] = q1y;
    parl[4] = m1x;
    parl[5] = m1y;
    ResultingMatrices[0].SetRectToParl(bx1, by1, x1, y1, parl);

    parl[0] = q1x;
    parl[1] = q1y;
    parl[2] = q2x;
    parl[3] = q2y;
    parl[4] = m2x;
    parl[5] = m2y;
    ResultingMatrices[1].SetRectToParl(x1, by1, x2, y1, parl);

    parl[0] = q2x;
    parl[1] = q2y;
    parl[2] = p2x;
    parl[3] = p2y;
    parl[4] = q3x;
    parl[5] = q3y;
    ResultingMatrices[2].SetRectToParl(x2, by1, bx2, y1, parl);

    parl[0] = q6x;
    parl[1] = q6y;
    parl[2] = m1x;
    parl[3] = m1y;
    parl[4] = m4x;
    parl[5] = m4y;
    ResultingMatrices[3].SetRectToParl(bx1, y1, x1, y2, parl);

    parl[0] = m1x;
    parl[1] = m1y;
    parl[2] = m2x;
    parl[3] = m2y;
    parl[4] = m3x;
    parl[5] = m3y;
    ResultingMatrices[4].SetRectToParl(x1, y1, x2, y2, parl);

    parl[0] = m2x;
    parl[1] = m2y;
    parl[2] = q3x;
    parl[3] = q3y;
    parl[4] = q4x;
    parl[5] = q4y;
    ResultingMatrices[5].SetRectToParl(x2, y1, bx2, y2, parl);

    parl[0] = q5x;
    parl[1] = q5y;
    parl[2] = m4x;
    parl[3] = m4y;
    parl[4] = p4x + (p3x - p4x) * k1;
    parl[5] = p4y + (p3y - p4y) * k1;
    ResultingMatrices[6].SetRectToParl(bx1, y2, x1, by2, parl);

    parl[0] = m4x;
    parl[1] = m4y;
    parl[2] = m3x;
    parl[3] = m3y;
    parl[4] = p3x - (p3x - p4x) * k3;
    parl[5] = p3y - (p3y - p4y) * k3;
    ResultingMatrices[7].SetRectToParl(x1, y2, x2, by2, parl);

    parl[0] = m3x;
    parl[1] = m3y;
    parl[2] = q4x;
    parl[3] = q4y;
    parl[4] = p3x;
    parl[5] = p3y;
    ResultingMatrices[8].SetRectToParl(x2, y2, bx2, by2, parl);

    ResultingGrid.Left = x1;
    ResultingGrid.Top = y1;
    ResultingGrid.Right = x2;
    ResultingGrid.Bottom = y2;
}

// Maps each collected image rectangle onto its transformed parallelogram.
// FUNCTION: 0x009D4D50
void GFxScale9GridInfo::ComputeImgAdjustMatrices()
{
    for (UPInt i = 0; i < ImgAdjustments.size(); ++i)
    {
        ImgAdjust &adjust = ImgAdjustments[i];
        if (adjust.x1 < adjust.x2 && adjust.y1 < adjust.y2)
        {
            Float parl[6] = {adjust.x1, adjust.y1, adjust.x2, adjust.y1, adjust.x2, adjust.y2};
            Transform(&parl[0], &parl[1]);
            Transform(&parl[2], &parl[3]);
            Transform(&parl[4], &parl[5]);
            adjust.Matrix.SetRectToParl(adjust.x1, adjust.y1, adjust.x2, adjust.y2, parl);
        }
    }
}

// FUNCTION: 0x009D4E40 GFxTexture9Grid::Display
void GFxTexture9Grid::Display(GFxDisplayContext &context, const GFxFillStyle &style, const GRenderer::Matrix &mat)
{
    if (NumBitmaps)
    {
        GRenderer::FillTexture texture;
        style.GetFillTexture(&texture, context, ScaleMultiplierInv, 0);
        context.GetRenderer()->DrawBitmaps(Bitmaps, NumBitmaps, 0, NumBitmaps, texture.pTexture, mat);
    }
}

// FUNCTION: 0x009D4EB0
GRectF GFxScale9GridInfo::AdjustBounds(const GRectF &bounds) const
{
    Float x0 = bounds.Left, y0 = bounds.Top;
    Float x1 = bounds.Right, y1 = bounds.Top;
    Float x2 = bounds.Right, y2 = bounds.Bottom;
    Float x3 = bounds.Left, y3 = bounds.Bottom;
    Transform(&x0, &y0);
    Transform(&x1, &y1);
    Transform(&x2, &y2);
    Transform(&x3, &y3);

    Float left = x0, top = y0, right = x0, bottom = y0;
    if (x1 < left)
        left = x1;
    if (y1 < top)
        top = y1;
    if (right < x1)
        right = x1;
    if (bottom < y1)
        bottom = y1;
    if (x2 < left)
        left = x2;
    if (y2 < top)
        top = y2;
    if (right < x2)
        right = x2;
    if (bottom < y2)
        bottom = y2;
    if (x3 < left)
        left = x3;
    if (y3 < top)
        top = y3;
    if (right < x3)
        right = x3;
    if (bottom < y3)
        bottom = y3;
    return GRectF(left, top, right, bottom);
}

// FUNCTION: 0x009D5070 std::garray<GFxScale9GridInfo::ImgAdjust>::resize_impl
template void GTL::garray<GFxScale9GridInfo::ImgAdjust>::resize_impl(UPInt);

// Grows the image rectangle of every image or gradient fill style by the paths that use it.
// FUNCTION: 0x009D5140
void GFxScale9GridInfo::ComputeImgAdjustRects(const GCompoundShape &cs, const GFxFillStyle *pfillStyles,
                                              UPInt fillStylesNum)
{
    for (UInt i = 0; i < cs.GetNumPaths(); ++i)
    {
        const GCompoundShape::SPath &path = cs.GetPath(i);
        if (path.GetLeftStyle() >= 0)
        {
            const GFxFillStyle &fill = pfillStyles[path.GetLeftStyle()];
            if (fill.IsImageFill() || fill.IsGradientFill())
            {
                if (ImgAdjustments.size() == 0)
                    ImgAdjustments.resize(fillStylesNum);
                ImgAdjust &adjust = ImgAdjustments[path.GetLeftStyle()];
                GCompoundShape::ExpandPathBounds(path, &adjust.x1, &adjust.y1, &adjust.x2, &adjust.y2);
            }
        }
        if (path.GetRightStyle() >= 0)
        {
            const GFxFillStyle &fill = pfillStyles[path.GetRightStyle()];
            if (fill.IsImageFill() || fill.IsGradientFill())
            {
                if (ImgAdjustments.size() == 0)
                    ImgAdjustments.resize(fillStylesNum);
                ImgAdjust &adjust = ImgAdjustments[path.GetRightStyle()];
                GCompoundShape::ExpandPathBounds(path, &adjust.x1, &adjust.y1, &adjust.x2, &adjust.y2);
            }
        }
    }
}

// === FROM GFxTexture9Grid.cpp ===

namespace
{
struct Scale9ClipRect
{
    Float x, y, z, w;
    Scale9ClipRect()
    {
    }
    void SetRect(Float a, Float b, Float width, Float height)
    {
        x = a;
        y = b;
        z = a + width;
        w = b + height;
    }
    Scale9ClipRect(Float a, Float b, Float c, Float d) : x(a), y(b), z(c), w(d)
    {
    }
    Scale9ClipRect(const Scale9ClipRect &r) : x(r.x), y(r.y), z(r.z), w(r.w)
    {
    }
};

} // namespace
static __forceinline void apply(GMatrix2D *m, Float *x, Float *y)
{
    Float a = *x, b = *y;
    *x = b * m->M_[0][1] + a * m->M_[0][0] + m->M_[0][2];
    *y = b * m->M_[1][1] + m->M_[1][0] * a + m->M_[1][2];
}

static __forceinline Float minimum(const Float &a, const Float &b)
{
    return a < b ? a : b;
}

static __forceinline Float maximum(const Float &a, const Float &b)
{
    return a > b ? a : b;
}

static __forceinline bool Intersects(const Scale9ClipRect &q, const Scale9ClipRect &c)
{
    return q.w >= c.y && c.w >= q.y && c.z >= q.x && q.z >= c.x;
}

static __forceinline Float minimum2(const Float &a, const Float &b)
{
    return a > b ? b : a;
}

static __forceinline bool Clip(Scale9ClipRect &q, Scale9ClipRect c)
{
    if (!Intersects(q, c))
    {
        q.SetRect(0, 0, 0, 0);
        return false;
    }
    q.x = maximum(q.x, c.x);
    q.z = minimum(c.z, q.z);
    q.y = maximum(q.y, c.y);
    q.w = minimum2(q.w, c.w);
    return true;
}

static __forceinline Float Scale(Float *x, Float *y, Float f)
{
    *x *= f;
    *y *= f;
    return f;
}

// Builds transformed and clipped rectangles.
// From src/ThirdParty_Scaleform/0x009D5230_FUN_009D5230.cpp
// FUNCTION: 0x009D5230
void GFxTexture9Grid::Compute(const GFxScale9GridInfo &sg, const GRectF &clipRect, Float scaleMultiplier,
                              UInt fillStyleIdx)
{
    FillStyleIdx = fillStyleIdx;
    ScaleMultiplierInv = 1.0f / scaleMultiplier;
    Scale9ClipRect r[9] = {
        Scale9ClipRect(sg.Bounds.Left, sg.Bounds.Top, sg.ResultingGrid.Left, sg.ResultingGrid.Top),
        Scale9ClipRect(sg.ResultingGrid.Left, sg.Bounds.Top, sg.ResultingGrid.Right, sg.ResultingGrid.Top),
        Scale9ClipRect(sg.ResultingGrid.Right, sg.Bounds.Top, sg.Bounds.Right, sg.ResultingGrid.Top),
        Scale9ClipRect(sg.Bounds.Left, sg.ResultingGrid.Top, sg.ResultingGrid.Left, sg.ResultingGrid.Bottom),
        Scale9ClipRect(sg.ResultingGrid.Left, sg.ResultingGrid.Top, sg.ResultingGrid.Right, sg.ResultingGrid.Bottom),
        Scale9ClipRect(sg.ResultingGrid.Right, sg.ResultingGrid.Top, sg.Bounds.Right, sg.ResultingGrid.Bottom),
        Scale9ClipRect(sg.Bounds.Left, sg.ResultingGrid.Bottom, sg.ResultingGrid.Left, sg.Bounds.Bottom),
        Scale9ClipRect(sg.ResultingGrid.Left, sg.ResultingGrid.Bottom, sg.ResultingGrid.Right, sg.Bounds.Bottom),
        Scale9ClipRect(sg.ResultingGrid.Right, sg.ResultingGrid.Bottom, sg.Bounds.Right, sg.Bounds.Bottom)};
    NumBitmaps = 0;
    Float x = clipRect.Left;
    Float y = clipRect.Top;
    Float sx = 1.0f / Float(clipRect.Right - clipRect.Left);
    Float sy = 1.0f / Float(clipRect.Bottom - clipRect.Top);
    GMatrix2D m;
    m.SetInverse(sg.ShapeMatrix);
    for (int i = 0; i < 9; i++)
    {
        Scale9ClipRect &q = r[i];
        apply(&m, &q.x, &q.y);
        apply(&m, &q.z, &q.w);
        Clip(q, Scale9ClipRect(*reinterpret_cast<const Scale9ClipRect *>(&clipRect)));
        if (!(q.x >= q.z) && !(q.y >= q.w))
        {
            GRenderer::BitmapDesc &e = Bitmaps[NumBitmaps];
            e.Coords.Left = q.x;
            e.Coords.Top = q.y;
            e.Coords.Right = q.z;
            e.Coords.Bottom = q.w;
            sg.Transform(&e.Coords.Left, &e.Coords.Top);
            sg.Transform(&e.Coords.Right, &e.Coords.Bottom);
            Float f = Scale(&e.Coords.Left, &e.Coords.Top, scaleMultiplier);
            Scale(&e.Coords.Right, &e.Coords.Bottom, f);
            e.TextureCoords.Left = sx * (q.x - x);
            e.TextureCoords.Top = sy * (q.y - y);
            e.TextureCoords.Right = (q.z - x) * sx;
            e.TextureCoords.Bottom = (q.w - y) * sy;
            (volatile UInt32 &)e.Color.Raw = 0xFFFFFFFFu;
            NumBitmaps++;
        }
    }
}

// From
// src/ThirdParty_Scaleform/0x009D56B0_GFxScale9GridInfo_GFxScale9GridInfo.cpp
// FUNCTION: 0x009D56B0
GFxScale9GridInfo::GFxScale9GridInfo(const GFxScale9Grid *gr, const GMatrix2D &s9gMtx, const GMatrix2D &shapeMtx,
                                     Float pixelScale, const GRectF &bounds) throw()
{
    Scale9Grid = *gr;
    S9gMatrix = s9gMtx;
    ShapeMatrix = shapeMtx;
    PixelScale = pixelScale;
    Bounds = bounds;
    CanUseTiling = false;
}
