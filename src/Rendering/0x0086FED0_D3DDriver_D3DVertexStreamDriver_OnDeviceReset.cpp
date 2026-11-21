#include <d3d9.h>
#include <string.h>

namespace Graphics {
class RenderStream {
public:
    virtual ~RenderStream();
};
class IMemoryFootprint {
public:
    struct Triple {
        int a, b, c;
        bool flag;
    };
    virtual ~IMemoryFootprint();
    int unk4;
    Triple t;
};
}

namespace D3DDriver {
class D3DGraphicsDriver;
class D3DVertexStream : public Graphics::RenderStream, public Graphics::IMemoryFootprint {
public:
    virtual ~D3DVertexStream();
    unsigned size; // +0x1c
};
class D3DResetable {
public:
    virtual ~D3DResetable();
    virtual void ReleaseForReset(int);
    virtual void OnDeviceReset(IDirect3DDevice9*);
    virtual void OnDeviceLost(int);
    virtual void IsLost();
    D3DGraphicsDriver* driver;
    bool lost, registered;
};
class D3DVertexStreamDriver : public D3DVertexStream, public D3DResetable {
public:
    bool locked; // +0x2c
    IDirect3DVertexBuffer9* vertexBuffer; // +0x30
    unsigned usage;
    void* shadowCopy;
    virtual void OnDeviceReset(IDirect3DDevice9* device);
};
}

// FUNCTION: 0x0086FED0
void D3DDriver::D3DVertexStreamDriver::OnDeviceReset(IDirect3DDevice9* device)
{
    if (lost) {
        lost = false;
        IDirect3DVertexBuffer9* vb = 0;
        device->CreateVertexBuffer(size, usage, 0, D3DPOOL_DEFAULT, &vb, 0);
        if (shadowCopy && vb) {
            void* data = 0;
            vb->Lock(0, 0, &data, 0);
            memcpy(data, shadowCopy, size);
            vb->Unlock();
            t.flag = false;
        }
        vertexBuffer = vb;
    }
}
