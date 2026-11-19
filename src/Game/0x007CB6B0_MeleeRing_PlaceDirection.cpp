#include <xmmintrin.h>

struct __declspec(align(16)) Vector3 {
    float x, y, z, w;
    static void Normalized(Vector3* out, const Vector3* v);
    __forceinline Vector3 operator-(const Vector3& o) const
    {
        Vector3 r;
        __m128 b = *(const __m128*)&o;
        __m128 a = *(const __m128*)this;
        *(__m128*)&r = _mm_sub_ps(a, b);
        return r;
    }
};

class MeleeRing {
public:
    Vector3 pos;
    float radius;
    float degreesPerPlace;
    int countIndex;
    void* PlaceMiddle(void* out, unsigned int* index);
    Vector3* PlaceDirection(Vector3* out, unsigned int* index);
};

// FUNCTION: 0x007CB6B0
Vector3* MeleeRing::PlaceDirection(Vector3* out, unsigned int* index)
{
    Vector3 local = *(Vector3*)PlaceMiddle(&local, index) - pos;
    Vector3::Normalized(out, &local);
    return out;
}
