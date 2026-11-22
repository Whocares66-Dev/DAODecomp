#include "D3DDriver/D3DVertexShader.h"  // verified class header (tools/adopt.py)
void* operator_new(unsigned int size);

namespace D3DDriver {

class D3DGraphicsDriver;

class D3DGraphicsDriver {
public:
    int pad0[0x100 / 4];
    IDirect3DDevice9* device;                                   // +0x100
    D3DVertexShader* CreateVertexShaderFromSource(const std::wstring& a1, const std::wstring& a2, const std::wstring& a3);
};
}

// FUNCTION: 0x00868C60
D3DDriver::D3DVertexShader* D3DDriver::D3DGraphicsDriver::CreateVertexShaderFromSource(const std::wstring& a1, const std::wstring& a2, const std::wstring& a3)
{
    if (device != 0) {
        return new D3DVertexShader(a1, a2, a3, device, this);
    }
    return 0;
}
