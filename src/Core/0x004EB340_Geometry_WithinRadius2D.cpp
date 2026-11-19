// Candidate for 0x004EB340 Geometry::WithinRadius2D.
#include <xmmintrin.h>

struct __declspec(align(16)) Vec4f {
    float x, y, z, w;
};

class Geometry {
public:
    static int WithinRadius2D(const Vec4f* a, float ra, const Vec4f* b, float rb);
};

// FUNCTION: 0x004EB340
int Geometry::WithinRadius2D(const Vec4f* a, float ra, const Vec4f* b, float rb)
{
    Vec4f diff;
    __m128 va = _mm_load_ps(&a->x);
    va = _mm_sub_ps(va, _mm_load_ps(&b->x));
    _mm_store_ps(&diff.x, va);
    float dz = 0.0f;
    float d = diff.y * diff.y + diff.x * diff.x + dz * dz;
    if (d <= (ra + rb) * (ra + rb)) {
        return 1;
    }
    return 0;
}
