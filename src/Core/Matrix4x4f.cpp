#include "PCH/CorePCH.h"
#include "Math/Matrix4x4f.h"
#include "Quaternion.h"
#include "Endian.h"
#include "Math/Vector3f.h"
#include <dao_x87.h>
#include <math.h>
#include <string.h>

extern const float g_zeroMatrix4x4[16] = {};

// The original object 0x004D3360..0x004D4210 (tools/tu_map.py;
// dev/2026-11-24-tu-restore-2.md): Math::Matrix4x4f members with Gff4's two
// matrix byte-swappers, in the exe's order. Its STL COMDATs
// (basic_ostream::flush, sentry) come from the headers.

// FUNCTION: 0x004D3360
Math::Matrix4x4f &Math::Matrix4x4f::operator=(const float *src)
{
    memcpy(this, src, sizeof(Matrix4x4f));
    return *this;
}

namespace Gff4
{
// FUNCTION: 0x004D3380
void __fastcall SwapMatrix4x4f(void *data)
{
    Endian::SwapDWordArray(data, 0x10);
}

// FUNCTION: 0x004D3390
void SwapMatrix4x4fArray(void *data, int count)
{
    if (count > 0)
    {
        char *p = static_cast<char *>(data);
        do
        {
            SwapMatrix4x4f(p);
            p += sizeof(Math::Matrix4x4f);
            --count;
        } while (count != 0);
    }
}
} // namespace Gff4

// The source at 0x00AF0DF8 is only 8-byte aligned. The float-array
// assignment copies it without requiring an aligned matrix load.
static inline Math::Matrix4x4f ZeroMatrix()
{
    Math::Matrix4x4f result;
    result = g_zeroMatrix4x4;
    return result;
}

// FUNCTION: 0x004D33C0
Math::Matrix4x4f *Math::Matrix4x4f::GetZero(void)
{
    static Matrix4x4f s_zero = ZeroMatrix();
    return &s_zero;
}

// FUNCTION: 0x004D33F0
Quaternion *Math::Matrix4x4f::ToQuaternion(Quaternion *out, float scale)
{
    int next[3];
    float q[4];
    float A[9];
    float M[16];
    memcpy(M, m, sizeof(M));
    float inv = 1.0f / scale;
    next[0] = 1;
    next[1] = 2;
    next[2] = 0;
    M[0] = M[0] * inv;
    M[1] = M[1] * inv;
    M[2] = M[2] * inv;
    M[4] = M[4] * inv;
    M[5] = M[5] * inv;
    M[6] = M[6] * inv;
    M[8] = M[8] * inv;
    M[9] = M[9] * inv;
    M[10] = M[10] * inv;
    A[0] = M[0];
    A[3] = M[1];
    A[6] = M[2];
    A[1] = M[4];
    A[4] = M[5];
    A[7] = M[6];
    A[2] = M[8];
    A[5] = M[9];
    A[8] = M[10];

    float tr = (M[5] + M[0]) + M[10];
    if (tr > 0.0)
    {
        float s = (float)sqrt(1.0 + (double)tr);
        out->w = (float)(s * 0.5);
        float f = (float)(0.5 / s);
        out->x = (M[9] - M[6]) * f;
        out->y = (M[2] - M[8]) * f;
        out->z = (M[4] - M[1]) * f;
        return out;
    }
    int i = (M[5] > M[0]) ? 1 : 0;
    if (A[i * 4] < M[10])
        i = 2;
    int j = next[i];
    int k = next[j];
    float s = (float)sqrt(1.0 + (double)(A[i * 4] - (A[k * 4] + A[j * 4])));
    q[i] = (float)(s * 0.5);
    if (s != 0.0f)
        s = (float)(0.5 / s);
    float f = s;
    q[3] = (A[j * 3 + k] - A[k * 3 + j]) * f;
    q[j] = (A[i * 3 + j] + A[j * 3 + i]) * f;
    q[k] = (A[i * 3 + k] + A[k * 3 + i]) * f;
    out->x = q[0];
    out->y = q[1];
    out->z = q[2];
    out->w = q[3];
    return out;
}

