// Candidate for 0x004EAE80 Geometry::ComputeOutcode.
#include <xmmintrin.h>

struct __declspec(align(16)) Vec4f {
    float x, y, z, w;
};

class Geometry {
public:
    static unsigned char ComputeOutcode(const Vec4f* point, const Vec4f* boxMax, const Vec4f* boxMin);
};

// FUNCTION: 0x004EAE80
unsigned char Geometry::ComputeOutcode(const Vec4f* point, const Vec4f* boxMax, const Vec4f* boxMin)
{
    unsigned char r = 0;
    if (point->x > boxMin->x) {
        r = 1;
    } else if (point->x < boxMax->x) {
        r = 2;
    }
    if (point->y > boxMin->y) {
        r = r | 4;
    } else if (point->y < boxMax->y) {
        r = r | 8;
    }
    if (point->z > boxMin->z) {
        r = r | 0x10;
    } else if (point->z < boxMax->z) {
        r = r | 0x20;
    }
    return r;
}
