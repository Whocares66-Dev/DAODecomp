// Candidate for 0x0054F7C0 GraphicsStructures::Object::SetAnimationScaleVector. Check: python tools/daocheck.py <this file>
#include <xmmintrin.h>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Math {
struct Vector4f {
    float x, y, z, w;
};
}

namespace GraphicsStructures {
class Object {
public:
    void SetAnimationScaleVector(const Math::Vector4f* scale);
private:
    int pad0[0x290 / 4];
    Math::Vector4f animationScale;
};
}

// FUNCTION: 0x0054F7C0
void GraphicsStructures::Object::SetAnimationScaleVector(const Math::Vector4f* scale)
{
    __m128 v = *(const __m128*)scale;
    *(__m128*)&animationScale = v;
}
