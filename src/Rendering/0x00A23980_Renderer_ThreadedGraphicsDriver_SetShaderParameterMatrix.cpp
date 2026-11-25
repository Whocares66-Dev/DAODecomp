#include "Renderer/ThreadedGraphicsDriver.h"

// FUNCTION: 0x00A23980
void ::Renderer::ThreadedGraphicsDriver::SetShaderParameterMatrix(void* param, int index, void* data)
{
    ThreadedGraphicsDriver::SetShaderParameterData(param, index, (const void*)data, 0x40);
}
