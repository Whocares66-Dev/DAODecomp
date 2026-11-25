#include "Renderer/ThreadedGraphicsDriver.h"

// FUNCTION: 0x00A22020
Graphics::TextureCubeMap* ::Renderer::ThreadedGraphicsDriver::CreateTextureCubeMap(unsigned int a1, unsigned int a2, unsigned int a3, unsigned int a4, unsigned int a5)
{
    return wrappedDriver->CreateTextureCubeMap(a1, a2, a3, a4, a5);
}
