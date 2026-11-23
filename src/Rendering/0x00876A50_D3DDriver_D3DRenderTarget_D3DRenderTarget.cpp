#include <d3d9.h>
namespace Graphics { class IViewport; }
// The registration view leaves the graphics driver's viewport slot untyped.
#define vf16() DestroyViewport(Graphics::IViewport* viewport)
#include "D3DDriver/D3DResetableRegistration.h"
#include "D3DDriver/D3DResetable.h"
#undef vf16
#include "Renderer/FrameBufferEffects.h"

inline Graphics::IMemoryFootprint::~IMemoryFootprint() {}

namespace D3DDriver {
class D3DTexture2D;

class D3DRenderTarget : public Graphics::RenderTarget, public D3DResetable {
public:
    virtual ~D3DRenderTarget();
    virtual void BindAsRenderTarget(int index, bool colour, bool depth);
    virtual void MarkUnbound();
    virtual void SaveToFile();
    virtual void vf18();
    virtual IDirect3DSurface9* vf1C();
    virtual IDirect3DSurface9* vf20();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void OnDeviceReset(IDirect3DDevice9*);
    virtual void OnDeviceLost(int unused);

    int unk2C, unk30;
    int face;
    D3DTexture2D* texture;
    unsigned char unk3C;
    bool isBackBuffer;
    IDirect3DSurface9* colorSurface;
    IDirect3DSurface9* depthSurface;
    int backBufferIndex;
    int unk4C;
    unsigned char unk50;
    bool depthSurfaceNotOwned;
    int unk54;
};
}

// FUNCTION: 0x00876A50
D3DDriver::D3DRenderTarget::~D3DRenderTarget()
{
    Renderer::FrameBufferEffects::ForgetBoundTarget(this);
    if (colorSurface) {
        colorSurface->Release();
    }
    if (depthSurface) {
        depthSurface->Release();
    }
    driver->DestroyViewport(viewport);
}
