#include "D3DDriver/D3DGraphicsDriver.h"
#include "D3DDriver/D3DStateCache.h"  // verified class header (tools/adopt.py)
namespace D3DDriver {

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
