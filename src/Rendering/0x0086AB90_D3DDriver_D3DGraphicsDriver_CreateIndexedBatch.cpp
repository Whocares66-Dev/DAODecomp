#include <GraphicsStructures/VertexElement.h>

namespace Renderer {
class Obj;
struct VertexStream {
    Obj* buffer;
    unsigned stream;
    unsigned offset;
    unsigned stride;
};
}
extern Renderer::VertexStream DAT_00c2c088;

namespace D3DDriver { unsigned GetPrimitiveCount(unsigned count, unsigned primitiveType); }
namespace GraphicsStructures { bool GetVertexElementMasks(void* elements, unsigned int* usageMask, unsigned int* texcoordMask, unsigned char* colorMask); }

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> struct vector {
    int unk0;
    T* first;
    T* last;
    T* storageEnd;

    __forceinline unsigned size() const {
        return first == 0 ? 0 : last - first;
    }
    __forceinline T& operator[](unsigned index) {
        if (!(index < size()))
            _invalid_parameter_noinfo();
        return first[index];
    }
};
}

typedef std::vector<Renderer::VertexStream> VertexStreams;
__forceinline Renderer::VertexStream& StreamAt(VertexStreams& streams, unsigned index)
{
    return index < streams.size() ? streams[index] : DAT_00c2c088;
}

namespace D3DDriver { class D3DBatchIndex; }

// The reset registration header describes the driver's vtable. Supply the
// additional members used here in the same class, after its final placeholder.
#define vf106() vf106(); \
    static unsigned int s_primitiveTypeToD3D[6]; \
    int pad4[(0x100 - 4) / 4]; \
    IDirect3DDevice9* device; \
    D3DBatchIndex* CreateIndexedBatch(Renderer::Obj* indexBuffer, VertexStreams* streams, unsigned indexCount, \
        unsigned primitiveType, int p5, int p6, int p7, GraphicsStructures::VertexElement* elements, \
        int vertexCount, int unused, bool alternateType);
#include "D3DDriver/D3DResetable.h"
#undef vf106

#include "Graphics/IMemoryFootprint.h"

// These out-of-line mask operations are called by the original batch builder.
#define SetColors(value) SetColors(value); VertexStreamMask(); ~VertexStreamMask(); void SetUsage(unsigned int); void SetTexCoords(unsigned int)
#include "Graphics/VertexStreamMask.h"
#undef SetColors

// The declaration header embeds its older base layouts and D3D interfaces.
#define D3DResetable VertexDeclarationResetable
#define IMemoryFootprint VertexDeclarationMemoryFootprint
#define D3DVERTEXELEMENT9 DeclarationVertexElement9
#define IDirect3DDevice9 DeclarationDevice9
#define IDirect3DVertexDeclaration9 DeclarationInterface9
#include "D3DDriver/D3DVertexDeclaration.h"
#undef IDirect3DVertexDeclaration9
#undef IDirect3DDevice9
#undef D3DVERTEXELEMENT9
#undef IMemoryFootprint
#undef D3DResetable

namespace D3DDriver {

class D3DBatchIndex {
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
    virtual void AddVertexStream(Renderer::Obj* buffer, unsigned stream, unsigned offset, unsigned stride, bool dynamic);
    virtual void SetIndexStream(Renderer::Obj* stream);
    int pad4[2];
    Graphics::VertexStreamMask streamMask;
    int pad18[(0x7c - 0x18) / 4];
    D3DBatchIndex(int p1, int p2, int p3, int p4, int p5, int p6, int p7, D3DVertexDeclaration* declaration);
};

}

// FUNCTION: 0x0086AB90
D3DDriver::D3DBatchIndex* D3DDriver::D3DGraphicsDriver::CreateIndexedBatch(Renderer::Obj* indexBuffer, VertexStreams* streams, unsigned indexCount,
        unsigned primitiveType, int p5, int p6, int p7, GraphicsStructures::VertexElement* elements,
        int vertexCount, int unused, bool alternateType)
{
    D3DBatchIndex* batch = 0;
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
    D3DVertexDeclaration* decl = new D3DVertexDeclaration(reinterpret_cast<int*>(elements), reinterpret_cast<DeclarationDevice9*>(device), this);
    int batchType = alternateType ? 0x17 : 2;
    batch = new D3DBatchIndex(batchType, primCount, prim, p5, vertexCount, p6, p7, decl);
    batch->streamMask = mask;
    unsigned streamCount = streams->size();
    unsigned i = 0;
    for (; i < streamCount; ++i) {
        batch->AddVertexStream(StreamAt(*streams, i).buffer, StreamAt(*streams, i).stream,
                               StreamAt(*streams, i).offset, StreamAt(*streams, i).stride, 0);
    }
    batch->SetIndexStream(indexBuffer);
    return batch;
}

