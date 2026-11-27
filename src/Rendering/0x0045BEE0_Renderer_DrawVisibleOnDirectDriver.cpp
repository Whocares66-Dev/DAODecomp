// Candidate for 0x0045BEE0 Renderer::DrawVisibleOnDirectDriver.

#include "Renderer/Renderer.h"
extern bool g_finalScenePass;

namespace Graphics {
void __cdecl SelectRenderThreadDriver(bool threaded);
}



// FUNCTION: 0x0045BEE0
void Renderer::Renderer::DrawVisibleOnDirectDriver()
{
    if (g_finalScenePass) {
        Graphics::SelectRenderThreadDriver(true);
    }
    DrawVisible();
}
