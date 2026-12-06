// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GMatrix2D.h"
#include "gfx/GStd.h"

namespace
{
template <class T> __forceinline T Min(T a, T b)
{
    return a < b ? a : b;
}

template <class T> __forceinline T Max(T a, T b)
{
    return a < b ? b : a;
}

} // namespace
// SetInverse needs this body in the same TU for VC8's register allocation.

// From src/ThirdParty_Scaleform/0x009778F0_GMatrix2D_IsValid.cpp
// FUNCTION: 0x009778F0
bool GMatrix2D::IsValid() const
{
    return -3.4028234663852886e+38 <= M_[0][0] && M_[0][0] <= 3.4028234663852886e+38 &&
           -3.4028234663852886e+38 <= M_[0][1] && M_[0][1] <= 3.4028234663852886e+38 &&
           -3.4028234663852886e+38 <= M_[0][2] && M_[0][2] <= 3.4028234663852886e+38 &&
           -3.4028234663852886e+38 <= M_[1][0] && M_[1][0] <= 3.4028234663852886e+38 &&
           -3.4028234663852886e+38 <= M_[1][1] && M_[1][1] <= 3.4028234663852886e+38 &&
           -3.4028234663852886e+38 <= M_[1][2] && M_[1][2] <= 3.4028234663852886e+38;
}

static __forceinline Float Lerp(Float a, Float b, Float t)
{
    return a + (b - a) * t;
}

// FUNCTION: 0x009779B0
void GMatrix2D::SetIdentity()
{
    M_[0][0] = 1.0f;
    M_[0][1] = 0.0f;
    M_[0][2] = 0.0f;
    M_[1][0] = 0.0f;
    M_[1][2] = 0.0f;
    M_[1][1] = 1.0f;
}

// FUNCTION: 0x009779D0
void GMatrix2D::SetLerp(const GMatrix2D &a, const GMatrix2D &b, Float t)
{
    M_[0][0] = Lerp(a.M_[0][0], b.M_[0][0], t);
    M_[1][0] = Lerp(a.M_[1][0], b.M_[1][0], t);
    M_[0][1] = Lerp(a.M_[0][1], b.M_[0][1], t);
    M_[1][1] = Lerp(a.M_[1][1], b.M_[1][1], t);
    M_[0][2] = Lerp(a.M_[0][2], b.M_[0][2], t);
    M_[1][2] = Lerp(a.M_[1][2], b.M_[1][2], t);
}

// FUNCTION: 0x00977A80
void GMatrix2D::Format(char *dst) const
{
    gfc_sprintf(dst, 0x200, "| %4.4f %4.4f %4.4f |\n| %4.4f %4.4f %4.4f |\n", static_cast<double>(M_[0][0]),
                static_cast<double>(M_[0][1]), static_cast<double>(M_[0][2] / 20.0f), static_cast<double>(M_[1][0]),
                static_cast<double>(M_[1][1]), static_cast<double>(M_[1][2] / 20.0f));
}

// FUNCTION: 0x00977AD0
void GMatrix2D::Transform(GPointF *out, const GPointF &v) const
{
    out->x = v.x * M_[0][0] + M_[0][1] * v.y + M_[0][2];
    out->y = M_[1][0] * v.x + M_[1][1] * v.y + M_[1][2];
}

// FUNCTION: 0x00977B00
void GMatrix2D::TransformVector(GPointF *out, const GPointF &v) const
{
    out->x = v.x * M_[0][0] + M_[0][1] * v.y;
    out->y = M_[1][1] * v.y + M_[1][0] * v.x;
}

