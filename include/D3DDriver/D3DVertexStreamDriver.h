#pragma once
#include <d3d9.h>
#include <string.h>
namespace General { class Token { public: virtual ~Token() {} }; }
namespace Graphics {
class MemoryFootprintTally {
public:
    void Add(IDirect3DVertexBuffer9*, unsigned int);
};
class IMemoryFootprint {
public:
    struct Triple {
        int a, b, c;
        bool flag;
        Triple() { flag = true; c = 0; b = 0; a = 0; }
    };
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(unsigned int*, unsigned int*) = 0;
    int unk4;
    Triple t;
};
class RenderStream : public General::Token, public IMemoryFootprint { public: virtual ~RenderStream(); };
__forceinline RenderStream::~RenderStream() {}
class __declspec(novtable) RenderStream;
class VertexRenderStream : public RenderStream { public: virtual ~VertexRenderStream() = 0; };

inline VertexRenderStream::~VertexRenderStream() {}
}
namespace D3DDriver {
class D3DGraphicsDriver;
class D3DStateCache {
public:
    void SetStreamSource(unsigned int, IDirect3DVertexBuffer9*, int, int, bool);
    void SetStreamSourceFreq(int, int, bool);
};
class D3DVertexStream : public Graphics::VertexRenderStream {
public:
    D3DVertexStream(unsigned int size) : size1C(size) {}
    virtual ~D3DVertexStream() = 0;
    virtual int vf04() { return unk4; }
    virtual void* Lock(unsigned, unsigned, unsigned) = 0;
    virtual void Unlock() = 0;
    virtual unsigned int vf10() { return size1C; }
    virtual void CollectResourceFootprint(Graphics::MemoryFootprintTally*) = 0;
    virtual void vf18() = 0;
    virtual void vf1C() = 0;
    unsigned int size1C;
};
inline D3DVertexStream::~D3DVertexStream() {}
class D3DResetable {
public:
    D3DResetable(D3DGraphicsDriver*);
    virtual ~D3DResetable();
    virtual void ReleaseForReset(int);
    virtual void OnDeviceReset(IDirect3DDevice9*);
    virtual void OnDeviceLost(int);
    virtual void IsLost();
    D3DGraphicsDriver* driver;
    bool lost, registered;
};
class D3DVertexStreamDriver : public D3DVertexStream, private D3DResetable {
public:
    D3DVertexStreamDriver(IDirect3DVertexBuffer9*, unsigned int, unsigned int, void*, int, bool, bool, D3DGraphicsDriver*);
    virtual ~D3DVertexStreamDriver();
    virtual void* Lock(unsigned, unsigned, unsigned);
    virtual void Unlock();
    virtual void CollectResourceFootprint(Graphics::MemoryFootprintTally*);
    virtual void vf18();
    virtual void vf1C();
    virtual void GetMemoryFootprint(unsigned int*, unsigned int*);
    virtual void OnDeviceReset(IDirect3DDevice9*);
    virtual void OnDeviceLost(int);
    bool BindStream(D3DStateCache*, unsigned int, int, int, unsigned int, bool);
    static void __stdcall ResetFrequency(D3DStateCache*, int);
    bool locked;
    IDirect3DVertexBuffer9* vertexBuffer;
    unsigned int usage;
    void* shadowCopy;
    int pad3C, pad40, pad44;
    int frequencyMode, unk4C;
};
}










