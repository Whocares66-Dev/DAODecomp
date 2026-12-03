// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <stdio.h>
#include "DirtySDK/TagField.h"
class TagFieldOwner
{
  public:
    const char *Find(const char *);
};
typedef struct
{
    virtual void unused();
    virtual void Set(const char *);
} DateValue;
typedef struct
{
    char name[32];
    unsigned low, high;
    int valid;
    int unk2c;
    int count;
    DateValue date;
} Achievement;
typedef struct
{
    TagFieldOwner *owner;
    int index;
    bool ReadNextAchievement(Achievement *);
} FeslIterator;

#include <stdlib.h>
#include "Fesl/AllocatorImpl.h"

class ServiceHubImpl;

// From src/ThirdParty_Fesl/0x004263A0_FUN_004263A0.cpp
// Reads the next achievement's owner, count, name and date.
// FUNCTION: 0x004263A0
bool FeslIterator::ReadNextAchievement(Achievement *out)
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
    char *key = (char *)&keybuf;
    char *value = (char *)&valuebuf;
    char *date = (char *)&datebuf;
    sprintf(key, "achievements.%d.ownerId", index);
    unsigned __int64 id = -1;
    const char *field = owner->Find(key);
    if (field)
    {
        DirtySDK::TagFieldGetString((unsigned char *)field, (unsigned char *)value, 64, (unsigned char *)"");
        sscanf(value, "%I64d", &id);
    }
    if (id == (unsigned __int64)-1)
        return false;
    out->high = (unsigned)(id >> 32);
    out->low = (unsigned)id;
    out->valid = 1;
    sprintf(key, "achievements.%d.count", index);
    field = owner->Find(key);
    out->count = field ? DirtySDK::TagFieldGetNumber((const char *)field, 0) : 0;
    sprintf(key, "achievements.%d.name", index);
    field = owner->Find(key);
    if (field)
        DirtySDK::TagFieldGetString((unsigned char *)field, (unsigned char *)out->name, 32, (unsigned char *)"");
    else
        out->name[0] = 0;
    date[0] = 0;
    sprintf(key, "achievements.%d.date", index);
    field = owner->Find(key);
    if (field)
        DirtySDK::TagFieldGetString((unsigned char *)field, (unsigned char *)date, 32, (unsigned char *)"");
    else
        date[0] = 0;
    out->date.Set(date);
    ++index;
    return true;
}
