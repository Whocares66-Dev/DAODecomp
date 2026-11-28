#include <GraphicsStructures/VertexElement.h>
#include "ECBase/ECDynArray.h"

namespace Renderer
{
class Obj;
struct VertexStream
{
    Obj *buffer;
    unsigned stream;
    unsigned offset;
    unsigned stride;
};
} // namespace Renderer

namespace D3DDriver
{
unsigned GetPrimitiveCount(unsigned count, unsigned primitiveType);
}
namespace GraphicsStructures
{
bool GetVertexElementMasks(void *elements, unsigned int *usageMask, unsigned int *texcoordMask,
                           unsigned char *colorMask);
}

extern "C" void __cdecl _invalid_parameter_noinfo();
template <class T> struct StreamVectorView
{
    int unk0;
    T *first;
    T *last;
    T *storageEnd;

    __forceinline unsigned size() const
    {
        return first == 0 ? 0 : last - first;
    }
    __forceinline T &operator[](unsigned index)
    {
        if (!(index < size()))
            _invalid_parameter_noinfo();
        return first[index];
    }
};
typedef StreamVectorView<Renderer::VertexStream> VertexStreams;
__forceinline Renderer::VertexStream &StreamAt(VertexStreams &streams, unsigned index)
{
    return index < streams.size() ? streams[index] : ECBase::ECDynArray<Renderer::VertexStream>::s_default;
}

namespace D3DDriver
{
class D3DBatchIndex;
}

#include "D3DDriver/D3DGraphicsDriver.h"
#include "D3DDriver/D3DResetable.h"

#include "Graphics/IMemoryFootprint.h"

// These out-of-line mask operations are called by the original batch builder.
#define SetColors(value)                                                                                               \
    SetColors(value);                                                                                                  \
    VertexStreamMask();                                                                                                \
    ~VertexStreamMask();                                                                                               \
    void SetUsage(unsigned int);                                                                                       \
    void SetTexCoords(unsigned int)
#include "Graphics/VertexStreamMask.h"
#undef SetColors

#include "D3DDriver/D3DVertexDeclaration.h"

namespace D3DDriver
{

class D3DBatchIndex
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
    virtual void AddVertexStream(Renderer::Obj *buffer, unsigned stream, unsigned offset, unsigned stride,
                                 bool dynamic);
    virtual void SetIndexStream(Renderer::Obj *stream);
    int pad4[2];
    Graphics::VertexStreamMask streamMask;
    int pad18[(0x7c - 0x18) / 4];
    D3DBatchIndex(int p1, int p2, int p3, int p4, int p5, int p6, int p7, D3DVertexDeclaration *declaration);
};

} // namespace D3DDriver

// FUNCTION: 0x0086AB90
Graphics::Batch *D3DDriver::D3DGraphicsDriver::CreateIndexedBatch(void *indexBufferArg, void *streamsArg,
                                                                  unsigned int indexCount, unsigned int primitiveType,
                                                                  int p5, int p6, int p7, void *elementsArg,
                                                                  int vertexCount, int unused, bool alternateType)
{
    Renderer::Obj *indexBuffer = static_cast<Renderer::Obj *>(indexBufferArg);
    VertexStreams *streams = static_cast<VertexStreams *>(streamsArg);
    GraphicsStructures::VertexElement *elements = static_cast<GraphicsStructures::VertexElement *>(elementsArg);
    D3DBatchIndex *batch = 0;
    Graphics::VertexStreamMask mask;
    unsigned int usage;
    unsigned int tex;
    unsigned char color;
    GraphicsStructures::GetVertexElementMasks(elements, &usage, &tex, &color);
    mask.SetUsage(usage);
    mask.SetTexCoords(tex);
    mask.SetColors(color);
    unsigned int prim = s_primitiveTypeToD3D[primitiveType];
    unsigned int primCount = GetPrimitiveCount(indexCount, prim);
    D3DVertexDeclaration *decl = new D3DVertexDeclaration(reinterpret_cast<int *>(elements), device, this);
    int batchType = alternateType ? 0x17 : 2;
    batch = new D3DBatchIndex(batchType, primCount, prim, p5, vertexCount, p6, p7, decl);
    batch->streamMask = mask;
    unsigned streamCount = streams->size();
    unsigned i = 0;
    for (; i < streamCount; ++i)
    {
        batch->AddVertexStream(StreamAt(*streams, i).buffer, StreamAt(*streams, i).stream, StreamAt(*streams, i).offset,
                               StreamAt(*streams, i).stride, 0);
    }
    batch->SetIndexStream(indexBuffer);
    return reinterpret_cast<Graphics::Batch *>(batch);
}
