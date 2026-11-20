#include <windows.h>
#include <mmsystem.h>

// Returns the multimedia timer value in microseconds.
// FUNCTION: 0x0041A9D0
unsigned __int64 FUN_0041A9D0()
{
    return (unsigned __int64)timeGetTime() * 1000;
}
