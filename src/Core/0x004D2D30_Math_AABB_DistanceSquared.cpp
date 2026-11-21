#include <xmmintrin.h>

namespace Math {
struct __declspec(align(16)) Vec4f {
    float x, y, z, w;
};

class Vector3 {
public:
    static void* DivideScalar(void* out, void* v, float s);
};

class AABB {
public:
    int pad0[0x110 / 4];
    Vec4f min;
    Vec4f max;

    float DistanceSquared(const Vec4f* p);
};
}

// FUNCTION: 0x004D2D30
float Math::AABB::DistanceSquared(const Vec4f* p)
{
    float dist = 0.0f;
    Vec4f sum;
    Vec4f center;
    Vec4f ext;
    Vec4f half;
    *(__m128*)&sum = _mm_add_ps(*(__m128*)&min, *(__m128*)&max);
    Vector3::DivideScalar(&center, &sum, 2.0f);
    *(__m128*)&sum = _mm_sub_ps(*(__m128*)p, *(__m128*)&center);
    *(__m128*)&ext = _mm_sub_ps(*(__m128*)&max, *(__m128*)&min);
    Vector3::DivideScalar(&half, &ext, 2.0f);
    float t;
    if (sum.x > half.x) {
        t = sum.x - half.x;
        dist = t * t + 0.0;
    } else {
        if (sum.x < -half.x) {
            t = half.x + sum.x;
            dist = t * t + 0.0;
        }
    }
    if (sum.y > half.y) {
        t = sum.y - half.y;
        dist = t * t + dist;
    } else {
        if (sum.y < -half.y) {
            t = half.y + sum.y;
            dist = t * t + dist;
        }
    }
    if (sum.z > half.z) {
        t = sum.z - half.z;
        dist = t * t + dist;
    } else {
        if (sum.z < -half.z) {
            t = half.z + sum.z;
            dist = t * t + dist;
        }
    }
    return dist;
}

