class D3DDriver {
public:
    class D3DStateCache {
    public:
        void DrawPrimitive(int primitiveType, unsigned startVertex, unsigned primitiveCount);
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
        virtual void unk0();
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
        void BindVertexStreams(D3DStateCache* a, unsigned b, unsigned c, unsigned d, unsigned e);
        void DrawRange(D3DStateCache* a1, unsigned a2, unsigned a3, unsigned a4, unsigned a5, unsigned a6, unsigned a7);
    };
};

// FUNCTION: 0x00870D90
void D3DDriver::D3DBatch::DrawRange(D3DStateCache* a1, unsigned a2, unsigned a3, unsigned a4, unsigned a5, unsigned a6, unsigned a7)
{
    BindVertexStreams(a1, a4, a5, a6, a7);
    vertexDeclaration->unk6((unsigned)a1);
    a1->DrawPrimitive(unk16(), a2, a3);
}
