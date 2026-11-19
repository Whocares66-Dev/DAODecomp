void __cdecl operator delete(void* p);

namespace D3DDriver {

class D3DGraphicsDriver;

class D3DPixelShader {
public:
    int pad0[0xa4 / 4];
    D3DPixelShader(void* bytecode, void* device, D3DGraphicsDriver* driver);
};

class D3DGraphicsDriver {
public:
    int pad0[0x100 / 4];
    void* device;  // +0x100
    D3DPixelShader* CreatePixelShaderFromBytecode(void* bytecode);
};
}

// FUNCTION: 0x00868A20
D3DDriver::D3DPixelShader* D3DDriver::D3DGraphicsDriver::CreatePixelShaderFromBytecode(void* bytecode)
{
    if (device != 0) {
        return new D3DPixelShader(bytecode, device, this);
    }
    return 0;
}
