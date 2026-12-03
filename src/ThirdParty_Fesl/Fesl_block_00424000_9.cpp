// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "DirtySDK/TagField.h"
#include "Fesl/FeslUnknown_004221B0.h"
#include "Fesl/NextChunkReader.h"
#include "Fesl/SystemService.h"
#include "Fesl/TxnPacket.h"
#include <stdio.h>

static __forceinline bool ReadString(Fesl::TxnPacket *owner, const char *key, char *dest)
{
    unsigned char *field = owner->Find(key);
    if (field)
    {
        DirtySDK::TagFieldGetString(field, reinterpret_cast<unsigned char *>(dest), 32,
                                    reinterpret_cast<unsigned char *>(const_cast<char *>("")));
        return true;
    }
    *dest = 0;
    return false;
}

// From src/ThirdParty_Fesl/0x00426520_FUN_00426520.cpp
// Reads the next history record from tag fields.
// FUNCTION: 0x00426520
bool Fesl::NextChunkReader::ReadNextHistory(AchievementHistoryPacket *h)
{
    struct Buffer
    {
        int data[8];
    } valueBuf;
    struct Key
    {
        int data[16];
    } keyBuf;
    char *value = reinterpret_cast<char *>(&valueBuf);
    char *key = reinterpret_cast<char *>(&keyBuf);
    unsigned char *field;
    sprintf(key, "histories.%d.name", index);
    if (!ReadString(owner, key, h->text10))
        return false;
    sprintf(key, "histories.%d.groupName", index);
    ReadString(owner, key, h->text30);
    value[0] = 0;
    sprintf(key, "histories.%d.date", index);
    field = owner->Find(key);
    if (field)
        DirtySDK::TagFieldGetString(field, reinterpret_cast<unsigned char *>(value), 32,
                                    reinterpret_cast<unsigned char *>(const_cast<char *>("")));
    else
        value[0] = 0;
    h->date50.Parse(value);
    sprintf(key, "histories.%d.expireDate", index);
    field = owner->Find(key);
    if (field)
        DirtySDK::TagFieldGetString(field, reinterpret_cast<unsigned char *>(value), 32,
                                    reinterpret_cast<unsigned char *>(const_cast<char *>("")));
    else
        value[0] = 0;
    h->date5C.Parse(value);
    sprintf(key, "histories.%d.sourceType", index);
    ReadString(owner, key, h->source.type);
    sprintf(key, "histories.%d.sourceId", index);
    h->source.id = owner->GetNumber64(key, -1);
    sprintf(key, "histories.%d.ownerType", index);
    field = owner->Find(key);
    h->ownerType = field ? DirtySDK::TagFieldGetNumber(reinterpret_cast<const char *>(field), 0) : 0;
    sprintf(key, "histories.%d.ownerId", index);
    *reinterpret_cast<__int64 *>(&h->ownerIdLow) = owner->GetNumber64(key, -1);
    sprintf(key, "histories.%d.typeId", index);
    field = owner->Find(key);
    h->count = field ? DirtySDK::TagFieldGetNumber(reinterpret_cast<const char *>(field), 0) : 0;
    ++index;
    return true;
}

// From src/ThirdParty_Fesl/0x00427490_FUN_00427490.cpp
// Forwards the first argument to FUN_00427130 on the second argument.
// FUNCTION: 0x00427490
void __cdecl FUN_00427490(void *value, Fesl::SystemService *object)
{
    object->HandleGoodbye(value);
}
