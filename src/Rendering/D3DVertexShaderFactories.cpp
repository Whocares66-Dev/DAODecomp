#include "D3DDriver/D3DGraphicsDriver.h"
#include "D3DDriver/D3DVertexShader.h"

// FUNCTION: 0x00868BD0
Graphics::VertexShader *D3DDriver::D3DGraphicsDriver::CreateVertexShaderFromBytecode(void *bytecode)
{
    if (device != 0)
    {
        return new D3DVertexShader(static_cast<const unsigned long *>(bytecode), device, this);
    }
    return 0;
}

// FUNCTION: 0x00868C60
Graphics::VertexShader *D3DDriver::D3DGraphicsDriver::CreateVertexShaderFromSource(const ECBase::ECString &a1,
                                                                                   const ECBase::ECString &a2,
                                                                                   const ECBase::ECString &a3)
{
    if (device != 0)
    {
        return new D3DVertexShader(a1, a2, a3, device, this);
    }
    return 0;
}
