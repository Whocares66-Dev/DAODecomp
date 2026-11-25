#include "D3DDriver/D3DGraphicsDriver.h"
#include "D3DDriver/D3DPixelShader.h"  // verified class header (tools/adopt.py)

namespace D3DDriver {

}

// FUNCTION: 0x00868A20
Graphics::PixelShader* D3DDriver::D3DGraphicsDriver::CreatePixelShaderFromBytecode(void* bytecode)
{
    if (device != 0) {
        return new D3DPixelShader(bytecode, device, this);
    }
    return 0;
}
