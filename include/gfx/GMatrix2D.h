#ifndef INC_GMATRIX2D_H
#define INC_GMATRIX2D_H

#include "GTypes.h"
#include "GTypes2DF.h"

#ifdef GFC_MATH_H
#include GFC_MATH_H
#else
#include <math.h>
#endif

#if defined(_XBOX)
XMGLOBALCONST XMVECTOR g_XMIdentityR0 = {1.0f, 0.0f, 0.0f, 0.0f};
XMGLOBALCONST XMVECTOR g_XMIdentityR1 = {0.0f, 1.0f, 0.0f, 0.0f};
XMGLOBALCONST XMVECTOR g_XMIdentityR2 = {0.0f, 0.0f, 1.0f, 0.0f};
XMGLOBALCONST XMVECTOR g_XMIdentityR3 = {0.0f, 0.0f, 0.0f, 1.0f};

XMFINLINE XMMATRIX XMLoadFloat2x4A(CONST FLOAT *pSource)
{
    XMMATRIX M;
    M.r[0] = __lvx(pSource, 0);
    M.r[1] = __lvx(pSource, 16);
    M.r[2] = g_XMIdentityR2;
    M.r[3] = g_XMIdentityR3;
    return M;
}

XMFINLINE VOID XMStoreFloat2x4A(FLOAT *pDestination, XMMATRIX M)
{
    __stvx(M.r[0], pDestination, 0);
    __stvx(M.r[1], pDestination, 16);
}

inline void Copy2Vector4(__vector4 *__restrict dst, const __vector4 *__restrict src)
{
    dst[0] = src[0];
    dst[1] = src[1];
}

#endif

class GMatrix2D;

#if defined(_XBOX)
_DECLSPEC_ALIGN_16_ struct XMMATRIX2X4
{
    union {
        Float M_[2][4];
        __vector4 r[2];
    };
};

XMFINLINE XMMATRIX2X4 XMMatrixMultiply(XMMATRIX2X4 M1, XMMATRIX2X4 M2)
{
    XMVECTOR M1S0, M1S1;
    XMVECTOR R0, R1;
    XMMATRIX2X4 Result;

    M1S0 = XMVectorSplatX(M1.r[0]);
    M1S1 = XMVectorSplatX(M1.r[1]);

    R0 = XMVectorMultiply(M1S0, M2.r[0]);
    R1 = XMVectorMultiply(M1S1, M2.r[0]);

    M1S0 = XMVectorSplatY(M1.r[0]);
    M1S1 = XMVectorSplatY(M1.r[1]);

    R0 = XMVectorMultiplyAdd(M1S0, M2.r[1], R0);
    R1 = XMVectorMultiplyAdd(M1S1, M2.r[1], R1);

    M1S0 = XMVectorSplatZ(M1.r[0]);
    M1S1 = XMVectorSplatZ(M1.r[1]);

    const XMVECTOR XMIdentityR2 = {0.0f, 0.0f, 1.0f, 0.0f};
    Result.r[0] = XMVectorMultiplyAdd(M1S0, XMIdentityR2, R0);
    Result.r[1] = XMVectorMultiplyAdd(M1S1, XMIdentityR2, R1);

    return Result;
}

#else
struct XMMATRIX2X4
{
    Float M_[2][3];
};
#endif

#if defined(_XBOX)
_DECLSPEC_ALIGN_16_
#endif
class GMatrix2D : public XMMATRIX2X4
{
#if defined(_XBOX)
    explicit GMatrix2D(const XMMATRIX2X4 &product) : XMMATRIX2X4(product)
    {
    }
#endif

  public:
#if defined(_XBOX)
    typedef GMatrix2D Param;
#else
    typedef GMatrix2D &Param;
#endif

    static GMatrix2D Identity;

    GINLINE GMatrix2D(); // identity

    GINLINE GMatrix2D(const GMatrix2D &m);

    GINLINE GMatrix2D(Float v0, Float v1, Float v2, Float v3, Float v4, Float v5);

    GINLINE void SetMatrix(const GMatrix2D &m);

    GINLINE void SetMatrix(Float v0, Float v1, Float v2, Float v3, Float v4, Float v5);

