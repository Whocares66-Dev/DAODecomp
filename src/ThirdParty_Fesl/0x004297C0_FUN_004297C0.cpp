#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <new>

extern struct {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void* allocate(size_t, int);
} *DAT_00C1D9E0;

struct FeslBaseA {
    virtual void a0() = 0;
};
struct FeslBaseB {
    int unk8;
    FeslBaseB(int p) : unk8(p) {}
    virtual void b0() = 0;
};
struct FeslObj : FeslBaseA, FeslBaseB {
    FeslObj(int p) : FeslBaseB(p) { FUN_004238B0(); }
    virtual void a0();
    virtual void b0();
    void FUN_004238B0() throw();
};

// Creates a 12-byte object through the FESL allocator.
// FUNCTION: 0x004297C0
FeslObj* FUN_004297C0(int param)
{
    void* mem;
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    if (DAT_00C1D9E0)
        mem = DAT_00C1D9E0->allocate(12, 0);
    else
        mem = malloc(12);
    if (mem)
        return new (mem) FeslObj(param);
    return 0;
}
