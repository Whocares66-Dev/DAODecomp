#include <windows.h>

struct IDirect3DSwapChain9 {
    virtual void __stdcall QueryInterface();
    virtual void __stdcall AddRef();
    virtual void __stdcall Release();
    virtual HRESULT __stdcall Present(const RECT* src, const RECT* dest, HWND wnd, const RGNDATA* dirty, DWORD flags);
};

namespace D3DDriver {
class D3DSwapChain {
public:
    int pad0[4];
    IDirect3DSwapChain9* d3dSwapChain;
    bool Present();
};
}

// FUNCTION: 0x00879180
bool D3DDriver::D3DSwapChain::Present()
{
    HRESULT hr = this->d3dSwapChain->Present(0, 0, 0, 0, 0);
    if (hr == (HRESULT)0x88760868) return false;
    return true;
}
