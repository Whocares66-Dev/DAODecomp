#include "Renderer/ThreadedGraphicsDriver.h"
// Candidate for 0x00A23A70 ::Renderer::ThreadedGraphicsDriver::SetVertexShaderConstantsInt.

// FUNCTION: 0x00A23A70
void ::Renderer::ThreadedGraphicsDriver::SetVertexShaderConstantsInt(int startRegister, void* data, int count)
{
    ThreadedGraphicsDriver::SetShaderConstants(startRegister, (const void*)data, count, true, false);
}
