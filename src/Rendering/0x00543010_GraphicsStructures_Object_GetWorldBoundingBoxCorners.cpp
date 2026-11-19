// Candidate for 0x00543010 GraphicsStructures::Object::GetWorldBoundingBoxCorners. Check: python tools/daocheck.py <this file>
#include <string.h>

namespace Math {
__declspec(align(16)) struct Vector4f {
    float x, y, z, w;
    Vector4f() {}
    Vector4f(float _x, float _y, float _z, float _w) : x(_x), y(_y), z(_z), w(_w) {}
    Vector4f& operator=(const Vector4f& o) {
        if (this != &o) {
            memcpy(this, &o, sizeof(Vector4f));
        }
        return *this;
    }
};

__declspec(align(16)) struct Vector3f {
    float x, y, z;
    Vector3f() {}
    Vector3f(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
};

__declspec(align(16)) struct Matrix4x4f {
    float m[16];
    static Vector4f* __cdecl MultiplyVector4(Vector4f* out, const Matrix4x4f* matrix, const Vector4f* v);
    static Matrix4x4f* __cdecl FromQuaternionTranslationScale(Matrix4x4f* out, const Vector4f* q, const Vector3f* translation, const Vector3f* scale);
};
}

namespace GraphicsStructures {
struct Vec4Raw {
    float x, y, z, w;
};
class Object {
public:
    void GetWorldBoundingBoxCorners(Math::Vector4f* c0, Math::Vector4f* c1, Math::Vector4f* c2, Math::Vector4f* c3, Math::Vector4f* c4, Math::Vector4f* c5, Math::Vector4f* c6, Math::Vector4f* c7);
private:
    int pad0[0x58 / 4];
    float scale;
    int pad1[(0xFC - 0x5C) / 4];
    Vec4Raw place;
    int pad2[(0x11C - 0x10C) / 4];
    Vec4Raw orientation;
    int pad3[(0x13C - 0x12C) / 4];
    Vec4Raw boundsMin;
    Vec4Raw boundsMax;
};
}

// FUNCTION: 0x00543010
void GraphicsStructures::Object::GetWorldBoundingBoxCorners(Math::Vector4f* c0, Math::Vector4f* c1, Math::Vector4f* c2, Math::Vector4f* c3, Math::Vector4f* c4, Math::Vector4f* c5, Math::Vector4f* c6, Math::Vector4f* c7)
{
    Math::Matrix4x4f mat;
    Math::Vector3f t(place.x, place.y, place.z);
    Math::Matrix4x4f::FromQuaternionTranslationScale(
        &mat,
        (const Math::Vector4f*)&orientation,
        &t,
        &Math::Vector3f(scale, scale, scale));

    Math::Vector4f v;
    v.x = boundsMax.x; v.y = boundsMin.y; v.z = boundsMax.z; v.w = 1.0f;
    *c1 = v;
    *c1 = *Math::Matrix4x4f::MultiplyVector4(&v, &mat, c1);

    v.x = boundsMin.x; v.y = boundsMin.y; v.z = boundsMax.z; v.w = 1.0f;
    *c2 = v;
    *c2 = *Math::Matrix4x4f::MultiplyVector4(&v, &mat, c2);

    v.x = boundsMin.x; v.y = boundsMax.y; v.z = boundsMax.z; v.w = 1.0f;
    *c3 = v;
    *c3 = *Math::Matrix4x4f::MultiplyVector4(&v, &mat, c3);

    v.x = boundsMax.x; v.y = boundsMax.y; v.z = boundsMin.z; v.w = 1.0f;
    *c4 = v;
    *c4 = *Math::Matrix4x4f::MultiplyVector4(&v, &mat, c4);

    v.x = boundsMax.x; v.y = boundsMin.y; v.z = boundsMin.z; v.w = 1.0f;
    *c5 = v;
    *c5 = *Math::Matrix4x4f::MultiplyVector4(&v, &mat, c5);

    v.x = boundsMin.x; v.y = boundsMax.y; v.z = boundsMin.z; v.w = 1.0f;
    *c7 = v;
    *c7 = *Math::Matrix4x4f::MultiplyVector4(&v, &mat, c7);

    Math::Vector4f tmp2;
    v.x = boundsMax.x; v.y = boundsMax.y; v.z = boundsMax.z; v.w = 1.0f;
    *c0 = *Math::Matrix4x4f::MultiplyVector4(&tmp2, &mat, &v);
    v.x = boundsMin.x; v.y = boundsMin.y; v.z = boundsMin.z; v.w = 1.0f;
    *c6 = *Math::Matrix4x4f::MultiplyVector4(&tmp2, &mat, &v);
}
