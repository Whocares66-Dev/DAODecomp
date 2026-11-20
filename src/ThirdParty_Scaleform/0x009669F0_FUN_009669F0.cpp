namespace GMemory { void* __stdcall Alloc(unsigned int); }
float FUN_00920110(float);
struct GFxDrawingContext {
    int unk0, unk4;
    struct Ref { void* f; void (__fastcall *Release)(GFxDrawingContext*, int); } *unk8;
    int pad[33];
    GFxDrawingContext() throw();
    void FUN_009DB7B0(float, float);
    void* operator new(unsigned int n) throw() { void* p = GMemory::Alloc(n); if (p) { ((int*)p)[1] = 0x56471e89; ((unsigned*)p)[2] = 0x9fe1234a; } return p; }
};
struct ScaleformObject {
    char pad[0x1b4];
    GFxDrawingContext* unk1B4;
    void FUN_0097B310();
    void FUN_009669F0(float, float);
};
// Creates a drawing context if needed and forwards scaled coordinates to it.
// FUNCTION: 0x009669F0
void ScaleformObject::FUN_009669F0(float x, float y) {
    if (!unk1B4) {
        GFxDrawingContext* p = new GFxDrawingContext;
        if (unk1B4) unk1B4->unk8->Release(unk1B4, 0);
        unk1B4 = p;
    }
    unk1B4->FUN_009DB7B0(FUN_00920110(x), FUN_00920110(y));
    FUN_0097B310();
}
