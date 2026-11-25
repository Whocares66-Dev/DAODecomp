#include "Graphics/GraphicsDriverManager.h"
#include "D3DDriver/D3DGraphicsCapabilitiesDriverManager.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include <windows.h>
#include <new>
#include "Graphics/ExternalDeviceCaps.h"  // verified class header (tools/adopt.py)




namespace D3DDriver {



// FUNCTION: 0x008653C0
bool D3DGraphicsDriverManager::Initialize()
{
    direct3D9 = (int)Direct3DCreate9(0x20);
    if (direct3D9 == 0) {
        return false;
    }
    D3DGraphicsCapabilitiesDriverManager* m = (D3DGraphicsCapabilitiesDriverManager*)::operator new(8);
    D3DGraphicsCapabilitiesDriverManager* p;
    if (m != 0) {
        p = new (m) D3DGraphicsCapabilitiesDriverManager((void*)direct3D9);
    } else {
        p = 0;
    }
    capabilitiesManager = (int)p;
    initialized = true;
    return true;
}

}
