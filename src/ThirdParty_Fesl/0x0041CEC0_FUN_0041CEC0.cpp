#include <stdio.h>
#include <stdlib.h>
extern void **DAT_00C1D9E0;
// Frees an allocation using the configured FESL allocator or the C runtime.
// FUNCTION: 0x0041CEC0
void __stdcall FUN_0041CEC0(void *p, int unused)
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    if (DAT_00C1D9E0)
        ((void (__thiscall **)(void **, void *, int))(*DAT_00C1D9E0))[8](DAT_00C1D9E0, p, 0);
    else
        free(p);
}

