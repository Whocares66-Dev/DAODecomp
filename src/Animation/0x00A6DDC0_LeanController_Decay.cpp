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
    float Decay(unsigned int dtMs);
    virtual ~LeanController();
    char pad0[0xc];
    Math::Vector4f direction;
    float lean;
    float decayStep;
    int hasDirection;
};

// FUNCTION: 0x00A6DDC0
float LeanController::Decay(unsigned int dtMs)
{
    if (lean == 0.0f) {
        goto done;
    }
    if (decayStep == 0.0f) {
        decayStep = (float)dtMs / 1000.0;
    }
    else {
        decayStep = ((float)dtMs * 0.05000000074505806 < decayStep * 1.5) ? (float)dtMs * 0.05000000074505806 : decayStep * 1.5;
    }
    if (lean < 0.0f) {
        lean = (0.0f < decayStep + lean) ? 0.0f : decayStep + lean;
    } else if (lean > 0.0f) {
        lean = (lean - decayStep < 0.0f) ? 0.0f : lean - decayStep;
    }
done:
    return lean;
}
