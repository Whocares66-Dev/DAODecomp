#include "Renderer/ThreadedGraphicsDriver.h"
// Candidate for 0x00A23AB0 ::Renderer::ThreadedGraphicsDriver::SetPixelShaderConstantsInt.

// FUNCTION: 0x00A23AB0
void ::Renderer::ThreadedGraphicsDriver::SetPixelShaderConstantsInt(int startRegister, void* data, int count)
{
    ThreadedGraphicsDriver::SetShaderConstants(startRegister, (const void*)data, count, false, false);
}
