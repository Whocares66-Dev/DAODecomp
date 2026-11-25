#include "Renderer/ThreadedGraphicsDriver.h"
// Candidate for 0x00A23850 ::Renderer::ThreadedGraphicsDriver::SetShaderParameterScalar.

// FUNCTION: 0x00A23850
void ::Renderer::ThreadedGraphicsDriver::SetShaderParameterScalar(void* param, int index, void* data)
{
    ThreadedGraphicsDriver::SetShaderParameterData(param, index, (const void*)data, 4);
}
