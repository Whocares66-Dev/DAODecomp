#include "Fesl/Allocator.h"
#include "Fesl/FeslAlloc.h"
#include <intrin.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern Fesl::Allocator* DAT_00C1D9E0;

// FUNCTION: 0x0041CDD0
void* __cdecl FUN_0041CDD0(unsigned size, const char*, int)
{
    void* result = malloc(size);
    _ReadWriteBarrier();
    return result;
}

// FUNCTION: 0x0041CDE0
void FUN_0041CDE0(void* p, int)
{
    free(p);
}

// FUNCTION: 0x0041CDF0
void* FESL::Alloc(unsigned size, ...)
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    if (DAT_00C1D9E0)
        return DAT_00C1D9E0->vf07_Allocate(size, 0);
    void* result = malloc(size);
    _ReadWriteBarrier();
    return result;
}

// FUNCTION: 0x0041CE30
void FESL::Free(void* p, unsigned tag, unsigned value)
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    if (DAT_00C1D9E0)
        DAT_00C1D9E0->vf08_Free(p, 0);
    else
        free(p);
}

// FUNCTION: 0x0041CE80
void* __stdcall FUN_0041CE80(unsigned size, int unused)
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    if (DAT_00C1D9E0)
        return DAT_00C1D9E0->vf07_Allocate(size, 0);
    return malloc(size);
}

// FUNCTION: 0x0041CEC0
void __stdcall FUN_0041CEC0(void* p, int unused)
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    if (DAT_00C1D9E0)
        DAT_00C1D9E0->vf08_Free(p, 0);
    else
        free(p);
}

// FUNCTION: 0x0041E210
void* FUN_0041E210(size_t size)
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    if (DAT_00C1D9E0)
        return DAT_00C1D9E0->vf07_Allocate(size, 0);
    return malloc(size);
}

// FUNCTION: 0x004214A0
void* __stdcall FUN_004214A0(unsigned n)
{
    unsigned count = n * 4;
    unsigned size = count + 4;
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    void* p;
    if (DAT_00C1D9E0)
        p = DAT_00C1D9E0->vf07_Allocate(size, 0);
    else
        p = malloc(size);
    memset(p, 0, count);
    ((int*)p)[n] = -1;
    return p;
}

// FUNCTION: 0x00421550
void* __stdcall FUN_00421550(size_t size)
{
    if (DAT_00C1D9E0 == 0)
        printf("no FESL allocator defined\n");
    if (DAT_00C1D9E0 != 0)
        return DAT_00C1D9E0->vf07_Allocate(size, 0);
    return malloc(size);
}
