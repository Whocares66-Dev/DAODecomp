#include "../../include/EC/ITimer.h"

class Clock {
public:
static unsigned __int64 Microseconds();
};

// From src/Core/0x004CB130_EC_ITimer_ITimer.cpp
// FUNCTION: 0x004CB130
EC::ITimer::ITimer()
{
    unk10 = 0.0f;
    unk18 = 0.0;
    microseconds = Clock::Microseconds();
}

// From src/Core/0x004CB160_EC_ITimer_Update.cpp
// FUNCTION: 0x004CB160
double EC::ITimer::Update(float param_1)
{
    unsigned __int64 now = Clock::Microseconds();
    if ((__int64)now >= (__int64)microseconds) {
        unk10 = (float)((double)(__int64)(now - microseconds) / 1000000.0);
    }
    if (param_1 > 0.0f) {
        unk10 = 1.0f / param_1;
    }
    microseconds = now;
    unk18 += unk10;
    return unk18;
}

// From src/Core/0x004CB1D0_EC_ITimer_SinceUpdate.cpp
// FUNCTION: 0x004CB1D0
float EC::ITimer::SinceUpdate()
{
    unsigned __int64 diff = Clock::Microseconds() - microseconds;
    return (float)((double)diff / 1000000.0);
}

// From src/Core/0x004CB220_EC_ITimer_ITimer.cpp
// FUNCTION: 0x004CB220
EC::ITimer::~ITimer() {}

// From src/Core/0x004CB230_EC_ITimer_GetDeltaSeconds.cpp
// FUNCTION: 0x004CB230
float EC::ITimer::GetDeltaSeconds()
{
    return unk10;
}

// From src/Core/0x004CB240_EC_ITimer_GetDeltaMilliseconds.cpp
// FUNCTION: 0x004CB240
int EC::ITimer::GetDeltaMilliseconds()
{
    return (int)(unk10 * 1000.0);
}

// From src/Core/0x004CB250_EC_ITimer_GetTotalSeconds.cpp
// FUNCTION: 0x004CB250
double EC::ITimer::GetTotalSeconds()
{
    return unk18;
}

