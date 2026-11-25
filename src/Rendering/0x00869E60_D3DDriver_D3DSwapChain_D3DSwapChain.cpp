#include <windows.h>
#include "Graphics/SwapChain.h"  // verified class header (tools/adopt.py)
#include "D3DDriver/D3DResetable.h"  // verified class header (tools/adopt.py)

inline Graphics::SwapChain::~SwapChain() {}

#include "D3DDriver/D3DSwapChain.h"

// FUNCTION: 0x00869E60
D3DDriver::D3DSwapChain::~D3DSwapChain()
{
    if (depthStencil != 0) {
        depthStencil->Release();
    }
    if (backBuffer != 0) {
        backBuffer->Release();
    }
    if (reinterpret_cast<IDirect3DSwapChain9*>(d3dSwapChain) != 0) {
        reinterpret_cast<IDirect3DSwapChain9*>(d3dSwapChain)->Release();
    }
}
