#include <windows.h>

#pragma optimize("s", on)
// FUNCTION: 0x008E0D70
void __cdecl _Mtxlock(LPCRITICAL_SECTION cs)
{
    EnterCriticalSection(cs);
}
