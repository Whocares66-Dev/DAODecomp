#include <stdio.h>
class TagFieldOwner
{
  public:
    int FUN_0041FC40(const char *);
};
namespace DirtySDK
{
int TagFieldGetNumber(int, int);
int TagFieldGetString(int, char *, int, const char *);
} // namespace DirtySDK
class FeslDate
{
  public:
    virtual void f0();
    virtual void Set(const char *);
};
struct FeslAchievement
{
    char name[32];
    unsigned low, high;
    int valid;
    int unk2C;
    int count;
    FeslDate date;
    char pad38[8];
    char group[32];
};
class FeslIterator
{
  public:
    TagFieldOwner *owner;
    int index;
    bool FUN_004261B0(FeslAchievement *);
};

extern int DAT_00AE19D0;
struct FeslObject
{
    int *vtable;
    int unk04;
    short unk08;
    short pad0a;
    char *unk0c;
    int unk10, unk14, unk18, unk1c, unk20, unk24, unk2c;
    char unk30;
    int unk34, unk38, unk3c;
    char unk40;
    void FUN_0041F960();
};
struct FeslReceiver
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5(FeslObject *);
};
struct FeslOwner
{
    virtual FeslReceiver *f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8(FeslObject *);
    void FUN_00427090(int);
};

class FeslWrapper
{
  public:
    void FUN_00433E30(int, int, int, const char *);
};
extern FeslWrapper *DAT_00C1DA20;
namespace DirtySDK
{
int TagFieldGetNumber(int, int);
}

#include <stddef.h>
#include <stdlib.h>
#include <new>

extern struct
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void *allocate(size_t, int);
} *DAT_00C1D9E0;

struct FeslBaseA
{
    virtual void a0() = 0;
};
struct FeslBaseB
{
    int unk8;
    FeslBaseB(int p) : unk8(p)
    {
    }
    virtual void b0() = 0;
};
struct FeslObj : FeslBaseA, FeslBaseB
{
    FeslObj(int p) : FeslBaseB(p)
    {
        FUN_00422F20();
    }
    virtual void a0();
    virtual void b0();
    void FUN_00422F20() throw();
};

// From src/ThirdParty_Fesl/0x004261B0_FUN_004261B0.cpp
// Reads the next achievement record and advances the iterator.
// FUNCTION: 0x004261B0
bool FeslIterator::FUN_004261B0(FeslAchievement *out)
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
    union {
        __int64 id;
        struct
        {
            unsigned low, high;
        };
    } u;
    u.id = -1;
    int p = owner->FUN_0041FC40(key);
    if (p)
    {
        DirtySDK::TagFieldGetString(p, value, 64, "");
        sscanf(value, "%I64d", &u.id);
    }
    if ((u.high & u.low) == 0xffffffff)
        return false;
    out->high = u.high;
    out->low = u.low;
    out->valid = 1;
    sprintf(key, "achievements.%d.count", index);
    p = owner->FUN_0041FC40(key);
    out->count = p ? DirtySDK::TagFieldGetNumber(p, 0) : 0;
    sprintf(key, "achievements.%d.name", index);
    p = owner->FUN_0041FC40(key);
    if (p)
        DirtySDK::TagFieldGetString(p, out->name, 32, "");
    else
        out->name[0] = 0;
    sprintf(key, "achievements.%d.groupName", index);
    char *group = out->group;
    p = owner->FUN_0041FC40(key);
    if (p)
        DirtySDK::TagFieldGetString(p, group, 32, "");
    else
        group[0] = 0;
    date[0] = 0;
    sprintf(key, "achievements.%d.date", index);
    p = owner->FUN_0041FC40(key);
    if (p)
        DirtySDK::TagFieldGetString(p, date, 32, "");
    else
        date[0] = 0;
    out->date.Set(date);
    ++index;
    return true;
}

// From src/ThirdParty_Fesl/0x00427090_FUN_00427090.cpp
// Constructs and dispatches a temporary message.
// FUNCTION: 0x00427090
void FeslOwner::FUN_00427090(int)
{
    int buffer[8];
    FeslObject o;
    o.unk04 = 0;
    o.unk08 = 0;
    o.unk0c = (char *)buffer;
    o.vtable = &DAT_00AE19D0;
    o.unk10 = 32;
    o.unk14 = 0;
    o.unk24 = 0;
    o.unk20 = 0;
    o.unk1c = 0;
    o.unk18 = 0;
    *(char *)buffer = 0;
    o.unk30 = 0;
    o.unk38 = 0;
    o.unk34 = 0;
    o.unk40 = 0;
    o.unk2c = 4;
    o.unk3c = 1;
    f8(&o);
    f0()->f5(&o);
    o.FUN_0041F960();
}

// From src/ThirdParty_Fesl/0x00427130_FUN_00427130.cpp
// Maps the goodbye reason to an error and reports it.
// FUNCTION: 0x00427130
void __stdcall FUN_00427130(TagFieldOwner *owner)
{
    int buffer[64];
    int field = owner->FUN_0041FC40("reason");
    int reason = field ? DirtySDK::TagFieldGetNumber(field, 0) : 0;
    int error = 0;
    if (reason == 4)
        error = -207;
    else if (reason == 2)
        error = -204;
    sprintf((char *)buffer, "Goodbye received - code %i, err %i", reason, error);
    DAT_00C1DA20->FUN_00433E30(error, 4, 5, (char *)buffer);
}

// From src/ThirdParty_Fesl/0x00427DB0_FUN_00427DB0.cpp
// Creates a 12-byte object through the FESL allocator.
// FUNCTION: 0x00427DB0
FeslObj *FUN_00427DB0(int param)
{
    void *mem;
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    if (DAT_00C1D9E0)
        mem = DAT_00C1D9E0->allocate(12, 0);
    else
        mem = malloc(12);
    if (mem)
        return new (mem) FeslObj(param);
    return 0;
}
