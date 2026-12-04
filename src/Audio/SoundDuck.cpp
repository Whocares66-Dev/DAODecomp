#include "SoundDuck.h"

// From src/Audio/0x005B6230_SoundDuck_OnStop.cpp
// FUNCTION: 0x005B6230
void SoundDuck::OnStop()
{
    unk44 = true;
}

// From src/Audio/0x005B6240_SoundDuck_OnStart.cpp
// FUNCTION: 0x005B6240
void SoundDuck::OnStart()
{
    int s = state;
    eventStopped = 0;
    if (s != 1)
    {
        time = 0.0f;
    }
    if (s == 3 || s == 0 || s == 4)
    {
        state = 1;
    }
}
