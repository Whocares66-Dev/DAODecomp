#include "Renderer/ThreadedGraphicsDriver.h"

// FUNCTION: 0x00A21F70
Graphics::Batch* ::Renderer::ThreadedGraphicsDriver::CreateBatch(void* a1, unsigned int a2, unsigned int a3, unsigned int a4, void* a5, int a6)
{
    return wrappedDriver->CreateBatch(a1, a2, a3, a4, a5, a6);
}
