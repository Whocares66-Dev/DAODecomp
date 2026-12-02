#include <stdio.h>
struct FeslBuf
{
    char pad0[0x18];
    int unk18;
    void Reset();
};
struct FeslObject : FeslBuf
{
    void FUN_00424690(const char *, const char *);
    void FUN_00424580(const char *, unsigned);
};
struct FeslU04Entry;
struct FeslU04Owner
{
    __int64 id;
    unsigned type;
};
extern const char *DAT_00BF1AC0;
int FUN_0041E160(unsigned);
struct FeslContext
{
    void FUN_004285A0(FeslObject *, FeslU04Entry *, unsigned);
    void FUN_0042D110(FeslObject *, FeslU04Owner *, FeslU04Entry *, unsigned, unsigned, unsigned);
};
// Builds a rank request with an optional owner and period fields.
// From src/ThirdParty_Fesl/0x0042D110_FUN_0042D110.cpp
// FUNCTION: 0x0042D110
void FeslContext::FUN_0042D110(FeslObject *object, FeslU04Owner *owner, FeslU04Entry *entries, unsigned count,
                               unsigned period, unsigned past)
{
    int storage[8];
    const char *txn = DAT_00BF1AC0;
    object->Reset();
    object->unk18 = 0x72616e6b;
    object->FUN_00424690("TXN", txn);
    if (owner)
    {
        sprintf((char *)storage, "%I64d", owner->id);
        object->FUN_00424690("owner", (char *)storage);
        object->FUN_00424580("ownerType", owner->type);
    }
    object->FUN_00424580("periodId", FUN_0041E160(period));
    object->FUN_00424580("periodPast", past);
    FUN_004285A0(object, entries, count);
}

#include <string.h>
#include <new>
#include "Stub.h"
class FeslTagOwner;
class FeslChunkFlag
{
  public:
    int data[3];
    FeslChunkFlag(FeslTagOwner *);
};
namespace Fesl
{
class FeslDateTime
{
  public:
    virtual void f0();
    int a, b;
    FeslDateTime() throw();
    FeslDateTime(const FeslDateTime &);
    FeslDateTime &operator=(const FeslDateTime &);
};
} // namespace Fesl
struct FeslU04Achievement
{
    char name[32];
    int low, high, valid, unk2c, count;
    Fesl::FeslDateTime date;
    char group[32];
};
void *__fastcall FUN_00421FB0(char *);
class FeslIterator
{
  public:
    bool FUN_004261B0(FeslU04Achievement *);
};
namespace Physics
{
class MemoryReadStream
{
  public:
    int a;
    void vfunction8(const char *);
};
} // namespace Physics
struct List
{
    List *next;
    List *prev;
};
struct Allocator
{
    void *FUN_0041CE80(unsigned, int);
};
struct EntryList
{
    virtual void f0();
    List list;
    Physics::MemoryReadStream allocator;
    EntryList()
    {
        memset(&list, 0, sizeof(list));
        allocator.vfunction8("EASTL list");
        list.next = &list;
        list.prev = &list;
    }
};
struct Derived
{
    virtual ~Derived() throw();
    char name[32], group[32];
    int count, low, high, valid, unk;
    Fesl::FeslDateTime date;
    EntryList entries;
    Derived() throw() : low(0), high(0), valid(0)
    {
        name[0] = 0;
        group[0] = 0;
        count = 0;
    }
    Derived(const Derived &) throw();
};
struct FeslU04Node
{
    FeslU04Node *next;
    FeslU04Node *prev;
    Derived value;
};
void *__stdcall FUN_0041CE80(unsigned, int);
int FUN_0041E7B0(int, int, int);
typedef void (*Callback)();
void FUN_00431FE0();
struct Service
{
    int FUN_00437650(int);
};
struct CallbackSlot
{
    void FUN_00438090(Callback, int);
};
struct Manager
{
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0c();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1c();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2c();
    virtual void f30();
    virtual void f34();
    virtual void f38();
    virtual Service *Get();
};
extern Manager *DAT_00C1D9E4;
struct Check
{
    virtual void f0();
    virtual int f1();
};
class FeslHandler
{
  public:
    char pad[0x80];
    Check check;
    List list;
    Allocator allocator;
    int pad90[4];
    CallbackSlot callback;
    void FUN_0043B9A0(Stub *, int);
};
// Reads achievements and dispatches the completion callback.
// From src/ThirdParty_Fesl/0x0043B9A0_FUN_0043B9A0.cpp
// FUNCTION: 0x0043B9A0
void FeslHandler::FUN_0043B9A0(Stub *input, int unused)
{
    if (!input->IsDwordSet_0x20())
    {
        FeslChunkFlag it((FeslTagOwner *)input);
        int storage[24];
        FUN_00421FB0((char *)storage);
        FeslU04Achievement *a = (FeslU04Achievement *)storage;
        if (((FeslIterator *)&it)->FUN_004261B0(a))
        {
            List *head = &list;
            Allocator *alloc = (Allocator *)(head + 1);
            do
            {
                int temp[30];
                Derived &d = *(Derived *)temp;
                new (&d) Derived();
                strncpy(d.name, a->group, 32);
                strncpy(d.group, a->name, 32);
                d.count = a->count;
                d.low = a->low;
                d.high = a->high;
                d.valid = a->valid;
                d.unk = a->unk2c;
                d.date = a->date;
                FeslU04Node *n = (FeslU04Node *)alloc->FUN_0041CE80(0x80, 0);
                if (&n->value)
                    new (&n->value) Derived(d);
                n->next = (FeslU04Node *)head;
                n->prev = (FeslU04Node *)head->prev;
                head->prev->next = (List *)n;
                head->prev = (List *)n;
                d.Derived::~Derived();
            } while (((FeslIterator *)&it)->FUN_004261B0(a));
        }
        if (!check.f1())
            FUN_0041E7B0(0x41434849, 0x45564e5a, 0);
        Service *svc = DAT_00C1D9E4->Get();
        int result = svc->FUN_00437650(0);
        callback.FUN_00438090(FUN_00431FE0, result);
    }
    else
    {
        unsigned code = input->GetDword_0x20();
        Service *svc = DAT_00C1D9E4->Get();
        int result = svc->FUN_00437650(code);
        callback.FUN_00438090(FUN_00431FE0, result);
    }
}

