#include <windows.h>
// Clears the pointer and decrements the adjacent count when positive.
// FUNCTION: 0x0041A900
void __fastcall FUN_0041A900(long* p)
{
    long* count = p + 1;
    *p = 0;
    if (*count > 0)
        InterlockedExchangeAdd(count, -1);
}
