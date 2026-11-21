// FLAGS: /O1 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR
#include <windows.h>

// Deletes a critical section through the Windows API.
// FUNCTION: 0x008E0D65
void FUN_008E0D65(LPCRITICAL_SECTION section)
{
    DeleteCriticalSection(section);
}
