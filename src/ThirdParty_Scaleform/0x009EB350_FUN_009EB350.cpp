struct Part { void FUN_009D0C90(); };
struct FUN_009EB350 : Part {
    int pad0[5]; Part a;
    int pad1[4]; Part b;
    int padAlloc[6];
    void* allocation;
    Part c;
    int padD[4]; Part d;
    int padE[4]; Part e;
};
namespace GMemory { void __stdcall Free(void*); }
// Destroys embedded Scaleform parts and releases the allocation.
// FUNCTION: 0x009EB350
void __fastcall FUN_009EB350(FUN_009EB350* self) {
    self->e.FUN_009D0C90();
    self->d.FUN_009D0C90();
    self->c.FUN_009D0C90();
    if (self->allocation) GMemory::Free(self->allocation);
    self->b.FUN_009D0C90();
    self->a.FUN_009D0C90();
    self->FUN_009D0C90();
}
