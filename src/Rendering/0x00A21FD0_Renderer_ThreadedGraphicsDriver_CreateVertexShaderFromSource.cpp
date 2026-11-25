#include "Renderer/ThreadedGraphicsDriver.h"
#include "ECBase/ECString.h"

// FUNCTION: 0x00A21FD0
Graphics::VertexShader* ::Renderer::ThreadedGraphicsDriver::CreateVertexShaderFromSource(const ECBase::ECString& a, const ECBase::ECString& b, const ECBase::ECString& c)
{
    return wrappedDriver->CreateVertexShaderFromSource(a, b, c);
}
