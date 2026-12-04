#pragma once

#include "ECBase/ECString.h"

class SoundPlayParams
{
  public:
    SoundPlayParams();
    int flags;                // +0x0 bitmask: 1=volume, 2=pitch, 4=cutscene, 8=occludable, 0x10=param
    float volume;             // +0x4
    float pitch;              // +0x8
    unsigned char cutscene;   // +0xC set with playback flag 4 in 0x006B6290
    unsigned char occludable; // +0xD
    char pad_000E[0x2];       // +0xE unproven
    float paramValue;         // +0x10
    ECBase::ECString text;    // +0x14
};
