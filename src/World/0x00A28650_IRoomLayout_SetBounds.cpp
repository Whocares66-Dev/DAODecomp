#include <math.h>
#include <xmmintrin.h>

namespace Math {
struct __declspec(align(16)) Vector4f {
    float x, y, z, w;
};
}

class Vector3 {
public:
    static void* DivideScalar(void* out, void* v, float s);
};

class IRoomLayout {
public:
    char pad0[0x230];
    Math::Vector4f minBounds;    // +0x230
    Math::Vector4f maxBounds;    // +0x240
    char pad1[0x70];
    Math::Vector4f boundsCenter; // +0x2C0
    float boundsRadius;          // +0x2D0
    void SetBounds(const void* first, const void* second);
};

// FUNCTION: 0x00A28650
void IRoomLayout::SetBounds(const void* first, const void* second)
{
    const Math::Vector4f* pa = (const Math::Vector4f*)first;
    const Math::Vector4f* pb = (const Math::Vector4f*)second;
    struct Box {
        Math::Vector4f lo;
        Math::Vector4f hi;
    } box;
    box.hi.x = (pa->x > pb->x) ? pa->x : pb->x;
    box.hi.y = (pa->y > pb->y) ? pa->y : pb->y;
    box.hi.z = (pa->z > pb->z) ? pa->z : pb->z;
    box.lo.x = (pa->x < pb->x) ? pa->x : pb->x;
    box.lo.y = (pa->y < pb->y) ? pa->y : pb->y;
    box.lo.z = (pa->z < pb->z) ? pa->z : pb->z;
    __m128 vhi = *(__m128*)&box.hi;
    __m128 vlo = *(__m128*)&box.lo;
    _mm_store_ps((float*)&maxBounds, vhi);
    _mm_store_ps((float*)&minBounds, vlo);
    Math::Vector4f sum;
    _mm_store_ps((float*)&sum, _mm_add_ps(vlo, vhi));
    Math::Vector4f c;
    Math::Vector4f* cp = (Math::Vector4f*)Vector3::DivideScalar(&c, &sum, 2.0f);
    *(__m128*)&boundsCenter = *(__m128*)cp;
    *(__m128*)&box.lo = _mm_sub_ps(vhi, vlo);
    float lenSq = (box.lo.y * box.lo.y + box.lo.x * box.lo.x) + box.lo.z * box.lo.z;
    float r = (float)sqrt((double)lenSq);
    boundsRadius = (float)(r * 0.5);
}
