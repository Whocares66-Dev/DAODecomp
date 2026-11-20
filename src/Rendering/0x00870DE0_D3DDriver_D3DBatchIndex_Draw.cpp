namespace General {
class Token {
public:
    virtual ~Token();
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace Graphics {
class MemoryFootprintTally;

class IndexStream {
public:
    virtual ~IndexStream();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void CollectResourceFootprint(MemoryFootprintTally* tally);
    virtual void slot6();
    virtual void slot7();
    virtual void* GetIndexBuffer();
};
}

namespace Graphics {
class Batch : public General::Token, public Graphics::IMemoryFootprint {
public:
    virtual void vf04();
    virtual void SetElementCount(unsigned count);
    virtual void vf0C();
    virtual void SetFirstVertex(unsigned v);
    virtual void GetParam(unsigned a);
    virtual void vf18();
    virtual void vf1C();
    virtual void SetFont(unsigned a);
    virtual void GetVertexCount(unsigned a);
    virtual void vf28();
    virtual void GetResourceContext(unsigned a);
    virtual void AddVertexStream(unsigned a);
    virtual void vf34();
    virtual void CollectResourceFootprint(unsigned a);
    int unk8;
    int pad0C[(0x18 - 0x0C) / 4];
    bool indexed;
};
}

namespace D3DDriver {
class D3DStateCache {
public:
    void SetIndices(void* index_buffer, bool force);
    void DrawIndexedPrimitive(int type, int baseVertexIndex, unsigned minVertexIndex, unsigned numVertices, unsigned startIndex, unsigned primCount);
};

class VertexDeclaration {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6(D3DStateCache* cache);
};

class D3DBatch : public Graphics::Batch {
public:
    virtual void Draw(D3DStateCache* cache, unsigned a2, unsigned a3, unsigned a4, Graphics::IndexStream* a5);
    virtual int vf40();
    void BindVertexStreams(D3DStateCache* a, unsigned b, unsigned c, unsigned d, Graphics::IndexStream* e);
};
}

namespace D3DDriver {
class D3DBatchIndex : public D3DDriver::D3DBatch {
public:
    virtual ~D3DBatchIndex();
    virtual void GetMemoryFootprint(int* a, int* b);
    VertexDeclaration* vertexDeclaration;   // 0x1C
    int pad20[(0x60 - 0x20) / 4];
    unsigned firstVertex;                   // 0x60
    unsigned primitiveCount;                // 0x64
    int pad68;
    Graphics::IndexStream* indexStream;     // 0x6C
    unsigned minVertexIndex;                // 0x70
    unsigned startIndex;                    // 0x74
    unsigned vertexCount;                   // 0x78

    void UnbindStreams(D3DStateCache* a, unsigned b, Graphics::IndexStream* c);
    virtual void Draw(D3DStateCache* cache, unsigned a2, unsigned a3, unsigned a4, Graphics::IndexStream* a5);
};
}

// FUNCTION: 0x00870DE0
void D3DDriver::D3DBatchIndex::Draw(D3DStateCache* cache, unsigned a2, unsigned a3, unsigned a4, Graphics::IndexStream* a5)
{
    bool force = false;
    D3DBatch::BindVertexStreams(cache, a2, a3, a4, a5);
    if (a5) cache->SetIndices(a5->GetIndexBuffer(), false);
    else cache->SetIndices(indexStream->GetIndexBuffer(), false);
    vertexDeclaration->s6(cache);
    cache->DrawIndexedPrimitive(vf40(), firstVertex, minVertexIndex, vertexCount, startIndex, primitiveCount);
    UnbindStreams(cache, a4, a5);
}

