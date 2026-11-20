#include <windows.h>
namespace GMemory { void __stdcall Free(void*); }
// Releases the reference-counted allocation and marks the object as invalid.
// FUNCTION: 0x009A9CB0
void __fastcall FUN_009A9CB0(int* p) {
    int* allocation = (int*)p[2];
    if (InterlockedExchangeAdd((LONG*)&allocation[2], -1) - 1 == 0)
        GMemory::Free(allocation);
    *p = -2;
}
