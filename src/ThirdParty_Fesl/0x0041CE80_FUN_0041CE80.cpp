#include <stdlib.h>
typedef struct {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(); virtual void f6();
    virtual void* allocate(unsigned, int);
} FeslAllocator;
extern FeslAllocator* DAT_00C1D9E0;
extern int __cdecl FID_conflict__wprintf(const char*, ...);
// Allocates through the configured FESL allocator, or falls back to malloc.
// FUNCTION: 0x0041CE80
void* __stdcall FUN_0041CE80(unsigned size, int unused) {
    if (!DAT_00C1D9E0)
        FID_conflict__wprintf("no FESL allocator defined\n");
    if (DAT_00C1D9E0)
        return DAT_00C1D9E0->allocate(size, 0);
    return malloc(size);
}

