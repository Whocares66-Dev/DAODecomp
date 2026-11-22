// Candidate for 0x00456E60 Renderer::FindFrameBufferEffect. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "Renderer/FrameBufferEffects.h"  // verified class header (tools/adopt.py)
namespace Renderer {

// FUNCTION: 0x00456E60
FrameBufferEffect* __cdecl FindFrameBufferEffect(ECBase::ECString* name)
{
    return g_loadedFrameBufferEffects.Find(name);
}

}
