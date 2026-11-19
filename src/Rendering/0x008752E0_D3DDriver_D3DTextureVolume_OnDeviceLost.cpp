namespace D3DDriver {

class IDirect3DVolumeTexture9 {
public:
    virtual long __stdcall QueryInterface(const void* riid, void** ppv);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
};

class D3DTextureVolume {
public:
    void OnDeviceLost(int unused);
private:
    int pad0[6];
public:
    IDirect3DVolumeTexture9* d3dTexture;   // +0x18
};

}

// FUNCTION: 0x008752E0
void D3DDriver::D3DTextureVolume::OnDeviceLost(int unused)
{
    if (d3dTexture) {
        d3dTexture->Release();
    }
    d3dTexture = 0;
}
