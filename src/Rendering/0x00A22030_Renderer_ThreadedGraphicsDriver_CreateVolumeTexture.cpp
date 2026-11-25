#include "Renderer/ThreadedGraphicsDriver.h"

// FUNCTION: 0x00A22030
Graphics::TextureVolume* ::Renderer::ThreadedGraphicsDriver::CreateVolumeTexture(unsigned int width, unsigned int height, unsigned int depth, unsigned int levels, unsigned int usage, int format)
{
    return wrappedDriver->CreateVolumeTexture(width, height, depth, levels, usage, format);
}
