#include <math.h>

// Graphics.h provides LightState but omits these two member declarations.
#define ProvideLightProbeCube EaseSun(float target, char snap); static float s_fadeRate; void ProvideLightProbeCube
#include "Graphics.h"
#undef ProvideLightProbeCube

extern Graphics* g_graphics;

// FUNCTION: 0x0046A520
void Renderer::LightState::EaseSun(float target, char snap)
{
    float& sunShare = *reinterpret_cast<float*>(reinterpret_cast<char*>(this) + 0x200);
    if (target == sunShare) {
        return;
    }
    if (snap == 0) {
        float diff = target - sunShare;
        float step = g_graphics->unk3C * s_fadeRate;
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
