#pragma once
#include "D3DDriver/D3DResetable.h"
#include "Graphics/IMemoryFootprint.h"

#include <d3d9.h>

namespace GraphicsStructures
{
class VertexElement;
}

namespace D3DDriver
{
class D3DStateCache;

class D3DVertexDeclaration : private D3DResetable, public Graphics::IMemoryFootprint
{
  public:
    struct CreateDeviceDeclaration
    {
        static const unsigned int s_elementTypeToD3D[18];
        static const unsigned int s_elementUsageToD3D[14];
    };
    D3DVertexDeclaration(GraphicsStructures::VertexElement *, IDirect3DDevice9 *, void *);
    virtual ~D3DVertexDeclaration();
    virtual void OnDeviceReset(IDirect3DDevice9 *);
    virtual void OnDeviceLost(int);
    virtual void CreateDeviceDeclaration(GraphicsStructures::VertexElement *, IDirect3DDevice9 *);
    virtual void Bind(D3DStateCache *);
    virtual void GetMemoryFootprint(int *, int *);
    IDirect3DVertexDeclaration9 *d3dDeclaration;
    void *elements;
};
} // namespace D3DDriver
