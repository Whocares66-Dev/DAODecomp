#include "PCH/CorePCH.h"
#include "EC/ITimer.h"
#include "Clock.h"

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
double EC::ITimer::Update(float frameRate)
{
    const unsigned __int64 now = Clock::Microseconds();
    const __int64 current = now;
    const __int64 previous = microseconds;
    if (current >= previous)
    {
        const __int64 elapsed = now - microseconds;
        deltaSeconds = elapsed / 1000000.0;
    }
    if (frameRate > 0.0f)
    {
        deltaSeconds = 1.0f / frameRate;
    }
    microseconds = now;
    totalSeconds += deltaSeconds;
    return totalSeconds;
}

// From src/Core/0x004CB1D0_EC_ITimer_SinceUpdate.cpp
// FUNCTION: 0x004CB1D0
float EC::ITimer::SinceUpdate()
{
    const unsigned __int64 elapsed = Clock::Microseconds() - microseconds;
    return elapsed / 1000000.0;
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
    return static_cast<int>(deltaSeconds * 1000.0);
}

// From src/Core/0x004CB250_EC_ITimer_GetTotalSeconds.cpp
// FUNCTION: 0x004CB250
double EC::ITimer::GetTotalSeconds()
{
    return totalSeconds;
}
