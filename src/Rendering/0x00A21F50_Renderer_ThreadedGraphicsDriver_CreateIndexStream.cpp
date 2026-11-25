#include "Renderer/ThreadedGraphicsDriver.h"

// FUNCTION: 0x00A21F50
Graphics::IndexRenderStream* ::Renderer::ThreadedGraphicsDriver::CreateIndexStream(const void* a1, unsigned int a2, unsigned int a3, unsigned int a4)
{
    return wrappedDriver->CreateIndexStream(a1, a2, a3, a4);
}
