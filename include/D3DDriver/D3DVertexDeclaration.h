#pragma once
#include "D3DDriver/D3DResetable.h"
#include "Graphics/IMemoryFootprint.h"

#include "GraphicsStructures/VertexElement.h"

#include <d3d9.h>

namespace D3DDriver
{
class D3DStateCache;
class D3DGraphicsDriver;

class D3DVertexDeclaration : private D3DResetable, public Graphics::IMemoryFootprint
{
  public:
    struct CreateDeviceDeclaration
    {
        static const unsigned int s_elementTypeToD3D[18];
        static const unsigned int s_elementUsageToD3D[14];
    };
    D3DVertexDeclaration(const GraphicsStructures::VertexElement *, IDirect3DDevice9 *, D3DGraphicsDriver *);
    virtual ~D3DVertexDeclaration();
    virtual void OnDeviceReset(IDirect3DDevice9 *);
    virtual void OnDeviceLost(IDirect3DDevice9 *device);
    virtual void CreateDeviceDeclaration(const GraphicsStructures::VertexElement *, IDirect3DDevice9 *);
    virtual void Bind(D3DStateCache *);
    virtual void GetMemoryFootprint(int *, int *);
    IDirect3DVertexDeclaration9 *d3dDeclaration;
    D3DVERTEXELEMENT9 *elements;
};
} // namespace D3DDriver
