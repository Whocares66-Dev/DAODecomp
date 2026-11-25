#include "Renderer/ThreadedGraphicsDriver.h"

// FUNCTION: 0x00A21F40
Graphics::VertexRenderStream* ::Renderer::ThreadedGraphicsDriver::CreateVertexStream(void* a1, unsigned int a2, unsigned int a3, int a4, bool a5, bool a6)
{
    return wrappedDriver->CreateVertexStream(a1, a2, a3, a4, a5, a6);
}
