#include <stdlib.h>

struct FeslAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void* Alloc(unsigned int size, int flags);
};

struct Pair12 {
    int a;
    int b;
    int c;
};

extern FeslAllocator* DAT_00c1d9e0;
extern "C" int __cdecl FID_conflict_wprintf(const char* fmt, ...);

// Allocates a 12-byte node through the FESL allocator (or malloc) and copies two words from the argument.
// FUNCTION: 0x00425990
Pair12* __stdcall FUN_00425990(const Pair12* src)
{
    Pair12* p;
    if (DAT_00c1d9e0 == 0)
        FID_conflict_wprintf("no FESL allocator defined\n");
    if (DAT_00c1d9e0 != 0)
        p = (Pair12*)DAT_00c1d9e0->Alloc(12, 0);
    else
        p = (Pair12*)malloc(12);
    if (p) {
        p->a = src->a;
        p->b = src->b;
    }
    p->c = 0;
    return p;
}