    GEXPORT void SetIdentity(); // 0x009779B0

    GEXPORT void SetInverse(const GMatrix2D &m); // 0x00977B30

    GINLINE GMatrix2D GetInverse() const;

    GEXPORT void SetLerp(const GMatrix2D &m1, const GMatrix2D &m2,
                         Float t); // 0x009779D0

    GINLINE void Reset();

    GEXPORT void Swap(GMatrix2D *pm); // inline; an out-of-line copy at 0x00402AB0

    GEXPORT GMatrix2D &Append(const GMatrix2D &m);  // 0x00977D50
    GEXPORT GMatrix2D &Prepend(const GMatrix2D &m); // 0x00977C90

    GINLINE void AppendScaling(Float scale);
    void AppendScaling(Float sx, Float sy);
    GINLINE void PrependScaling(Float scale);
    GINLINE void PrependScaling(Float sx, Float sy);

    GINLINE void AppendShearing(Float sh, Float sv);
    GINLINE void PrependShearing(Float sh, Float sv);

    GINLINE void AppendRotation(Float radians);
    GINLINE void PrependRotation(Float radians);

    GINLINE void AppendTranslation(Float sx, Float sy);
    GINLINE void PrependTranslation(Float sx, Float sy);

    GMatrix2D &SetParlToParl(const Float *src, const Float *dst);
    GMatrix2D &SetRectToParl(Float x1, Float y1, Float x2, Float y2, const Float *parl);
    GMatrix2D &SetParlToRect(const Float *parl, Float x1, Float y1, Float x2, Float y2);

    GINLINE GMatrix2D &Invert();

    GEXPORT bool IsValid() const; // 0x009778F0

    GEXPORT bool DoesFlip() const; // 0x00977BD0

    GEXPORT float GetDeterminant() const; // 0x00977C00

    GEXPORT float GetMaxScale() const; // 0x00977EA0

    GEXPORT float GetX() const; // 0x00977C20

    GEXPORT float GetY() const; // 0x00977C30

    GEXPORT Double GetXScale() const; // 0x00977C40

    GEXPORT Double GetYScale() const; // 0x00977C60

    GEXPORT Double GetRotation() const; // 0x00977C80

    GINLINE bool IsFreeRotation(Float epsilon = 1e-6f) const;

    GEXPORT void Transform(GPointF *result, const GPointF &p) const; // 0x00977AD0
    GINLINE GPointF Transform(const GPointF &p) const;
    GINLINE void Transform(Float *x, Float *y) const;

    GEXPORT void TransformVector(GPointF *result,
                                 const GPointF &p) const; // 0x00977B00

    GEXPORT void TransformByInverse(GPointF *result,
                                    const GPointF &p) const; // 0x00977E10
    GINLINE GPointF TransformByInverse(const GPointF &p) const;
    GINLINE void TransformByInverse(Float *x, Float *y) const;

    GEXPORT void EncloseTransform(GRectF *pr, const GRectF &r) const; // 0x00978020
    GINLINE GRectF EncloseTransform(const GRectF &r) const;

    GEXPORT void Format(char *pbuffer) const; // 0x00977A80

    GINLINE static GMatrix2D Translation(Float dx, Float dy);

    GINLINE static GMatrix2D Scaling(Float scale);
    GINLINE static GMatrix2D Scaling(Float sx, Float sy);

    GINLINE static GMatrix2D Shearing(Float sh, Float sv);

    GINLINE static GMatrix2D Rotation(Float radians);

    GINLINE void operator=(const GMatrix2D &m);
    GINLINE void operator*=(const GMatrix2D &m);

    GINLINE friend bool operator==(const GMatrix2D &m1, const GMatrix2D &m2);
    GINLINE friend bool operator!=(const GMatrix2D &m1, const GMatrix2D &m2);

    GINLINE friend GMatrix2D operator*(const GMatrix2D &m1, const GMatrix2D &m2);
    GINLINE friend const GPointF operator*(const GMatrix2D &m, const GPointF &pt);
    GINLINE friend const GRectF operator*(const GMatrix2D &m, const GRectF &r);
};

