void* operator_new(unsigned int size);

namespace D3DDriver {

class D3DGraphicsDriver;

class D3DVertexShader {
public:
    int pad0[0x88 / 4];
    D3DVertexShader(int a, int b, int c, void* device, D3DGraphicsDriver* owner);
};

class D3DGraphicsDriver {
public:
    int pad0[0x100 / 4];
    void* device;                                   // +0x100
    D3DVertexShader* CreateVertexShaderFromSource(int a1, int a2, int a3);
};
}

// FUNCTION: 0x00868C60
D3DDriver::D3DVertexShader* D3DDriver::D3DGraphicsDriver::CreateVertexShaderFromSource(int a1, int a2, int a3)
{
    if (device != 0) {
        return new D3DVertexShader(a1, a2, a3, device, this);
    }
    return 0;
}
