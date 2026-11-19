// Candidate for 0x004EB010 Geometry::PointWithinRadius2D.
#include <xmmintrin.h>

struct __declspec(align(16)) Vec4f {
    float x, y, z, w;
};

class Geometry {
public:
    static int PointWithinRadius2D(const Vec4f* a, const Vec4f* b, float r);
};

// FUNCTION: 0x004EB010
int Geometry::PointWithinRadius2D(const Vec4f* a, const Vec4f* b, float r)
{
    Vec4f diff;
    _mm_store_ps(&diff.x, _mm_sub_ps(_mm_load_ps(&a->x), _mm_load_ps(&b->x)));
    float dz = 0.0f;
    float d = diff.y * diff.y + diff.x * diff.x + dz * dz;
    if (d <= r * r) {
        return 1;
    }
    return 0;
}
