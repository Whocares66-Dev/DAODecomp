#include <math.h>

struct Graphics {
    char pad0[0x3c];
    float frameDelta;
};
extern Graphics* g_graphics;

namespace Renderer {
class LightState {
public:
    char pad0[0x200];
    float sunShare;
    static float s_fadeRate;
    void EaseSun(float target, char snap);
};
}

// FUNCTION: 0x0046A520
void Renderer::LightState::EaseSun(float target, char snap)
{
    if (target == sunShare) {
        return;
    }
    if (snap == 0) {
        float diff = target - sunShare;
        float step = g_graphics->frameDelta * s_fadeRate;
        float m = ((float)fabs(diff) < step) ? (float)fabs(diff) : step;
        float sign;
        if (diff < 0.0f) {
            sign = -1.0f;
        } else {
            sign = 1.0f;
        }
        float delta = sign * m;
        sunShare = sunShare + delta;
    } else {
        sunShare = target;
    }
}
