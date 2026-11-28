#include "gfx/GMemory.h"
struct FUN_0097B320_t
{
    int refCount;
    void ReleasePair();
};
struct RCPtr
{
    void *p;
    void Assign(const RCPtr &);
};
struct FUN_0094F360_t
{
    int unk0;
    int unk4;
    volatile int unk8;
    RCPtr unkC;
    int unk10;
    FUN_0097B320_t *volatile unk14;
    unsigned char unk18;
    char pad19[0x4b];
    unsigned char unk64;
    void FUN_0094F360(int, FUN_0097B320_t *, int, const RCPtr &, int, unsigned char);
};
// Updates the stored values and reference-counted pair.
// FUNCTION: 0x0094F360
void FUN_0094F360_t::FUN_0094F360(int a, FUN_0097B320_t *b, int c, const RCPtr &d, int e, unsigned char f)
{
    unk4 = a;
    if (b)
        ++b->refCount;
    FUN_0097B320_t *old = unk14;
    if (old && --old->refCount <= 0)
    {
        old->ReleasePair();
        GMemory::Free(old);
    }
    unk14 = b;
    unk8 = e;
    unk10 = c;
    unk0 = 0;
    unkC.Assign(d);
    unk18 = f;
    unk64 = 0;
}
