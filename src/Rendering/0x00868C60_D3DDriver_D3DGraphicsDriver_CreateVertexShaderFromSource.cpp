#include "D3DDriver/D3DVertexShader.h"  // verified class header (tools/adopt.py)

namespace D3DDriver {

class D3DGraphicsDriver;

class D3DGraphicsDriver {
public:
    int pad0[0x100 / 4];
    IDirect3DDevice9* device;                                   // +0x100
    D3DVertexShader* CreateVertexShaderFromSource(const ECBase::ECString& a1, const ECBase::ECString& a2, const ECBase::ECString& a3);
};
}

// FUNCTION: 0x00868C60
D3DDriver::D3DVertexShader* D3DDriver::D3DGraphicsDriver::CreateVertexShaderFromSource(const ECBase::ECString& a1, const ECBase::ECString& a2, const ECBase::ECString& a3)
{
    if (device != 0) {
        return new D3DVertexShader(a1, a2, a3, device, this);
    }
    return 0;
}