// FUNCTION: 0x004D3650
Math::Matrix4x4f *__cdecl Math::Matrix4x4f::OrthoOffCenterLH(Matrix4x4f *out, float l, float r, float b, float t,
                                                             float zn, float zf)
{
    memset(out, 0, sizeof(*out));
    out->m00 = 2.0 / (r - l);
    out->m11 = 2.0 / (t - b);
    out->m22 = 1.0 / (zf - zn);
    out->m03 = -((l + r) / (r - l));
    out->m13 = -((b + t) / (b - t));
    out->m23 = -zn / (zf - zn);
    out->m33 = 1.0;
    return out;
}

// FUNCTION: 0x004D36E0
void Math::Matrix4x4f::SetRow(unsigned int row, const Vector4f &v)
{
    float *d = &this->Floats()[row * 4];
    d[0] = v.x;
    d[1] = v.y;
    d[2] = v.z;
    d[3] = v.w;
}

// FUNCTION: 0x004D3730
Math::Vector4f *__cdecl Math::Matrix4x4f::MultiplyVector4(Vector4f *out, const Matrix4x4f &matrix,
                                                          const Vector4f &input)
{
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    out->w = 1.0f;
    Vector4f product;
    product.v = _mm_mul_ps(matrix.row[0], input.v);
    out->x = product.x + product.y + product.z + product.w;
    product.v = _mm_mul_ps(matrix.row[1], input.v);
    out->y = product.x + product.y + product.z + product.w;
    product.v = _mm_mul_ps(matrix.row[2], input.v);
    out->z = product.x + product.y + product.z + product.w;
    product.v = _mm_mul_ps(matrix.row[3], input.v);
    out->w = product.x + product.y + product.z + product.w;
    return out;
}

// FUNCTION: 0x004D37E0
Math::Matrix4x4f *Math::Matrix4x4f::Transpose(Matrix4x4f *out) const
{
    const float *s = m + 8;
    float *d = out->m + 2;
    int i = 4;
    Vector3f t;
    while (i != 0)
    {
        d[-2] = s[-8];
        d[-1] = s[-4];
        d[0] = s[0];
        d[1] = s[4];
        d += 4;
        s += 1;
        --i;
    }
    return out;
}

// FUNCTION: 0x004D3830
Math::Matrix4x4f *Math::Matrix4x4f::InverseRigid(Matrix4x4f *out)
{
    Vector4f t;
    t.x = -row0.w;
    t.y = -row1.w;
    t.z = -row2.w;
    t.w = 1.0f;
    Transpose(out);
    Matrix4x4f *m = out;
    Vector4f p;
    p.v = _mm_mul_ps(_mm_load_ps(&t.x), _mm_load_ps(&out->row0.x));
    out->row0.w = p.x + p.y + p.z + p.w;
    p.v = _mm_mul_ps(t.v, _mm_load_ps(&out->row1.x));
    out->row1.w = p.x + p.y + p.z + p.w;
    p.v = _mm_mul_ps(_mm_load_ps(&t.x), _mm_load_ps(&out->row2.x));
    out->row2.w = p.x + p.y + p.z + p.w;
    m->row3.x = 0.0f;
    m->row3.y = 0.0f;
    m->row3.z = 0.0f;
    return out;
}

// FUNCTION: 0x004D38E0
Math::Matrix4x4f *Math::Matrix4x4f::GetIdentity(void)
{
    static Matrix4x4f s_identity;
    static bool s_built;
    if (!s_built)
    {
        memset(&s_identity, 0, sizeof(s_identity));
        s_identity.m00 = 1.0f;
        s_identity.m11 = 1.0f;
        s_identity.m22 = 1.0f;
        s_identity.m33 = 1.0f;
        s_built = true;
    }
    return &s_identity;
}

