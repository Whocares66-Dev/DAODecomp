// FUNCTION: 0x004CC060
#include "Math/VectorUA4f.h"
Math::VectorUA4f::VectorUA4f(bool unitW) {
    float* p;
    if (unitW) {
        p = (float*)UnitW();
    } else {
        p = (float*)Zero();
    }
    x = p[0];
    y = p[1];
    z = p[2];
    w = p[3];
}
