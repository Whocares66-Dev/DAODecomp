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

// From src/Audio/0x005B6270_SoundDuck_Update.cpp
// FUNCTION: 0x005B6270
bool SoundDuck::Update(float dt)
{
    switch (state)
    {
    case 3:
        time += dt;
        gainNow = gain + ((1.0f - gain) * time) / release;
        pitchNow = (1.0f - time / attack) * pitch;
        if (time > release)
        {
            state = 4;
            gainNow = 1.0f;
            pitchNow = 0.0f;
            return true;
        }
        break;
    case 2:
        if (eventStopped != 0)
        {
            time += dt;
            if (hold <= time)
            {
                state = 3;
                time = 0.0f;
                return false;
            }
        }
        break;
    case 1:
        time += dt;
        gainNow = 1.0f - ((1.0f - gain) * time) / attack;
        pitchNow = (time * pitch) / attack;
        if (time > attack)
        {
            state = 2;
            gainNow = gain;
            pitchNow = pitch;
            time = 0.0f;
        }
        break;
    }
    return false;
}
