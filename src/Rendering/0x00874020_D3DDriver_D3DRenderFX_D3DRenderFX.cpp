#include <windows.h>

namespace Graphics {
class RenderFX {
public:
    virtual ~RenderFX() {}
};
}

namespace D3DDriver {
class D3DRenderFX : public Graphics::RenderFX {
public:
    virtual ~D3DRenderFX();
    void* D3DRenderFX_data;
};
}

// FUNCTION: 0x00874020
D3DDriver::D3DRenderFX::~D3DRenderFX()
{
    void* effect = this->D3DRenderFX_data;
    ((void (__stdcall*)(void*))(*(void***)effect)[2])(effect);
}
