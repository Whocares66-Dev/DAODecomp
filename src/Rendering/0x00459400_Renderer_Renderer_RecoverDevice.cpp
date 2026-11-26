#include "Renderer/Renderer.h"
#include "Graphics/GraphicsDriver.h"
#include "Eclipse/IGraphicsInternal.h"
#include "TexManager/TextureManager.h"

namespace Renderer {
void __cdecl CreateMainRenderTarget(unsigned int size);  // 0x004569F0
}

// FUNCTION: 0x00459400
void Renderer::Renderer::RecoverDevice()
{
    device->ResetDevice();
    TexManager::TextureManager::Get()->ReloadTextures(true);
    ::Renderer::CreateMainRenderTarget(1);
    if (g_graphics != 0) {
        g_graphics->MarkMixGuiMoviesDirty();
    }
}
