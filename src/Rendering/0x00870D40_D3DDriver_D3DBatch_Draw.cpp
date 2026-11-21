#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
namespace General {
class Token {
public:
    virtual ~Token();
};
}

namespace Graphics {

}

namespace Graphics {
class Batch : public General::Token, public Graphics::IMemoryFootprint {
public:
    virtual void vf04();
    virtual void SetElementCount(unsigned count);
    virtual void vf0C();
    virtual void SetFirstVertex(unsigned v);
    virtual void GetParam(unsigned a);
    virtual void vf18();
    virtual void vf1C();
    virtual void SetFont(unsigned a);
    virtual void GetVertexCount(unsigned a);
    virtual void vf28();
    virtual void GetResourceContext(unsigned a);
    virtual void AddVertexStream(unsigned a);
    virtual void vf34();
    virtual void CollectResourceFootprint(unsigned a);
};
}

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
    char pad0[0x14];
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
