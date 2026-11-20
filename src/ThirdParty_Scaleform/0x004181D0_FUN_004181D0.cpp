#include <windows.h>

// Waits indefinitely for the handle and increments its acquisition count on success.
// FUNCTION: 0x004181D0
void __fastcall FUN_004181D0(unsigned* object)
{
    if (WaitForSingleObject((HANDLE)object[0], INFINITE) == WAIT_OBJECT_0)
        ++object[2];
}
