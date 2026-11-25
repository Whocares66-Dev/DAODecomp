#include "Renderer/ThreadedGraphicsDriver.h"

// FUNCTION: 0x00A21FA0
Graphics::PixelShader* ::Renderer::ThreadedGraphicsDriver::CreatePixelShaderFromBytecode(void* bytecode)
{
    return wrappedDriver->CreatePixelShaderFromBytecode(bytecode);
}
