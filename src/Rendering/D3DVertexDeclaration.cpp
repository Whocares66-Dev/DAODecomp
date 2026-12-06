// The original translation unit of the object 0x00879DC0..0x0087A080 (tools/tu_map.py), functions in exe order.

// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR /IC:/toolchains/dxsdk-nov2007/x/Include
#include "PCH/GraphicsPCH.h"
#include "D3DDriver/D3DVertexDeclaration.h"
#include "D3DDriver/D3DStateCache.h"

namespace D3DDriver
{
struct Entry8
{
    unsigned char b[8];
};

struct CreateDeviceDeclarationElement
{
    int stream;
    int offset;
    int type;
    int usage;
    unsigned char usageIndex;
    unsigned char pad[7];
};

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
void D3DDriver::D3DVertexDeclaration::CreateDeviceDeclaration(int *param_1, IDirect3DDevice9 *device)
{
    CreateDeviceDeclarationElement *src = (CreateDeviceDeclarationElement *)param_1;
    CreateDeviceDeclarationElement *s = src;
    unsigned int count = 1;
    while (s->stream != -1)
    {
        ++s;
        ++count;
    }
    Entry8 *arr = new Entry8[count];
    unsigned char *dst = (unsigned char *)arr;
    *(unsigned short *)(dst + count * 8 - 8) = 0xff;
    *(unsigned short *)(dst + count * 8 - 6) = 0;
    dst[count * 8 - 4] = 0x11;
    dst[count * 8 - 3] = 0;
    dst[count * 8 - 2] = 0;
    dst[count * 8 - 1] = 0;
    int n = (int)count - 1;
    if (n > 0)
    {
        unsigned char *d = dst + 4;
        CreateDeviceDeclarationElement *e = src;
        do
        {
            *(short *)(d - 4) = (short)e->stream;
            *(short *)(d - 2) = (short)e->offset;
            d[0] = (unsigned char)CreateDeviceDeclaration::s_elementTypeToD3D[e->type];
            d[1] = 0;
            d[2] = (unsigned char)CreateDeviceDeclaration::s_elementUsageToD3D[e->usage];
            d[3] = e->usageIndex;
            ++e;
            d += 8;
            --n;
        } while (n != 0);
    }
    IDirect3DVertexDeclaration9 *decl;
    device->CreateVertexDeclaration((const D3DVERTEXELEMENT9 *)dst, &decl);
    elements = dst;
    d3dDeclaration = decl;
}

// From
// src/Rendering/0x00879EC0_D3DDriver_D3DVertexDeclaration_OnDeviceReset.cpp
// FUNCTION: 0x00879EC0
void D3DDriver::D3DVertexDeclaration::OnDeviceReset(IDirect3DDevice9 *device)
{
    IDirect3DVertexDeclaration9 *decl;
    device->CreateVertexDeclaration((const D3DVERTEXELEMENT9 *)elements, &decl);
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
    short *p = (short *)elements;
    short s = *p;
    while (s != 0xff)
    {
        *bytes = *bytes + 8;
        p += 4;
        s = *p;
    }
}

// From
// src/Rendering/0x00879F30_D3DDriver_D3DVertexDeclaration_D3DVertexDeclaration.cpp
// FUNCTION: 0x00879F30
D3DDriver::D3DVertexDeclaration::D3DVertexDeclaration(int *param_1, IDirect3DDevice9 *param_2, void *param_3)
    : D3DResetable(static_cast<D3DGraphicsDriver *>(param_3)), Graphics::IMemoryFootprint()
{
    CreateDeviceDeclaration(param_1, param_2);
}

// From src/Rendering/0x00879FB0_D3DDriver_D3DVertexDeclaration_OnDeviceLost.cpp
// FUNCTION: 0x00879FB0
inline void D3DDriver::D3DVertexDeclaration::OnDeviceLost(int unused)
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
