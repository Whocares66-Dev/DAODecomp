#include "Renderer/ThreadedGraphicsDriver.h"

// FUNCTION: 0x00A22130
Graphics::RenderTarget* ::Renderer::ThreadedGraphicsDriver::CreateTextureRenderTarget(void* a1, int a2, int a3)
{
    return wrappedDriver->CreateTextureRenderTarget(a1, a2, a3);
}
