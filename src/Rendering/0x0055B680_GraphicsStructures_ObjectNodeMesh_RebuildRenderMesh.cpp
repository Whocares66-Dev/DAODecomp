#include <GraphicsStructures/VertexElement.h>
#include "GraphicsStructures/MeshChunk.h" // verified class header (tools/adopt.py)

namespace GraphicsStructures
{
class DrawBatch;
class Object;
} // namespace GraphicsStructures
namespace Umbra
{
class Object
{
  public:
    void set(int property, bool enabled);
};
} // namespace Umbra

namespace Renderer
{
class Obj;
struct VertexStream
{
    Obj *buffer;
    unsigned stream;
    unsigned offset;
    unsigned stride;

    __forceinline void Set(unsigned byteOffset, unsigned vertexStride, unsigned streamNumber, Obj *streamBuffer)
    {
        buffer = streamBuffer;
        stream = streamNumber;
        offset = byteOffset;
        stride = vertexStride;
    }
};
} // namespace Renderer

namespace std
{
template <class T> class vector
{
  public:
    vector(unsigned count);
    void push_back(const T &value);
    void _Tidy() throw();
    ~vector()
    {
        _Tidy();
    }
    int storage[4];
};
} // namespace std

namespace Graphics
{
class GraphicsDriver
{
  public:
    virtual ~GraphicsDriver();
    virtual void ToggleFullscreen();
    virtual void SetDisplayMode();
    virtual void CreateSwapChain();
    virtual void CreateDefaultSwapChain();
    virtual void DestroySwapChain();
    virtual void GetDisplaySettings();
    virtual void vfunction7();
    virtual void vfunction8();
    virtual void vfunction9();
    virtual void Present();
    virtual void Clear();
    virtual void SetClearColor();
    virtual void SetClearDepth();
    virtual void SetClearStencil();
    virtual void CreateViewport();
    virtual void DestroyViewport();
    virtual void SetScissorRect();
    virtual void BeginScene();
    virtual void EndScene();
    virtual void IsInScene();
    virtual Renderer::Obj *CreateVertexStream(const void *data, unsigned size, unsigned usage, unsigned pool,
                                              unsigned dynamic, unsigned flags);
    virtual void CreateIndexStream();
    virtual void DestroyStream(Renderer::Obj *buffer);
    virtual GraphicsStructures::DrawBatch *CreateIndexedBatch(
        Renderer::Obj *indexBuffer, std::vector<Renderer::VertexStream> *streams, unsigned indexCount,
        unsigned startIndex, unsigned baseVertex, unsigned primitiveType, unsigned flags,
        GraphicsStructures::VertexElement *declaration, unsigned vertexCount, unsigned dynamic, unsigned reserved);
    virtual void CreateBatch();
    virtual void CreateBatchWithPrimitive();
    virtual void DestroyBatch(GraphicsStructures::DrawBatch *batch);
};
GraphicsDriver *GetSubmitDriver();
} // namespace Graphics

namespace D3DDriver
{
class D3DGraphicsDriverManager
{
  public:
    static D3DGraphicsDriverManager *Get();
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual Graphics::GraphicsDriver *GetCurrentDriver();
};
} // namespace D3DDriver

namespace GraphicsStructures
{
unsigned GetVertexStride(VertexElement *elements);

class ObjectNodeMeshBlueprint
{
  public:
    char pad0[0x14c];
    MeshChunk *chunk;
    volatile unsigned vertexCount;
    char pad154[0x19c - 0x154];
    Renderer::Obj *indexBuffer;
    Renderer::Obj *vertexBuffer;
};

class ObjectNodeMesh
{
  public:
    char pad0[0x154];
    Object *owner;
    unsigned unk158;
    char pad15c[0x10];
    DrawBatch *drawBatch;
    char pad170[4];
    ObjectNodeMeshBlueprint *blueprint;
    char pad178[0x28];
    Umbra::Object **umbraObject;
    char pad1a4[0x14];
    Renderer::Obj *ptr1b8;
    VertexElement *MergeVertexDeclarations(VertexElement *first, VertexElement *second);
    bool RebuildRenderMesh(unsigned count, const void *vertexData, VertexElement *vertexDeclaration);
};
} // namespace GraphicsStructures

