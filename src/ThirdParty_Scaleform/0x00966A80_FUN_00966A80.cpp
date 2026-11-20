namespace GMemory { void* __stdcall Alloc(unsigned int); }
float FUN_00920110(float);
inline void* operator new(unsigned int, void* p) { return p; }
struct GFxDrawingContext {
    int unk0, unk4; void** unk8;
    GFxDrawingContext() throw();
    void FUN_009DB7E0(float, float, float, float);
};
__forceinline GFxDrawingContext* MakeContext() {
    GFxDrawingContext* p = (GFxDrawingContext*)GMemory::Alloc(0x90);
    if (p) {
        p->unk4 = 0x56471e89;
        p->unk8 = (void**)0x9fe1234a;
        return new (p) GFxDrawingContext;
    }
    return 0;
}
struct FUN_00966A80_this {
    char pad0[0x1b4]; GFxDrawingContext* unk1B4;
    void FUN_0097B310();
    void FUN_00966A80(float, float, float, float);
};
// Creates a drawing context if needed and updates its rectangle.
// FUNCTION: 0x00966A80
void FUN_00966A80_this::FUN_00966A80(float a, float b, float c, float d) {
    if (!unk1B4) {
        GFxDrawingContext* p = MakeContext();
        if (unk1B4) ((void (__fastcall *)(GFxDrawingContext*, int))unk1B4->unk8[1])(unk1B4, 0);
        unk1B4 = p;
    }
    unk1B4->FUN_009DB7E0(FUN_00920110(a), FUN_00920110(b), FUN_00920110(c), FUN_00920110(d));
    FUN_0097B310();
}


