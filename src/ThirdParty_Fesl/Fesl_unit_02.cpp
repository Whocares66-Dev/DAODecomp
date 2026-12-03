// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <stdio.h>
#include "Fesl/TxnPacket.h"
#include "Fesl/FeslUnknown_004221B0.h"
#include "Fesl/NextChunkReader.h"
#include "Fesl/FeslUnknown_004422B0.h"
#include "DirtySDK/TagField.h"

static __forceinline bool ReadHistoryText(Fesl::TxnPacket *owner, const char *key, char *dest)
{
    unsigned char *field = owner->FUN_0041FC40(key);
    if (field)
    {
        DirtySDK::TagFieldGetString(field, reinterpret_cast<unsigned char *>(dest), 32, (unsigned char *)"");
        return true;
    }
    dest[0] = 0;
    return false;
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
    out->source.id = owner->FUN_00424630(key, -1);
    sprintf(key, "histories.%d.ownerType", index);
    field = owner->FUN_0041FC40(key);
    out->unk08 = field ? DirtySDK::TagFieldGetNumber(reinterpret_cast<const char *>(field), 0) : 0;
    sprintf(key, "histories.%d.ownerId", index);
    __int64 ownerId = owner->FUN_00424630(key, -1);
    out->unk00 = static_cast<int>(ownerId);
    out->unk04 = static_cast<int>(static_cast<unsigned __int64>(ownerId) >> 32);
    ++index;
    return true;
}

// Initializes the empty tree: zeroed anchor pointing at itself, no nodes.
// From src/ThirdParty_Fesl/0x004422F0_FUN_004422F0.cpp
// FUNCTION: 0x004422F0
Fesl::FeslUnknown_004422B0::FeslUnknown_004422B0(const FeslUnknown_0041CE70 &allocator)
    : sentinel(), count(0), allocator(allocator)
{
    sentinel.mpNodeRight = &sentinel;
    sentinel.mpNodeLeft = &sentinel;
    sentinel.mpNodeParent = 0;
    sentinel.mColor = 0;
    count = 0;
}
