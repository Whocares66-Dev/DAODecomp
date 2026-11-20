#include <stdio.h>
#include <stdlib.h>
#include <intrin.h>
extern struct {
    virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c();
    virtual void f10(); virtual void f14(); virtual void f18();
    virtual void* Alloc(unsigned, int);
} *DAT_00C1D9E0;
struct FESL { static void* Alloc(unsigned); };
// FUNCTION: 0x0041CDF0
void* FESL::Alloc(unsigned size)
{
    if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
    if (DAT_00C1D9E0) return DAT_00C1D9E0->Alloc(size, 0);
    void* result = malloc(size);
    _ReadWriteBarrier();
    return result;
}

