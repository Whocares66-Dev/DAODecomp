#include "Renderer/ThreadedGraphicsDriver.h"

// FUNCTION: 0x00A22090
void ::Renderer::ThreadedGraphicsDriver::GetClearColor(float* r, float* g, float* b, float* a)
{
    wrappedDriver->GetClearColor(r, g, b, a);
}
