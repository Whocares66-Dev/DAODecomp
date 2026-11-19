struct IDirect3DCubeTexture9 {
    virtual long __stdcall QueryInterface(const void* riid, void** ppv);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
};

namespace D3DDriver {

class D3DTextureCubeMap {
public:
    int pad0[4];                          // 0x00..0x0F (this = base at +0x30 of the full object)
    IDirect3DCubeTexture9* deviceTexture; // +0x10 here (+0x40 in the full object)
    void OnDeviceLost(int unused);
};

}

// FUNCTION: 0x00874D40
void D3DDriver::D3DTextureCubeMap::OnDeviceLost(int unused)
{
    if (deviceTexture) {
        deviceTexture->Release();
    }
    deviceTexture = 0;
}
