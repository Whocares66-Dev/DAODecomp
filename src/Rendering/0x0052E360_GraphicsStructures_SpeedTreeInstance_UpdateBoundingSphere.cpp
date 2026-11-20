#include <xmmintrin.h>

namespace Math {
float __cdecl FastSqrt(float x);

struct __declspec(align(16)) Vector4f {
    union {
        __m128 v;
        struct {
            float x, y, z, w;
        };
    };
    Vector4f() {}
    Vector4f(__m128 m) : v(m) {}
    Vector4f(float x_, float y_, float z_) { x = x_; y = y_; z = z_; }
};

__forceinline Vector4f operator-(const Vector4f& a, const Vector4f& b)
{
    return Vector4f(_mm_sub_ps(a.v, b.v));
}
__forceinline Vector4f operator+(const Vector4f& a, const Vector4f& b)
{
    return Vector4f(_mm_add_ps(_mm_load_ps(&a.x), _mm_load_ps(&b.x)));
}
__forceinline Vector4f operator*(const Vector4f& a, double s)
{
    Vector4f r;
    r.x = a.x * s;
    r.y = a.y * s;
    r.z = a.z * s;
    return r;
}
__forceinline Vector4f operator*(const Vector4f& a, float s)
{
    Vector4f r;
    r.x = s * a.x;
    r.y = s * a.y;
    r.z = s * a.z;
    return r;
}
}

class CSpeedTreeRT {
public:
    void GetBoundingBox(float* box);
};

namespace GraphicsStructures {
class SpeedTreeInstance {
public:
    char pad0[0x10];
    void* model;
    char pad1[0x20 - 0x14];
    Math::Vector4f position;
    char pad2[0x64 - 0x30];
    float scale;
    char pad3[0x100 - 0x68];
    Math::Vector4f sphereCenter;
    float size;
    void UpdateBoundingSphere();
};
}

using namespace Math;

// FUNCTION: 0x0052E360
void GraphicsStructures::SpeedTreeInstance::UpdateBoundingSphere()
{
    float box[6];
    ((CSpeedTreeRT*)model)->GetBoundingBox(box);
    Vector4f mn(box[0], box[1], box[2]);
    Vector4f mx(box[3], box[4], box[5]);
    Vector4f half = (mx - mn) * 0.5;
    _mm_store_ps(&sphereCenter.x, (position + (mn + half) * scale).v);
    Vector4f e = half * scale;
    size = FastSqrt(e.x * e.x + e.y * e.y + e.z * e.z);
}
