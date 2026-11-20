#include <windows.h>
namespace GMemory { void __stdcall Free(void*); }

// Releases the two reference-counted allocations held at offsets 8 and 4.
// FUNCTION: 0x00913500
void __fastcall FUN_00913500(void** p)
{
    void* a = p[2];
    switch (InterlockedExchangeAdd((volatile LONG*)a + 2, -1)) case 1:
        GMemory::Free(a);
    void* b = p[1];
    switch (InterlockedExchangeAdd((volatile LONG*)b + 2, -1)) case 1:
        GMemory::Free(b);
}

