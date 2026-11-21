#include "GFxResource.h"  // verified class header (tools/adopt.py)

struct GMemory { static void __stdcall Free(void*); };
__forceinline void releaseEntries(int*& p, unsigned count) {
    do {
        if (*p) ((GFxResource*)*p)->Release();
        p += 2;
    } while (--count);
}
// Releases resources in an allocated array, then frees the array.
// FUNCTION: 0x0091D880
void __fastcall FUN_0091D880(int* a, int) {
    if (((volatile int*)a)[1]) {
        unsigned count = a[0];
        int* p = (int*)a[1];
        if (count > 0) releaseEntries(p, count);
        GMemory::Free((void*)a[1]);
        a[1] = 0;
    }
}


