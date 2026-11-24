// FUNCTION: 0x0053DEC0
#include "Math/Vector4f.h"
void Math::Vector4f::Scaled(Vector4f* out, float s) const {
    float* o = &out->x;
    o[0] = s * x;
    o[1] = y * s;
    o[2] = z * s;
    o[3] = s * w;
}
