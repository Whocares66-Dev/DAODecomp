namespace D3DDriver {
class D3DPixelShader {
public:
    int pad0[0xa4 / 4];
    D3DPixelShader(int a, int b, int c, void* device, void* owner);
};

class D3DGraphicsDriver {
public:
    int pad0[0x100 / 4];
    void* device;  // +0x100
    D3DPixelShader* CreatePixelShaderFromSource(int a, int b, int c);
};
}

// FUNCTION: 0x00868AB0
D3DDriver::D3DPixelShader* D3DDriver::D3DGraphicsDriver::CreatePixelShaderFromSource(int a, int b, int c)
{
    if (device != 0) {
        return new D3DPixelShader(a, b, c, device, this);
    }
    return 0;
}
