struct GFxVertexInterface { virtual ~GFxVertexInterface(); };
struct Format { int unk0; int unk4; GFxVertexInterface* unk8; };
struct Result { char* unk0; GFxVertexInterface* unk4; __forceinline Result(char* p, GFxVertexInterface* f) : unk0(p), unk4(f) {} };
typedef struct { unsigned unk0, unk4; char* unk8; Format* unkC; void FUN_009E3450(unsigned, int); Result FUN_009E3590(); } Array;
__forceinline GFxVertexInterface* GetEmptyVertexInterface() { static GFxVertexInterface empty; return &empty; }
// Allocates an element and returns its address and vertex interface.
// FUNCTION: 0x009E3590
Result Array::FUN_009E3590() {
    if (unk4 <= unk0) FUN_009E3450(unk0 + 16, 0);
    if (unk4 > unk0) {
        Format* format = unkC;
        ++unk0;
        return Result(unk8 + (unk0 - 1) * unkC->unk4, unkC->unk8);
    }

    return Result(0, GetEmptyVertexInterface());
}



