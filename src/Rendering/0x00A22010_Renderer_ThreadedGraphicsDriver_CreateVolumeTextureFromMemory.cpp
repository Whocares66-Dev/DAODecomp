#include "Renderer/ThreadedGraphicsDriver.h"

// FUNCTION: 0x00A22010
Graphics::TextureVolume* ::Renderer::ThreadedGraphicsDriver::CreateVolumeTextureFromMemory(unsigned int a1, unsigned int a2, unsigned int a3, unsigned int a4, unsigned int a5, int a6, const void* a7, unsigned int a8)
{
    return wrappedDriver->CreateVolumeTextureFromMemory(a1, a2, a3, a4, a5, a6, a7, a8);
}
