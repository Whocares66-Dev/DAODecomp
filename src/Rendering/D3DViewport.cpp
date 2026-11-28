#include "D3DDriver/D3DViewport.h"

namespace D3DDriver
{
class D3DGraphicsDriverManager
{
  public:
    static void *Get();
};
} // namespace D3DDriver

struct D3DWrappedDriver
{
    int pad0[64];
    void *device;
};

typedef void *(__thiscall *VoidGetFn)(void *);

typedef long(__stdcall *SetViewportFn)(void *, const void *);

// From src/Rendering/0x0086FE10_D3DDriver_D3DViewport_Apply.cpp
// FUNCTION: 0x0086FE10
void D3DDriver::D3DViewport::Apply()
{
    void *mgr = D3DDriver::D3DGraphicsDriverManager::Get();
    void *drv = ((VoidGetFn)(*(void ***)mgr)[7])(mgr);
    D3DWrappedDriver *w = (D3DWrappedDriver *)((VoidGetFn)(*(void ***)drv)[63])(drv);
    void *dev = w->device;
    void **vt = *(void ***)dev;
    ((SetViewportFn)vt[47])(dev, &left);
}

// From src/Rendering/0x0086FE50_D3DDriver_D3DViewport_Set.cpp
// FUNCTION: 0x0086FE50
void D3DDriver::D3DViewport::Set(int x, int y, int width, int height, float minZ, float maxZ)
{
    minDepth = minZ;
    left = x;
    maxDepth = maxZ;
    top = y;
    this->width = width;
    this->height = height;
}

// From src/Rendering/0x0086FE80_D3DDriver_D3DViewport_D3DViewport.cpp
// FUNCTION: 0x0086FE80
D3DDriver::D3DViewport::D3DViewport()
{
    left = 0;
    top = 0;
    width = 0;
    height = 0;
    minDepth = 0;
    maxDepth = 0;
}

Graphics::IViewport::~IViewport()
{
}
