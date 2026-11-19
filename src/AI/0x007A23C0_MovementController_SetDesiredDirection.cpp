#include <xmmintrin.h>

struct Vec4Tmp {
    float x, y, z, w;
};

class Vector3 {
public:
    static void* Normalized(Vec4Tmp* out, void* v);
};

class MovementController {
public:
    char pad0[0x80];
    __m128 movementDirection;
    void SetDesiredDirection(void* vector);
};

// FUNCTION: 0x007A23C0
void MovementController::SetDesiredDirection(void* vector)
{
    Vec4Tmp tmp;
    __m128* p = (__m128*)Vector3::Normalized(&tmp, vector);
    _mm_store_ps((float*)&movementDirection, *p);
}
