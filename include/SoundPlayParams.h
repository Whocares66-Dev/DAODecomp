#pragma once

#include "ECBase/ECString.h"

class SoundPlayParams
{
  public:
    SoundPlayParams();
    int flags;                // +0x0 bitmask: 1=volume, 2=pitch, 4=cutscene, 8=occludable, 0x10=param
    float volume;             // +0x4 used, 1 files [thin]
    float pitch;              // +0x8 used, 1 files [thin]
    unsigned char cutscene;   // +0xC set with playback flag 4 in 0x006B6290
    unsigned char occludable; // +0xD used, 1 files [thin]
    char pad_000E[0x2];       // +0xE unproven
    float paramValue;         // +0x10 used, 1 files [thin]
    ECBase::ECString text;    // +0x14 own, 1 files; also: int name (used, 1 files)
};
