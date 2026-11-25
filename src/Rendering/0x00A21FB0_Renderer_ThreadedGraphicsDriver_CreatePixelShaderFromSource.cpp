#include "Renderer/ThreadedGraphicsDriver.h"
#include "ECBase/ECString.h"

// FUNCTION: 0x00A21FB0
Graphics::PixelShader* ::Renderer::ThreadedGraphicsDriver::CreatePixelShaderFromSource(const ECBase::ECString& a, const ECBase::ECString& b, const ECBase::ECString& c)
{
    return wrappedDriver->CreatePixelShaderFromSource(a, b, c);
}
