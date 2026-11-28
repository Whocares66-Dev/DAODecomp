#pragma once
#include <string>

class SoundDuck
{
  public:
    void OnStop();
    void OnStart();
    bool Update(float dt);
    std::wstring category; // +0x0 structs.csv, 1 files [thin]
    float gain;            // +0x1C own, 2 files
    float pitch;           // +0x20 own, 2 files
    float attack;          // +0x24 own, 2 files
    float hold;            // +0x28 own, 2 files
    float release;         // +0x2C own, 2 files
    int unk30;             // +0x30 own, 2 files
    float time;            // +0x34 own, 3 files
    float gainNow;         // +0x38 own, 2 files
    float pitchNow;        // +0x3C own, 2 files
    int state;             // +0x40 own, 3 files
    union {
        unsigned char eventStopped;
        bool unk44;
    };
    char pad_0045[0x3]; // +0x45 to the end, unproven
};
