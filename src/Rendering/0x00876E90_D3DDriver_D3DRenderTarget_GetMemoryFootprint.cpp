#include "General/Token.h"
#include "D3DDriver/D3DResetable.h"

// RenderTarget.h declares a smaller Token base specific to this layout.
#define Token RenderTargetToken
#include "Graphics/RenderTarget.h"
#undef Token
namespace D3DDriver {


class D3DRenderTarget : public Graphics::RenderTarget, public D3DDriver::D3DResetable {
public:
    virtual ~D3DRenderTarget();
    virtual void BindAsRenderTarget(int index, bool colour, bool depth);
    virtual void MarkUnbound();
    virtual void SaveToFile();
    virtual void vf18();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void OnDeviceReset();
    virtual void OnDeviceLost(int unused);
};
}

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
