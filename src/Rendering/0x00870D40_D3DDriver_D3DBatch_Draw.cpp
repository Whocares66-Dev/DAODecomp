#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
#include "General/Token.h"  // verified class header (tools/adopt.py)
// Batch.h carries private dependency stand-ins; isolate them from the real headers.
#define Token BatchHeaderToken
#define IMemoryFootprint BatchHeaderMemoryFootprint
#include "Graphics/Batch.h"  // verified class header (tools/adopt.py)
#undef IMemoryFootprint
#undef Token

namespace D3DDriver {
class D3DStateCache {
public:
    void DrawPrimitive(int primitiveType, unsigned startVertex, unsigned primitiveCount);
};

class VertexDeclaration {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6(D3DStateCache* cache);
};

class D3DBatch : public Graphics::Batch {
public:
    VertexDeclaration* vertexDeclaration;   // +0x1C
    char pad1[0x40];
    unsigned firstVertex;                   // +0x60
    unsigned primitiveCount;                // +0x64

    void BindVertexStreams(D3DStateCache* a, unsigned b, unsigned c, unsigned d, unsigned e);
    virtual void Draw(D3DStateCache* cache, unsigned a2, unsigned a3, unsigned a4, unsigned a5);
    virtual int vf40();
};
}

// FUNCTION: 0x00870D40
void D3DDriver::D3DBatch::Draw(D3DStateCache* cache, unsigned a2, unsigned a3, unsigned a4, unsigned a5)
{
    BindVertexStreams(cache, a2, a3, a4, a5);
    vertexDeclaration->s6(cache);
    cache->DrawPrimitive(vf40(), firstVertex, primitiveCount);
}
