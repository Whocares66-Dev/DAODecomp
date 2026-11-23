#include <vector>
#include "GraphicsStructures/ParticleVertexPool.h"  // verified class header (tools/adopt.py)
#include "GraphicsStructures/ObjectNode.h"  // verified class header (tools/adopt.py)
namespace D3DDriver {

class D3DDevice {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual int CreateDrawBuffer(void* indexBuffer, void* batch, int a, int b, int c, int d, int e,
                                 void* vertexDecl, int f, int g, int h);
};

class D3DGraphicsDriverManager {
public:
    static D3DGraphicsDriverManager* Get();
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual D3DDevice* GetDevice();
};

}

namespace GraphicsStructures {

class SpriteParticle;
template<class T> class ObjectNodeEmitterSprite {
public:
    bool CreateDrawBatch(void* vertexDeclaration);
private:
    int GetVertexStride();
    int pad0[0x16c / 4];
    int unk16c;
    int pad1[(0x510 - 0x170) / 4];
    int unk510;
};

}
extern GraphicsStructures::ParticleVertexPool* g_particleStandardVertexPool;
extern GraphicsStructures::ParticleVertexPool* g_particleTangentVertexPool;

template<> std::vector<Vector4ArrayElement>::vector(size_type);
template<> void std::vector<Vector4ArrayElement>::push_back(const Vector4ArrayElement&);
template<> __declspec(nothrow) void std::vector<Vector4ArrayElement>::_Tidy();

// FUNCTION: 0x00553E50
bool GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::CreateDrawBatch(void* vertexDeclaration)
{
    reinterpret_cast<ObjectNode*>(this)->ReleaseDrawBatch();
    void* vb;
    void* ib;
    if (unk510 == 0) {
        ParticleVertexPool* pool = g_particleStandardVertexPool;
        vb = reinterpret_cast<void*>(pool->unk24);
        ib = reinterpret_cast<void*>(pool->unk28);
    } else {
        ParticleVertexPool* pool = g_particleTangentVertexPool;
        vb = reinterpret_cast<void*>(pool->unk24);
        ib = reinterpret_cast<void*>(pool->unk28);
    }
    struct { void* buffer; int offset; int unused; int stride; } elem;
    int stride = GetVertexStride();
    elem.buffer = vb;
    elem.offset = 0;
    elem.unused = 0;
    elem.stride = stride;
    Vector4Array batch(0);
    batch.push_back(reinterpret_cast<const Vector4ArrayElement&>(elem));
    D3DDriver::D3DDevice* device = D3DDriver::D3DGraphicsDriverManager::Get()->GetDevice();
    unk16c = device->CreateDrawBuffer(ib, &batch, 0x600, 0, 0, 0, 0, vertexDeclaration, 0x400, 0, 1);
    return true;
}
