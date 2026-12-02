#include <intrin.h>

struct FeslNode;

struct FeslList
{
    int unk0;
    FeslNode *unk4;
    FeslNode *unk8;
    FeslNode *unkC;
    FeslNode *unk10;
};

void __fastcall FUN_0041F450(FeslList *list);

struct FeslU08Receiver
{
    FeslList list;
    void FUN_004241F0();
};

struct FeslObject
{
    void FUN_0041F070();
};

struct Block1
{
    virtual void v0(int);
    virtual void v4();
    virtual void v8(int);

    int unk4, unk8, unkC;
    char pad10[0x20];
    char unk30;
    char pad31[0x27];
    char unk58;
    char pad59[0x1f];
    char unk78;
    char pad79[9];
    char unk82;
};

struct Block2
{
    virtual void v0(int);
    virtual void v4();
    virtual void v8();
    virtual void vC();
    virtual void v10(int);

    int unk4, unk8, unkC;
    char pad10[0x20];
    char unk30;
    char pad31[0x1f];
    char unk50;
    char pad51[0x3f];
    char unk90;
    char pad91[0x3f];
    char unkD0;
    char padD1[0x3f];
    char unk110;
    char pad111[0xb];
};

struct Block3
{
    virtual void v0();
    virtual void v4();
    virtual void v8();
    virtual void vC(int, int);

    int unk4, unk8, unkC, unk10, unk14, unk18;
    char pad1C[0x10];
    int unk2C, unk30;
};

struct FeslState
{
    int unk0;
    Block1 unk4;
    Block2 unk88;
    Block3 unk1A4;
    FeslU08Receiver receiver;
    int unk1EC, unk1F0, unk1F4, unk1F8;
    volatile unsigned unk1FC, unk200;
    int unk204, unk208, unk20C, unk210, unk214, unk218;
    FeslObject unk21C;

    void FUN_0042E1F0(int a, int b, int c, int d, int e);
};

// Configures the FESL components, resets the receiver's lists and sets the
// default flags.
// From src/ThirdParty_Fesl/0x0042E1F0_FUN_0042E1F0.cpp
// FUNCTION: 0x0042E1F0
void FeslState::FUN_0042E1F0(int a, int b, int c, int d, int e)
{
    Block1 &first = unk4;
    first.v0(b);
    first.v8(a);
    first.unk4 = 0;
    first.unk58 = 0;
    first.unk30 = 0;
    first.unk78 = 0;
    first.unkC = 0;
    first.unk82 = 1;
    first.unk8 = 0;

    Block2 &second = unk88;
    second.unk4 = d;
    second.unk110 = 0;
    second.v0(c);
    second.unk30 = 0;
    second.v10(e);
    second.unk50 = 0;
    second.unk90 = 0;
    second.unkD0 = 0;
    second.unk8 = 0;
    second.unkC = 0;

    Block3 &third = unk1A4;
    third.unk4 = 0;
    third.vC(1, 3);
    third.unkC = 0x1fa0;
    third.unk14 = 0x80;
    third.unk10 = 0x400;
    third.unk18 = 0;
    third.unk2C = 4;
    third.unk30 = 0;

    FUN_0041F450(&receiver.list);
    receiver.FUN_004241F0();
    unk1F0 = 0;
    unk1F4 = 0;
    unk1FC = 0;
    unk1FC &= ~1u;
    unk1FC &= ~2u;
    unk1FC |= 4;
    unk1FC &= ~8u;

    unk200 = 0;
    _ReadWriteBarrier();
    unk200 |= 1;
    unk200 |= 2;
    unk200 |= 4;
    unk200 |= 8;

    unk20C = 0;
    unk208 = 0;
    unk214 = 0;
    unk210 = 0;
    unk218 = 1;
    _ReadWriteBarrier();
    unk21C.FUN_0041F070();
}

#include <string.h>

