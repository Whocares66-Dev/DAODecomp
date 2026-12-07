#include "PCH/CorePCH.h"
#include "EC/ITimer.h"
#include "EngineServicesFunctions.h"

namespace Clock
{
}

// From src/Core/0x004CB130_EC_ITimer_ITimer.cpp
// FUNCTION: 0x004CB130
EC::ITimer::ITimer()
{
    deltaSeconds = 0.0f;
    totalSeconds = 0.0;
    microseconds = Clock::Microseconds();
}

// From src/Core/0x004CB160_EC_ITimer_Update.cpp
// FUNCTION: 0x004CB160
double EC::ITimer::Update(float param_1)
{
    unsigned __int64 now = Clock::Microseconds();
    if ((__int64)now >= (__int64)microseconds)
    {
        deltaSeconds = (float)((double)(__int64)(now - microseconds) / 1000000.0);
    }
    if (param_1 > 0.0f)
    {
        deltaSeconds = 1.0f / param_1;
    }
    microseconds = now;
    totalSeconds += deltaSeconds;
    return totalSeconds;
}

// From src/Core/0x004CB1D0_EC_ITimer_SinceUpdate.cpp
// FUNCTION: 0x004CB1D0
float EC::ITimer::SinceUpdate()
{
    unsigned __int64 diff = Clock::Microseconds() - microseconds;
    return (float)((double)diff / 1000000.0);
}

// From src/Core/0x004CB220_EC_ITimer_ITimer.cpp
// FUNCTION: 0x004CB220 EC::ITimer::~ITimer

// From src/Core/0x004CB230_EC_ITimer_GetDeltaSeconds.cpp
// FUNCTION: 0x004CB230
float EC::ITimer::GetDeltaSeconds()
{
    return deltaSeconds;
}

// From src/Core/0x004CB240_EC_ITimer_GetDeltaMilliseconds.cpp
// FUNCTION: 0x004CB240
int EC::ITimer::GetDeltaMilliseconds()
{
    return (int)(deltaSeconds * 1000.0);
}

// From src/Core/0x004CB250_EC_ITimer_GetTotalSeconds.cpp
// FUNCTION: 0x004CB250
double EC::ITimer::GetTotalSeconds()
{
    return totalSeconds;
}