namespace Fesl
{
struct Allocator
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual unsigned char *Alloc(unsigned, int);
    virtual void Free(void *, int);
    static Allocator *GetInstance();
};
} // namespace Fesl
struct Src
{
    int pad[9];
    int unk24;
};
struct FeslFields
{
    int data[16];
    void *FUN_00424460(unsigned char *, int);
    void Init();
};
struct FeslU04Class
{
    void Init();
};
typedef __int64 Pair;
struct FeslU04Entry
{
    int key, unk;
    Pair pair;
};
struct FeslU04Sink
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9(void *, FeslU04Entry *, unsigned, int, int);
    virtual void v10(void *, Pair *, unsigned, int, int, int, int);
};
struct Top
{
    virtual void v0();
    virtual FeslU04Sink *v1();
};
Top *FUN_0041E250();
struct Fesl_Holder
{
    void FUN_00443B80(Src *, const int *);
    void FUN_00443D00(Pair *, unsigned, int *, const int *);
};
// Submits a list of pairs, optionally with keys, using temporary allocated
// storage.
// From src/ThirdParty_Fesl/0x00443D00_FUN_00443D00.cpp
// FUNCTION: 0x00443D00
void Fesl_Holder::FUN_00443D00(Pair *pairs, unsigned count, int *keys, const int *values)
{
    FeslFields fields;
    if (!keys)
    {
        unsigned size = (count + 8) * 32;
        unsigned char *buffer = Fesl::Allocator::GetInstance()->Alloc(size, 2);
        fields.FUN_00424460(buffer, size);
        FUN_0041E250()->v1()->v10(&fields, pairs, count, 0, 0, 0, 0);
        FUN_00443B80((Src *)&fields, values);
        Fesl::Allocator::GetInstance()->Free(buffer, 2);
    }
    else
    {
        unsigned size = (count + 9) * 32;
        unsigned char *buffer = Fesl::Allocator::GetInstance()->Alloc(size, 2);
        fields.FUN_00424460(buffer, size);
        FeslU04Entry *entries = (FeslU04Entry *)Fesl::Allocator::GetInstance()->Alloc(count * 16, 2);
        unsigned i = 0;
        if (i < count)
        {
            FeslU04Entry *entry = entries;
            do
            {
                entry->key = keys[i];
                entry->pair = pairs[i];
                ++i;
                ++entry;
            } while (i < count);
        }
        FUN_0041E250()->v1()->v9(&fields, entries, count, 0, 0);
        FUN_00443B80((Src *)&fields, values);
        Fesl::Allocator::GetInstance()->Free(entries, 2);
        Fesl::Allocator::GetInstance()->Free(buffer, 2);
    }
    ((FeslU04Class *)&fields)->Init();
}
