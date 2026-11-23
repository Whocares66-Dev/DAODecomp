#pragma once
#include "D3DDriver/D3DResetable.h"
#include "Graphics/IMemoryFootprint.h"

namespace D3DDriver {
class D3DStateCache {
public:
    void SetVertexDeclaration(void* declaration, bool force);
};
}



struct IDirect3DVertexDeclaration9;





namespace D3DDriver {

class D3DVertexDeclaration : private D3DResetable, public Graphics::IMemoryFootprint {
public:
    struct CreateDeviceDeclaration { static const unsigned int s_elementTypeToD3D[18]; static const unsigned int s_elementUsageToD3D[14]; };
    D3DVertexDeclaration(int*, IDirect3DDevice9*, void*);
    virtual ~D3DVertexDeclaration();
    virtual void OnDeviceReset(IDirect3DDevice9*);
    virtual void OnDeviceLost(int);
    virtual void CreateDeviceDeclaration(int*, IDirect3DDevice9*);
    virtual void Bind(D3DStateCache*);
    virtual void GetMemoryFootprint(int*, int*);
    IDirect3DVertexDeclaration9* d3dDeclaration;
    void* elements;
};
}

