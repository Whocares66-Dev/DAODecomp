#include "D3DDriver/D3DSwapChain.h"
#include <windows.h>
#include "Graphics/SwapChain.h"  // verified class header (tools/adopt.py)
#include "D3DDriver/D3DResetable.h"  // verified class header (tools/adopt.py)



// FUNCTION: 0x00869DA0
D3DDriver::D3DSwapChain::D3DSwapChain(IDirect3DSwapChain9* sc, D3DGraphicsDriver* drv, HWND wnd, IDirect3DSurface9* depth, bool flag)
    : D3DResetable(drv)
{
    d3dSwapChain = sc;
    hwnd = wnd;
    driver2 = drv;
    depthStencil = depth;
    flag25 = flag;
    sc->GetBackBuffer(0, D3DBACKBUFFER_TYPE_MONO, &backBuffer);
    hasDepthStencil = depthStencil != 0;
}
