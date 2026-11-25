#include "Renderer/ThreadedGraphicsDriver.h"

// FUNCTION: 0x00A22000
Graphics::Texture2D* ::Renderer::ThreadedGraphicsDriver::CreateTextureFromMemory(const void* data, unsigned int size)
{
    return wrappedDriver->CreateTextureFromMemory(data, size);
}
