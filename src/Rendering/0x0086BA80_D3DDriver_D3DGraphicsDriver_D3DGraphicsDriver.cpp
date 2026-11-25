#include "D3DDriver/D3DGraphicsDriver.h"
#include <windows.h>
#include <string.h>
#include <new>
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "D3DDriver/D3DStateCache.h"  // verified class header (tools/adopt.py)
#include "D3DDriver/D3DGraphicsCapabilitiesDriver.h"  // verified class header (tools/adopt.py)



namespace Multithreading {

}


namespace D3DDriver {
class D3DGraphicsDriverManager;


}

// FUNCTION: 0x0086BA80
D3DDriver::D3DGraphicsDriver::D3DGraphicsDriver(unsigned int* params, bool windowed, D3DDriver::D3DGraphicsDriverManager* mgr, HWND hwnd)
    : maxAnisotropy(1), windowed(windowed), manager(mgr), hwnd(hwnd), resetFailed(false), windowStyle(0),
      resetables(), resetablesMutex(true, 0), unsupportedFilterFlags(0), unsupportedFilterFlags2(0), stateCache()
{
    aspectCorrection = 1.0f;
    inScene = false;
    textureLoadWidth = -1;
    textureLoadHeight = -1;
    umbraRenderer = 0;
    resetables.Clear(false);
    parameterCopy = (D3DDisplaySettings*)::operator new(0x48);
    memcpy(parameterCopy, params, 0x48);
    device = 0;
    RECT rc;
    GetClientRect(hwnd, &rc);
    windowedRect = rc;
    RECT rc2;
    GetWindowRect(hwnd, &rc2);
    unk154 = rc2;
    memset(&fullscreenRect, 0, sizeof(fullscreenRect));
    windowStyle = GetWindowLongW(hwnd, -16);
    RECT bounds; bounds.left = 0; bounds.top = 0; bounds.bottom = params[5]; bounds.right = params[4];
    fullscreenRect = bounds;
    capsDriver = new D3DGraphicsCapabilitiesDriver(this);
    ClearStateValueTables();
    InitStateValueTables();
}
