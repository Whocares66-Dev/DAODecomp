// The original translation unit of the object 0x00879DC0..0x0087A080 (tools/tu_map.py), functions in exe order.

// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR /IC:/toolchains/dxsdk-nov2007/x/Include
#include "PCH/GraphicsPCH.h"
#include "D3DDriver/D3DVertexDeclaration.h"
#include "D3DDriver/D3DStateCache.h"

static const D3DDECLTYPE s_elementTypeToD3D[18] = {
    D3DDECLTYPE_FLOAT1,    D3DDECLTYPE_FLOAT2,    D3DDECLTYPE_FLOAT3,   D3DDECLTYPE_FLOAT4,  D3DDECLTYPE_D3DCOLOR,
    D3DDECLTYPE_UBYTE4,    D3DDECLTYPE_SHORT2,    D3DDECLTYPE_SHORT4,   D3DDECLTYPE_UBYTE4N, D3DDECLTYPE_SHORT2N,
    D3DDECLTYPE_SHORT4N,   D3DDECLTYPE_USHORT2N,  D3DDECLTYPE_USHORT4N, D3DDECLTYPE_UDEC3,   D3DDECLTYPE_DEC3N,
    D3DDECLTYPE_FLOAT16_2, D3DDECLTYPE_FLOAT16_4, D3DDECLTYPE_UNUSED};

static const D3DDECLUSAGE s_elementUsageToD3D[14] = {
    D3DDECLUSAGE_POSITION,   D3DDECLUSAGE_BLENDWEIGHT, D3DDECLUSAGE_BLENDINDICES, D3DDECLUSAGE_NORMAL,
    D3DDECLUSAGE_PSIZE,      D3DDECLUSAGE_TEXCOORD,    D3DDECLUSAGE_TANGENT,      D3DDECLUSAGE_BINORMAL,
    D3DDECLUSAGE_TESSFACTOR, D3DDECLUSAGE_POSITIONT,   D3DDECLUSAGE_COLOR,        D3DDECLUSAGE_FOG,
    D3DDECLUSAGE_DEPTH,      D3DDECLUSAGE_SAMPLE};

// FUNCTION: 0x00879DC0
void D3DDriver::D3DVertexDeclaration::Bind(D3DStateCache *stateCache)
{
    stateCache->SetVertexDeclaration(d3dDeclaration, false);
}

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
    dst[count - 1].Type = D3DDECLTYPE_UNUSED;
    dst[count - 1].Method = D3DDECLMETHOD_DEFAULT;
    dst[count - 1].Usage = 0;
    dst[count - 1].UsageIndex = 0;
    int n = count - 1;
    if (n > 0)
    {
        D3DVERTEXELEMENT9 *d = dst;
        const GraphicsStructures::VertexElement *e = src;
        do
        {
            d->Stream = e->stream;
            d->Offset = e->offset;
            d->Type = s_elementTypeToD3D[e->type];
            d->Method = D3DDECLMETHOD_DEFAULT;
            d->Usage = s_elementUsageToD3D[e->usage];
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

// FUNCTION: 0x00879EC0
void D3DDriver::D3DVertexDeclaration::OnDeviceReset(IDirect3DDevice9 *device)
{
    IDirect3DVertexDeclaration9 *decl;
    device->CreateVertexDeclaration(elements, &decl);
    d3dDeclaration = decl;
}

// FUNCTION: 0x00879EF0
void D3DDriver::D3DVertexDeclaration::GetMemoryFootprint(int *bytes, int *other)
{
    *bytes = 0;
    *other = 0;
    *bytes += sizeof(*this);
    D3DVERTEXELEMENT9 *p = elements;
    WORD s = p->Stream;
    while (s != 0xff)
    {
        *bytes += sizeof(*p);
        ++p;
        s = p->Stream;
    }
}

// FUNCTION: 0x00879F30
D3DDriver::D3DVertexDeclaration::D3DVertexDeclaration(const GraphicsStructures::VertexElement *src,
                                                      IDirect3DDevice9 *device, D3DGraphicsDriver *driver)
    : D3DResetable(driver), Graphics::IMemoryFootprint()
{
    CreateDeviceDeclaration(src, device);
}

// FUNCTION: 0x00879FB0
inline void D3DDriver::D3DVertexDeclaration::OnDeviceLost(IDirect3DDevice9 *)
{
    d3dDeclaration->Release();
    d3dDeclaration = 0;
}

// FUNCTION: 0x00879FD0 [thunk]:D3DDriver::D3DVertexDeclaration::`vector deleting destructor'
// FUNCTION: 0x00879FE0
D3DDriver::D3DVertexDeclaration::~D3DVertexDeclaration()
{
    d3dDeclaration->Release();
    ::operator delete(elements);
}

// FUNCTION: 0x0087A060 D3DDriver::D3DVertexDeclaration::`scalar deleting destructor'
