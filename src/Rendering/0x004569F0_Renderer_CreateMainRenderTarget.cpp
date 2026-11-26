#include "Renderer/FrameBufferEffects.h"  // verified class header (tools/adopt.py)

namespace Renderer {
void __cdecl ReleaseRenderTargets(unsigned char release);

class Renderer {
public:
    static void __cdecl CreateMainRenderTarget(unsigned int size);
};
}

// FUNCTION: 0x004569F0
void __cdecl Renderer::Renderer::CreateMainRenderTarget(unsigned int size)
{
    Graphics::GetSubmitDriver()->DestroyRenderTarget(g_mainRenderTarget);
    Graphics::RenderTarget* t = FrameBufferEffects::s_driver->CreateBackBufferRenderTarget(0, (size << 16) | 2);
    g_mainRenderTarget = t;
    if (t != 0) {
        t->unk8 = 1.0f;
        ((Graphics::RenderTarget* volatile&)g_mainRenderTarget)->unkC = 1.0f;
        ReleaseRenderTargets(0);
        FrameBufferEffects::OnResize(FrameBufferEffects::s_mainWidth, FrameBufferEffects::s_mainHeight,
            g_mainRenderTarget->vf04(), g_mainRenderTarget->vf08(), 1);
    }
}
