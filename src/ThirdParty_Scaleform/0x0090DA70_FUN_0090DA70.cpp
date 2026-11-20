#include <windows.h>

// Copies a pointer and increments its reference count.
// FUNCTION: 0x0090DA70
LONG** __fastcall FUN_0090DA70(LONG** self, void*, LONG** other)
{
    *self = *other;
    InterlockedExchangeAdd(*self + 2, 1);
    return self;
}
