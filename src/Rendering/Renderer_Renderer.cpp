#include "Renderer/Renderer.h"
#include "Graphics/GraphicsDriver.h"
#include "Eclipse/IGraphicsInternal.h"
#include "TexManager/TextureManager.h"
#include "Renderer/MoviePlayerInternal.h"
#include "Graphics/MaterialManager.h"  // verified class header (tools/adopt.py)

namespace Renderer {
void __cdecl CreateMainRenderTarget(unsigned int size);  // 0x004569F0
}

// From src/Rendering/0x00459570_Renderer_Renderer_AttachWindow.cpp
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

// From src/Rendering/0x004598A0_Renderer_Renderer_Clear.cpp
// FUNCTION: 0x004598A0
void Renderer::Renderer::Clear()
{
    if (unk48 != 0) {
        Graphics::GraphicsDriver* drv = (Graphics::GraphicsDriver*)Graphics::GetCurrentDriver();
        drv->SetClearColor(clearColor.r, clearColor.g, clearColor.b, clearColor.a);
        drv = (Graphics::GraphicsDriver*)Graphics::GetCurrentDriver();
        drv->Clear(unk48);
    }
}

// From src/Rendering/0x0045A9D0_Renderer_Renderer_IsFullScreen.cpp
// FUNCTION: 0x0045A9D0
bool Renderer::Renderer::IsFullScreen()
{
    const DisplaySettings* s = &static_cast<const DisplaySettings&>(device->GetDisplaySettings());
    return s->windowed == false;
}

// From src/Rendering/0x00459400_Renderer_Renderer_RecoverDevice.cpp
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

// From src/Rendering/0x004594D0_Renderer_Renderer_ResetDisplay.cpp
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