template <class T> __forceinline T &Field(void *subobject, int offset)
{
    return *reinterpret_cast<T *>(static_cast<char *>(subobject) + offset);
}

__forceinline GraphicsStructures::DrawBatch *BuildBatch(
    Graphics::GraphicsDriver *driver, GraphicsStructures::ObjectNodeMeshBlueprint *blueprint,
    std::vector<Renderer::VertexStream> *streams, unsigned indexCount, unsigned startIndex, unsigned baseVertex,
    unsigned primitiveType, GraphicsStructures::VertexElement *volatile &declaration, unsigned vertexCount)
{
    return driver->CreateIndexedBatch(blueprint->indexBuffer, streams, indexCount, startIndex, baseVertex,
                                      primitiveType, 0, declaration, vertexCount, 1, 0);
}

// FUNCTION: 0x0055B680
bool GraphicsStructures::ObjectNodeMesh::RebuildRenderMesh(unsigned count, const void *vertexData,
                                                           VertexElement *vertexDeclaration)
{
    // This virtual entry receives the IObjectNodeMesh subobject at +0x1ac.
    ObjectNodeMeshBlueprint *blueprint = Field<ObjectNodeMeshBlueprint *>(this, -0x38);
    ObjectNodeMeshBlueprint *batchBlueprint;
    if (!blueprint || !Field<Object *>(this, -0x58))
        return false;
    MeshChunk *chunk = blueprint->chunk;
    if (!chunk)
        return false;

    Graphics::GraphicsDriver *driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    if (Field<Renderer::Obj *>(this, 0xc))
    {
        Graphics::GetSubmitDriver()->DestroyStream(Field<Renderer::Obj *>(this, 0xc));
        Field<Renderer::Obj *>(this, 0xc) = 0;
    }

    Renderer::VertexStream stream;
    stream.Set(chunk->unk44, chunk->vertexSize, 0, blueprint->vertexBuffer);
    std::vector<Renderer::VertexStream> streams(0);
    streams.push_back(stream);
    VertexElement *volatile declaration = chunk->vertexElements;
    if (vertexData)
    {
        unsigned stride = GetVertexStride(vertexDeclaration);
        Renderer::Obj *buffer = driver->CreateVertexStream(vertexData, stride * count, 3, 1, 1, 0);
        Field<Renderer::Obj *>(this, 0xc) = buffer;
        stream.buffer = buffer;
        stream.stream = 1;
        stream.stride = stride;
        stream.offset = 0;
        streams.push_back(stream);
        VertexElement *merged = reinterpret_cast<ObjectNodeMesh *>(reinterpret_cast<char *>(this) - 0x1ac)
                                    ->MergeVertexDeclarations(chunk->vertexElements, vertexDeclaration);
        batchBlueprint = (ObjectNodeMeshBlueprint *volatile &)blueprint;
        declaration = merged;
    }
    else
    {
        batchBlueprint = blueprint;
    }
    if (Field<DrawBatch *>(this, -0x40))
        Graphics::GetSubmitDriver()->DestroyBatch(Field<DrawBatch *>(this, -0x40));

    Field<DrawBatch *>(this, -0x40) = BuildBatch(driver, batchBlueprint, &streams, chunk->indexCount, chunk->unk30,
                                                 chunk->unk40, chunk->unk50, declaration, batchBlueprint->vertexCount);
    Field<unsigned>(this, -0x54) = count;
    if (Field<Umbra::Object **>(this, -0xc))
        (*Field<Umbra::Object **>(this, -0xc))->set(7, true);
    return true;
}
