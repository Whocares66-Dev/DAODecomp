typedef struct {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
    virtual void Free(void*, int);
} Allocator;
extern Allocator* DAT_00C1D9E0;
extern "C" int printf(const char*, ...);
typedef struct { int pad[4]; void* unk10; int unk14; } FeslObject;
// Frees the allocation at offset 0x10 and clears its associated fields.
// FUNCTION: 0x0041DE50
bool __fastcall FUN_0041DE50(FeslObject* self) {
    if (self->unk10) {
        if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
        DAT_00C1D9E0->Free(self->unk10, 0);
        self->unk10 = 0;
        self->unk14 = 0;
        return true;
    }
    return false;
}

