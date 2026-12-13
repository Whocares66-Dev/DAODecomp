#pragma once
#include "ECBase/ECString.h"

// sizeof 0x48 (SoundEventInstance::ParseEventParameters, 0x005B9750)
class SoundDuck
{
  public:
    SoundDuck()
    {
        gain = 0.0f;
        unk30 = false;
        attack = 0.0f;
        state = 0;
        hold = 0.0f;
        eventStopped = 0;
        release = 0.0f;
        time = 0.0f;
        gainNow = 0.0f;
        pitch = 0.0f;
        pitchNow = 0.0f;
    }
    void OnStop();         // 0x005B6230
    void OnStart();        // 0x005B6240
    bool Update(float dt); // 0x005B6270

    ECBase::ECString category;  // +0x0
    float gain;                 // +0x1C
    float pitch;                // +0x20
    float attack;               // +0x24
    float hold;                 // +0x28
    float release;              // +0x2C
    unsigned char unk30;        // +0x30 (byte store in 0x005B9750)
    float time;                 // +0x34
    float gainNow;              // +0x38
    float pitchNow;             // +0x3C
    int state;                  // +0x40
    unsigned char eventStopped; // +0x44
};
