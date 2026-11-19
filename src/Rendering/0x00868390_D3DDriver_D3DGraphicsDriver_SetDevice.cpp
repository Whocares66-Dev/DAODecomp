struct IDirect3DDevice9;
struct D3DCAPS9;

namespace D3DDriver {

class D3DGraphicsCapabilitiesDriver {
public:
    void Initialize(void* caps);
};

class D3DStateCache {
public:
    void SetDevice(IDirect3DDevice9* dev, const D3DCAPS9* caps);
};

class D3DGraphicsDriver {
public:
    int pad0[0xfc / 4];
    D3DGraphicsCapabilitiesDriver* capsDriver;  // +0xFC
    IDirect3DDevice9* device;                   // +0x100
    int pad1[(0x1ac - 0x104) / 4];
    D3DStateCache stateCache;                   // +0x1AC
    void SetDevice(IDirect3DDevice9* dev);
};
}

// FUNCTION: 0x00868390
void D3DDriver::D3DGraphicsDriver::SetDevice(IDirect3DDevice9* dev)
{
    if (device != 0) {
        ((int (__stdcall*)(void*))(*(void***)device)[2])(device);
    }
    device = dev;
    int caps[0x4c];
    ((int (__stdcall*)(void*, void*))(*(void***)dev)[0x1c / 4])(dev, caps);
    capsDriver->Initialize(caps);
    stateCache.SetDevice(device, (const D3DCAPS9*)caps);
}
