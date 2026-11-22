#include "D3DDriver/D3DStateCache.h"  // verified class header (tools/adopt.py)
namespace D3DDriver {
class D3DGraphicsDriver {
public:
    int pad0[0x100 / 4];
    IDirect3DDevice9* device;
    int pad1[(0x1ac - 0x104) / 4];
    D3DStateCache stateCache;
    bool inScene;
    void BeginScene();
};
}

// FUNCTION: 0x00868730
void D3DDriver::D3DGraphicsDriver::BeginScene()
{
    if (!inScene) {
        IDirect3DDevice9* dev = device;
        dev->BeginScene();
        inScene = true;
    }
    stateCache.FUN_0086F420();
}
