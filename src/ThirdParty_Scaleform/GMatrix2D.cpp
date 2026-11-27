#include "gfx/GMatrix2D.h"
#include "gfx/GStd.h"

// SetInverse needs this body in the same TU for VC8's register allocation.
// The exe address is already annotated in GFx_block_00974000_2.cpp.
void GMatrix2D::SetIdentity()
{
    M_[0][0] = 1.0f;
    M_[0][1] = 0.0f;
    M_[0][2] = 0.0f;
    M_[1][0] = 0.0f;
    M_[1][2] = 0.0f;
    M_[1][1] = 1.0f;
}

static __forceinline Float Lerp(Float a, Float b, Float t)
{
    return a + (b - a) * t;
}

// FUNCTION: 0x009779D0
void GMatrix2D::SetLerp(const GMatrix2D& a, const GMatrix2D& b, Float t)
{
    M_[0][0] = Lerp(a.M_[0][0], b.M_[0][0], t);
    M_[1][0] = Lerp(a.M_[1][0], b.M_[1][0], t);
    M_[0][1] = Lerp(a.M_[0][1], b.M_[0][1], t);
    M_[1][1] = Lerp(a.M_[1][1], b.M_[1][1], t);
    M_[0][2] = Lerp(a.M_[0][2], b.M_[0][2], t);
    M_[1][2] = Lerp(a.M_[1][2], b.M_[1][2], t);
}

// FUNCTION: 0x00977A80
void GMatrix2D::Format(char* dst) const
{
    gfc_sprintf(dst, 0x200,
        "| %4.4f %4.4f %4.4f |\n| %4.4f %4.4f %4.4f |\n",
        static_cast<double>(M_[0][0]), static_cast<double>(M_[0][1]),
        static_cast<double>(M_[0][2] / 20.0f),
        static_cast<double>(M_[1][0]), static_cast<double>(M_[1][1]),
        static_cast<double>(M_[1][2] / 20.0f));
}

// FUNCTION: 0x00977AD0
void GMatrix2D::Transform(GPointF* out, const GPointF& v) const
{
    out->x = v.x * M_[0][0] + M_[0][1] * v.y + M_[0][2];
    out->y = M_[1][0] * v.x + M_[1][1] * v.y + M_[1][2];
}

// FUNCTION: 0x00977B00
void GMatrix2D::TransformVector(GPointF* out, const GPointF& v) const
{
    out->x = v.x * M_[0][0] + M_[0][1] * v.y;
    out->y = M_[1][1] * v.y + M_[1][0] * v.x;
}

// FUNCTION: 0x00977B30
GEXPORT void GMatrix2D::SetInverse(const GMatrix2D& m)
{
    float det = m.M_[0][0] * m.M_[1][1] - m.M_[1][0] * m.M_[0][1];
    if (det == 0.0f) {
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
    M_[0][2] = -(M_[0][0] * m.M_[0][2] + (*(volatile const float*)&M_[0][1]) * m.M_[1][2]);
    M_[1][2] = -(m.M_[1][2] * M_[1][1] + (*(volatile const float*)&M_[1][0]) * m.M_[0][2]);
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
GMatrix2D& GMatrix2D::Prepend(const GMatrix2D& m)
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
GMatrix2D& GMatrix2D::Append(const GMatrix2D& m)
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
void GMatrix2D::TransformByInverse(GPointF* out, const GPointF& v) const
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
