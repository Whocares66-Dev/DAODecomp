// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GRenderer.h"
#include "gfx/GFxStyles.h"
#include "gfx/GFxScale9Grid.h"
#include "gfx/GFxDisplayContext.h"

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
