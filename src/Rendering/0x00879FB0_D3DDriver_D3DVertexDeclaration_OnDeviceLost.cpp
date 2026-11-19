namespace D3DDriver {

class IDirect3DVertexDeclaration9 {
public:
    virtual long __stdcall QueryInterface(const void* riid, void** ppv);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
};

class D3DVertexDeclaration {
public:
    int unk0[4];
    IDirect3DVertexDeclaration9* d3dDeclaration;   // +0x10
    void OnDeviceLost(int unused);
};

}

// FUNCTION: 0x00879FB0
void D3DDriver::D3DVertexDeclaration::OnDeviceLost(int unused)
{
    d3dDeclaration->Release();
    d3dDeclaration = 0;
}
