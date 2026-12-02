#include "Math/Matrix4x4f.h"
#include "Math/Vector3f.h"

extern const float DAT_00af0df8[16];

// The original object 0x004D3360..0x004D4210 (tools/tu_map.py;
// dev/2026-11-24-tu-restore-2.md): Math::Matrix4x4f members with Gff4's two
// matrix byte-swappers, in the exe's order. Its STL COMDATs
// (basic_ostream::flush, sentry) come from the headers.

// Take the address of the header's inline copy assignment to emit its COMDAT.
typedef Math::Matrix4x4f &(Math::Matrix4x4f::*MatrixCopyAssignment)(const Math::Matrix4x4f &);
// FUNCTION: 0x00451B30 Math::Matrix4x4f::operator=
extern __declspec(selectany) const MatrixCopyAssignment g_matrix4x4fCopyAssignmentEntry = &Math::Matrix4x4f::operator=;

// From src/Core/0x00451B60_Math_Matrix4x4f_Multiply.cpp
// FUNCTION: 0x00451B60
Math::Matrix4x4f *__cdecl Math::Matrix4x4f::Multiply(Matrix4x4f *out, Matrix4x4f *a, Matrix4x4f *b)
{
    int d = (int)out - (int)a;
    const __m128 *pa = (const __m128 *)a;
    const __m128 *pb = (const __m128 *)b;
    for (int i = 0; i < 4; ++i)
    {
        __m128 *po = (__m128 *)((char *)out + ((char *)pa - (char *)a));
        *po = _mm_mul_ps(_mm_shuffle_ps(*pa, *pa, 0x00), pb[0]);
        *po = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(*pa, *pa, 0x55), pb[1]), *po);
        *po = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(*pa, *pa, 0xaa), pb[2]), *po);
        *po = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(*pa, *pa, 0xff), pb[3]), *po);
        pa = pa + 1;
    }
    return out;
}

// From src/Core/0x004524D0_Math_Matrix4x4f_OrthographicOffCenter.cpp
// FUNCTION: 0x004524D0
void __cdecl Math::Matrix4x4f::OrthographicOffCenter(float *out, float left, float right, float bottom, float top,
                                                     float zNear, float zFar)
{
    float *id = (float *)GetIdentity();
    *(__m128 *)&out[0] = *(__m128 *)&id[0];
    *(__m128 *)&out[4] = *(__m128 *)&id[4];
    *(__m128 *)&out[8] = *(__m128 *)&id[8];
    *(__m128 *)&out[12] = *(__m128 *)&id[12];
    out[0] = (float)(2.0 / (right - left));
    out[5] = (float)(2.0 / (bottom - top));
    out[10] = (float)(1.0 / (zFar - zNear));
    out[3] = (float)-((left + right) / (right - left));
    out[7] = (float)-((top + bottom) / (bottom - top));
    out[11] = (float)(-zNear / (zFar - zNear));
    out[15] = 1.0f;
}

// FUNCTION: 0x004D3360
Math::Matrix4x4f &Math::Matrix4x4f::operator=(const float *src)
{
    memcpy((void *)this, src, sizeof(Matrix4x4f));
    return *this;
}

namespace Endian
{
void SwapUInt32Array(void *data, unsigned int count);
}

namespace Gff4
{
// FUNCTION: 0x004D3380
void __fastcall SwapMatrix4x4f(void *data)
{
    Endian::SwapUInt32Array(data, 0x10);
}

// FUNCTION: 0x004D3390
void SwapMatrix4x4fArray(void *data, int count)
{
    if (count > 0)
    {
        char *p = (char *)data;
        do
        {
            SwapMatrix4x4f(p);
            p = p + 0x40;
            --count;
        } while (count != 0);
    }
}
} // namespace Gff4

// FUNCTION: 0x004D33C0
void *Math::Matrix4x4f::GetZero(void)
{
    static float s_zero[16];
    static int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        *(Matrix4x4f *)s_zero = DAT_00af0df8;
    }
    return &s_zero;
}

