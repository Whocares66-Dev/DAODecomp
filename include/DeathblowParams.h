#pragma once
#include <stddef.h>

// DeathblowParams: the parameters of a deathblow. No vftable (no RTTI), no
// base. sizeof 0x40: the creator at 0x00746325 pushes 0x40 for the allocator
// 0x00413660 and calls the constructor 0x00742D60 on the result (0x00746335);
// the other caller 0x007A71BF constructs one in a stack frame. Members are
// those the constructor stores (0x00742D66..0x00742D90); the float/int split
// follows its fldz/fst and zeroing stores. Gaps stay pad.
class DeathblowParams
{
  public:
    __declspec(nothrow) DeathblowParams(); // 0x00742D60

    int partnerId;                     // +0x00: -1 (0x00742D6C)
    unsigned char isInitiator;         // +0x04: cleared
    unsigned char pad5, pad6, pad7;    // +0x05
    int tableId;                       // +0x08: zeroed
    int rowId;                         // +0x0C: zeroed
    unsigned char reserved10;          // +0x10: cleared
    unsigned char pad11, pad12, pad13; // +0x11
    float distanceOffset;              // +0x14: 0.0 (fst, 0x00742D66)
    float reserved18;                  // +0x18: 0.0
    int pad1C;                         // +0x1C
    float reserved20;                  // +0x20: 0.0
    float reserved24;                  // +0x24: 0.0
    float reserved28;                  // +0x28: 0.0
    int pad2C;                         // +0x2C
    unsigned char reserved30;          // +0x30: cleared
    unsigned char reserved31;          // +0x31: cleared
    unsigned short pad32;              // +0x32
    int reserved34;                    // +0x34: zeroed
    float blendTime;                   // +0x38: 0.0 (fstp, 0x00742D8A)
    int pad3C;                         // +0x3C
};
typedef char DeathblowParams_size[sizeof(DeathblowParams) == 0x40 ? 1 : -1];
typedef char DeathblowParams_off[offsetof(DeathblowParams, blendTime) == 0x38 ? 1 : -1];
