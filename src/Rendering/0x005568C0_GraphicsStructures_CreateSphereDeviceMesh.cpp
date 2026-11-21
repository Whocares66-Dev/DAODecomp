#include <windows.h>

namespace GraphicsStructures {

struct __declspec(align(16)) Vec3 { float x, y, z, w; };

struct VertexElement {
    VertexElement();
    int stream;
    int offset;
    int type;
    int method;
    int usage;
    int usageIndex;
};

}

namespace Graphics {
class GraphicsDriver {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void* CreateVertexStream(void* data, unsigned size, unsigned usage, unsigned pool, unsigned a, unsigned b);
    virtual void* CreateIndexStream(void* data, unsigned size, unsigned usage, unsigned pool);
    virtual void vf5C();
    virtual void* CreateIndexedBatch(void* ib, void* vec, unsigned n, int a, int b, int c, int d, GraphicsStructures::VertexElement* elems, unsigned count, int e, int f);
};

}
namespace GraphicsStructures {
void* __cdecl CreateSphereDeviceMesh(const Vec3* centre, float radius, int segments);
__declspec(noalias) void __cdecl BuildSphereMesh(const Vec3* centre, float radius, int slices, float** outVertices, int* outVertexCount, unsigned short** outIndices, int* outIndexCount);

}

struct SphereBufferRef {
    void* buffer;
    unsigned offset;
    unsigned unk;
    unsigned stride;
};

namespace std {
template<class T> struct vector {
    vector(unsigned count);
    void push_back(const T& v);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
};
}

extern Graphics::GraphicsDriver* g_primitiveGraphicsDriver;
extern void* g_primitiveSphereVertexBuffer;
extern void* g_primitiveSphereIndexBuffer;

// FUNCTION: 0x005568C0
void* __cdecl GraphicsStructures::CreateSphereDeviceMesh(const Vec3* centre, float radius, int segments)
{
    float* verts = 0;
    unsigned short* indices = 0;
    int vcount = 0;
    int icount = 0;
    GraphicsStructures::BuildSphereMesh(centre, radius, segments, &verts, &vcount, &indices, &icount);
    GraphicsStructures::VertexElement* elems = new GraphicsStructures::VertexElement[2];
    int vbCount = (int)vcount;
    void* vbData = verts;
    elems[1].stream = -1;
    elems[0].stream = 0;
    elems[0].method = 0;
    elems[0].type = 2;
    elems[0].usageIndex = 0;
    elems[0].offset = 0;
    elems[0].usage = 0;
    void* vb = g_primitiveGraphicsDriver->CreateVertexStream(vbData, vbCount * 12, 2, 1, 0, 0);
    g_primitiveSphereVertexBuffer = vb;
    SphereBufferRef ref;
    ref.unk = 0;
    ref.offset = 0;
    ref.stride = 12;
    ref.buffer = vb;
    std::vector<SphereBufferRef> vbs(0);
    vbs.push_back(ref);
    g_primitiveSphereIndexBuffer = g_primitiveGraphicsDriver->CreateIndexStream(indices, icount * 2, 2, 0);
    void* mesh = g_primitiveGraphicsDriver->CreateIndexedBatch(g_primitiveSphereIndexBuffer, &vbs, icount, 0, 0, 0, 0, elems, vbCount, 0, 0);
    ::operator delete(vbData);
    ::operator delete(indices);
    return mesh;
}