class FeslTagOwner
{
  public:
    bool IsDwordSet_0x20();
    unsigned GetDword_0x20();
};
namespace Physics
{
struct FeslU08MemoryReadStream
{
    FeslU08MemoryReadStream *vfunction8(const char *) throw();
    void *FUN_0041CE80(unsigned, int) throw();
};
} // namespace Physics
namespace Fesl
{
class FeslDateTime
{
  public:
    virtual void f00();
    virtual void Set(const char *);
    unsigned char day, month;
    unsigned short year;
    unsigned char hour, minute, second;
    FeslDateTime() throw();
    FeslDateTime &operator=(const FeslDateTime &) throw();
};
} // namespace Fesl
struct FeslDateTimeData
{
    union {
        int name[8];
        char first;
    };
    unsigned low, high;
    int valid, unk2C, count;
    Fesl::FeslDateTime date;
    FeslDateTimeData() throw();
};
struct FeslChunkFlag
{
    FeslTagOwner *owner;
    int index;
    bool nextChunk;
    FeslChunkFlag(FeslTagOwner *) throw();
    bool FUN_004263A0(FeslDateTimeData *);
};
struct List
{
    List *next;
    List *prev;
    Physics::FeslU08MemoryReadStream allocator;
    __forceinline List() throw()
    {
        memset(&next, 0, 8);
        allocator.vfunction8("EASTL list");
        next = this;
        prev = next;
    }
};
struct BaseB
{
    virtual ~BaseB() throw()
    {
    }
};
struct BaseC : BaseB
{
    List list;
    __forceinline BaseC() throw()
    {
    }
    virtual ~BaseC() throw();
    virtual void f04();
    virtual void f08();
    virtual void f0C();
};
struct Derived
{
    virtual ~Derived() throw();
    virtual void f04();
    virtual const char *GetName();
    union {
        int name[8];
        char nameFirst;
    };
    union {
        int key[8];
        char keyFirst;
    };
    int count;
    unsigned low, high;
    int valid, unk54;
    Fesl::FeslDateTime date;
    BaseC member;
    __forceinline Derived() throw() : low(0), high(0), valid(0)
    {
        nameFirst = 0;
        keyFirst = 0;
        count = 0;
    }
    Derived(const Derived &) throw();
};
struct FeslU08Node
{
    FeslU08Node *next;
    FeslU08Node *prev;
    Derived value;
};
struct FeslLookup
{
    char pad[0x54];
    void *FUN_00439AD0(const char *);
};
struct FeslU08Entry
{
    int pad[4];
    FeslLookup lookup;
};
struct Service
{
    virtual void f00();
    virtual int Ready();
};
struct Errors
{
    int FUN_00437650(int);
};
typedef void(__thiscall *Callback)(void *, int);
struct Callbacks
{
    void FUN_00438090(Callback, int);
};
struct Manager
{
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0C();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1C();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2C();
    virtual void f30();
    virtual void f34();
    virtual void f38();
    virtual Errors *GetErrors();
};
extern Manager *DAT_00C1D9E4;
int FUN_0041E7B0(int, int, int);
void FUN_00431FE0();
struct FeslU08OnlineFeatures
{
    int pad[0x80 / 4];
    Service service;
    List list;
    int pad90[4];
    Callbacks callbacks;
    int padA4[15];
    FeslU08Entry *begin;
    FeslU08Entry *end;
    void FUN_0043BBD0(FeslTagOwner *, int);
};
// Copies response achievements into the pending list and queues completion.
// From src/ThirdParty_Fesl/0x0043BBD0_FUN_0043BBD0.cpp
// FUNCTION: 0x0043BBD0
void FeslU08OnlineFeatures::FUN_0043BBD0(FeslTagOwner *owner, int unused)
{
    if (!owner->IsDwordSet_0x20())
    {
        FeslChunkFlag iterator(owner);
        FeslDateTimeData achievement;
        while (iterator.FUN_004263A0(&achievement))
        {
            int recordMemory[30];
            Derived &record = *(Derived *)recordMemory;
            record.Derived::Derived();
            strncpy((char *)record.key, (const char *)achievement.name, 32);
            FeslU08Entry *p = begin;
            FeslU08Entry *last = end;
            for (; p != last; ++p)
            {
                void *found = p->lookup.FUN_00439AD0((const char *)achievement.name);
                if (found)
                {
                    const char *name = (const char *)found + 0x18;
                    if (name == 0)
                        record.nameFirst = 0;
                    else
                        strncpy((char *)record.name, name, 32);
                    record.count = achievement.count;
                    record.low = achievement.low;
                    record.high = achievement.high;
                    record.valid = achievement.valid;
                    record.unk54 = achievement.unk2C;
                    record.date = achievement.date;
                    List *head = &list;
                    FeslU08Node *n = (FeslU08Node *)head->allocator.FUN_0041CE80(0x80, 0);
                    if (&n->value)
                        n->value.Derived::Derived(record);
                    n->next = (FeslU08Node *)head;
                    n->prev = (FeslU08Node *)head->prev;
                    head->prev->next = (List *)n;
                    head->prev = (List *)n;
                    break;
                }
            }
            record.Derived::~Derived();
        }
        if (!service.Ready())
            FUN_0041E7B0(0x41434849, 0x45564e5a, 0);
        Errors *errors = DAT_00C1D9E4->GetErrors();
        callbacks.FUN_00438090((Callback)FUN_00431FE0, errors->FUN_00437650(0));
    }
    else
    {
        int code = owner->GetDword_0x20();
        Errors *errors = DAT_00C1D9E4->GetErrors();
        callbacks.FUN_00438090((Callback)FUN_00431FE0, errors->FUN_00437650(code));
    }
}