// FUNCTION: 0x00977B30
GEXPORT void GMatrix2D::SetInverse(const GMatrix2D &m)
{
    float det = m.M_[0][0] * m.M_[1][1] - m.M_[1][0] * m.M_[0][1];
    if (det == 0.0f)
    {
        SetIdentity();
        M_[0][2] = -m.M_[0][2];
        M_[1][2] = -m.M_[1][2];
        return;
    }
    det = 1.0f / det;
    M_[0][0] = det * m.M_[1][1];
    M_[1][1] = m.M_[0][0] * det;
    M_[0][1] = -m.M_[0][1] * det;
    M_[1][0] = -m.M_[1][0] * det;
    M_[0][2] = -(M_[0][0] * m.M_[0][2] + (*(volatile const float *)&M_[0][1]) * m.M_[1][2]);
    M_[1][2] = -(m.M_[1][2] * M_[1][1] + (*(volatile const float *)&M_[1][0]) * m.M_[0][2]);
}

// FUNCTION: 0x00977BD0
bool GMatrix2D::DoesFlip() const
{
    Float determinant = M_[1][1] * M_[0][0] - M_[1][0] * M_[0][1];
    return determinant < 0.0f;
}

// FUNCTION: 0x00977C00
float GMatrix2D::GetDeterminant() const
{
    return M_[1][1] * M_[0][0] - M_[1][0] * M_[0][1];
}

// FUNCTION: 0x00977C20
float GMatrix2D::GetX() const
{
    return M_[0][2];
}

// FUNCTION: 0x00977C30
float GMatrix2D::GetY() const
{
    return M_[1][2];
}

// FUNCTION: 0x00977C40
Double GMatrix2D::GetXScale() const
{
    return sqrt(static_cast<Double>(M_[1][0] * M_[1][0] + M_[0][0] * M_[0][0]));
}

// FUNCTION: 0x00977C60
Double GMatrix2D::GetYScale() const
{
    Double yy = M_[1][1];
    Double xy = M_[0][1];
    return sqrt(xy * xy + yy * yy);
}

// FUNCTION: 0x00977C80
Double GMatrix2D::GetRotation() const
{
    return atan2(static_cast<Double>(M_[1][0]), static_cast<Double>(M_[0][0]));
}

// FUNCTION: 0x00977C90
GMatrix2D &GMatrix2D::Prepend(const GMatrix2D &m)
{
    GMatrix2D original(*this);
    M_[0][0] = original.M_[0][0] * m.M_[0][0] + original.M_[0][1] * m.M_[1][0];
    M_[1][0] = original.M_[1][0] * m.M_[0][0] + original.M_[1][1] * m.M_[1][0];
    M_[0][1] = original.M_[0][1] * m.M_[1][1] + original.M_[0][0] * m.M_[0][1];
    M_[1][1] = original.M_[1][1] * m.M_[1][1] + original.M_[1][0] * m.M_[0][1];
    M_[0][2] = original.M_[0][1] * m.M_[1][2] + original.M_[0][0] * m.M_[0][2] + original.M_[0][2];
    M_[1][2] = original.M_[1][1] * m.M_[1][2] + original.M_[1][0] * m.M_[0][2] + original.M_[1][2];
    return *this;
}

// FUNCTION: 0x00977D50
GMatrix2D &GMatrix2D::Append(const GMatrix2D &m)
{
    XMMATRIX2X4 original;
    original.M_[0][0] = M_[0][0];
    original.M_[0][1] = M_[0][1];
    original.M_[0][2] = M_[0][2];
    original.M_[1][0] = M_[1][0];
    original.M_[1][1] = M_[1][1];
    original.M_[1][2] = M_[1][2];
    M_[0][0] = original.M_[1][0] * m.M_[0][1] + original.M_[0][0] * m.M_[0][0];
    M_[1][0] = original.M_[1][0] * m.M_[1][1] + original.M_[0][0] * m.M_[1][0];
    M_[0][1] = original.M_[1][1] * m.M_[0][1] + original.M_[0][1] * m.M_[0][0];
    M_[1][1] = original.M_[1][1] * m.M_[1][1] + original.M_[0][1] * m.M_[1][0];
    M_[0][2] = original.M_[1][2] * m.M_[0][1] + original.M_[0][2] * m.M_[0][0] + m.M_[0][2];
    M_[1][2] = original.M_[1][2] * m.M_[1][1] + original.M_[0][2] * m.M_[1][0] + m.M_[1][2];
    return *this;
}

