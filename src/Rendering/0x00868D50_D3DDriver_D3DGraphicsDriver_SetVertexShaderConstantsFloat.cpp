#include "D3DDriver/D3DGraphicsDriver.h"

// FUNCTION: 0x00868D50
void D3DDriver::D3DGraphicsDriver::SetVertexShaderConstantsFloat(int startRegister, void* data, int count)
{
    device->SetVertexShaderConstantF(startRegister, (const float*)data, count);
}
