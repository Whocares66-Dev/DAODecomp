namespace D3DDriver {

class IDirect3DResource9 {
public:
    virtual long __stdcall QueryInterface(const void* riid, void** ppv);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
};

class D3DGraphicsDriver;

class D3DResetable {
public:
    D3DResetable(D3DGraphicsDriver* driver);
    virtual ~D3DResetable();
    virtual void ReleaseForReset();
    virtual void OnDeviceReset() = 0;
    virtual void OnDeviceLost(int unused) = 0;
    virtual void IsLost();
    D3DGraphicsDriver* driver;
    bool lost;
    bool registered;
    unsigned short unkA;
    int unkC;
    IDirect3DResource9* d3dResource;   // +0x10
};

}

// FUNCTION: 0x0086FF60
void D3DDriver::D3DResetable::OnDeviceLost(int unused)
{
    lost = true;
    if (d3dResource != 0) {
        d3dResource->Release();
    }
    d3dResource = 0;
}
