#pragma once
#include <stddef.h>
#include "Math/Vector4f.h"

// DeathblowParams: the parameters of a deathblow. No vftable (no RTTI), no
// base. sizeof 0x40: the creator at 0x00746325 pushes 0x40 for the allocator
// 0x00413660 and calls the constructor 0x00742D60 on the result (0x00746335);
// the other caller 0x007A71BF constructs one in a 16-aligned stack slot. Members
// are those the constructor stores (0x00742D66..0x00742D90); the float/int split
// follows its fldz/fst and zeroing stores. +0x20 is a Math::Vector4f: its x, y, z
// stores form their own group between the scalar ones (an inline constructor in
// the member-initializer list), and it makes the class 16-aligned. Gaps stay pad.
class DeathblowParams
{
  public:
    __declspec(nothrow) DeathblowParams(); // 0x00742D60

    // The inline clip setup in PlayClipOnce and SyncEffectPlacement.
    __forceinline DeathblowParams(int partner, unsigned char initiator)
        : tableId(0), rowId(0), reserved10(0), distanceOffset(0.0f), reserved18(0.0f), reserved20(0.0f, 0.0f, 0.0f),
          reserved30(0), reserved31(0), reserved34(0), blendTime(0.0f)
    {
        isInitiator = initiator;
        partnerId = partner;
    }

    int partnerId;                     // +0x00: -1 (0x00742D6C)
    unsigned char isInitiator;         // +0x04: cleared
    unsigned char pad5, pad6, pad7;    // +0x05
    int tableId;                       // +0x08: zeroed
    int rowId;                         // +0x0C: zeroed
    unsigned char reserved10;          // +0x10: snap to ground
    unsigned char pad11, pad12, pad13; // +0x11
    float distanceOffset;              // +0x14: 0.0 (fst, 0x00742D66)
    float reserved18;                  // +0x18: target yaw
    int pad1C;                         // +0x1C
    Math::Vector4f reserved20;         // +0x20: target point
    unsigned char reserved30;          // +0x30: use target yaw
    unsigned char reserved31;          // +0x31: use target point
    unsigned short pad32;              // +0x32
    int reserved34;                    // +0x34: zeroed
    float blendTime;                   // +0x38: 0.0 (fstp, 0x00742D8A)
    int pad3C;                         // +0x3C
};
