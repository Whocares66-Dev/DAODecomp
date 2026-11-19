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

namespace D3DDriver {
class D3DStateCache {
public:
    void SetIndices(void* index_buffer, bool force);
    void DrawIndexedPrimitive(int type, int baseVertexIndex, unsigned minVertexIndex, unsigned numVertices, unsigned startIndex, unsigned primCount);
};

class VertexDecl {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6(unsigned a);
};

class D3DBatch {
public:
    virtual ~D3DBatch();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    virtual void unk9();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual int unk16();
    char pad0[0x18];
    VertexDecl* vertexDeclaration;   // +0x1c
    char pad1[0x20];
    void BindVertexStreams(D3DStateCache* a, int b, int c, int d, Graphics::IndexStream* e);
};

class D3DBatchIndex : public D3DBatch {
public:
    void DrawRange(D3DStateCache* a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, Graphics::IndexStream* a10);
    void UnbindStreams(D3DStateCache* a, int b, Graphics::IndexStream* c);
    int pad40[(0x6C - 0x40) / 4];
    Graphics::IndexStream* indexStream;   // 0x6C
};
}

// FUNCTION: 0x00870E70
void D3DDriver::D3DBatchIndex::DrawRange(D3DStateCache* a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, Graphics::IndexStream* a10)
{
    BindVertexStreams(a1, a7, a8, a9, a10);
    if (a10) a1->SetIndices(a10->GetIndexBuffer(), false);
    else a1->SetIndices(indexStream->GetIndexBuffer(), false);
    vertexDeclaration->unk6((unsigned)a1);
    a1->DrawIndexedPrimitive(unk16(), a2, a3, a4, a5, a6);
    UnbindStreams(a1, a9, a10);
}
