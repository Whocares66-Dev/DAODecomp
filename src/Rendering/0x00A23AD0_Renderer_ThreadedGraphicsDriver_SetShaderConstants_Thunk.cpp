#include "Renderer/ThreadedGraphicsDriver.h"

// FUNCTION: 0x00A23AD0
void ::Renderer::ThreadedGraphicsDriver::SetShaderConstants(int startRegister, void* data, int count, bool vertex, bool isFloat)
{
    SetShaderConstants(startRegister, (const void*)data, count, vertex, isFloat);
}