// FUNCTION: 0x004D33F0
float *Math::Matrix4x4f::ToQuaternion(float *out, float scale)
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
        out[3] = (float)(s * 0.5);
        float f = (float)(0.5 / s);
        out[0] = (M[9] - M[6]) * f;
        out[1] = (M[2] - M[8]) * f;
        out[2] = (M[4] - M[1]) * f;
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
    out[0] = q[0];
    out[1] = q[1];
    out[2] = q[2];
    out[3] = q[3];
    return out;
}

// FUNCTION: 0x004D3650
float *__cdecl Math::Matrix4x4f::OrthoOffCenterLH(float *out, float l, float r, float b, float t, float zn, float zf)
{
    memset(out, 0, 0x40);
    out[0] = 2.0 / (r - l);
    out[5] = 2.0 / (t - b);
    out[10] = 1.0 / (zf - zn);
    out[3] = -((l + r) / (r - l));
    out[7] = -((b + t) / (b - t));
    out[11] = -zn / (zf - zn);
    out[15] = 1.0;
    return out;
}

// FUNCTION: 0x004D36E0
void Math::Matrix4x4f::SetRow(unsigned int row, float *v)
{
    float *d = &this->Floats()[row * 4];
    d[0] = v[0];
    d[1] = v[1];
    d[2] = v[2];
    d[3] = v[3];
}

// FUNCTION: 0x004D3730
float *__cdecl Math::Matrix4x4f::MultiplyVector4(float *out, float *matrix, float *v)
{
    out[0] = 0.0f;
    out[1] = 0.0f;
    out[2] = 0.0f;
    out[3] = 1.0f;
    Math::Vector4f p;
    p.v = _mm_mul_ps(_mm_load_ps(matrix), _mm_load_ps(v));
    out[0] = p.x + p.y + p.z + p.w;
    p.v = _mm_mul_ps(_mm_load_ps(matrix + 4), _mm_load_ps(v));
    out[1] = p.x + p.y + p.z + p.w;
    p.v = _mm_mul_ps(_mm_load_ps(matrix + 8), _mm_load_ps(v));
    out[2] = p.x + p.y + p.z + p.w;
    p.v = _mm_mul_ps(_mm_load_ps(matrix + 12), _mm_load_ps(v));
    out[3] = p.x + p.y + p.z + p.w;
    return out;
}

