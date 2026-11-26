#include "Renderer/Renderer.h"
#include "Renderer/MoviePlayerInternal.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/MaterialManager.h"  // verified class header (tools/adopt.py)
#include "Eclipse/IGraphicsInternal.h"
#include "TexManager/TextureManager.h"

namespace Renderer {
void __cdecl CreateMainRenderTarget(unsigned int size);  // 0x004569F0
}

// FUNCTION: 0x004594D0
void Renderer::Renderer::ResetDisplay()
{
    if (vf34() != 0) {
        vf34()->SetHidden(true);
    }
    device->ToggleFullscreen();
    TexManager::TextureManager::Get()->ReloadTextures(true);
    ::Renderer::CreateMainRenderTarget(2);
    if (g_graphics != 0) {
        g_graphics->MarkMixGuiMoviesDirty();
    }
    Graphics::MaterialManager::Get()->ReloadShaders();
    if (vf34() != 0) {
        vf34()->OnDeviceReset();
        vf34()->SetHidden(false);
    }
}
