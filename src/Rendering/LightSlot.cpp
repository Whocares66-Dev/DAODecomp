#include "Renderer/LightSlot.h"

#include "Renderer/LightState.h"

// From src/Rendering/0x0046A430_Renderer_LightSlot_SetFadeState.cpp
namespace Renderer
{
// FUNCTION: 0x0046A430
void LightSlot::SetFadeState(int state)
{
    if ((fadeState == 3 && state == 1) || (fadeState == 1 && state == 3))
    {
        fadeState = state;
        fadeSeconds = 0.25 - fadeSeconds;
        return;
    }
    fadeState = state;
    fadeSeconds = 0.0f;
}
} // namespace Renderer

// From src/Rendering/0x0046A470_Renderer_LightSlot_Weight.cpp
namespace Renderer
{
// FUNCTION: 0x0046A470
float LightSlot::Weight()
{
    switch (fadeState)
    {
    case 1: {
        double v = fadeSeconds * LightState::s_fadeRate;
        double r;
        if (v < 1.0)
        {
            r = v;
        }
        else
        {
            r = 1.0;
        }
        return (float)r;
    }
    case 2:
        return 1.0f;
    case 3: {
        double v = fadeSeconds * LightState::s_fadeRate;
        if (!(v < 1.0))
        {
            v = 1.0;
        }
        return (float)(1.0 - v);
    }
    }
    return 0.0f;
}
} // namespace Renderer

// From src/Rendering/0x0046AC30_Renderer_LightSlot_LightSlot.cpp
namespace Renderer
{
// FUNCTION: 0x0046AC30
LightSlot::~LightSlot()
{
    fadeSeconds = 0.0f;
    fadeState = 0;
    chosen = false;
    // light releases its reference through its destructor.
}
} // namespace Renderer

// From src/Rendering/0x0046B0E0_Renderer_LightSlot_LightSlot.cpp
namespace Renderer
{
// FUNCTION: 0x0046B0E0
LightSlot::LightSlot(const General::SafePointer<ObjectNodeLightReference> &ref, bool flag, unsigned char fadingIn)
    : light(ref)
{
    light.MakeWeak();
    fadeSeconds = 0.0f;
    fadeState = fadingIn ? 1 : 2;
    chosen = flag;
}
} // namespace Renderer
