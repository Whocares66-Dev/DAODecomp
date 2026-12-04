// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "DirtySDK/TagField.h"
#include "Fesl/AchievementRecord.h"
#include "Fesl/AchievementRecordReader.h"
#include "Fesl/TxnPacket.h"
#include <stdio.h>

// From src/ThirdParty_Fesl/0x004263A0_FUN_004263A0.cpp
// Reads the next achievement's owner, count, name and date.
// FUNCTION: 0x004263A0
bool Fesl::AchievementRecordReader::ReadNextAchievement(AchievementRecord *out)
{
    struct Buffer64
    {
        int data[16];
    };
    struct Buffer32
    {
        int data[8];
    };
    Buffer64 keybuf, valuebuf;
    Buffer32 datebuf;
    char *key = reinterpret_cast<char *>(&keybuf);
    char *value = reinterpret_cast<char *>(&valuebuf);
    char *date = reinterpret_cast<char *>(&datebuf);
    sprintf(key, "achievements.%d.ownerId", index);
    unsigned __int64 id = -1;
    const char *field = owner->Find(key);
    if (field)
    {
        DirtySDK::TagFieldGetString(field, value, 64, "");
        sscanf(value, "%I64d", &id);
    }
    if (id == static_cast<unsigned __int64>(-1))
        return false;
    reinterpret_cast<unsigned *>(&out->owner.id)[1] = static_cast<unsigned>(id >> 32);
    reinterpret_cast<unsigned *>(&out->owner.id)[0] = static_cast<unsigned>(id);
    out->owner.type = 1;
    sprintf(key, "achievements.%d.count", index);
    field = owner->Find(key);
    out->count = field ? DirtySDK::TagFieldGetNumber(field, 0) : 0;
    sprintf(key, "achievements.%d.name", index);
    field = owner->Find(key);
    if (field)
        DirtySDK::TagFieldGetString(field, out->name, 32, "");
    else
        out->name[0] = 0;
    date[0] = 0;
    sprintf(key, "achievements.%d.date", index);
    field = owner->Find(key);
    if (field)
        DirtySDK::TagFieldGetString(field, date, 32, "");
    else
        date[0] = 0;
    out->date.Parse(date);
    ++index;
    return true;
}
