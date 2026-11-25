#include "Renderer/ThreadedGraphicsDriver.h"

// FUNCTION: 0x00A21F60
Graphics::Batch* ::Renderer::ThreadedGraphicsDriver::CreateIndexedBatch(void* a1, void* a2, unsigned int a3, unsigned int a4, int a5, int a6, int a7, void* a8, int a9, int a10, bool a11)
{
    return wrappedDriver->CreateIndexedBatch(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11);
}
