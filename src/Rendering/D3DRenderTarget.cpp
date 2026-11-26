#include "D3DDriver/D3DRenderTarget.h"
#include <d3d9.h>
#define vf16() DestroyViewport(Graphics::IViewport* viewport)
#include "D3DDriver/D3DGraphicsDriver.h"
#include "D3DDriver/D3DResetable.h"
#undef vf16
#include "Renderer/FrameBufferEffects.h"
#include "D3DDriver/D3DTexture2D.h"

namespace Graphics {
class IViewport;
}

namespace D3DDriver {
class D3DTexture2D;
}

__forceinline Graphics::RenderTarget::~RenderTarget() {}


// From src/Rendering/0x00876A50_D3DDriver_D3DRenderTarget_D3DRenderTarget.cpp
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

// From src/Rendering/0x00876B00_D3DDriver_D3DRenderTarget_OnDeviceLost.cpp
// FUNCTION: 0x00876B00
void D3DDriver::D3DRenderTarget::OnDeviceLost(int unused)
{
    lost = true;
    if (colorSurface != 0) {
        colorSurface->Release();
        colorSurface = 0;
    }
    if (depthSurface != 0) {
        depthSurface->Release();
        depthSurface = 0;
    }
    if (!isBackBuffer && texture != 0) {
        texture->OnDeviceLost(unused);
    }
}

// From src/Rendering/0x00876E80_D3DDriver_D3DRenderTarget_MarkUnbound.cpp
// FUNCTION: 0x00876E80
void D3DDriver::D3DRenderTarget::MarkUnbound()
{
    flags = flags & 0xfffffeff;
}

// From src/Rendering/0x00876E90_D3DDriver_D3DRenderTarget_GetMemoryFootprint.cpp
// FUNCTION: 0x00876E90
void D3DDriver::D3DRenderTarget::GetMemoryFootprint(int* a, int* b)
{
    *a = 0x58;
    if (depthSurfaceNotOwned) {
        *b = 0;
        return;
    }
    *b = vf04() * vf08() * 4;
}
