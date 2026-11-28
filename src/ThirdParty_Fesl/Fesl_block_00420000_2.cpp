#include <intrin.h>
#include <stdio.h>
#include <string.h>
#include "Fesl/Allocator.h"

typedef void(__thiscall *LogMethod)(void *, const char *);
typedef void(__thiscall *NotifyMethod)(void *, int, int);
extern void *DAT_00C1D9E8;
__int64 __cdecl _time64(__int64 *timer);

struct Log
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void log(int, const char *, ...);
};
extern Log *DAT_00c1d9e8;
struct Callback
{
    virtual void f0();
    virtual void f1();
    virtual void call(int, int *);
};
struct FeslContext
{
    char pad[0x33bc];
    Callback *callback;
};
// Logs a connection error and forwards its value to the callback.

#pragma intrinsic(_ReadWriteBarrier)
struct UnnamedRecord
{
    const char *unk0, *unk4;
    int unk8;
    bool FUN_00420780(const UnnamedRecord &other);
};
struct FUN_00424FC0_Type
{
    int unk00, unk04, unk08, unk0C, unk10, unk14, unk18, unk1C, unk20, unk24, unk28;
};
class FUN_00424FC0_Class
{
  public:
    int unk00, unk04, unk08, unk0C, unk10;
    int count;
    int pad18[(0x2e40 - 0x18) / 4];
    FUN_00424FC0_Type *FUN_004209A0(UnnamedRecord *value);
};
// Searches active records for a matching value.

struct FeslObject
{
    int pad[36];
    int unk90;
    int unk94;
    void FUN_00420B10(int first, int second);
};

struct FeslNode
{
    FeslNode *next;
};
struct FeslAllocator
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void Free(void *, int);
};
extern FeslAllocator *DAT_00c1d9e0;
struct FeslList
{
    int unk0;
    FeslNode *unk4;
    int unk8;
};
// Frees each node and clears the three list fields.

extern Fesl::Allocator *DAT_00C1D9E0;
// Allocates and appends a node, returning its payload.

struct Six
{
    int a, b, c, d, e, f;
};
struct Record
{
    int unk0, unk4;
    int unk8[4];
    Six unk18;
    Six unk30;
    unsigned unk48;
};
struct State
{
    int count;
    Record records[10];
};
// Pops a record and copies its data to the output.

struct FixedPool
{
    void *unk0;
    void FUN_00421070(char *base, unsigned size, unsigned stride, unsigned align, int unused);
};
// Builds a free list in an aligned buffer.

struct TreeNode
{
    TreeNode *left;
    TreeNode *parent;
    TreeNode *right;
};

// Returns the previous node in an ordered tree traversal.

class TagFieldOwner
{
  public:
    int FUN_0041FC40(const char *);
};
class FeslEnum
{
  public:
    void Init(int, const char *, const char *);
};
namespace DirtySDK
{
int TagFieldGetString(int, char *, int, const char *);
int TagFieldGetNumber(int, int);
} // namespace DirtySDK
struct Result
{
    char group[32];
    int pos;
    char name[32];
    FeslEnum attribs;
};
class FeslIterator
{
  public:
    TagFieldOwner *owner;
    int index;
    bool FUN_00421FF0(Result *);
};
__forceinline bool readString(TagFieldOwner *owner, const char *key, char *out)
{
    int v = owner->FUN_0041FC40(key);
    if (v)
    {
        DirtySDK::TagFieldGetString(v, out, 32, "");
        return true;
    }
    out[0] = 0;
    return false;
}

namespace DirtySDK
{
int TagFieldGetNumber(int, int);
int TagFieldGetString(int, char *, int, const char *);
} // namespace DirtySDK
struct Data
{
    TagFieldOwner *owner;
    char text[512];
    int salt;
    Data(TagFieldOwner *);
};
struct Buffer16
{
    int v[4];
};
struct Buffer32
{
    int v[8];
};
struct Pair
{
    unsigned addr;
    int len;
};
__forceinline bool ReadString(int p, Buffer32 &value)
{
    if (p)
    {
        DirtySDK::TagFieldGetString(p, (char *)&value, 32, "");
        return true;
    }
    ((char *)&value)[0] = 0;
    return false;
}

namespace DirtySDK
{
int TagFieldGetString(int, char *, int, const char *);
int TagFieldGetNumber(int, int);
} // namespace DirtySDK
class FeslGameInfo
{
  public:
    TagFieldOwner *volatile owner;
    char gameId[64];
    char sessionId[64];
    int state;
    FeslGameInfo *FUN_004230A0(TagFieldOwner *);
};

