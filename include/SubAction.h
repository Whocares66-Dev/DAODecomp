#pragma once

#include <string.h>

#include "Gff4/BlockRef.h"
#include "CDataArrays.h"
namespace Gff4 { class RootedFile; }

class SubAction
{
  public:
    SubAction();
    ~SubAction();
    float GetProgress();
    int Read(Gff4::BlockRef *gffStruct); // 0x00744FC0
    void Write(Gff4::BlockRef *structRef);
    static int __cdecl BuildSaveTemplate(Gff4::RootedFile *builder);
    int RemainingMs(SubAction *self); // 0x007A1AE0
    void SetStartDelayMs(int value);  // folded setter of +0x18
    int type;                         // +0x0
    unsigned char uninterruptible;    // +0x4
    char pad_0005[0x3];               // +0x5 unproven
    int savedField415D;               // +0x8
    int elapsedMs;                    // +0xC
    int savedField415F;               // +0x10
    int durationMs;                   // +0x14
    int startDelayMs;                 // +0x18
    CDataArrays *data;                // +0x1C
};
