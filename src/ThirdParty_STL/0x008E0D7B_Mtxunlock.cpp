#include <windows.h>

// FUNCTION: 0x008E0D7B
#pragma optimize("s", on)
void __cdecl _Mtxunlock(LPCRITICAL_SECTION cs)
{
    LeaveCriticalSection(cs);
}
