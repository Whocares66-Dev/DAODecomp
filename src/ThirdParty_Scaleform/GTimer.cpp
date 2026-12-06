// The Win32 timer: ticks are microseconds at the multimedia timer's resolution.
#include "gfx/GTimer.h"
#include <windows.h>
#include <mmsystem.h>

// FUNCTION: 0x0041A9D0
UInt64 GSTDCALL GTimer::GetTicks()
{
    UInt64 ticks = timeGetTime();
    return ticks * 1000;
}

Double GSTDCALL GTimer::TicksToSeconds(UInt64 ticks)
{
    return (Double)ticks * 1e-6f;
}
