#include "D3DDriver/D3DStateCache.h"  // verified class header (tools/adopt.py)
namespace D3DDriver {
class D3DGraphicsDriver {
public:
    int pad0[0x100 / 4];
    IDirect3DDevice9* device;
    int pad1[(0x1ac - 0x104) / 4];
    D3DStateCache stateCache;
    bool inScene;
    void EndScene();
};
}

// FUNCTION: 0x00868760
void D3DDriver::D3DGraphicsDriver::EndScene()
{
    if (inScene) {
        stateCache.Flush(0);
        IDirect3DDevice9* dev = device;
        dev->EndScene();
        inScene = false;
    }
}
