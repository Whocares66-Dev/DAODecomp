#include <stdio.h>
class TagFieldOwner
{
  public:
    const char *FUN_0041FC40(const char *);
    __int64 FUN_00424630(const char *, __int64);
};
namespace DirtySDK
{
int TagFieldGetNumber(const char *, int);
void TagFieldGetString(const char *, char *, int, const char *);
} // namespace DirtySDK
namespace Fesl
{
struct FeslDateTime
{
    virtual ~FeslDateTime();
    virtual void Set(const char *);
    int data[2];
};
} // namespace Fesl
struct FeslRecord
{
    __int64 ownerId;
    int ownerType;
    int unkC;
    char name[32];
    char groupName[32];
    Fesl::FeslDateTime date, expireDate;
    int unk68, unk6C;
    char sourceType[32];
    __int64 sourceId;
};
struct FeslChunkFlag
{
    TagFieldOwner *owner;
    int index;
    bool FUN_00426790(FeslRecord *);
};
__forceinline bool ReadField(TagFieldOwner *owner, const char *key, char *dest)
{
    const char *field = owner->FUN_0041FC40(key);
    if (field)
    {
        DirtySDK::TagFieldGetString(field, dest, 32, "");
        return true;
    }
    dest[0] = 0;
    return false;
}
// Reads the next history record from its tag fields.
// FUNCTION: 0x00426790
bool FeslChunkFlag::FUN_00426790(FeslRecord *out)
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
    if (!ReadField(owner, key, out->name))
        return false;
    const char *field;
    sprintf(key, "histories.%d.groupName", index);
    ReadField(owner, key, out->groupName);
    date[0] = 0;
    sprintf(key, "histories.%d.date", index);
    ReadField(owner, key, date);
    out->date.Set(date);
    sprintf(key, "histories.%d.expireDate", index);
    ReadField(owner, key, date);
    out->expireDate.Set(date);
    sprintf(key, "histories.%d.sourceType", index);
    ReadField(owner, key, out->sourceType);
    sprintf(key, "histories.%d.sourceId", index);
    out->sourceId = owner->FUN_00424630(key, -1);
    sprintf(key, "histories.%d.ownerType", index);
    field = owner->FUN_0041FC40(key);
    out->ownerType = field ? DirtySDK::TagFieldGetNumber(field, 0) : 0;
    sprintf(key, "histories.%d.ownerId", index);
    out->ownerId = owner->FUN_00424630(key, -1);
    ++index;
    return true;
}
