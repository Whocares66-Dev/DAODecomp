#include "Renderer/ThreadedGraphicsDriver.h"

// FUNCTION: 0x00A21F80
Graphics::Batch* ::Renderer::ThreadedGraphicsDriver::CreateBatchWithPrimitive(void* a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
    return wrappedDriver->CreateBatchWithPrimitive(a1, a2, a3, a4, a5, a6, a7);
}
