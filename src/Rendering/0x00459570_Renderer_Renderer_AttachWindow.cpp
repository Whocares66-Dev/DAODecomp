#include "Renderer/Renderer.h"
#include "Graphics/GraphicsDriver.h"
#include "Eclipse/IGraphicsInternal.h"
#include "TexManager/TextureManager.h"

// FUNCTION: 0x00459570
bool Renderer::Renderer::AttachWindow(void* hwnd, int* width, int* height, int flag)
{
    Graphics::GetSubmitDriver()->DestroySwapChain((Graphics::SwapChain*)surface0C);
    g_graphics->WaitForRenderThread();
    surface0C = 0;
    ShowWindow((HWND)hwnd, 1);
    if (flag46 == 0) {
        device->SetDisplayMode(width, height, *reinterpret_cast<bool*>(&flag));
        TexManager::TextureManager::Get()->ReloadTextures(true);
    }
    if (flag46 == 1) {
        surface0C = device->CreateSwapChain((HWND__*)hwnd, *width, *height, 1, 1, 0);
    } else {
        surface0C = device->CreateDefaultSwapChain(0);
    }
    return true;
}
