#include <GraphicsStructures/VertexElement.h>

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
namespace ECBase
{
template <class T> struct ECDynArray
{
    static T s_default;
};
} // namespace ECBase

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
namespace std
{
template <class T> struct vector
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
} // namespace std

typedef std::vector<Renderer::VertexStream> VertexStreams;
__forceinline Renderer::VertexStream &StreamAt(VertexStreams &streams, unsigned index)
{
    return index < streams.size() ? streams[index] : ECBase::ECDynArray<Renderer::VertexStream>::s_default;
}

#include "D3DDriver/D3DVertexDeclaration.h"

#define SetColors(value)                                                                                               \
    SetColors(value);                                                                                                  \
    VertexStreamMask();                                                                                                \
    ~VertexStreamMask();                                                                                               \
    void SetUsage(unsigned int);                                                                                       \
    void SetTexCoords(unsigned int)
#include "Graphics/VertexStreamMask.h"
#undef SetColors

namespace D3DDriver
{

class D3DBatch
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
    virtual void AddVertexStream(Renderer::Obj *buffer, unsigned stream, unsigned offset, unsigned stride, bool clear);
    int pad4[2];
    Graphics::VertexStreamMask streamMask;
    int pad18[(0x6c - 0x18) / 4];
    D3DBatch(int batchType, unsigned primitiveCount, unsigned primitiveType, unsigned firstVertex,
             D3DVertexDeclaration *declaration, bool indexed);
};

class D3DGraphicsDriver
{
  public:
    static unsigned s_primitiveTypeToD3D[6];
    int pad0[0x100 / 4];
    IDirect3DDevice9 *device;
    D3DBatch *CreateBatch(VertexStreams *streams, unsigned vertexCount, unsigned primitiveType, unsigned firstVertex,
                          GraphicsStructures::VertexElement *elements, int unused);
};

} // namespace D3DDriver

// FUNCTION: 0x0086A710
D3DDriver::D3DBatch *D3DDriver::D3DGraphicsDriver::CreateBatch(VertexStreams *streams, unsigned vertexCount,
                                                               unsigned primitiveType, unsigned firstVertex,
                                                               GraphicsStructures::VertexElement *elements, int unused)
{
    D3DBatch *batch = 0;
    Graphics::VertexStreamMask mask;
    unsigned int usage;
    unsigned int tex;
    unsigned char color;
    GraphicsStructures::GetVertexElementMasks(elements, &usage, &tex, &color);
    mask.SetUsage(usage);
    mask.SetTexCoords(tex);
    mask.SetColors(color);
    unsigned int prim = s_primitiveTypeToD3D[primitiveType];
    unsigned int primCount = GetPrimitiveCount(vertexCount, prim);
    D3DVertexDeclaration *decl = new D3DVertexDeclaration(reinterpret_cast<int *>(elements), device, this);
    batch = new D3DBatch(4, primCount, prim, firstVertex, decl, false);
    batch->streamMask = mask;
    unsigned streamCount = streams->size();
    unsigned i = 0;
    for (; i < streamCount; ++i)
    {
        batch->AddVertexStream(StreamAt(*streams, i).buffer, StreamAt(*streams, i).stream, StreamAt(*streams, i).offset,
                               StreamAt(*streams, i).stride, 0);
    }
    return batch;
}