GINLINE GMatrix2D::GMatrix2D()
{
    SetIdentity();
}
GINLINE GMatrix2D::GMatrix2D(const GMatrix2D &m)
{
    SetMatrix(m);
}
GINLINE GMatrix2D::GMatrix2D(Float v0, Float v1, Float v2, Float v3, Float v4, Float v5)
{
    SetMatrix(v0, v1, v2, v3, v4, v5);
}

GINLINE void GMatrix2D::SetMatrix(const GMatrix2D &m)
{
#if defined(_XBOX)
    Copy2Vector4(&r[0], &m.r[0]);
#else
    M_[0][0] = m.M_[0][0];
    M_[0][1] = m.M_[0][1];
    M_[0][2] = m.M_[0][2];
    M_[1][0] = m.M_[1][0];
    M_[1][1] = m.M_[1][1];
    M_[1][2] = m.M_[1][2];
#endif
}

GINLINE void GMatrix2D::SetMatrix(Float v0, Float v1, Float v2, Float v3, Float v4, Float v5)
{
#if defined(_XBOX)
    r[0] = XMVectorSet(v0, v1, v4, 0.0f);
    r[1] = XMVectorSet(v2, v3, v5, 0.0f);
#else
    M_[0][0] = v0;
    M_[0][1] = v1;
    M_[0][2] = v4;
    M_[1][0] = v2;
    M_[1][1] = v3;
    M_[1][2] = v5;
#endif
}

GINLINE void GMatrix2D::Reset()
{
    SetIdentity();
}

GINLINE void GMatrix2D::Swap(GMatrix2D *pm)
{
#if defined(_XBOX)
    GTL::gswap(r[0], pm->r[0]);
    GTL::gswap(r[1], pm->r[1]);
#else
    GTL::gswap(M_[0][0], pm->M_[0][0]);
    GTL::gswap(M_[0][1], pm->M_[0][1]);
    GTL::gswap(M_[0][2], pm->M_[0][2]);
    GTL::gswap(M_[1][0], pm->M_[1][0]);
    GTL::gswap(M_[1][1], pm->M_[1][1]);
    GTL::gswap(M_[1][2], pm->M_[1][2]);
#endif
}

GINLINE GMatrix2D &GMatrix2D::Invert()
{
    SetInverse(GMatrix2D(*this));
    return *this;
}
GINLINE GMatrix2D GMatrix2D::GetInverse() const
{
    GMatrix2D m;
    m.SetInverse(*this);
    return m;
}
GINLINE GPointF GMatrix2D::Transform(const GPointF &p) const
{
    GPointF pt;
    Transform(&pt, p);
    return pt;
}

GINLINE GPointF GMatrix2D::TransformByInverse(const GPointF &p) const
{
    GPointF pt;
    TransformByInverse(&pt, p);
    return pt;
}

GINLINE void GMatrix2D::Transform(Float *x, Float *y) const
{
    Float tx = *x;
    Float ty = *y;
    *x = M_[0][0] * tx + M_[0][1] * ty + M_[0][2];
    *y = M_[1][0] * tx + M_[1][1] * ty + M_[1][2];
}

GINLINE void GMatrix2D::TransformByInverse(Float *x, Float *y) const
{
    GMatrix2D(*this).Invert().Transform(x, y);
}

GINLINE GRectF GMatrix2D::EncloseTransform(const GRectF &r) const
{
    GRectF d;
    EncloseTransform(&d, r);
    return d;
}

GINLINE GMatrix2D GMatrix2D::Translation(Float dx, Float dy)
{
    return GMatrix2D(1.0, 0.0, 0.0, 1.0, dx, dy);
}
GINLINE GMatrix2D GMatrix2D::Scaling(Float s)
{
    return GMatrix2D(s, 0.0, 0.0, s, 0.0, 0.0);
}
GINLINE GMatrix2D GMatrix2D::Scaling(Float sx, Float sy)
{
    return GMatrix2D(sx, 0.0, 0.0, sy, 0.0, 0.0);
}
GINLINE GMatrix2D GMatrix2D::Shearing(Float sh, Float sv)
{
    return GMatrix2D(1.0, tanf(sv), tanf(sh), 1.0, 0.0, 0.0);
}
GINLINE GMatrix2D GMatrix2D::Rotation(Float r)
{
    Float cosa = cosf(r);
    Float sina = sinf(r);
    return GMatrix2D(cosa, -sina, sina, cosa, 0.0, 0.0);
}

