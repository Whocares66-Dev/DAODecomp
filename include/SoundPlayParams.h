#pragma once

#include "ECBase/ECString.h"

class SoundPlayParams
{
  public:
    SoundPlayParams();
    int unk0;                 // +0x0 own, 1 files; also: int flags (used, 1 files)
    float volume;             // +0x4 used, 1 files [thin]
    float pitch;              // +0x8 used, 1 files [thin]
    char pad_000C[0x1];       // +0xC unproven
    unsigned char occludable; // +0xD used, 1 files [thin]
    char pad_000E[0x2];       // +0xE unproven
    float paramValue;         // +0x10 used, 1 files [thin]
    ECBase::ECString text;    // +0x14 own, 1 files; also: int name (used, 1 files)
};
