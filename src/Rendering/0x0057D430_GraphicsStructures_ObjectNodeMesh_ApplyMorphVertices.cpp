namespace GraphicsStructures
{
class DrawBatch;
}
#include <GraphicsStructures/MeshChunk.h>
#include <intrin.h>

// Adds the morph vertex stream, merges matching vertex elements, and rebuilds
// the draw batch.

namespace Graphics
{
class MaterialObjectInstance;
}

namespace std
{
template <class T> class vector
{
  public:
    vector(unsigned int n);
    ~vector()
    {
        _Tidy();
    }
    void _Tidy() throw();
    void push_back(const T &v);
    int allocatorProxy;
    T *first;
    T *last;
    T *end;
};
} // namespace std

namespace Renderer
{
class Obj;
struct VertexStream
{
    Renderer::Obj *data;
    int stream;
    unsigned int offset;
    unsigned int stride;
};
} // namespace Renderer

template <class T> struct StringMap
{
    T *FindOrDefault(const std::wstring &key);
};

namespace GraphicsStructures
{
class Morph
{
  public:
    struct NodeInfo
    {
        char pad0[0x10];
        Renderer::Obj *vertexBuffer;
        GraphicsStructures::VertexElement *elements;
        unsigned int vertexCount18;
    };
    int pad0[0x24 / 4];
    StringMap<NodeInfo> nodes24;
};
} // namespace GraphicsStructures
namespace Multithreading
{
template <class T> class SynchSafePointer
{
  public:
    T *value;
    T *Get();
};
} // namespace Multithreading

namespace Graphics
{
class GraphicsDriver
{
  public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual GraphicsStructures::DrawBatch *CreateIndexedBatch(Renderer::Obj *a,
                                                              const std::vector<Renderer::VertexStream> &vec, int b,
                                                              unsigned int c, unsigned int d, unsigned int e,
                                                              unsigned int f, void *g, unsigned int h, unsigned int i,
                                                              unsigned int j);
    virtual GraphicsStructures::DrawBatch *CreateBatch(const std::vector<Renderer::VertexStream> &vec,
                                                       unsigned int vertexCount, unsigned int c, unsigned int d,
                                                       void *e, unsigned int f);
    virtual void vf26();
    virtual void DestroyBatch(GraphicsStructures::DrawBatch *batch);
};

GraphicsDriver *GetSubmitDriver();
} // namespace Graphics

namespace D3DDriver
{
class D3DGraphicsDriverManager
{
  public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual Graphics::GraphicsDriver *GetDriver();
    static D3DGraphicsDriverManager *Get();
};
} // namespace D3DDriver

namespace GraphicsStructures
{
class Object
{
  public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual Multithreading::SynchSafePointer<Morph> *GetMorphSafePointer();
};
} // namespace GraphicsStructures

namespace GraphicsStructures
{
class ObjectNodeMesh
{
  public:
    char pad0[0x14c];
    MeshChunk *chunk14C;
    unsigned int vertexCount150;
    Object *owner154;
    int pad158[5];
    DrawBatch *drawBatch;
    void *GetAddress_0xC0();
    void ApplyMorphVertices(ObjectNodeMesh *node, Renderer::Obj *indexBuffer, Renderer::Obj *vertexBuffer);
};
} // namespace GraphicsStructures

namespace GraphicsStructures
{
void *GroupVertexElementsByStream(VertexElement *elems, unsigned int count);
unsigned int GetVertexStride(VertexElement *elements);
} // namespace GraphicsStructures

// FUNCTION: 0x0057D430
void GraphicsStructures::ObjectNodeMesh::ApplyMorphVertices(ObjectNodeMesh *node, Renderer::Obj *indexBuffer,
                                                            Renderer::Obj *vertexBuffer)
{
    Renderer::VertexStream e;
    std::vector<Renderer::VertexStream> list(0);
    Multithreading::SynchSafePointer<Morph> *counter;
    Morph::NodeInfo *entry;
    void *pv;
    Morph *morph;
    e.data = vertexBuffer;
    int n1 = list.first == 0 ? 0 : list.last - list.first;
    e.stream = n1;
    unsigned int stride0 = chunk14C->vertexSize;
    unsigned int kind0 = chunk14C->unk44;
    e.offset = kind0;
    e.stride = stride0;
    list.push_back(e);
    void *param3 = 0;
    counter = node->owner154->GetMorphSafePointer();
    if (counter->value != 0)
    {
        pv = GetAddress_0xC0();
        morph = counter->Get();
        entry = morph->nodes24.FindOrDefault(*(std::wstring *)pv);
        if (entry->vertexBuffer != 0)
        {
            unsigned int id = entry->vertexCount18;
            if (id == chunk14C->vertexCount)
            {
                e.data = entry->vertexBuffer;
                int n2 = list.first == 0 ? 0 : list.last - list.first;
                e.stream = n2;
                VertexElement *morphDecl = entry->elements;
                const unsigned int stride = GetVertexStride(morphDecl);
                e.stride = stride;
                e.offset = 0;
                list.push_back(e);
                unsigned int nVert = CountVertexElements(chunk14C->vertexElements);
                VertexElement *morphElements = entry->elements;
                unsigned int nEntry = CountVertexElements(morphElements);
                GraphicsStructures::VertexElement *elems = new GraphicsStructures::VertexElement[nVert];
                unsigned int count = nVert - 1;
                for (unsigned int i = 0; i < count; ++i)
                {
                    elems[i].unk8 = chunk14C->vertexElements[i].unk8;
                    elems[i].unk14 = chunk14C->vertexElements[i].unk14;
                    elems[i].unk4 = chunk14C->vertexElements[i].unk4;
                    elems[i].stream = chunk14C->vertexElements[i].stream;
                    elems[i].usage = chunk14C->vertexElements[i].usage;
                    elems[i].usageIndex = chunk14C->vertexElements[i].usageIndex;
                    for (unsigned int j = 0; j < nEntry - 1; ++j)
                    {
                        if (entry->elements[j].usage == chunk14C->vertexElements[i].usage &&
                            entry->elements[j].usageIndex == chunk14C->vertexElements[i].usageIndex)
                        {
                            elems[i].unk4 = entry->elements[j].unk4;
                            elems[i].stream = n2;
                            break;
                        }
                    }
                }
                elems[nVert - 1].stream = -1;
                param3 = GroupVertexElementsByStream(elems, nVert - 1);
            }
        }
    }
    vertexCount150 = chunk14C->vertexCount;
    D3DDriver::D3DGraphicsDriverManager *mgr = D3DDriver::D3DGraphicsDriverManager::Get();
    Graphics::GraphicsDriver *pGVar8 = mgr->GetDriver();
    if (node->drawBatch != 0)
    {
        Graphics::GraphicsDriver *sub = Graphics::GetSubmitDriver();
        sub->DestroyBatch(node->drawBatch);
        node->drawBatch = 0;
    }
    if (counter->value != 0)
    {
        void *pvVar4 = param3 ? param3 : chunk14C->vertexElements;
        if ((unsigned)chunk14C->indexCount > 0)
        {
            node->drawBatch =
                pGVar8->CreateIndexedBatch(indexBuffer, list, chunk14C->indexCount, chunk14C->unk30, chunk14C->unk40,
                                           chunk14C->unk50, 0, pvVar4, vertexCount150, 0, 0);
        }
        else
        {
            node->drawBatch = pGVar8->CreateBatch(list, vertexCount150, chunk14C->unk30, chunk14C->unk40, pvVar4, 0);
        }
    }
    ::operator delete(param3);
}
