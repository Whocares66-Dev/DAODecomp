#pragma once
// Online achievement record used by the standalone container instantiations.
// The same executable layout is declared as OnlineFeatures::Achievement.
// sizeof 0x124: the vector's stride (std::vector<Achievement>::erase 0x00480D50
// `add esi, 0x124`). No virtual functions. Layout read from the constructor
// 0x00474290, the destructor 0x004743A0 (which resets the scalars before
// destroying the strings, so it is user-written) and operator= 0x00475410: nine
// ECStrings at +0, +0x1C, +0x48, +0x64, +0x80, +0x9C, +0xB8, +0xD4, +0xF0 and
// the scalar fields below. Their roles are visible in the online achievement
// loader, the GUI achievement bindings and the script progress command.
#include "ECBase/ECString.h"
#include <stddef.h>

class Achievement
{
  public:
    Achievement();                                    // 0x00474290, plain ret
    ~Achievement();                                   // 0x004743A0, plain ret
    Achievement(const Achievement &other);            // 0x00474A90, ret 4
    Achievement &operator=(const Achievement &other); // 0x00475410, ret 4

    ECBase::ECString str00;         // +0x00
    ECBase::ECString str1C;         // +0x1C
    unsigned char isInDefaultGroup; // +0x38: 0
    // +0x39..+0x3B: nothing proves a field
    int achievementId;               // +0x3C: -1 in the constructor, 0 in the destructor
    unsigned int definitionRowIndex; // +0x40: 0
    unsigned int points;             // +0x44: 0
    ECBase::ECString str48;          // +0x48
    ECBase::ECString str64;          // +0x64
    ECBase::ECString str80;          // +0x80
    ECBase::ECString str9C;          // +0x9C
    ECBase::ECString strB8;          // +0xB8
    ECBase::ECString strD4;          // +0xD4
    ECBase::ECString strF0;          // +0xF0
    unsigned char isUnlocked;        // +0x10C: 0
    unsigned char isSecret;          // +0x10D: 0
    unsigned char isUnlockedOnline;  // +0x10E: 0
    unsigned char isNew;             // +0x10F: 0
    int requiredCount;               // +0x110: 1
    unsigned int progressCount;      // +0x114: 0
    unsigned char unk118;            // +0x118: 0
    // +0x119..+0x11B: nothing proves a field
    unsigned int unk11C; // +0x11C: 0
    unsigned int unk120; // +0x120: 0
};
typedef char Achievement_off_str1C[offsetof(Achievement, str1C) == 0x1C ? 1 : -1];
typedef char Achievement_off_achievementId[offsetof(Achievement, achievementId) == 0x3C ? 1 : -1];
typedef char Achievement_off_str48[offsetof(Achievement, str48) == 0x48 ? 1 : -1];
typedef char Achievement_off_strF0[offsetof(Achievement, strF0) == 0xF0 ? 1 : -1];
typedef char Achievement_off_requiredCount[offsetof(Achievement, requiredCount) == 0x110 ? 1 : -1];
typedef char Achievement_off_unk120[offsetof(Achievement, unk120) == 0x120 ? 1 : -1];
typedef char Achievement_size[sizeof(Achievement) == 0x124 ? 1 : -1];
