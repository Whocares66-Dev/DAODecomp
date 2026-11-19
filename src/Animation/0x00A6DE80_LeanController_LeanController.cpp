#include <xmmintrin.h>

namespace Math {
struct Vector4f {
    float x, y, z, w;
    Vector4f() {}
    Vector4f(float a, float b, float c) : x(a), y(b), z(c) {}
};
}

class LeanController {
public:
    LeanController();
    virtual ~LeanController() {}
    char pad0[0xc];
    Math::Vector4f direction;
    float lean;
    float decayStep;
    int hasDirection;
};

// FUNCTION: 0x00A6DE80
LeanController::LeanController()
    : direction(0.0f, 0.0f, 0.0f)
{
    __declspec(align(16)) Math::Vector4f v(0.0f, 0.0f, 0.0f);
    _mm_store_ps((float*)&direction, *(__m128*)&v);
    lean = 0.0f;
    decayStep = 0.0f;
    hasDirection = 0;
}
