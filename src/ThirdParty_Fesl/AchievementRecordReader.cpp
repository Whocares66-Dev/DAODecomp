// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR-
#include "Fesl/AchievementRecordReader.h"
#include "DirtySDK/TagField.h"
#include "Fesl/AchievementRecord.h"
#include "Fesl/ChangeRecord.h"
#include "Fesl/TxnPacket.h"
#include <stdio.h>

static __forceinline bool ReadTagString(Fesl::TxnPacket *owner, const char *key, char *out, int size)
{
    const char *f = owner->Find(key);
    if (f)
    {
        DirtySDK::TagFieldGetString(f, out, size, "");
        return true;
    }
    *out = 0;
    return false;
}

static __forceinline int ReadTagNumber(Fesl::TxnPacket *owner, const char *key)
{
    const char *f = owner->Find(key);
    if (f)
        return DirtySDK::TagFieldGetNumber(f, 0);
    return 0;
}

namespace Fesl
{
// FUNCTION: 0x0041CCF0
AchievementRecordReader::AchievementRecordReader(TxnPacket *owner) : owner(owner), index(0)
{
}

// Reads the next change's name, type and date from tag fields.
// FUNCTION: 0x004222B0
bool AchievementRecordReader::ReadNextChange(ChangeRecord *out)
{
    char date[32];
    char key[64];
    sprintf(key, "changes.%d.name", index);
    if (!ReadTagString(owner, key, out->name, 32))
        return false;
    sprintf(key, "changes.%d.typeId", index);
    out->type = ReadTagNumber(owner, key);
    date[0] = 0;
    sprintf(key, "changes.%d.date", index);
    ReadTagString(owner, key, date, 32);
    out->date.Parse(date);
    ++index;
    return true;
}

// Reads the next achievement's owner, count, name and date.
// FUNCTION: 0x004263A0
bool AchievementRecordReader::ReadNextAchievement(AchievementRecord *out)
{
    char key[64], value[64];
    char date[32];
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
} // namespace Fesl