GINLINE void GMatrix2D::PrependScaling(Float sxArg, Float syArg)
{
    Prepend(Scaling(sxArg, syArg));
}

GINLINE void GMatrix2D::PrependScaling(Float scale)
{
    return PrependScaling(scale, scale);
}

GINLINE void GMatrix2D::AppendScaling(Float sx, Float sy)
{
#if defined(_XBOX)
    r[0] = r[0] * sx;
    r[1] = r[1] * sy;
#else
    M_[0][0] *= sx;
    M_[0][1] *= sx;
    M_[0][2] *= sx;
    M_[1][0] *= sy;
    M_[1][1] *= sy;
    M_[1][2] *= sy;
#endif
}

GINLINE void GMatrix2D::AppendScaling(Float scale)
{
    return AppendScaling(scale, scale);
}

GINLINE void GMatrix2D::PrependShearing(Float sh, Float sv)
{
    Prepend(Shearing(sh, sv));
}

GINLINE void GMatrix2D::AppendShearing(Float sh, Float sv)
{
    Append(Shearing(sh, sv));
}

GINLINE void GMatrix2D::PrependRotation(Float radians)
{
    Prepend(Rotation(radians));
}

GINLINE void GMatrix2D::AppendRotation(Float radians)
{
    Append(Rotation(radians));
}

GINLINE void GMatrix2D::PrependTranslation(Float dx, Float dy)
{
    M_[0][2] += M_[0][0] * dx + M_[0][1] * dy;
    M_[1][2] += M_[1][0] * dx + M_[1][1] * dy;
}

GINLINE void GMatrix2D::AppendTranslation(Float dx, Float dy)
{
    M_[0][2] += dx;
    M_[1][2] += dy;
}

GINLINE bool GMatrix2D::IsFreeRotation(Float epsilon) const
{
    GMatrix2D mat2(*this);
    mat2.M_[0][2] = 0;
    mat2.M_[1][2] = 0;
    GPointF p10 = mat2.Transform(GPointF(1, 0));
    return fabsf(p10.x) > epsilon && fabsf(p10.y) > epsilon;
}

GINLINE bool operator==(const GMatrix2D &m1, const GMatrix2D &m2)
{
    return (m1.M_[0][0] == m2.M_[0][0]) && (m1.M_[0][1] == m2.M_[0][1]) && (m1.M_[0][2] == m2.M_[0][2]) &&
           (m1.M_[1][0] == m2.M_[1][0]) && (m1.M_[1][1] == m2.M_[1][1]) && (m1.M_[1][2] == m2.M_[1][2]);
}

GINLINE bool operator!=(const GMatrix2D &m1, const GMatrix2D &m2)
{
    return (m1.M_[0][0] != m2.M_[0][0]) || (m1.M_[0][1] != m2.M_[0][1]) || (m1.M_[0][2] != m2.M_[0][2]) ||
           (m1.M_[1][0] != m2.M_[1][0]) || (m1.M_[1][1] != m2.M_[1][1]) || (m1.M_[1][2] != m2.M_[1][2]);
}

GINLINE void GMatrix2D::operator=(const GMatrix2D &m)
{
    SetMatrix(m);
}
GINLINE void GMatrix2D::operator*=(const GMatrix2D &m)
{
    Prepend(m);
}

GINLINE GMatrix2D operator*(const GMatrix2D &m1, const GMatrix2D &m2)
{
#if defined(_XBOX)
    return GMatrix2D(XMMatrixMultiply(m1, m2));
#else
    GMatrix2D nm(m1);
    nm.Prepend(m2);
    return nm;
#endif
}
GINLINE const GPointF operator*(const GMatrix2D &m, const GPointF &pt)
{
    return m.Transform(pt);
}
GINLINE const GRectF operator*(const GMatrix2D &m, const GRectF &r)
{
    return m.EncloseTransform(r);
}

#endif