// FUNCTION: 0x00977E10
void GMatrix2D::TransformByInverse(GPointF *out, const GPointF &v) const
{
    GMatrix2D inverse(*this);
    inverse.SetInverse(GMatrix2D(inverse));
    inverse.Transform(out, v);
}

// FUNCTION: 0x00977EA0
GEXPORT float GMatrix2D::GetMaxScale() const
{
    float fVar1 = M_[0][0] * M_[0][0] + M_[1][0] * M_[1][0];
    float fVar2 = M_[0][1] * M_[0][1] + M_[1][1] * M_[1][1];
    float fVar3 = fVar2 < fVar1 ? fVar1 : fVar2;
    return sqrtf(fVar3);
}

// FUNCTION: 0x00977F00
GMatrix2D &GMatrix2D::SetParlToParl(const Float *src, const Float *dst)
{
    const Float x = src[4] - src[0];
    const Float y = src[3] - src[1];
    const Float z = src[5] - src[1];
    const Float u = src[0];
    const Float v = src[1];
    M_[0][0] = src[2] - src[0];
    M_[0][1] = x;
    M_[0][2] = u;
    M_[1][0] = y;
    M_[1][1] = z;
    M_[1][2] = v;

    GMatrix2D target(*this);
    target.M_[0][0] = dst[2] - dst[0];
    target.M_[0][1] = dst[4] - dst[0];
    target.M_[0][2] = dst[0];
    target.M_[1][0] = dst[3] - dst[1];
    target.M_[1][1] = dst[5] - dst[1];
    target.M_[1][2] = dst[1];

    GMatrix2D source(*this);
    SetInverse(source);
    Append(target);
    return *this;
}

// FUNCTION: 0x00977FE0
GMatrix2D &GMatrix2D::SetRectToParl(Float x1, Float y1, Float x2, Float y2, const Float *dst)
{
    Float corners[6];
    corners[0] = x1;
    corners[1] = y1;
    corners[2] = x2;
    corners[4] = x2;
    corners[3] = y1;
    corners[5] = y2;
    return SetParlToParl(corners, dst);
}

// FUNCTION: 0x00978020
void GMatrix2D::EncloseTransform(GRectF *out, const GRectF &rect) const
{
    GPointF point, topLeft, topRight, bottomRight, bottomLeft;
    point.x = rect.Left;
    point.y = rect.Top;
    Transform(&topLeft, point);
    point.x = rect.Right;
    point.y = rect.Top;
    Transform(&topRight, point);
    point.x = rect.Right;
    point.y = rect.Bottom;
    Transform(&bottomRight, point);
    point.x = rect.Left;
    point.y = rect.Bottom;
    Transform(&bottomLeft, point);

    out->Left = topLeft.x;
    out->Top = topLeft.y;
    out->Right = topLeft.x;
    out->Bottom = topLeft.y;
    out->Left = Min(out->Left, topRight.x);
    out->Top = Min(out->Top, topRight.y);
    out->Right = Max(topRight.x, out->Right);
    out->Bottom = Max(topRight.y, out->Bottom);
    out->Left = Min(out->Left, bottomRight.x);
    out->Top = Min(out->Top, bottomRight.y);
    out->Right = Max(bottomRight.x, out->Right);
    out->Bottom = Max(bottomRight.y, out->Bottom);
    out->Left = Min(out->Left, bottomLeft.x);
    out->Top = Min(out->Top, bottomLeft.y);
    out->Right = Max(bottomLeft.x, out->Right);
    out->Bottom = Max(bottomLeft.y, out->Bottom);
}

GMatrix2D GMatrix2D::Identity;

// FUNCTION: 0x00402AB0 GMatrix2D::Swap
