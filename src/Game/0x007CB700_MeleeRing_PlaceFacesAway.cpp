#include <xmmintrin.h>

namespace Math {
struct __declspec(align(16)) Vector4f {
    float x, y, z, w;
};
struct Vector3 {
    float x, y, z;
    static void Normalized(Vector3* out, const Vector3* in);
};
}

class MeleeRing {
public:
    Math::Vector4f centre;
    Math::Vector3* PlaceDirection(Math::Vector3* out, unsigned int* index);
    bool PlaceFacesAway(unsigned int* index, const Math::Vector4f* point);
};

// FUNCTION: 0x007CB700
bool MeleeRing::PlaceFacesAway(unsigned int* index, const Math::Vector4f* point)
{
    float dot;
    struct { Math::Vector4f dir; Math::Vector4f norm; } t;
    PlaceDirection((Math::Vector3*)&t.dir, index);
    Math::Vector4f diff;
    *(__m128*)&diff = _mm_sub_ps(*(const __m128*)point, *(const __m128*)&centre);
    Math::Vector3::Normalized((Math::Vector3*)&t.norm, (const Math::Vector3*)&diff);
    dot = t.dir.x * t.norm.x + t.norm.y * t.dir.y + t.norm.z * t.dir.z;
    if (dot < 0.0f)
        return true;
    return false;
}