// FUNCTION: 0x004D3940
void __cdecl Math::Matrix4x4f::FromQuaternion(float *out, const float *quaternion)
{
    float x = quaternion[0];
    float y = quaternion[1];
    float z = quaternion[2];
    float w = quaternion[3];
    float sw = w * w;
    float sx = x * x;
    float sy = y * y;
    float sz = z * z;
    out[0] = (((sx + sw) - sy) - sz);
    double xy2 = x * 2.0 * y;
    double w2 = w * 2.0;
    out[1] = (float)(xy2 - z * w2);
    double yw2 = y * w2;
    double zx2 = x * 2.0 * z;
    out[2] = (float)(zx2 + yw2);
    out[3] = 0.0f;
    out[4] = (float)(z * w2 + xy2);
    double t = sw - sx;
    out[5] = (float)((t + sy) - sz);
    double yz2 = (y * 2.0f) * z;
    double xw2 = x * w2;
    out[6] = (float)(yz2 - xw2);
    out[7] = 0.0f;
    out[8] = (float)(zx2 - yw2);
    out[9] = (float)(xw2 + yz2);
    out[10] = (float)((t - sy) + sz);
    out[11] = 0.0f;
    out[12] = 0.0f;
    out[13] = 0.0f;
    out[14] = 0.0f;
    out[15] = 1.0f;
}

// FUNCTION: 0x004D3A60
Math::Matrix4x4f *__cdecl Math::Matrix4x4f::PerspectiveFovRH(Matrix4x4f *out, float fovY, float aspect, float zn,
                                                             float zf)
{
    fovY = (float)(fovY * 0.5);
    fovY = tan(fovY);
    float cot = 1.0f / fovY;
    memset(out, 0, sizeof(*out));
    out->m00 = cot / aspect;
    out->m11 = cot;
    out->m22 = zf / (zn - zf);
    out->m32 = -1.0f;
    out->m23 = (zn * zf) / (zn - zf);
    return out;
}

// FUNCTION: 0x004D3AE0
Math::Matrix4x4f *__cdecl Math::Matrix4x4f::FromScale(Matrix4x4f *out, float *scale)
{
    Matrix4x4f *id = GetIdentity();
    *out = *id;
    out->m00 = scale[0];
    out->m11 = scale[1];
    out->m22 = scale[2];
    return out;
}

// FUNCTION: 0x004D3B30
Math::Matrix4x4f *__cdecl Math::Matrix4x4f::FromTranslation(Matrix4x4f *out, const float *translation)
{
    *out = *GetIdentity();
    out->m03 = translation[0];
    out->m13 = translation[1];
    out->m23 = translation[2];
    return out;
}

// FUNCTION: 0x004D3B80
Math::Matrix4x4f Math::Matrix4x4f::TranslationFromVector4(const Vector4f &v)
{
    Matrix4x4f m(GetIdentity()->m);
    float *f = m.m;
    f[3] = v.x / v.w;
    f[7] = v.y / v.w;
    f[11] = v.z / v.w;
    return m;
}

// FUNCTION: 0x004D3BD0
Math::Matrix4x4f *__cdecl Math::Matrix4x4f::FromAxisAngle(Matrix4x4f *out, const float *axis, float angle)
{
    float s;
    float c;
    DAO_SinCos(angle, &s, &c);
    float t = 1.0f - c;
    float x = axis[0];
    float y = axis[1];
    float z = axis[2];
    out->m00 = (c + t * (float)(x * x));
    double xyt = (double)(y * (t * x));
    double zs = (double)(z * s);
    out->m10 = (float)(xyt + zs);
    double xzt = (double)(z * (t * x));
    double ys = (double)(y * s);
    out->m20 = (float)(xzt - ys);
    out->m30 = 0.0f;
    out->m01 = (float)(xyt - zs);
    out->m11 = (c + t * (float)(y * y));
    out->m21 = (x * s + y * t * z);
    out->m31 = 0.0f;
    out->m02 = (float)(xzt + ys);
    out->m12 = (y * t * z - x * s);
    out->m22 = (c + t * (float)(z * z));
    out->m32 = 0.0f;
    out->m03 = 0.0f;
    out->m13 = 0.0f;
    out->m23 = 0.0f;
    out->m33 = 1.0f;
    return out;
}

