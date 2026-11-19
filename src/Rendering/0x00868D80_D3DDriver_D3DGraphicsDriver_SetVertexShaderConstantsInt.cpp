#include <windows.h>
#include <d3d9.h>

namespace D3DDriver {
class D3DGraphicsDriver {
public:
    int unk0;
    int renderStateValueTable[0x33];
    int samplerStateValueTable[11];
    int pad0[(0x100 - 0xfc) / 4];
    IDirect3DDevice9* device;
    void SetVertexShaderConstantsInt(int startRegister, const int* data, unsigned int count);
};
}

// FUNCTION: 0x00868D80
void D3DDriver::D3DGraphicsDriver::SetVertexShaderConstantsInt(int startRegister, const int* data, unsigned int count)
{
    device->SetVertexShaderConstantI(startRegister, data, count);
}
