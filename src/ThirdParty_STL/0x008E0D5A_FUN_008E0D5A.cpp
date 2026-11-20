#include <windows.h>

#pragma optimize("s", on)
// Initializes the supplied critical section.
// FUNCTION: 0x008E0D5A
void FUN_008E0D5A(LPCRITICAL_SECTION section)
{
    InitializeCriticalSection(section);
}

