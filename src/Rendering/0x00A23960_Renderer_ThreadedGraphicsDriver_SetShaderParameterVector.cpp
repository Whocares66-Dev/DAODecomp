#include "Renderer/ThreadedGraphicsDriver.h"

// FUNCTION: 0x00A23960
void ::Renderer::ThreadedGraphicsDriver::SetShaderParameterVector(void* param, int index, void* data)
{
    ThreadedGraphicsDriver::SetShaderParameterData(param, index, (const void*)data, 0x10);
}
