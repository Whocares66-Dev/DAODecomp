#include <windows.h>

// Increments a nonzero reference count atomically.
// FUNCTION: 0x0090B7F0
bool __fastcall FUN_0090B7F0(long* p)
{
    long* count = p + 1;
    long value = *count;
    while (value != 0) {
        if (InterlockedCompareExchange(count, value + 1, value) == value)
            return true;
        value = *count;
    }
    return false;
}
