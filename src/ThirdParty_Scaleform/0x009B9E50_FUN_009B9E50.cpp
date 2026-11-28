// Candidate for 0x009B9E50 FUN_009B9E50. Check: python tools/daocheck.py <this
// file>

#include "gfx/GMemory.h"
struct RefThing
{
    int pad[3];
    int *unkC;
    int *FUN_00419080();
};

// Stores a RefThing pointer at +0x34 and swaps the refcounted block at +0x30.
class RefHolder
{
  public:
    char pad0[0x30];
    int *unk30;
    RefThing *unk34;
    void FUN_009B9E50(RefThing *r);
};

// FUNCTION: 0x009B9E50
void RefHolder::FUN_009B9E50(RefThing *r)
{
    unk34 = r;
    if (r)
    {
        int *p = r->FUN_00419080();
        int *old = unk30;
        if (old && --*old == 0)
            GMemory::Free(old);
        unk30 = p;
        return;
    }
    int *old = unk30;
    if (old && --*old == 0)
        GMemory::Free(old);
    unk30 = 0;
}
