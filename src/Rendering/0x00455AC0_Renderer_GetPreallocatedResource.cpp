// Candidate for 0x00455AC0 ::Renderer::GetPreallocatedResource.

#include "Renderer/FrameBufferEffects.h"  // verified class header (tools/adopt.py)
namespace Renderer {

// FUNCTION: 0x00455AC0
void* __cdecl GetPreallocatedResource(int index)
{
    void* r = 0;
    if (index > 0 && (unsigned)index <= 1)
        r = ::Renderer::FrameBufferEffects::s_preallocatedResources[index - 1];
    return r;
}

}
