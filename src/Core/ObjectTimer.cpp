// The original translation unit of the object 0x006FA1D0..0x006FA480 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "ObjectTimer.h"
#include "EC/WorldTimer.h"
#include "CClientExoApp.h"

// From src/Core/0x006FA1D0_ObjectTimer_Update.cpp
// FUNCTION: 0x006FA1D0
void ObjectTimer::Update()
{
    int day = 0;
    int milliseconds = 0;
    int elapsedDays = 0;
    int elapsedMilliseconds = 0;
    EC::WorldTimer *timer = g_clientExoApp->worldTimer;
    timer->WorldTime(&day, &milliseconds);
    if (this->lastMilliseconds == 0 && this->lastDay == 0)
    {
        this->lastMilliseconds = milliseconds;
        this->lastDay = day;
        return;
    }
    timer->SubtractTimes(day, milliseconds, this->lastDay, this->lastMilliseconds, &elapsedDays, &elapsedMilliseconds);
    this->deltaMilliseconds = elapsedMilliseconds;
    this->lastDay = day;
    this->lastMilliseconds = milliseconds;
}

// folded in the exe with Stub::ZeroDwords_0_4_8 (0x0041CAF0)
ObjectTimer::ObjectTimer() : lastMilliseconds(0), lastDay(0), deltaMilliseconds(0)
{
}

// folded in the exe with Stub::NoOp (0x005BDCF0)
ObjectTimer::~ObjectTimer()
{
}