// From src/ThirdParty_Fesl/0x00420850_FUN_00420850.cpp
// FUNCTION: 0x00420850
void __fastcall FUN_00420850(void *self)
{
    void *logger = DAT_00C1D9E8;
    (*(LogMethod **)logger)[4](logger, "conn broken\n");
    void *target = *(void **)((char *)self + 0x33bc);
    (*(NotifyMethod **)target)[2](target, 0, 0);
}

// From src/ThirdParty_Fesl/0x00420880_FUN_00420880.cpp
// FUNCTION: 0x00420880
void __fastcall FUN_00420880(FeslContext *self, void *, int value)
{
    Log *logger = DAT_00c1d9e8;
    int local = value;
    logger->log(0, "conn err %d\n", value);
    self->callback->call(0, &local);
}

// From src/ThirdParty_Fesl/0x00421FF0_FUN_00421FF0.cpp
// Reads the next achievement definition and advances the index.
// FUNCTION: 0x00421FF0
bool FeslIterator::FUN_00421FF0(Result *out)
{
    int storage[16];
    char *key = (char *)storage;
    sprintf(key, "achiDefs.%d.name", index);
    if (!readString(owner, key, out->name))
        return false;
    sprintf(key, "achiDefs.%d.groupName", index);
    readString(owner, key, out->group);
    int value;
    sprintf(key, "achiDefs.%d.pos", index);
    value = owner->FUN_0041FC40(key);
    out->pos = value ? DirtySDK::TagFieldGetNumber(value, -1) : -1;
    sprintf(key, "achiDefs.%d.attribs.{", index);
    out->attribs.Init((int)owner, key, "}");
    ++index;
    return true;
}

// From src/ThirdParty_Fesl/0x004229A0_FUN_004229A0.cpp
// Reads memcheck entries and combines the stored text with the salt.
// FUNCTION: 0x004229A0
Data::Data(TagFieldOwner *owner)
{
    this->owner = owner;
    this->text[0] = 0;
    int p = owner->FUN_0041FC40("salt");

    this->salt = p ? DirtySDK::TagFieldGetNumber(p, 0) : 0;
    p = this->owner->FUN_0041FC40("type");
    int type = p ? DirtySDK::TagFieldGetNumber(p, 0) : 0;
    int i = 0;
    p = this->owner->FUN_0041FC40("memcheck.[]");
    if (!p)
        return;
    {
        int count = DirtySDK::TagFieldGetNumber(p, 0);
        if (count > 0)
        {
            Pair entries[32];
            Buffer32 addrkey, lenkey, value;
            for (; i < count; ++i)
            {
                sprintf((char *)&addrkey, "memcheck.%d.addr", i);
                sprintf((char *)&lenkey, "memcheck.%d.len", i);
                p = this->owner->FUN_0041FC40((char *)&addrkey);
                if (ReadString(p, value))
                    sscanf((char *)&value, "0x%x", &entries[i].addr);
                else
                    entries[i].addr = 0;
                p = this->owner->FUN_0041FC40((char *)&lenkey);
                entries[i].len = p ? DirtySDK::TagFieldGetNumber(p, 0) : 0;
            }
            if (!type)
                this->text[0] = 0;
            unsigned n = 0;
            Buffer16 buf = {{0}};
            strncpy((char *)&buf, this->text, 8);
            sscanf((char *)&buf, "%x", &n);
            n ^= this->salt;
            sprintf((char *)&buf, "%08x", n);
            strncpy(this->text, (char *)&buf, 8);
        }
    }
}

// From src/ThirdParty_Fesl/0x004230A0_FUN_004230A0.cpp
// Initializes game and session identifiers and state from tag fields.
// FUNCTION: 0x004230A0
FeslGameInfo *FeslGameInfo::FUN_004230A0(TagFieldOwner *p)
{
    int storage[16];
    char *buf = (char *)storage;
    owner = p;
    *(volatile char *)gameId = 0;
    *(volatile char *)sessionId = 0;
    int v = owner->FUN_0041FC40("gameId");
    if (v)
        DirtySDK::TagFieldGetString(v, buf, 64, "");
    else
        strcpy(buf, "<InvalidGameId>");
    strncpy(gameId, buf, 64);
    v = owner->FUN_0041FC40("state");
    state = v ? DirtySDK::TagFieldGetNumber(v, -2) : -2;
    v = owner->FUN_0041FC40("sessionId");
    if (v)
    {
        DirtySDK::TagFieldGetString(v, buf, 64, "");
        strncpy(sessionId, buf, 64);
    }

    return this;
}
