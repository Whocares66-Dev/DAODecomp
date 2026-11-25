#include "Renderer/ThreadedGraphicsDriver.h"

// FUNCTION: 0x00A21F10
Graphics::SwapChain* ::Renderer::ThreadedGraphicsDriver::CreateSwapChain(HWND__* hwnd, int p2, int p3, bool p4, int p5, bool p6)
{
    return wrappedDriver->CreateSwapChain(hwnd, p2, p3, p4, p5, p6);
}
