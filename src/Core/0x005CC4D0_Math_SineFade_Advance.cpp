#include "Math/SineFade.h"

// FUNCTION: 0x005CC4D0
void Math::SineFade::Advance(float dt)
{
    float zero = 0.0f;
    float one = 1.0f;
    if (duration > zero && elapsed < duration) {
        elapsed += dt;
        if (duration < elapsed) {
            elapsed = duration;
        }
        fraction = elapsed / duration;
        if (fraction >= one) {
            fraction = one;
            active = false;
        }
        current = ease(from, to, fraction);
    }
}
