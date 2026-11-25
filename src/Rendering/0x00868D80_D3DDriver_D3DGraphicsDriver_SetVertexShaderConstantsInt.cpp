#include "D3DDriver/D3DGraphicsDriver.h"
#include <windows.h>
#include <d3d9.h>

namespace D3DDriver {

}

// FUNCTION: 0x00868D80
void D3DDriver::D3DGraphicsDriver::SetVertexShaderConstantsInt(int startRegister, void* data_, int count)
{
    const int* data = (const int*)data_;
    device->SetVertexShaderConstantI(startRegister, data, count);
}
