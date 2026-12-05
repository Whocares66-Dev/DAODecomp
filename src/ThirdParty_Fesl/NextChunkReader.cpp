// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR-
#include "Fesl/NextChunkReader.h"
#include "DirtySDK/TagField.h"
#include "Fesl/AchievementGroupDefinition.h"
#include "Fesl/FeslUnknown_00421FB0.h"
#include "Fesl/FeslUnknown_004221B0.h"
#include "Fesl/FeslUnknown_00426370.h"
#include "Fesl/TagFieldReader.h"
#include "Fesl/TxnPacket.h"
#include <stdio.h>
#include <string.h>

static __forceinline int FieldNumber(const char *field, int fallback)
{
    return DirtySDK::TagFieldGetNumber(field, fallback);
}

static __forceinline void FieldString(const char *field, char *out, int size)
{
    DirtySDK::TagFieldGetString(field, out, size, "");
}

static __forceinline bool ReadHistoryText(Fesl::TxnPacket *owner, const char *key, char *dest)
{
    const char *field = owner->Find(key);
    if (field)
    {
        DirtySDK::TagFieldGetString(field, dest, 32, "");
        return true;
    }
    dest[0] = 0;
    return false;
}

static __forceinline bool ReadDefinitionString(Fesl::TxnPacket *owner, const char *key, char *out)
{
    const char *field = owner->Find(key);
    if (field)
    {
        FieldString(field, out, 32);
        return true;
    }
    out[0] = 0;
    return false;
}

__forceinline Fesl::TagFieldReader::~TagFieldReader()
{
}

static __forceinline bool ReadGroupString(Fesl::TxnPacket *owner, const char *key, char *out)
{
    const char *field = owner->Find(key);
    if (field)
    {
        DirtySDK::TagFieldGetString(field, out, 32, "");
        return true;
    }
    out[0] = 0;
    return false;
}

// Reads the next achievement definition and advances the index.
// FUNCTION: 0x00421FF0
bool Fesl::NextChunkReader::ReadNextAchievementDef(AchievementDefPacket *out)
{
    int storage[16];
    char *key = (char *)storage;
    sprintf(key, "achiDefs.%d.name", index);
    if (!ReadDefinitionString(owner, key, out->key))
        return false;
    sprintf(key, "achiDefs.%d.groupName", index);
    ReadDefinitionString(owner, key, out->group);
    const char *value;
    sprintf(key, "achiDefs.%d.pos", index);
    value = owner->Find(key);
    out->id = value ? FieldNumber(value, -1) : -1;
    sprintf(key, "achiDefs.%d.attribs.{", index);
    out->fields.Init(owner, key, "}");
    ++index;
    return true;
}

// Reads the next achievement group name and attributes.
// FUNCTION: 0x00422120
bool Fesl::NextChunkReader::ReadNextGroupDef(AchievementGroupDefinition *out)
{
    int storage[16];
    char *key = (char *)storage;
    sprintf(key, "achiGrpDefs.%d.name", index);
    if (!ReadGroupString(owner, key, out->name))
        return false;
    sprintf(key, "achiGrpDefs.%d.attribs.{", index);
    out->fields.Init(owner, key, "}");
    ++index;
    return true;
}

// FUNCTION: 0x00422230
Fesl::NextChunkReader::NextChunkReader(TxnPacket *fields)
{
    owner = fields;
    index = 0;
    const char *tag = fields->Find("nextChunkFlag");
    int value = tag ? DirtySDK::TagFieldGetNumber(tag, 0) : 0;
    nextChunk = value != 0;
}

// Reads the next achievement record and advances the iterator.
// FUNCTION: 0x004261B0
bool Fesl::NextChunkReader::ReadNextDefinition(AchievementDefinitionRecord *out)
{
    char key[64], value[64];
    char date[32];
    sprintf(key, "achievements.%d.ownerId", index);
    union {
        __int64 id;
        struct
        {
            unsigned low, high;
        };
    } u;
    u.id = -1;
    const char *p = owner->Find(key);
    if (p)
    {
        DirtySDK::TagFieldGetString(p, value, 64, "");
        sscanf(value, "%I64d", &u.id);
    }
    if ((u.high & u.low) == 0xffffffff)
        return false;
    reinterpret_cast<unsigned *>(&out->owner.id)[1] = u.high;
    reinterpret_cast<unsigned *>(&out->owner.id)[0] = u.low;
    out->owner.type = 1;
    sprintf(key, "achievements.%d.count", index);
    p = owner->Find(key);
    out->count = p ? DirtySDK::TagFieldGetNumber(p, 0) : 0;
    sprintf(key, "achievements.%d.name", index);
    p = owner->Find(key);
    if (p)
        DirtySDK::TagFieldGetString(p, out->name, 32, "");
    else
        out->name[0] = 0;
    sprintf(key, "achievements.%d.groupName", index);
    char *group = out->group;
    p = owner->Find(key);
    if (p)
        DirtySDK::TagFieldGetString(p, group, 32, "");
    else
        group[0] = 0;
    date[0] = 0;
    sprintf(key, "achievements.%d.date", index);
    p = owner->Find(key);
    if (p)
        DirtySDK::TagFieldGetString(p, date, 32, "");
    else
        date[0] = 0;
    out->date.Parse(date);
    ++index;
    return true;
}

