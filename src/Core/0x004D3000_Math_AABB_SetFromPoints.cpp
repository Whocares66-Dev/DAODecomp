#include <xmmintrin.h>

namespace Math {
class __declspec(align(16)) Vector4f {
public:
    float x, y, z, w;
    Vector4f* NormalizeW();
};

class AABB {
public:
    static float s_infinity;
    int pad0[0x110 / 4];
    Vector4f min;
    Vector4f max;
    void UpdateCenter();
    void SetFromPoints(void* points, unsigned int stride, unsigned int count);
};
}

// FUNCTION: 0x004D3000
void Math::AABB::SetFromPoints(void* points, unsigned int stride, unsigned int count)
{
    Vector4f mn;
    mn.x = s_infinity;
    mn.y = s_infinity;
    mn.z = s_infinity;
    mn.w = 1.0f;
    mn.NormalizeW();
    float neg = -s_infinity;
    *(__m128*)&min = *(__m128*)&mn;

    Vector4f mx;
    mn.x = neg;
    mn.y = neg;
    mn.z = neg;
    mx.x = ((volatile Vector4f*)&mn)->x;
    mx.y = ((volatile Vector4f*)&mn)->y;
    mx.z = ((volatile Vector4f*)&mn)->z;
    mx.w = 1.0f;
    mx.NormalizeW();
    *(__m128*)&max = *(__m128*)&mx;

    if (count > 0) {
        float* p = (float*)((char*)points + 8);
        unsigned int remaining = count;
        do {
            float f;
            if (p[-2] < min.x) f = p[-2]; else f = min.x;
            min.x = f;
            if (p[-1] < min.y) f = p[-1]; else f = min.y;
            min.y = f;
            if (p[0] < min.z) f = p[0]; else f = min.z;
            min.z = f;
            if (p[-2] > max.x) f = p[-2]; else f = max.x;
            max.x = f;
            if (p[-1] > max.y) f = p[-1]; else f = max.y;
            max.y = f;
            if (p[0] > max.z) f = p[0]; else f = max.z;
            p = (float*)((char*)p + stride);
            remaining = remaining - 1;
            max.z = f;
        } while (remaining != 0);
    }
    UpdateCenter();
}



