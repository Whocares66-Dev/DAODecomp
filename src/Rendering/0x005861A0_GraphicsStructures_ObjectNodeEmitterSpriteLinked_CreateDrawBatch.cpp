#include <vector>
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
    int CreateBatch(void* indexBuffer, void* batch, void* vertexDecl)
    {
        return CreateDrawBuffer(indexBuffer, batch, 0x600, 0, 0, 0, 0, vertexDecl, 0x400, 0, 1);
    }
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

class ObjectNodeEmitterSprite : public ObjectNode {
public:
    virtual ~ObjectNodeEmitterSprite();
    int GetVertexStride();
};

class SpriteParticle;

class IfaceAt180 {
public:
    virtual void Notify180();
};

template<class T>
class ObjectNodeEmitterSpriteLinked : public ObjectNodeEmitterSprite, public IfaceAt180 {
public:
    bool CreateDrawBatch(void* declaration);
};

}

struct VertexPool { int pad[0x24 / 4]; void* vb24; void* vb28; };
extern VertexPool* g_particleStandardVertexPool;

template<> std::vector<Vector4ArrayElement>::vector(size_type);
template<> void std::vector<Vector4ArrayElement>::push_back(const Vector4ArrayElement&);
template<> __declspec(nothrow) void std::vector<Vector4ArrayElement>::_Tidy();

// FUNCTION: 0x005861A0
template<class T>
bool GraphicsStructures::ObjectNodeEmitterSpriteLinked<T>::CreateDrawBatch(void* declaration)
{
    ReleaseDrawBatch();
    int stride = GetVertexStride();
    float elem[4];
    *(void**)&elem[0] = g_particleStandardVertexPool->vb24;
    *(int*)&elem[1] = 0;
    *(int*)&elem[2] = 0;
    *(int*)&elem[3] = stride;
    Vector4Array batch(0);
    batch.push_back(*reinterpret_cast<const Vector4ArrayElement*>(elem));
    D3DDriver::D3DDevice* device = D3DDriver::D3DGraphicsDriverManager::Get()->GetDevice();
    drawBatch = (Graphics::Batch*)device->CreateBatch(g_particleStandardVertexPool->vb28, &batch, declaration);
    return true;
}

template class GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::SpriteParticle>;
