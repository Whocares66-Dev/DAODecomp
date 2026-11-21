// Candidate for 0x004EB240 Geometry::SegmentMeetsCircle.
#include <xmmintrin.h>

struct __declspec(align(16)) Vec4f {
    float x, y, z, w;
};

static __forceinline float LenSq2D(const __m128& v)
{
    float dz = 0.0f;
    return v.m128_f32[0] * v.m128_f32[0] + v.m128_f32[1] * v.m128_f32[1] + dz * dz;
}

class Geometry {
public:
    static bool FootOnSegment(const Vec4f* p, const Vec4f* a, const Vec4f* b, float* t);
    static bool SegmentMeetsCircle(const Vec4f* a, const Vec4f* b, const Vec4f* c, float r);
};

// FUNCTION: 0x004EB240
bool Geometry::SegmentMeetsCircle(const Vec4f* a, const Vec4f* b, const Vec4f* c, float r)
{
    bool result = false;
    __m128 d1 = _mm_sub_ps(_mm_load_ps(&a->x), _mm_load_ps(&c->x));
    __m128 d2 = _mm_sub_ps(_mm_load_ps(&b->x), _mm_load_ps(&c->x));
    float dist2 = LenSq2D(d2);
    double y = ((const volatile __m128&)d1).m128_f32[1];
    double x = ((const volatile __m128&)d1).m128_f32[0];
    float rr = r * r;
    float zero = 0;
    float dist1 = (float)(x*x + y*y + zero*zero);
    bool inA = dist1 < rr;
    bool inB = dist2 < rr;
    if ((inA == 1 && (inB == inA || !inB)) || (!inA && inB == 1)) {
        result = true;
    } else {
        float t = 0.0f;
        if (FootOnSegment(c, a, b, &t) == true && t <= r * r) {
            result = true;
        }
    }
    return result;
}
