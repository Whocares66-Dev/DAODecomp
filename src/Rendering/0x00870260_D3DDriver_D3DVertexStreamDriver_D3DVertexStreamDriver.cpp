#include <intrin.h>
struct IDirect3DVertexBuffer9;

struct IDirect3DVertexBuffer9Vtbl {
    void* QueryInterface;
    void* AddRef;
    unsigned long (__stdcall* Release)(IDirect3DVertexBuffer9*);
};

struct IDirect3DVertexBuffer9 {
    IDirect3DVertexBuffer9Vtbl* lpVtbl;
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
    char pad0[0x18];
};
}

namespace D3DDriver {
class D3DResetable {
public:
    virtual ~D3DResetable();
    char pad0[0x10 - 4];
};

class D3DVertexStream : public General::Token, public Graphics::RenderStream {
};

class D3DVertexStreamDriver : public D3DVertexStream, public D3DResetable {
public:
    virtual ~D3DVertexStreamDriver();
    IDirect3DVertexBuffer9* vertexBuffer; // 0x30
    unsigned int usage;                   // 0x34
    void* shadowCopy;                     // 0x38
};
}

// FUNCTION: 0x00870260
D3DDriver::D3DVertexStreamDriver::~D3DVertexStreamDriver()
{
    IDirect3DVertexBuffer9* buffer = vertexBuffer;
    buffer->lpVtbl->Release(buffer);
    operator delete(shadowCopy);
}
