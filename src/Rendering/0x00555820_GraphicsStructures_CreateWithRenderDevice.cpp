// Candidate for 0x00555820 GraphicsStructures::CreateWithRenderDevice.

#include "D3DDriver/D3DGraphicsDriverManager.h"

namespace GraphicsStructures {
void* __cdecl LoadMorph(void* out, void* name, void* device);
}

namespace GraphicsStructures {
// FUNCTION: 0x00555820
void* __cdecl CreateWithRenderDevice(void* a, void* b)
{
    volatile int zero = 0;
    void* device = 0;
    D3DDriver::D3DGraphicsDriverManager* mgr = D3DDriver::D3DGraphicsDriverManager::Get();
    if (mgr != 0) {
        device = mgr->GetCurrentDriver();
    }
    LoadMorph(a, b, device);
    return a;
}
}
