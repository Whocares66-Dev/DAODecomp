#include <windows.h>

struct IDirect3DDevice9;

extern "C" long __stdcall D3DXCreateEffect(IDirect3DDevice9* device, const void* data, unsigned int size,
    const void* defines, void* include, unsigned long flags, void* pool, void** effect, void** errors);

namespace Graphics {
class RenderFX {
public:
    virtual ~RenderFX();
};
}

namespace D3DDriver {
class D3DRenderFX : public Graphics::RenderFX {
public:
    D3DRenderFX(const void* data, IDirect3DDevice9* device, unsigned int size);
    virtual ~D3DRenderFX();
    void* D3DRenderFX_data;
};
}

// FUNCTION: 0x00873FE0
D3DDriver::D3DRenderFX::D3DRenderFX(const void* data, IDirect3DDevice9* device, unsigned int size)
{
    D3DXCreateEffect(device, data, size, 0, 0, 0, 0, &this->D3DRenderFX_data, 0);
}
