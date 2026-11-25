#include "Renderer/ThreadedGraphicsDriver.h"

// FUNCTION: 0x00A21FE0
Graphics::Texture2D* ::Renderer::ThreadedGraphicsDriver::CreateTexture2D(int width, int height, int levels, unsigned int usageMask, int formatIndex, int type)
{
    return wrappedDriver->CreateTexture2D(width, height, levels, usageMask, formatIndex, type);
}
