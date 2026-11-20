#include <stdio.h>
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

extern FeslAllocator* DAT_00C1D9E0;

// Allocates count*4 bytes through the FESL allocator, falling back to malloc.
// FUNCTION: 0x0042A320
void* __stdcall FUN_0042A320(int count)
{
    if (count != 0) {
        unsigned int size = count * 4;
        if (DAT_00C1D9E0 == 0) {
            printf("no FESL allocator defined\n");
        }
        if (DAT_00C1D9E0 != 0)
            return DAT_00C1D9E0->Alloc(size, 0);
        return malloc(size);
    }
    return 0;
}
