// Candidate for 0x00459610 Renderer::AddFrameBufferEffect. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "Renderer/FrameBufferEffects.h"  // verified class header (tools/adopt.py)
namespace Renderer {
class Renderer {
public:
    int pad0[0x60 / 4];
    FrameBufferEffects frameBufferEffects;

    void AddFrameBufferEffect(void* effect);
};
}

// FUNCTION: 0x00459610
void Renderer::Renderer::AddFrameBufferEffect(void* effect)
{
    frameBufferEffects.Add(effect, 1);
}
