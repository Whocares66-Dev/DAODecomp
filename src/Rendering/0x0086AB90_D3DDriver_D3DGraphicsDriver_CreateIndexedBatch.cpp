// D3DVertexDeclaration layout from the packet, using the real Direct3D SDK.

namespace D3DDriver {
class D3DStateCache {
public:
    void SetVertexDeclaration(void* declaration, bool force);
};
}

// Use the Direct3D SDK interfaces in place of the verified header's SDK stand-ins.
#include <d3d9.h>
#include <GraphicsStructures/VertexElement.h>

namespace Graphics {
class IMemoryFootprint {
public:
    IMemoryFootprint() {}
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(unsigned int*, unsigned int*) = 0;
};
}
namespace D3DDriver {
class D3DResetable {
public:
    D3DResetable(void* driver);
    virtual ~D3DResetable();
    virtual void ReleaseForReset();
    virtual void OnDeviceReset(IDirect3DDevice9*) = 0;
    virtual void OnDeviceLost(int) = 0;
    virtual void IsLost();
    void* driver;
    bool lost;
    bool registered;
};
class D3DGraphicsDriver;
class D3DVertexDeclaration : private D3DResetable, public Graphics::IMemoryFootprint {
public:
    struct CreateDeviceDeclaration { static const unsigned int s_elementTypeToD3D[18]; static const unsigned int s_elementUsageToD3D[14]; };
    D3DVertexDeclaration(GraphicsStructures::VertexElement*, IDirect3DDevice9*, D3DGraphicsDriver*);
    virtual ~D3DVertexDeclaration();
    virtual void OnDeviceReset(IDirect3DDevice9*);
    virtual void OnDeviceLost(int);
    virtual void CreateDeviceDeclaration(int*, IDirect3DDevice9*);
    virtual void Bind(D3DStateCache*);
    virtual void GetMemoryFootprint(unsigned int*, unsigned int*);
    IDirect3DVertexDeclaration9* d3dDeclaration;
    void* elements;
};
}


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

namespace Graphics {
class VertexStreamMask {
public:
    unsigned usage;
    unsigned texcoordSets;
    unsigned char colourSets;
    VertexStreamMask();
    void SetUsage(unsigned int v);
    void SetTexCoords(unsigned int v);
    void SetColors(unsigned char value);
    ~VertexStreamMask();
};
}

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

class D3DGraphicsDriver {
public:
    static unsigned int s_primitiveTypeToD3D[6];
    int pad0[0x100 / 4];
    IDirect3DDevice9* device;  // +0x100
    D3DBatchIndex* CreateIndexedBatch(Renderer::Obj* indexBuffer, VertexStreams* streams, unsigned indexCount,
        unsigned primitiveType, int p5, int p6, int p7, GraphicsStructures::VertexElement* elements,
        int vertexCount, int unused, bool alternateType);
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
    D3DVertexDeclaration* decl = new D3DVertexDeclaration(elements, device, this);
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