// FUNCTION: 0x00426370
Fesl::AchievementDefPacket::AchievementDefPacket()
{
    group[0] = 0;
    id = -1;
    key[0] = 0;
}

// Reads the next history record from tag fields.
// FUNCTION: 0x00426520
bool Fesl::NextChunkReader::ReadNextHistory(AchievementHistoryPacket *h)
{
    char value[32];
    char key[64];
    const char *field;
    sprintf(key, "histories.%d.name", index);
    if (!ReadHistoryText(owner, key, h->text10))
        return false;
    sprintf(key, "histories.%d.groupName", index);
    ReadHistoryText(owner, key, h->text30);
    value[0] = 0;
    sprintf(key, "histories.%d.date", index);
    field = owner->Find(key);
    if (field)
        DirtySDK::TagFieldGetString(field, value, 32, "");
    else
        value[0] = 0;
    h->date50.Parse(value);
    sprintf(key, "histories.%d.expireDate", index);
    field = owner->Find(key);
    if (field)
        DirtySDK::TagFieldGetString(field, value, 32, "");
    else
        value[0] = 0;
    h->date5C.Parse(value);
    sprintf(key, "histories.%d.sourceType", index);
    ReadHistoryText(owner, key, h->source.type);
    sprintf(key, "histories.%d.sourceId", index);
    h->source.id = owner->GetNumber64(key, -1);
    sprintf(key, "histories.%d.ownerType", index);
    field = owner->Find(key);
    h->ownerType = field ? DirtySDK::TagFieldGetNumber(field, 0) : 0;
    sprintf(key, "histories.%d.ownerId", index);
    *reinterpret_cast<__int64 *>(&h->ownerIdLow) = owner->GetNumber64(key, -1);
    sprintf(key, "histories.%d.typeId", index);
    field = owner->Find(key);
    h->count = field ? DirtySDK::TagFieldGetNumber(field, 0) : 0;
    ++index;
    return true;
}

// Reads the next history record from its tag fields.
// FUNCTION: 0x00426790
bool Fesl::NextChunkReader::ReadNextGroupHistory(AchievementHistoryPacket *out)
{
    struct Buffer64
    {
        int data[16];
    };
    struct Buffer32
    {
        int data[8];
    };
    Buffer64 keybuf;
    Buffer32 datebuf;
    char *key = (char *)&keybuf;
    char *date = (char *)&datebuf;
    sprintf(key, "histories.%d.name", index);
    if (!ReadHistoryText(owner, key, out->text10))
        return false;
    const char *field;
    sprintf(key, "histories.%d.groupName", index);
    ReadHistoryText(owner, key, out->text30);
    date[0] = 0;
    sprintf(key, "histories.%d.date", index);
    ReadHistoryText(owner, key, date);
    FeslDateTime &start = out->date50;
    start.Parse(date);
    sprintf(key, "histories.%d.expireDate", index);
    ReadHistoryText(owner, key, date);
    FeslDateTime &expiry = out->date5C;
    expiry.Parse(date);
    sprintf(key, "histories.%d.sourceType", index);
    ReadHistoryText(owner, key, out->source.type);
    sprintf(key, "histories.%d.sourceId", index);
    out->source.id = owner->GetNumber64(key, -1);
    sprintf(key, "histories.%d.ownerType", index);
    field = owner->Find(key);
    out->ownerType = field ? DirtySDK::TagFieldGetNumber(field, 0) : 0;
    sprintf(key, "histories.%d.ownerId", index);
    __int64 ownerId = owner->GetNumber64(key, -1);
    out->ownerIdLow = static_cast<int>(ownerId);
    out->ownerIdHigh = static_cast<int>(static_cast<unsigned __int64>(ownerId) >> 32);
    ++index;
    return true;
}
