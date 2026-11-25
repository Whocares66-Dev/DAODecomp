#include "Renderer/ThreadedGraphicsDriver.h"

// FUNCTION: 0x00A21FC0
Graphics::VertexShader* ::Renderer::ThreadedGraphicsDriver::CreateVertexShaderFromBytecode(void* bytecode)
{
    return wrappedDriver->CreateVertexShaderFromBytecode(bytecode);
}
