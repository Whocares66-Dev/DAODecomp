#include "Renderer/ThreadedGraphicsDriver.h"

// FUNCTION: 0x00A23A40
void ::Renderer::ThreadedGraphicsDriver::SetShaderParameterData(void* param, int index, void* data, int size)
{
    SetShaderParameterData(param, index, (const void*)data, size);
}
