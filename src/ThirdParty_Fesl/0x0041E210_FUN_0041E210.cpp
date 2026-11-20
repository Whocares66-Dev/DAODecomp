#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>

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

// Allocates through the configured FESL allocator, falling back to malloc.
// FUNCTION: 0x0041E210
void* FUN_0041E210(size_t size)
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    if (DAT_00C1D9E0)
        return DAT_00C1D9E0->allocate(size, 0);
    return malloc(size);
}
