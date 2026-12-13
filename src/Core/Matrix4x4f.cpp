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
    float rotation[3][3];
    float scaled[4][4];
    memcpy(scaled, m, sizeof(scaled));
    float inverseScale = 1.0f / scale;
    next[0] = 1;
    next[1] = 2;
    next[2] = 0;

    scaled[0][0] *= inverseScale;
    scaled[0][1] *= inverseScale;
    scaled[0][2] *= inverseScale;
    scaled[1][0] *= inverseScale;
    scaled[1][1] *= inverseScale;
    scaled[1][2] *= inverseScale;
    scaled[2][0] *= inverseScale;
    scaled[2][1] *= inverseScale;
    scaled[2][2] *= inverseScale;

    // The diagonal fallback indexes the transposed 3x3 rotation by its largest axis.
    rotation[0][0] = scaled[0][0];
    rotation[1][0] = scaled[0][1];
    rotation[2][0] = scaled[0][2];
    rotation[0][1] = scaled[1][0];
    rotation[1][1] = scaled[1][1];
    rotation[2][1] = scaled[1][2];
    rotation[0][2] = scaled[2][0];
    rotation[1][2] = scaled[2][1];
    rotation[2][2] = scaled[2][2];

    float trace = (scaled[1][1] + scaled[0][0]) + scaled[2][2];
    if (trace > 0.0)
    {
        float s = sqrt(1.0 + trace);
        out->w = s * 0.5;
        float f = 0.5 / s;
        out->x = (scaled[2][1] - scaled[1][2]) * f;
        out->y = (scaled[0][2] - scaled[2][0]) * f;
        out->z = (scaled[1][0] - scaled[0][1]) * f;
        return out;
    }
    int i = (scaled[1][1] > scaled[0][0]) ? 1 : 0;
    if (rotation[i][i] < scaled[2][2])
        i = 2;
    int j = next[i];
    int k = next[j];
    float s = sqrt(1.0 + (rotation[i][i] - (rotation[k][k] + rotation[j][j])));
    q[i] = s * 0.5;
    if (s != 0.0f)
        s = 0.5 / s;
    q[3] = (rotation[j][k] - rotation[k][j]) * s;
    q[j] = (rotation[i][j] + rotation[j][i]) * s;
    q[k] = (rotation[i][k] + rotation[k][i]) * s;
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
    Vector4f translation;
    translation.x = -row0.w;
    translation.y = -row1.w;
    translation.z = -row2.w;
    translation.w = 1.0f;
    Transpose(out);
    Row &lastRow = out->row3;
    Vector4f product;
    product.v = _mm_mul_ps(_mm_load_ps(&translation.x), _mm_load_ps(&out->row0.x));
    out->row0.w = product.x + product.y + product.z + product.w;
    product.v = _mm_mul_ps(translation.v, _mm_load_ps(&out->row1.x));
    out->row1.w = product.x + product.y + product.z + product.w;
    product.v = _mm_mul_ps(_mm_load_ps(&translation.x), _mm_load_ps(&out->row2.x));
    out->row2.w = product.x + product.y + product.z + product.w;
    lastRow.x = 0.0f;
    lastRow.y = 0.0f;
    lastRow.z = 0.0f;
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
    out[0] = ((sx + sw) - sy) - sz;
    double xy2 = x * 2.0 * y;
    double w2 = w * 2.0;
    out[1] = xy2 - z * w2;
    double yw2 = y * w2;
    double zx2 = x * 2.0 * z;
    out[2] = zx2 + yw2;
    out[3] = 0.0f;
    out[4] = z * w2 + xy2;
    double wwxx = sw - sx;
    out[5] = (wwxx + sy) - sz;
    double yz2 = (y * 2.0f) * z;
    double xw2 = x * w2;
    out[6] = yz2 - xw2;
    out[7] = 0.0f;
    out[8] = zx2 - yw2;
    out[9] = xw2 + yz2;
    out[10] = (wwxx - sy) + sz;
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
    fovY *= 0.5f;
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
    float sine;
    float cosine;
    DAO_SinCos(angle, &sine, &cosine);
    float oneMinusCosine = 1.0f - cosine;
    float x = axis[0];
    float y = axis[1];
    float z = axis[2];
    const float xSquared = x * x;
    out->m00 = cosine + oneMinusCosine * xSquared;
    double xyt = y * (oneMinusCosine * x);
    double zs = z * sine;
    out->m10 = xyt + zs;
    double xzt = z * (oneMinusCosine * x);
    double ys = y * sine;
    out->m20 = xzt - ys;
    out->m30 = 0.0f;
    out->m01 = xyt - zs;
    const float ySquared = y * y;
    out->m11 = cosine + oneMinusCosine * ySquared;
    out->m21 = x * sine + y * oneMinusCosine * z;
    out->m31 = 0.0f;
    out->m02 = xzt + ys;
    out->m12 = y * oneMinusCosine * z - x * sine;
    const float zSquared = z * z;
    out->m22 = cosine + oneMinusCosine * zSquared;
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
    out[0] = ((sx + sw) - sy) - sz;
    double xy2 = x * 2.0 * y;
    double w2 = w * 2.0;
    out[1] = xy2 - z * w2;
    double yw2 = y * w2;
    double zx2 = x * 2.0 * z;
    out[2] = zx2 + yw2;
    out[4] = z * w2 + xy2;
    double wwxx = sw - sx;
    out[5] = (wwxx + sy) - sz;
    double yz2 = (y * 2.0f) * z;
    double xw2 = x * w2;
    out[6] = yz2 - xw2;
    out[8] = zx2 - yw2;
    out[9] = xw2 + yz2;
    out[10] = (wwxx - sy) + sz;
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
    float x = q[0];
    float y = q[1];
    float z = q[2];
    float w = q[3];
    float sw = w * w;
    float sx = x * x;
    float sy = y * y;
    float sz = z * z;
    out->m00 = (((sx + sw) - sy) - sz) * scale[0];
    double xy2 = x * 2.0 * y;
    double w2 = w * 2.0;
    out->m01 = (xy2 - z * w2) * scale[1];
    double yw2 = y * w2;
    double zx2 = x * 2.0 * z;
    out->m02 = (zx2 + yw2) * scale[2];
    out->m10 = (z * w2 + xy2) * scale[0];
    double wwxx = sw - sx;
    out->m11 = ((wwxx + sy) - sz) * scale[1];
    double yz2 = (y * 2.0f) * z;
    double xw2 = x * w2;
    out->m12 = (yz2 - xw2) * scale[2];
    out->m20 = (zx2 - yw2) * scale[0];
    out->m21 = (xw2 + yz2) * scale[1];
    out->m22 = ((wwxx - sy) + sz) * scale[2];
    out->m30 = 0.0f;
    out->m31 = 0.0f;
    out->m32 = 0.0f;
    out->m03 = translation[0];
    out->m13 = translation[1];
    out->m23 = translation[2];
    out->m33 = 1.0f;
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
