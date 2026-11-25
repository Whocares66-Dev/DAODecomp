#include "D3DDriver/D3DGraphicsDriver.h"

// FUNCTION: 0x00868DB0
void D3DDriver::D3DGraphicsDriver::SetPixelShaderConstantsFloat(int startRegister, void* data, int count)
{
    device->SetPixelShaderConstantF(startRegister, (const float*)data, count);
}
