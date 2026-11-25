#include "Renderer/ThreadedGraphicsDriver.h"
// Candidate for 0x00A23A50 ::Renderer::ThreadedGraphicsDriver::SetVertexShaderConstantsFloat.

// FUNCTION: 0x00A23A50
void ::Renderer::ThreadedGraphicsDriver::SetVertexShaderConstantsFloat(int startRegister, void* data, int count)
{
    ThreadedGraphicsDriver::SetShaderConstants(startRegister, (const void*)data, count, true, true);
}
