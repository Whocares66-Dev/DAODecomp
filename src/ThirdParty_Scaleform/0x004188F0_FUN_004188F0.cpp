#include <windows.h>

// Atomically applies a bit mask and returns the resulting value.
// FUNCTION: 0x004188F0
unsigned int __fastcall FUN_004188F0(volatile long* value, void*, unsigned int mask)
{
    long oldValue;
    long newValue;
    do {
        oldValue = *value;
        newValue = oldValue & mask;
    } while (InterlockedCompareExchange(value, newValue, oldValue) != oldValue);
    return newValue;
}
