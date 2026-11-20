#include <stdlib.h>
#include <stdio.h>
typedef void* (__thiscall *AllocatorCall)(void*, unsigned, int);
extern void** DAT_00C1D9E0;
// Allocates space for a number of 92-byte records.
// FUNCTION: 0x0042A2D0
void* __stdcall FUN_0042A2D0(unsigned count)
{
    if (count) {
        unsigned size = count * 0x5c;
        if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0) return ((AllocatorCall*)(*DAT_00C1D9E0))[7](DAT_00C1D9E0, size, 0);
        return malloc(size);
    }
    return 0;
}
