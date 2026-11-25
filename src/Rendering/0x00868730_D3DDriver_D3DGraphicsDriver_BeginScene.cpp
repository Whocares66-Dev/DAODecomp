#include "D3DDriver/D3DGraphicsDriver.h"
#include "D3DDriver/D3DStateCache.h"  // verified class header (tools/adopt.py)
namespace D3DDriver {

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
