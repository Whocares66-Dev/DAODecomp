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
    ((SetViewportFn)vt[47])(dev, &unk4);
}

// From src/Rendering/0x0086FE50_D3DDriver_D3DViewport_Set.cpp
// FUNCTION: 0x0086FE50
void D3DDriver::D3DViewport::Set(int x, int y, int width, int height, float minZ, float maxZ)
{
    unk14 = minZ;
    unk4 = x;
    unk18 = maxZ;
    unk8 = y;
    unkC = width;
    unk10 = height;
}

// From src/Rendering/0x0086FE80_D3DDriver_D3DViewport_D3DViewport.cpp
// FUNCTION: 0x0086FE80
D3DDriver::D3DViewport::D3DViewport()
{
    unk4 = 0;
    unk8 = 0;
    unkC = 0;
    unk10 = 0;
    unk14 = 0;
    unk18 = 0;
}

Graphics::IViewport::~IViewport()
{
}
