namespace std {
template<class T> struct vector {
    T* first; T* last; T* end; int pad;
    vector(unsigned int count);
    void push_back(const T& v);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Graphics {
class GraphicsDriver {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50();
    virtual void* CreateVertexStream(const void* data, unsigned int size, unsigned int usage, int x, int y, int z);
    virtual void* CreateIndexStream(const void* data, unsigned int size, unsigned int usage, int x);
    virtual void vf5C();
    virtual void* CreateIndexedBatch(void* ib, void* stream, unsigned int a, int b, int c, int d, int e, void* decl, int f, int g, int h);
};

}
extern Graphics::GraphicsDriver* g_primitiveGraphicsDriver;
extern void* g_primitiveBoxVertexBuffer;
extern void* g_primitiveBoxIndexBuffer;

namespace GraphicsStructures {
struct VertexElement {
    int unk0; int unk4; int unk8; int unkC; int unk10; int unk14;
    VertexElement();
};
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
    decl[0].unk0 = 0;
    decl[0].unkC = 0;
    decl[0].unk8 = 2;
    decl[0].unk14 = 0;
    decl[0].unk4 = 0;
    decl[0].unk10 = 0;
    decl[1].unk0 = -1;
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



