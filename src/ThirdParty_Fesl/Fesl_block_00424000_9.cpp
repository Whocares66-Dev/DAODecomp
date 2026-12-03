// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <stdio.h>
#include "DirtySDK/TagField.h"
class TagFieldOwner
{
  public:
    int Find(const char *);
    __int64 GetNumber64(const char *, __int64);
};
struct Date
{
    virtual void unk();
    virtual void Set(const char *);
    char pad[8];
};
struct History
{
    __int64 ownerId;
    int ownerType;
    char pad0[4];
    char name[32];
    char groupName[32];
    Date date;
    Date expireDate;
    int typeId;
    char pad1[4];
    char sourceType[32];
    __int64 sourceId;
};
__forceinline bool ReadString(TagFieldOwner *owner, const char *key, char *dest)
{
    int field = owner->Find(key);
    if (field)
    {
        DirtySDK::TagFieldGetString((unsigned char *)field, (unsigned char *)dest, 32, (unsigned char *)"");
        return true;
    }
    *dest = 0;
    return false;
}
class FeslHistoryReader
{
  public:
    TagFieldOwner *owner;
    int index;
    bool ReadNextHistory(History *);
};

// FUN_00427130 is called with the second argument as this and the first on the
// stack.
struct FeslObject
{
    void HandleGoodbye(void *value);
};

// From src/ThirdParty_Fesl/0x00426520_FUN_00426520.cpp
// Reads the next history record from tag fields.
// FUNCTION: 0x00426520
bool FeslHistoryReader::ReadNextHistory(History *h)
{
    struct Buffer
    {
        int data[8];
    } valueBuf;
    struct Key
    {
        int data[16];
    } keyBuf;
    char *value = (char *)&valueBuf;
    char *key = (char *)&keyBuf;
    int field;
    char *dest;
    sprintf(key, "histories.%d.name", index);
    if (!ReadString(owner, key, h->name))
        return false;
    sprintf(key, "histories.%d.groupName", index);
    ReadString(owner, key, h->groupName);
    value[0] = 0;
    sprintf(key, "histories.%d.date", index);
    field = owner->Find(key);
    if (field)
        DirtySDK::TagFieldGetString((unsigned char *)field, (unsigned char *)value, 32, (unsigned char *)"");
    else
        value[0] = 0;
    h->date.Set(value);
    sprintf(key, "histories.%d.expireDate", index);
    field = owner->Find(key);
    if (field)
        DirtySDK::TagFieldGetString((unsigned char *)field, (unsigned char *)value, 32, (unsigned char *)"");
    else
        value[0] = 0;
    h->expireDate.Set(value);
    sprintf(key, "histories.%d.sourceType", index);
    ReadString(owner, key, h->sourceType);
    sprintf(key, "histories.%d.sourceId", index);
    h->sourceId = owner->GetNumber64(key, -1);
    sprintf(key, "histories.%d.ownerType", index);
    field = owner->Find(key);
    h->ownerType = field ? DirtySDK::TagFieldGetNumber((const char *)field, 0) : 0;
    sprintf(key, "histories.%d.ownerId", index);
    h->ownerId = owner->GetNumber64(key, -1);
    sprintf(key, "histories.%d.typeId", index);
    field = owner->Find(key);
    h->typeId = field ? DirtySDK::TagFieldGetNumber((const char *)field, 0) : 0;
    ++index;
    return true;
}

// From src/ThirdParty_Fesl/0x00427490_FUN_00427490.cpp
// Forwards the first argument to FUN_00427130 on the second argument.
// FUNCTION: 0x00427490
void __cdecl FUN_00427490(void *value, FeslObject *object)
{
    object->HandleGoodbye(value);
}
