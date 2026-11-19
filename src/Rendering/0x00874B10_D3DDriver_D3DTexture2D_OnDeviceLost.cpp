namespace D3DDriver {

class IDirect3DTexture9 {
public:
    virtual long __stdcall QueryInterface(const void* riid, void** ppv);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
};

class D3DTexture2D {
public:
    virtual void vf00();
    virtual void ReleaseForReset(int arg);
    virtual void OnDeviceReset();
    virtual void OnDeviceLost(int arg);
    int pad0[4];
    IDirect3DTexture9* deviceTexture;   // +0x14
};

}

// FUNCTION: 0x00874B10
void D3DDriver::D3DTexture2D::OnDeviceLost(int arg)
{
    if (deviceTexture != 0) {
        deviceTexture->Release();
    }
    deviceTexture = 0;
}
