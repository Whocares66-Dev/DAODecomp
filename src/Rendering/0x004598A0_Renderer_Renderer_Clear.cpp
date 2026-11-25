#include "Renderer/Renderer.h"
#include "Graphics/GraphicsDriver.h"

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
