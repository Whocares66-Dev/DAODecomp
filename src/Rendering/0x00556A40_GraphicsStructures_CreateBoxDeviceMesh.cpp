#include "GraphicsStructures/VertexElement.h"  // verified class header (tools/adopt.py)
#include "Graphics/GraphicsDriver.h"
namespace std {
template<class T> struct vector {
    T* first; T* last; T* end; int pad;
    vector(unsigned int count);
    void push_back(const T& v);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

extern Graphics::GraphicsDriver* g_primitiveGraphicsDriver;
extern void* g_primitiveBoxVertexBuffer;
extern void* g_primitiveBoxIndexBuffer;

namespace GraphicsStructures {
struct StreamSource {
    void* vb; int offset; int pad; int stride;
};

void* __cdecl CreateBoxDeviceMesh(void* volatile corner0, void* corner1);
}

// FUNCTION: 0x00556A40
void* __cdecl GraphicsStructures::CreateBoxDeviceMesh(void* volatile corner0, void* corner1)
{
    static float s_corners[24];
    static int s_guard;
    static const unsigned short s_boxIndices[36];
    if ((s_guard & 1) == 0) {
        float* a = (float*)corner0;
        float* b = (float*)corner1;
        s_corners[0] = a[0];
        s_guard |= 1;
        s_corners[1] = a[1];
        s_corners[2] = a[2];
        s_corners[3] = b[0];
        s_corners[4] = a[1];
        s_corners[5] = a[2];
        s_corners[6] = a[0];
        s_corners[7] = b[1];
        s_corners[8] = a[2];
        s_corners[9] = a[0];
        s_corners[10] = a[1];
        s_corners[11] = b[2];
        s_corners[12] = b[0];
        s_corners[13] = b[1];
        s_corners[14] = a[2];
        s_corners[15] = a[0];
        s_corners[16] = b[1];
        s_corners[17] = b[2];
        s_corners[18] = b[0];
        s_corners[19] = a[1];
        s_corners[20] = b[2];
        s_corners[21] = b[0];
        s_corners[22] = b[1];
        s_corners[23] = b[2];
    }
    VertexElement* decl = new VertexElement[2];
    decl[0].stream = 0;
    decl[0].usage = 0;
    decl[0].unk8 = 2;
    decl[0].unk14 = 0;
    decl[0].unk4 = 0;
    decl[0].usageIndex = 0;
    decl[1].stream = -1;
    void* vb = g_primitiveGraphicsDriver->CreateVertexStream(s_corners, 0x60, 2, 1, 0, 0);
    g_primitiveBoxVertexBuffer = vb;
    StreamSource src;
    src.pad = 0; src.offset = 0; src.stride = 0xc; src.vb = vb;
    std::vector<StreamSource> streams(0);
    streams.push_back(src);
    void* ib = g_primitiveGraphicsDriver->CreateIndexStream(s_boxIndices, 0x48, 2, 0);
    g_primitiveBoxIndexBuffer = ib;
    void* result = g_primitiveGraphicsDriver->CreateIndexedBatch(ib, &streams, 0x24, 0, 0, 0, 0, decl, 8, 0, 0);
    return result;
}



