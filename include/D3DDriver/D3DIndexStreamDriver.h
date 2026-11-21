#pragma once
#include <d3d9.h>
#include <string.h>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
namespace Graphics { class MemoryFootprintTally; }
namespace General {
class Token {
public:
    virtual ~Token() {}
};
}
namespace Graphics {
class MemoryFootprintTally { public: void Add(IDirect3DIndexBuffer9*, unsigned int); };
struct IMemoryFootprintData {
    IMemoryFootprintData() { flag = true; fp10 = 0; fpC = 0; fp8 = 0; }
    int fp4, fp8, fpC, fp10;
    bool flag; char pad0[3];
    unsigned int length, format;
};
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(unsigned int*, unsigned int*) = 0;

};
class RenderStream : public General::Token, public IMemoryFootprint {
public:
    IMemoryFootprintData data;
    virtual ~RenderStream();

};

__forceinline RenderStream::~RenderStream() {}
class __declspec(novtable) RenderStream;

class IndexRenderStream : public RenderStream {
public:
    virtual void vf4();
    virtual void* Lock(unsigned int, unsigned int, unsigned int) = 0;
    virtual void Unlock() = 0;
    virtual void vf10();
    virtual void CollectResourceFootprint(MemoryFootprintTally*) = 0;
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();


};

}
namespace D3DDriver {
class D3DGraphicsDriver;
class D3DResetable {
public:
    D3DResetable(D3DGraphicsDriver*);
    virtual ~D3DResetable();
    virtual void ReleaseForReset();
    virtual void OnDeviceReset(IDirect3DDevice9*);
    virtual void OnDeviceLost(int);
    virtual bool IsLost();
    char pad0[8];
};
class D3DIndexStream : public Graphics::IndexRenderStream {
public:

    virtual ~D3DIndexStream() = 0;
    D3DIndexStream(unsigned int len, unsigned int fmt) { data.length = len; data.format = fmt; }
};

inline D3DIndexStream::~D3DIndexStream() {}
class D3DIndexStreamDriver : public D3DIndexStream, private D3DResetable {
public:
    D3DIndexStreamDriver(IDirect3DIndexBuffer9*, unsigned int, unsigned int, unsigned int, const void*, D3DGraphicsDriver*);
    virtual ~D3DIndexStreamDriver();
    virtual void* Lock(unsigned int, unsigned int, unsigned int);
    virtual void Unlock();
    virtual void CollectResourceFootprint(Graphics::MemoryFootprintTally*);
    virtual void vf18();
    virtual void vf20();
    virtual void GetMemoryFootprint(unsigned int*, unsigned int*);
    virtual void OnDeviceReset(IDirect3DDevice9*);
    virtual void OnDeviceLost(int);
    bool locked; char pad1[3];
    IDirect3DIndexBuffer9* indexBuffer;
    unsigned int usage;
    void* shadowCopy;
    int shadow40, shadow44, shadow48;
};
}

