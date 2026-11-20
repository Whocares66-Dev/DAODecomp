#include <windows.h>

// Assigns a sequence number and appends an entry to the interlocked list.
// FUNCTION: 0x0091ECC0
void __fastcall FUN_0091ECC0(char* self, void*, char* entry)
{
    *(int*)(entry + 0x14) = *(int*)(self + 0x2bc);
    ++*(int*)(self + 0x2bc);
    if (!*(char**)(self + 0x2d0))
        *(char**)(self + 0x2d0) = entry;
    char* list = *(char**)(self + 0x28) + 0xa0;
    if (!*(char**)(list + 8)) InterlockedExchange((LONG*)(list + 8), (LONG)entry);
    else InterlockedExchange((LONG*)(*(char**)(list + 0xc) + 0x18), (LONG)entry);
    *(char**)(list + 0xc) = entry;
    ++*(int*)(self + 0x2c0);
}


