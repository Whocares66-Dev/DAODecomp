#pragma once
#include "General/SafePointer.h"

namespace Renderer
{
class ObjectNodeLightReference;

// 0x14 bytes: the light (a General::SafePointer, made weak by the constructor
// 0x0046B0E0), the fade state and time.
class LightSlot
{
  public:
    General::SafePointer<ObjectNodeLightReference> light; // +0
    int fadeState;                                        // +8
    float fadeSeconds;                                    // +0xC
    bool chosen;                                          // +0x10

    void SetFadeState(int state);
    float Weight();
    ~LightSlot();
    LightSlot(const General::SafePointer<ObjectNodeLightReference> &ref, bool flag, unsigned char fadingIn);
};
} // namespace Renderer
