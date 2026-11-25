// Candidate for 0x00456000 Renderer::BindMainRenderTarget.

#include "D3DDriver/D3DGraphicsDriverManager.h"

namespace Renderer {
class RenderTarget {
    public:
        int pad0[0x10 / 4];
        int handle;   // 0x10
    };
void SetRenderTarget(void* target, int slot);
void BindMainRenderTarget(unsigned char flag);
}

extern Renderer::RenderTarget* g_mainRenderTarget;

// FUNCTION: 0x00456000
void __cdecl Renderer::BindMainRenderTarget(unsigned char flag)
{
    SetRenderTarget(g_mainRenderTarget, 0);
    if (flag != 0) {
        int handle = g_mainRenderTarget->handle;
        D3DDriver::D3DGraphicsDriverManager* mgr = D3DDriver::D3DGraphicsDriverManager::Get();
        Graphics::GraphicsDriver* dev = mgr->GetCurrentDriver();
        dev->vfunction68((void*)handle);
    }
}
