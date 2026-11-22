// The capabilities header carries a minimal driver view; this file needs the fuller layout below.
#define D3DGraphicsDriver D3DGraphicsDriverCapsView
#include "D3DDriver/D3DGraphicsCapabilitiesDriver.h"
#undef D3DGraphicsDriver

namespace D3DDriver {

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
        device->Release();
    }
    device = dev;
    int caps[0x4c];
    dev->GetDeviceCaps((D3DCAPS9*)caps);
    capsDriver->Initialize((const D3DCAPS9*)caps);
    stateCache.SetDevice(device, (const D3DCAPS9*)caps);
}
