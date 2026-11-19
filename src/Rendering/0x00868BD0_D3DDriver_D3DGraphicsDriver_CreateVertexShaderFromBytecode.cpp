namespace D3DDriver {

class D3DGraphicsDriver;

class D3DVertexShader {
public:
    int pad0[0x88 / 4];
    D3DVertexShader(void* bytecode, void* device, D3DGraphicsDriver* driver);
};

class D3DGraphicsDriver {
public:
    int pad0[0x100 / 4];
    void* device;  // +0x100
    D3DVertexShader* CreateVertexShaderFromBytecode(void* bytecode);
};
}

// FUNCTION: 0x00868BD0
D3DDriver::D3DVertexShader* D3DDriver::D3DGraphicsDriver::CreateVertexShaderFromBytecode(void* bytecode)
{
    if (device != 0) {
        return new D3DVertexShader(bytecode, device, this);
    }
    return 0;
}
