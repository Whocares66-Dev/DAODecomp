#include "D3DDriver/D3DGraphicsDriver.h"

// FUNCTION: 0x00868E10
void D3DDriver::D3DGraphicsDriver::SetShaderConstants(int startRegister, void* data, int count, bool vertex, bool isFloat)
{
    if (vertex) {
        if (isFloat) {
            device->SetVertexShaderConstantF(startRegister, (const float*)data, count);
            return;
        }
        device->SetVertexShaderConstantI(startRegister, (const int*)data, count);
        return;
    }
    if (isFloat) {
        device->SetPixelShaderConstantF(startRegister, (const float*)data, count);
        return;
    }
    device->SetPixelShaderConstantI(startRegister, (const int*)data, count);
}
