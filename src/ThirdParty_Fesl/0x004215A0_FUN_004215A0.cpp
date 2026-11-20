#include <stdlib.h>
extern "C" int __cdecl printf(const char*, ...);
extern void** DAT_00C1D9E0;
typedef void (__thiscall *FeslRelease)(void**, void*, int);

// Frees a pointer unless it is null or the owner's pointer at offset 0x10.
// FUNCTION: 0x004215A0
void __fastcall FUN_004215A0(void* owner, void*, void* p, int unused) {
    if (p && p != *(void**)((char*)owner + 0x10)) {
        if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0) ((FeslRelease*)(*DAT_00C1D9E0))[8](DAT_00C1D9E0, p, 0);
        else free(p);
    }
}
