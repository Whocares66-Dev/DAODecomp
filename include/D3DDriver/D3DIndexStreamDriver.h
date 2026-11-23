#pragma once
#include "D3DDriver/D3DResetable.h"
#include "Graphics/RenderStream.h"
#include <d3d9.h>
#include <string.h>
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)
namespace Graphics { class MemoryFootprintTally; }

namespace Graphics {
class MemoryFootprintTally { public: void Add(IDirect3DIndexBuffer9*, unsigned int); };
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

class D3DIndexStream : public Graphics::IndexRenderStream {
public:

    virtual ~D3DIndexStream() = 0;
    D3DIndexStream(unsigned int len, unsigned int fmt) { length = len; format = fmt; }
    unsigned int length, format;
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
    virtual void GetMemoryFootprint(int*, int*);
    virtual void OnDeviceReset(IDirect3DDevice9*);
    virtual void OnDeviceLost(int);
    bool locked; char pad1[3];
    IDirect3DIndexBuffer9* indexBuffer;
    unsigned int usage;
    void* shadowCopy;
    int shadow40, shadow44, shadow48;
};
}

