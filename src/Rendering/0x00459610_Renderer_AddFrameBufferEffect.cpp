// Candidate for 0x00459610 Renderer::AddFrameBufferEffect. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "Renderer/Renderer.h"
#include "Renderer/FrameBufferEffects.h"  // verified class header (tools/adopt.py)


// FUNCTION: 0x00459610
void Renderer::Renderer::AddFrameBufferEffect(void* effect)
{
    frameEffects.Add(effect, 1);
}
