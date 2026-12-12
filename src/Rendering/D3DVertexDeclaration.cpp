// The original translation unit of the object 0x00879DC0..0x0087A080 (tools/tu_map.py), functions in exe order.

// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR /IC:/toolchains/dxsdk-nov2007/x/Include
#include "PCH/GraphicsPCH.h"
#include "D3DDriver/D3DVertexDeclaration.h"
#include "D3DDriver/D3DStateCache.h"

namespace D3DDriver
{
} // namespace D3DDriver

// From src/Rendering/0x00879DC0_D3DDriver_D3DVertexDeclaration_Bind.cpp
// FUNCTION: 0x00879DC0
void D3DDriver::D3DVertexDeclaration::Bind(D3DStateCache *stateCache)
{
    stateCache->SetVertexDeclaration(d3dDeclaration, false);
}

// From
// src/Rendering/0x00879DE0_D3DDriver_D3DVertexDeclaration_CreateDeviceDeclaration.cpp
// FUNCTION: 0x00879DE0
void D3DDriver::D3DVertexDeclaration::CreateDeviceDeclaration(const GraphicsStructures::VertexElement *src,
                                                              IDirect3DDevice9 *device)
{
    const GraphicsStructures::VertexElement *s = src;
    unsigned int count = 1;
    while (s->stream != -1)
    {
        ++s;
        ++count;
    }
    D3DVERTEXELEMENT9 *dst = new D3DVERTEXELEMENT9[count];
    dst[count - 1].Stream = 0xff;
    dst[count - 1].Offset = 0;
    dst[count - 1].Type = 0x11;
    dst[count - 1].Method = 0;
    dst[count - 1].Usage = 0;
    dst[count - 1].UsageIndex = 0;
    int n = (int)count - 1;
    if (n > 0)
    {
        D3DVERTEXELEMENT9 *d = dst;
        const GraphicsStructures::VertexElement *e = src;
        do
        {
            d->Stream = (short)e->stream;
            d->Offset = (short)e->offset;
            d->Type = (unsigned char)CreateDeviceDeclaration::s_elementTypeToD3D[e->type];
            d->Method = 0;
            d->Usage = (unsigned char)CreateDeviceDeclaration::s_elementUsageToD3D[e->usage];
            d->UsageIndex = e->usageIndex;
            ++e;
            ++d;
            --n;
        } while (n != 0);
    }
    IDirect3DVertexDeclaration9 *decl;
    device->CreateVertexDeclaration(dst, &decl);
    elements = dst;
    d3dDeclaration = decl;
}

// From
// src/Rendering/0x00879EC0_D3DDriver_D3DVertexDeclaration_OnDeviceReset.cpp
// FUNCTION: 0x00879EC0
void D3DDriver::D3DVertexDeclaration::OnDeviceReset(IDirect3DDevice9 *device)
{
    IDirect3DVertexDeclaration9 *decl;
    device->CreateVertexDeclaration(elements, &decl);
    d3dDeclaration = decl;
}

// From
// src/Rendering/0x00879EF0_D3DDriver_D3DVertexDeclaration_GetMemoryFootprint.cpp
// FUNCTION: 0x00879EF0
void D3DDriver::D3DVertexDeclaration::GetMemoryFootprint(int *bytes, int *other)
{
    *bytes = 0;
    *other = 0;
    *bytes = *bytes + 0x18;
    D3DVERTEXELEMENT9 *p = elements;
    short s = p->Stream;
    while (s != 0xff)
    {
        *bytes = *bytes + 8;
        ++p;
        s = p->Stream;
    }
}

// From
// src/Rendering/0x00879F30_D3DDriver_D3DVertexDeclaration_D3DVertexDeclaration.cpp
// FUNCTION: 0x00879F30
D3DDriver::D3DVertexDeclaration::D3DVertexDeclaration(const GraphicsStructures::VertexElement *param_1,
                                                  IDirect3DDevice9 *param_2, D3DGraphicsDriver *param_3)
    : D3DResetable(param_3), Graphics::IMemoryFootprint()
{
    CreateDeviceDeclaration(param_1, param_2);
}

// From src/Rendering/0x00879FB0_D3DDriver_D3DVertexDeclaration_OnDeviceLost.cpp
// FUNCTION: 0x00879FB0
inline void D3DDriver::D3DVertexDeclaration::OnDeviceLost(IDirect3DDevice9 *)
{
    d3dDeclaration->Release();
    d3dDeclaration = 0;
}

// From
// src/Rendering/0x00879FE0_D3DDriver_D3DVertexDeclaration_D3DVertexDeclaration.cpp
// FUNCTION: 0x00879FE0
D3DDriver::D3DVertexDeclaration::~D3DVertexDeclaration()
{
    d3dDeclaration->Release();
    ::operator delete(elements);
}

const unsigned int D3DDriver::D3DVertexDeclaration::CreateDeviceDeclaration::s_elementTypeToD3D[18] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17};

const unsigned int D3DDriver::D3DVertexDeclaration::CreateDeviceDeclaration::s_elementUsageToD3D[14] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13};