// FUNCTION: 0x004D37E0
Math::Matrix4x4f *Math::Matrix4x4f::Transpose(Matrix4x4f *out)
{
    float *s = (float *)this + 8;
    float *d = (float *)out + 2;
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
float *Math::Matrix4x4f::InverseRigid(float *out)
{
    __declspec(align(16)) Vector4f t;
    t.x = -row0.w;
    t.y = -row1.w;
    t.z = -row2.w;
    t.w = 1.0f;
    Transpose((Matrix4x4f *)out);
    Matrix4x4f *m = (Matrix4x4f *)out;
    __declspec(align(16)) Vector4f p;
    *(__m128 *)&p = _mm_mul_ps(_mm_load_ps(&t.x), _mm_load_ps(out));
    out[3] = p.x + p.y + p.z + p.w;
    *(__m128 *)&p = _mm_mul_ps(*(const __m128 *)&t.x, _mm_load_ps(out + 4));
    out[7] = p.x + p.y + p.z + p.w;
    *(__m128 *)&p = _mm_mul_ps(_mm_load_ps(&t.x), _mm_load_ps(out + 8));
    out[11] = p.x + p.y + p.z + p.w;
    m->row3.x = 0.0f;
    m->row3.y = 0.0f;
    m->row3.z = 0.0f;
    return out;
}

// FUNCTION: 0x004D38E0
void *Math::Matrix4x4f::GetIdentity(void)
{
    static Matrix4x4f s_identity;
    static bool s_built;
    if (!s_built)
    {
        memset((void *)&s_identity, 0, 0x40);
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
    out[0] = (float)(((sx + sw) - sy) - sz);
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
float *__cdecl Math::Matrix4x4f::PerspectiveFovRH(float *out, float fovY, float aspect, float zn, float zf)
{
    fovY = (float)(fovY * 0.5);
    fovY = (float)tan(fovY);
    float cot = 1.0f / fovY;
    memset(out, 0, 0x40);
    out[0] = cot / aspect;
    out[5] = cot;
    out[10] = zf / (zn - zf);
    out[14] = -1.0f;
    out[11] = (zn * zf) / (zn - zf);
    return out;
}

// FUNCTION: 0x004D3AE0
float *__cdecl Math::Matrix4x4f::FromScale(float *out, float *scale)
{
    Matrix4x4f *id = (Matrix4x4f *)GetIdentity();
    *(Matrix4x4f *)out = *id;
    out[0] = scale[0];
    out[5] = scale[1];
    out[10] = scale[2];
    return out;
}

// FUNCTION: 0x004D3B30
float *__cdecl Math::Matrix4x4f::FromTranslation(float *out, float *translation)
{
    Matrix4x4f *m = (Matrix4x4f *)out;
    *m = *(const Matrix4x4f *)GetIdentity();
    out[3] = translation[0];
    out[7] = translation[1];
    out[11] = translation[2];
    return out;
}

// FUNCTION: 0x004D3B80
Math::Matrix4x4f Math::Matrix4x4f::TranslationFromVector4(const Vector4f &v)
{
    Matrix4x4f m((const float *)GetIdentity());
    float *f = &m.row0.x;
    f[3] = v.x / v.w;
    f[7] = v.y / v.w;
    f[11] = v.z / v.w;
    return m;
}

// FUNCTION: 0x004D3BD0
float *__cdecl Math::Matrix4x4f::FromAxisAngle(float *out, float *axis, float angle)
{
    float s;
    float c;
    DAO_SinCos(angle, &s, &c);
    float t = 1.0f - c;
    float x = axis[0];
    float y = axis[1];
    float z = axis[2];
    out[0] = (float)(c + t * (float)(x * x));
    double xyt = (double)(y * (t * x));
    double zs = (double)(z * s);
    out[4] = (float)(xyt + zs);
    double xzt = (double)(z * (t * x));
    double ys = (double)(y * s);
    out[8] = (float)(xzt - ys);
    out[12] = 0.0f;
    out[1] = (float)(xyt - zs);
    out[5] = (float)(c + t * (float)(y * y));
    out[9] = (float)(x * s + y * t * z);
    out[13] = 0.0f;
    out[2] = (float)(xzt + ys);
    out[6] = (float)(y * t * z - x * s);
    out[10] = (float)(c + t * (float)(z * z));
    out[14] = 0.0f;
    out[3] = 0.0f;
    out[7] = 0.0f;
    out[11] = 0.0f;
    out[15] = 1.0f;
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
    out[0] = (float)(((sx + sw) - sy) - sz);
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
float *Math::Matrix4x4f::InverseScaled(float *out, float *scale)
{
    int tmp[16];
    float sx = 1.0f / scale[0];
    float sy = 1.0f / scale[1];
    float sz = 1.0f / scale[2];
    for (int i = 0; i < 4; ++i)
        ((__m128 *)out)[i] = ((const __m128 *)this)[i];
    out[0] = out[0] * sx;
    out[5] = out[5] * sy;
    out[10] = sz * out[10];
    Matrix4x4f *r = (Matrix4x4f *)((Matrix4x4f *)out)->InverseRigid((float *)tmp);
    for (int i = 0; i < 4; ++i)
        ((__m128 *)out)[i] = ((const __m128 *)r)[i];
    out[0] = out[0] * sx;
    out[5] = out[5] * sy;
    out[10] = out[10] * sz;
    out[3] = out[3] * sx;
    out[7] = out[7] * sy;
    out[11] = out[11] * sz;
    return out;
}

// From src/Core/0x0053CA70_Math_Matrix4x4f_GetTranslationDivW.cpp
// FUNCTION: 0x0053CA70
void Math::Matrix4x4f::GetTranslationDivW(float *out)
{
    float w = Floats()[15];
    float r;
    _mm_store_ss(&r, _mm_rcp_ss(_mm_load_ss(&w)));
    float f = (2.0 - r * w) * r;
    out[0] = f * Floats()[3];
    out[1] = Floats()[7] * f;
    out[2] = f * Floats()[11];
}
