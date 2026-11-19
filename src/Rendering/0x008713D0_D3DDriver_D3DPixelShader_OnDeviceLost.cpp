namespace D3DDriver {

class IDirect3DPixelShader9 {
public:
    virtual long __stdcall QueryInterface(const void* riid, void** ppv);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
};

class D3DPixelShader {
public:
    void OnDeviceLost(int unused);
    int pad0[2];
    bool unk8;
    int pad1[1];
    IDirect3DPixelShader9* shader;   // +0x10
};

}

// FUNCTION: 0x008713D0
void D3DDriver::D3DPixelShader::OnDeviceLost(int unused)
{
    IDirect3DPixelShader9* s = shader;
    unk8 = true;
    if (s != 0) {
        s->Release();
        shader = 0;
    }
}
