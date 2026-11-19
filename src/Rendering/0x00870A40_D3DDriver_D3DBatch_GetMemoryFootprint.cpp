// Candidate for 0x00870A40 D3DDriver::D3DBatch::GetMemoryFootprint.

class FootprintSub {
public:
    virtual void unk0();
    virtual void GetMemoryFootprint(int* bytes, int* other);
};

class VertexDecl {
public:
    char pad0[0xc];
    FootprintSub footprint;   // +0x0c
};

struct U32List {
    unsigned* first;
    unsigned* last;
    unsigned* end;
    unsigned* unk;
};

class D3DDriver {
public:
    class D3DBatch {
    public:
        // this points at the IMemoryFootprint view, object + 4
        char pad0[0x18];
        VertexDecl* vertexDeclaration;   // view +0x18
        char pad1[0x4];
        U32List streamA;                 // view +0x20
        U32List streamB;                 // view +0x30
        U32List streamC;                 // view +0x40
        U32List streamD;                 // view +0x50

        void GetMemoryFootprint(int* bytes, int* other);
    };
};

// FUNCTION: 0x00870A40
void D3DDriver::D3DBatch::GetMemoryFootprint(int* bytes, int* other)
{
    if (vertexDeclaration != 0) {
        vertexDeclaration->footprint.GetMemoryFootprint(bytes, other);
    }
    *bytes = *bytes + 0x6c;
    int total = *bytes;
    int n = streamA.first == 0 ? 0 : streamA.last - streamA.first;
    total = total + n * 4;
    *bytes = total;
    n = streamB.first == 0 ? 0 : streamB.last - streamB.first;
    total = total + n * 4;
    *bytes = total;
    n = streamC.first == 0 ? 0 : streamC.last - streamC.first;
    total = total + n * 4;
    *bytes = total;
    n = streamD.first == 0 ? 0 : streamD.last - streamD.first;
    *bytes = total + n * 4 - 0x6c;
}
