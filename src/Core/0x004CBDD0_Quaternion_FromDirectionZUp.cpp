#include <math.h>
#include <xmmintrin.h>

namespace Math {
class Vector4f {
public:
    float x;
    float y;
    float z;
    float w;
    static Vector4f* __cdecl Cross(Vector4f* out, const Vector4f* a, const Vector4f* b);
    static Vector4f* __cdecl SubHomogeneous(Vector4f* out, const Vector4f* a, const Vector4f* b);
    static float __cdecl Dot4(const Vector4f* a, const Vector4f* b);
    static Vector4f* __cdecl NormalizedXYZ(Vector4f* out, const Vector4f* v);
};
}

class Vector3 {
public:
    float x;
    float y;
    float z;
    static Vector3* Normalized(Vector3* __restrict out, const Vector3* v);
};

class Quaternion {
public:
    float x;
    float y;
    float z;
    float w;
    Quaternion* FromAxisAngle(const float* axis, float angle);
    Vector3* GetYAxis(Vector3* out);
    Vector3* GetZAxis(Vector3* out);
    static Quaternion Multiply(const Quaternion& a, const Quaternion& b);
    static Quaternion* __cdecl FromDirectionZUp(Quaternion* out, const Math::Vector4f* dir);
};

// Reuse the vector scratch storage for the final quaternion result.
__forceinline void* operator new(unsigned int, Math::Vector4f* storage)
{
    return storage;
}

// FUNCTION: 0x004CBDD0
Quaternion* __cdecl Quaternion::FromDirectionZUp(Quaternion* out, const Math::Vector4f* dir)
{
    Quaternion* q = out;
    __declspec(align(16)) Math::Vector4f cross;
    __declspec(align(16)) Math::Vector4f zdown;
    zdown.x = 0.0f;
    zdown.y = 0.0f;
    zdown.z = -1.0f;
    zdown.w = 0.0f;
    Math::Vector4f::Cross(&cross, &zdown, dir);
    Vector3::Normalized((Vector3*)&zdown, (Vector3*)&cross);
    volatile float dot = -dir->z;
    float ang = (float)acos((double)dot);
    q->FromAxisAngle(&zdown.x, ang);
    Vector3* ny = Vector3::Normalized((Vector3*)&zdown, (Vector3*)q->GetYAxis((Vector3*)&cross));
    __declspec(align(16)) Math::Vector4f yaxis;
    yaxis.x = ny->x;
    yaxis.y = ny->y;
    yaxis.z = ny->z;
    yaxis.w = 1.0f;
    Vector3* nz = Vector3::Normalized((Vector3*)&zdown, (Vector3*)q->GetZAxis((Vector3*)&cross));
    Math::Vector4f zaxis;
    zaxis.x = nz->x;
    zaxis.y = nz->y;
    zaxis.z = nz->z;
    zaxis.w = 1.0f;
    zdown.x = zaxis.x;
    zdown.y = zaxis.y;
    zdown.z = zaxis.z;
    zdown.w = zaxis.w;
    cross.x = zaxis.z;
    cross.y = zaxis.z;
    cross.z = zaxis.z;
    cross.w = 1.0f;
    *(__m128*)&zdown = _mm_mul_ps(*(__m128*)&zdown, *(__m128*)&cross);
    cross.x = -0.0f;
    cross.y = -0.0f;
    cross.z = 1.0f;
    cross.w = 0.0f;
    __declspec(align(16)) struct {
        Math::Vector4f nrm, diff;
    } temps;
    Math::Vector4f &nrm = temps.nrm, &diff = temps.diff;
    Math::Vector4f* sub = Math::Vector4f::SubHomogeneous(&diff, &cross, &zdown);
    Math::Vector4f::NormalizedXYZ(&nrm, sub);
    float d = Math::Vector4f::Dot4(&yaxis, &nrm);
    d = 1.0 < (0.0f > d ? 0.0f : d) ? 1.0f : (0.0f > d ? 0.0f : d);
    Quaternion* qa = (Quaternion*)&cross;
    float angle2 = (float)acos((double)d);
    volatile float angle3 = angle2;
    qa->FromAxisAngle(&zaxis.x, angle3);
    Quaternion* result = new (&diff) Quaternion(Quaternion::Multiply(*qa, *q));
    q->x = result->x;
    q->y = result->y;
    q->z = result->z;
    q->w = result->w;
    return out;
}
