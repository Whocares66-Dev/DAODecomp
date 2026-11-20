typedef struct {
    virtual void f0();
    virtual void* Alloc(unsigned);
    virtual void f8();
    virtual void fC();
    virtual void f10();
    virtual void* Realloc(unsigned, void*, unsigned);
} Allocator;
struct Block { unsigned size; unsigned short unk4; unsigned char marker, unk7; };
typedef struct {
    char pad0[0x508];
    Allocator* unk508;

} Context;
extern Allocator* FUN_00419210();
// Allocates or resizes a block and writes its header.
// FUNCTION: 0x0041ABC0
void* __fastcall FUN_0041ABC0(Context* self, void*, unsigned size, void* old, unsigned extra) {
    if (!self->unk508) self->unk508 = FUN_00419210();
    Block* p;
    if (old) p = (Block*)self->unk508->Realloc(size, old, extra + 8);
    else { size += extra; p = (Block*)self->unk508->Alloc(size + 8); }
    if (!p) return 0;
    char* result = (char*)(p + 1);
    p->size = size;
    result[-2] = (char)0xaf;
    result[-1] = 0;
    return result;
}



