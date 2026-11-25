#include "Renderer/ThreadedGraphicsDriver.h"

// FUNCTION: 0x00A21F20
Graphics::SwapChain* ::Renderer::ThreadedGraphicsDriver::CreateDefaultSwapChain(bool p)
{
    return wrappedDriver->CreateDefaultSwapChain(p);
}
