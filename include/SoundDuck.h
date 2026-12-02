#pragma once
#include "ECBase/ECString.h"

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

    ECBase::ECString category; // +0x0 structs.csv, 1 files [thin]
    float gain;                // +0x1C own, 2 files
    float pitch;               // +0x20 own, 2 files
    float attack;              // +0x24 own, 2 files
    float hold;                // +0x28 own, 2 files
    float release;             // +0x2C own, 2 files
    unsigned char unk30;       // +0x30 (byte store in 0x005B9750)
    char pad31[3];
    float time;     // +0x34 own, 3 files
    float gainNow;  // +0x38 own, 2 files
    float pitchNow; // +0x3C own, 2 files
    int state;      // +0x40 own, 3 files
    union {
        unsigned char eventStopped;
        bool unk44;
    };
    char pad_0045[0x3]; // +0x45 to the end, unproven
};
