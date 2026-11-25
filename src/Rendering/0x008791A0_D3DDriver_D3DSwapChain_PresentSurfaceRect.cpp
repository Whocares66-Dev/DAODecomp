#include <d3d9.h>

#include "D3DDriver/D3DSwapChain.h"

// FUNCTION: 0x008791A0
bool D3DDriver::D3DSwapChain::PresentSurfaceRect(int left, int right, int top, int bottom, HWND hwndOverride)
{
    RECT src;
    RECT dst;
    dst.bottom = bottom;
    dst.right = right;
    dst.top = top;
    dst.left = left;
    src.bottom = bottom - top;
    src.top = 0;
    src.left = 0;
    src.right = right - left;
    HRESULT hr = this->d3dSwapChain->Present(&src, &dst, hwndOverride, 0, 0);
    if (hr == D3DERR_DEVICELOST) return false;
    return true;
}
