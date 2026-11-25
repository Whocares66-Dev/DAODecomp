#include "D3DDriver/D3DGraphicsDriver.h"
// The capabilities header carries a minimal driver view; this file needs the fuller layout below.
#include "D3DDriver/D3DStateCache.h"  // verified class header (tools/adopt.py)
#define D3DGraphicsDriver D3DGraphicsDriverCapsView
#include "D3DDriver/D3DGraphicsCapabilitiesDriver.h"
#undef D3DGraphicsDriver

namespace D3DDriver {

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
