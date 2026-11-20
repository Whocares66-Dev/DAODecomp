#include <stdlib.h>
#include <stdio.h>

struct FeslAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void Free(void* p, int n);
};

extern FeslAllocator* DAT_00C1D9E0;

struct FeslThing {
    void FUN_0042EFF0();
    FeslThing* FUN_0042FB40(unsigned char flags);
};

// Scalar deleting destructor of a Fesl object: runs the destructor body, frees via the FESL allocator.
// FUNCTION: 0x0042FB40
FeslThing* FeslThing::FUN_0042FB40(unsigned char flags)
{
    FUN_0042EFF0();
    if (flags & 1) {
        if (DAT_00C1D9E0 == 0)
            printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0 != 0)
            DAT_00C1D9E0->Free(this, 0);
        else
            free(this);
    }
    return this;
}
