#include <xmmintrin.h>

struct __declspec(align(16)) Vec4f {
    float x, y, z, w;
};

static __forceinline float Dot3(const Vec4f& offset, const __m128& direction, float offsetZ)
{
    return offset.y * direction.m128_f32[1] + offset.x * direction.m128_f32[0] + offsetZ * direction.m128_f32[2];
}

class Geometry {
public:
    static int FootOnSegment(const Vec4f* a, const Vec4f* b, const Vec4f* c, float* outDist2);
};

// FUNCTION: 0x004EAF10
int Geometry::FootOnSegment(const Vec4f* a, const Vec4f* b, const Vec4f* c, float* outDist2)
{
    __m128 vb = _mm_load_ps(&b->x);
    __m128 cb = _mm_sub_ps(_mm_load_ps(&c->x), vb);
    __m128 vab = _mm_sub_ps(_mm_load_ps(&a->x), vb);
    Vec4f ab;
    _mm_store_ps(&ab.x, vab);
    float dz = 0.0f;
    float len2 = cb.m128_f32[0] * cb.m128_f32[0] + cb.m128_f32[1] * cb.m128_f32[1] + dz * dz;
    float dot = Dot3(ab, cb, ab.z);
    float t = dot / len2;
    Vec4f pr;
    pr.x = t * cb.m128_f32[0];
    pr.y = t * cb.m128_f32[1];
    pr.z = t * cb.m128_f32[2];
    Vec4f diff;
    _mm_store_ps(&diff.x, _mm_sub_ps(_mm_load_ps(&pr.x), vab));
    float d2 = diff.x * diff.x + diff.y * diff.y + dz * dz;
    *outDist2 = d2;
    if (dot >= 0.0 && dot <= len2) {
        return 1;
    }
    return 0;
}
