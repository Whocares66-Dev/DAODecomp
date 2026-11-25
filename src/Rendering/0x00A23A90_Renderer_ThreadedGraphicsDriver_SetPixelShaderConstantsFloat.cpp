#include "Renderer/ThreadedGraphicsDriver.h"

// FUNCTION: 0x00A23A90
void ::Renderer::ThreadedGraphicsDriver::SetPixelShaderConstantsFloat(int startRegister, void* data, int count)
{
    ThreadedGraphicsDriver::SetShaderConstants(startRegister, (const void*)data, count, false, true);
}