// FUNCTION: 0x004D3D00
void __cdecl Math::Matrix4x4f::FromQuaternionTranslation(float *out, float *q, float *t)
{
    float x = q[0];
    float y = q[1];
    float z = q[2];
    float w = q[3];
    float sw = w * w;
    float sx = x * x;
    float sy = y * y;
    float sz = z * z;
    out[0] = (((sx + sw) - sy) - sz);
    double xy2 = x * 2.0 * y;
    double w2 = w * 2.0;
    out[1] = (float)(xy2 - z * w2);
    double yw2 = y * w2;
    double zx2 = x * 2.0 * z;
    out[2] = (float)(zx2 + yw2);
    out[4] = (float)(z * w2 + xy2);
    double wwxx = sw - sx;
    out[5] = (float)((wwxx + sy) - sz);
    double yz2 = (y * 2.0f) * z;
    double xw2 = x * w2;
    out[6] = (float)(yz2 - xw2);
    out[8] = (float)(zx2 - yw2);
    out[9] = (float)(xw2 + yz2);
    out[10] = (float)((wwxx - sy) + sz);
    out[12] = 0.0f;
    out[13] = 0.0f;
    out[14] = 0.0f;
    out[3] = t[0];
    out[7] = t[1];
    out[11] = t[2];
    out[15] = 1.0f;
}

// FUNCTION: 0x004D3E30
Math::Matrix4x4f *__cdecl Math::Matrix4x4f::FromQuaternionTranslationScale(Matrix4x4f *out, const float *q,
                                                                           const float *translation, const float *scale)
{
    float *o = out->Floats();
    float x = q[0];
    float y = q[1];
    float z = q[2];
    float w = q[3];
    float sw = w * w;
    float sx = x * x;
    float sy = y * y;
    float sz = z * z;
    o[0] = (((sx + sw) - sy) - sz) * scale[0];
    double xy2 = x * 2.0 * y;
    double w2 = w * 2.0;
    o[1] = (float)((xy2 - z * w2) * scale[1]);
    double yw2 = y * w2;
    double zx2 = x * 2.0 * z;
    o[2] = (float)((zx2 + yw2) * scale[2]);
    o[4] = (float)((z * w2 + xy2) * scale[0]);
    double wwxx = sw - sx;
    o[5] = (float)(((wwxx + sy) - sz) * scale[1]);
    double yz2 = (y * 2.0f) * z;
    double xw2 = x * w2;
    o[6] = (float)((yz2 - xw2) * scale[2]);
    o[8] = (float)((zx2 - yw2) * scale[0]);
    o[9] = (float)((xw2 + yz2) * scale[1]);
    o[10] = (float)(((wwxx - sy) + sz) * scale[2]);
    o[12] = 0.0f;
    o[13] = 0.0f;
    o[14] = 0.0f;
    o[3] = translation[0];
    o[7] = translation[1];
    o[11] = translation[2];
    o[15] = 1.0f;
    return out;
}

// FUNCTION: 0x004D3F80
Math::Matrix4x4f *Math::Matrix4x4f::InverseScaled(Matrix4x4f *out, const Vector4f &scale)
{
    Matrix4x4f tmp;
    float sx = 1.0f / scale.x;
    float sy = 1.0f / scale.y;
    float sz = 1.0f / scale.z;
    for (int i = 0; i < 4; ++i)
        out->row[i] = row[i];
    out->m00 = out->m00 * sx;
    out->m11 = out->m11 * sy;
    out->m22 = sz * out->m22;
    Matrix4x4f *r = out->InverseRigid(&tmp);
    for (int i = 0; i < 4; ++i)
        out->row[i] = r->row[i];
    out->m00 = out->m00 * sx;
    out->m11 = out->m11 * sy;
    out->m22 = out->m22 * sz;
    out->m03 = out->m03 * sx;
    out->m13 = out->m13 * sy;
    out->m23 = out->m23 * sz;
    return out;
}
