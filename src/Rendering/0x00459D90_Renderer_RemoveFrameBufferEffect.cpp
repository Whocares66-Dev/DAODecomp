#include "ECBase/ECDynArray.h"
// Candidate for 0x00459D90 Renderer::RemoveFrameBufferEffect. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.


class Renderer {
public:
    int pad0[0x60 / 4];
    ECBase::ECDynArray<void*> frameBufferEffects;
    void RemoveFrameBufferEffect(void* effect);
};

// FUNCTION: 0x00459D90
void Renderer::RemoveFrameBufferEffect(void* effect)
{
    void* value = effect;
    frameBufferEffects.RemoveValue(value);
}
