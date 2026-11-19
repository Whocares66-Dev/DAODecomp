#include <intrin.h>
struct IDirect3DIndexBuffer9;

struct IDirect3DIndexBuffer9Vtbl {
    void* QueryInterface;
    void* AddRef;
    unsigned long (__stdcall* Release)(IDirect3DIndexBuffer9*);
};

struct IDirect3DIndexBuffer9 {
    IDirect3DIndexBuffer9Vtbl* lpVtbl;
};

namespace ECMemory {
void Free(void* p);
}

namespace General {
class Token {
public:
    virtual ~Token() {}
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
};

class RenderStream : public IMemoryFootprint {
public:
    virtual ~RenderStream() { _ReadWriteBarrier(); }
    char pad0[0x20 - 4];
};
}

namespace D3DDriver {
class D3DResetable {
public:
    virtual ~D3DResetable();
    char pad0[0x10 - 4];
};

class D3DIndexStream : public General::Token, public Graphics::RenderStream {
};

class D3DIndexStreamDriver : public D3DIndexStream, public D3DResetable {
public:
    virtual ~D3DIndexStreamDriver();
    IDirect3DIndexBuffer9* indexBuffer; // 0x34
    unsigned int usage;                 // 0x38
    void* shadowCopy;                   // 0x3C
};
}

// FUNCTION: 0x0086A330
D3DDriver::D3DIndexStreamDriver::~D3DIndexStreamDriver()
{
    IDirect3DIndexBuffer9* buffer = indexBuffer;
    buffer->lpVtbl->Release(buffer);
    operator delete(shadowCopy);
}
