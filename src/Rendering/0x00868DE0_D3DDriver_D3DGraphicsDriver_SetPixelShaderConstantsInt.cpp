#include "D3DDriver/D3DGraphicsDriver.h"

// FUNCTION: 0x00868DE0
void D3DDriver::D3DGraphicsDriver::SetPixelShaderConstantsInt(int startRegister, void* data, int count)
{
    device->SetPixelShaderConstantI(startRegister, (const int*)data, count);
}
