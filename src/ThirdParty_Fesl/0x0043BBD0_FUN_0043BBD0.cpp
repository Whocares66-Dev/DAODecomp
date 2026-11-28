#include <string.h>

class FeslTagOwner
{
  public:
    bool IsDwordSet_0x20();
    unsigned GetDword_0x20();
};
namespace Physics
{
struct MemoryReadStream
{
    MemoryReadStream *vfunction8(const char *) throw();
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
    Physics::MemoryReadStream allocator;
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
struct Node
{
    Node *next;
    Node *prev;
    Derived value;
};
struct FeslLookup
{
    char pad[0x54];
    void *FUN_00439AD0(const char *);
};
struct Entry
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
struct OnlineFeatures
{
    int pad[0x80 / 4];
    Service service;
    List list;
    int pad90[4];
    Callbacks callbacks;
    int padA4[15];
    Entry *begin;
    Entry *end;
    void FUN_0043BBD0(FeslTagOwner *, int);
};
// Copies response achievements into the pending list and queues completion.
// FUNCTION: 0x0043BBD0
void OnlineFeatures::FUN_0043BBD0(FeslTagOwner *owner, int unused)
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
            Entry *p = begin;
            Entry *last = end;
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
                    Node *n = (Node *)head->allocator.FUN_0041CE80(0x80, 0);
                    if (&n->value)
                        n->value.Derived::Derived(record);
                    n->next = (Node *)head;
                    n->prev = (Node *)head->prev;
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
