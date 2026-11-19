#include <xmmintrin.h>

namespace Math {
struct Vector4f {
    float x;
    float y;
    float z;
    float w;
};
}

class Vector3 {
public:
    static float ToAngle(const Vector3* v);
};

class Quaternion {
public:
    static Math::Vector4f* FromYawPitchRoll(Math::Vector4f* out, float yaw, float pitch, float roll);
};

class RootMotion {
public:
    void Init(const Math::Vector4f* src, const Vector3* v);
private:
    Math::Vector4f position;
    Math::Vector4f baseOrientation;
    Math::Vector4f currentOrientation;
};

// FUNCTION: 0x00A65C80
void RootMotion::Init(const Math::Vector4f* src, const Vector3* v)
{
    *(__m128*)&position = *(const __m128*)src;
    Math::Vector4f q;
    Math::Vector4f* p = Quaternion::FromYawPitchRoll(&q, Vector3::ToAngle(v), 0.0f, 0.0f);
    baseOrientation.x = p->x;
    baseOrientation.y = p->y;
    baseOrientation.z = p->z;
    baseOrientation.w = p->w;
    currentOrientation.x = baseOrientation.x;
    currentOrientation.y = baseOrientation.y;
    currentOrientation.z = baseOrientation.z;
    currentOrientation.w = baseOrientation.w;
}
