#include <windows.h>

// Atomically sets the requested bits and returns the resulting value.
// FUNCTION: 0x00418920
long __fastcall FUN_00418920(volatile long* value, void*, long bits)
{
    long oldValue, newValue;
    do {
        oldValue = *value;
        newValue = oldValue | bits;
    } while (InterlockedCompareExchange(value, newValue, oldValue) != oldValue);
    return newValue;
}
