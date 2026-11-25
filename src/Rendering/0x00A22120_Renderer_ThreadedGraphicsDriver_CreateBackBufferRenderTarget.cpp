#include "Renderer/ThreadedGraphicsDriver.h"

// FUNCTION: 0x00A22120
Graphics::RenderTarget* ::Renderer::ThreadedGraphicsDriver::CreateBackBufferRenderTarget(int backBufferIndex, int a2)
{
    return wrappedDriver->CreateBackBufferRenderTarget(backBufferIndex, a2);
}
