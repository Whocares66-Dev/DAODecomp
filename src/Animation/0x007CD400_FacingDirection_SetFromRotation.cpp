// Candidate for 0x007CD400 FacingDirection::SetFromRotation.

#include <xmmintrin.h>

struct Vec4 { float x, y, z, w; };
struct Vec3 { float x, y, z; };
__declspec(align(8)) struct Vec3A { float x, y, z; };

namespace Quaternion {
    void RotateVector(Vec4* out, void* quat, Vec3A* in);
}

namespace Vector3 {
    bool NotEquals(const void* a, const void* b);
}

class FacingDirection {
public:
    char pad0[0x1d];
    unsigned char dirty1D;
    char pad1[0x40 - 0x1e];
    __m128 dir40;
    void SetFromRotation(void* quat);
};

// FUNCTION: 0x007CD400
void FacingDirection::SetFromRotation(void* quat)
{
    Vec3A up;
    Vec4 r;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    Quaternion::RotateVector(&r, quat, &up);
    if (Vector3::NotEquals(&dir40, &r)) {
        dir40 = *(__m128*)&r;
        dirty1D = 1;
    }
}
