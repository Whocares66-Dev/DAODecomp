// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <stdio.h>
#include <string.h>
#include "TransactorImpl.h"
#include "Fesl/DebugImpl.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/NextChunkReader.h"
#include "Fesl/MemCheckRequest.h"
#include "Fesl/GameRecord.h"
#include "Fesl/FeslUnknown_004235B0.h"
#include "Fesl/FeslUnknown_00426370.h"
#include "DirtySDK/TagField.h"

extern Fesl::Debug *DAT_00C1D9E8;

static __forceinline int FieldNumber(unsigned char *field, int fallback)
{
    return DirtySDK::TagFieldGetNumber(reinterpret_cast<const char *>(field), fallback);
}

static __forceinline void FieldString(unsigned char *field, char *out, int size)
{
    DirtySDK::TagFieldGetString(field, reinterpret_cast<unsigned char *>(out), size, (unsigned char *)"");
}

#include <EASTL/fixed_vector.h>
#include "Fesl/FeslUnknown_0041CE70.h"
#include "Fesl/TagFieldReader.h"
#include "Fesl/AchievementGroupDefinition.h"

typedef eastl::VectorBase<
    int, eastl::fixed_vector_allocator<sizeof(int), 32, sizeof(int), 0, true, Fesl::FeslUnknown_0041CE70> >
    FeslIntVectorBase;

#include "Fesl/FeslUnknown_004221B0.h"
#include "Fesl/FeslUnknown_004422B0.h"

static __forceinline bool ReadHistoryText(Fesl::TxnPacket *owner, const char *key, char *dest)
{
    unsigned char *field = owner->Find(key);
    if (field)
    {
        DirtySDK::TagFieldGetString(field, reinterpret_cast<unsigned char *>(dest), 32, (unsigned char *)"");
        return true;
    }
    dest[0] = 0;
    return false;
}

static __forceinline bool ReadDefinitionString(Fesl::TxnPacket *owner, const char *key, char *out)
{
    unsigned char *field = owner->Find(key);
    if (field)
    {
        FieldString(field, out, 32);
        return true;
    }
    out[0] = 0;
    return false;
}

// From src/ThirdParty_Fesl/0x00421FF0_FUN_00421FF0.cpp
// Reads the next achievement definition and advances the index.
// FUNCTION: 0x00421FF0
bool Fesl::NextChunkReader::FUN_00421FF0(FeslUnknown_00426370 *out)
{
    int storage[16];
    char *key = (char *)storage;
    sprintf(key, "achiDefs.%d.name", index);
    if (!ReadDefinitionString(owner, key, out->key))
        return false;
    sprintf(key, "achiDefs.%d.groupName", index);
    ReadDefinitionString(owner, key, out->group);
    unsigned char *value;
    sprintf(key, "achiDefs.%d.pos", index);
    value = owner->Find(key);
    out->id = value ? FieldNumber(value, -1) : -1;
    sprintf(key, "achiDefs.%d.attribs.{", index);
    out->fields.FUN_0041D200(owner, key, "}");
    ++index;
    return true;
}

struct MemcheckText32
{
    int v[8];
};

__forceinline bool ReadMemcheckString(unsigned char *p, MemcheckText32 &value)
{
    if (p)
    {
        FieldString(p, (char *)&value, 32);
        return true;
    }
    ((char *)&value)[0] = 0;
    return false;
}

__forceinline Fesl::FeslUnknown_0041D1B0::~FeslUnknown_0041D1B0()
{
}

__forceinline Fesl::TagFieldReader::~TagFieldReader()
{
}

static __forceinline bool ReadGroupString(Fesl::TxnPacket *owner, const char *key, char *out)
{
    unsigned char *field = owner->Find(key);
    if (field)
    {
        DirtySDK::TagFieldGetString(field, reinterpret_cast<unsigned char *>(out), 32, (unsigned char *)"");
        return true;
    }
    out[0] = 0;
    return false;
}

// From src/ThirdParty_Fesl/0x00422120_FUN_00422120.cpp
// Reads the next achievement group name and attributes.
// FUNCTION: 0x00422120
bool Fesl::NextChunkReader::FUN_00422120(AchievementGroupDefinition *out)
{
    int storage[16];
    char *key = (char *)storage;
    sprintf(key, "achiGrpDefs.%d.name", index);
    if (!ReadGroupString(owner, key, out->name))
        return false;
    sprintf(key, "achiGrpDefs.%d.attribs.{", index);
    out->fields.FUN_0041D200(owner, key, "}");
    ++index;
    return true;
}

// FUNCTION: 0x00422230
Fesl::NextChunkReader::NextChunkReader(TxnPacket *fields)
{
    owner = fields;
    index = 0;
    const char *tag = reinterpret_cast<const char *>(fields->Find("nextChunkFlag"));
    int value = tag ? DirtySDK::TagFieldGetNumber(tag, 0) : 0;
    nextChunk = value != 0;
}

// Reads the next history record from its tag fields.
// From src/ThirdParty_Fesl/0x00426790_FUN_00426790.cpp
// FUNCTION: 0x00426790
bool Fesl::NextChunkReader::FUN_00426790(FeslUnknown_004221B0 *out)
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
    unsigned char *field;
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
    out->unk08 = field ? DirtySDK::TagFieldGetNumber(reinterpret_cast<const char *>(field), 0) : 0;
    sprintf(key, "histories.%d.ownerId", index);
    __int64 ownerId = owner->GetNumber64(key, -1);
    out->unk00 = static_cast<int>(ownerId);
    out->unk04 = static_cast<int>(static_cast<unsigned __int64>(ownerId) >> 32);
    ++index;
    return true;
}
