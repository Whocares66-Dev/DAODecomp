#pragma once
#include "ECBase/ECString.h"
#include <stddef.h>

namespace OnlineFeatures {
// Layout proven by subobject_witness (ctors 0x00474290, 0x00474A90, dtor 0x004743A0) and member_witness.
class Achievement {
public:
    Achievement();                                          // 0x00474290
    ~Achievement();                                         // 0x004743A0
    Achievement(const Achievement& src);                    // 0x00474A90
    Achievement& operator=(const Achievement& src);         // 0x00475410

    ECBase::ECString str00;                                 // +0x00
    ECBase::ECString str1C;                                 // +0x1C
    unsigned char unk38;                                    // +0x38
    unsigned char pad39[3];
    int unk3C;                                              // +0x3C
    int unk40;                                              // +0x40
    int unk44;                                              // +0x44
    ECBase::ECString str48;                                 // +0x48
    ECBase::ECString str64;                                 // +0x64
    ECBase::ECString str80;                                 // +0x80
    ECBase::ECString str9C;                                 // +0x9C
    ECBase::ECString strB8;                                 // +0xB8
    ECBase::ECString strD4;                                 // +0xD4
    ECBase::ECString strF0;                                 // +0xF0
    unsigned char unk10C;                                   // +0x10C
    unsigned char unk10D;                                   // +0x10D
    unsigned char pad10E[2];
};
}

typedef char OnlineFeatures_Achievement_off_str1C[offsetof(OnlineFeatures::Achievement, str1C) == 0x1C ? 1 : -1];
typedef char OnlineFeatures_Achievement_off_str48[offsetof(OnlineFeatures::Achievement, str48) == 0x48 ? 1 : -1];
typedef char OnlineFeatures_Achievement_off_strF0[offsetof(OnlineFeatures::Achievement, strF0) == 0xF0 ? 1 : -1];
typedef char OnlineFeatures_Achievement_size[sizeof(OnlineFeatures::Achievement) == 0x110 ? 1 : -1];
