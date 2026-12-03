// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "ServiceHubImpl.h"
#include "Fesl/ListenerSlot.h"
#include "Fesl/AchievementManagerListener.h"
#include "Fesl/AchievementManagerImpl.h"
#include "Fesl/AccountService.h"
#include "Fesl/NextChunkReader.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/UserManagerImpl.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/FeslDateTime.h"
#include <EASTL/allocator.h>
#include <stdio.h>
struct FeslU04Entry;
extern const char *DAT_00BF1AC0;
int FUN_0041E160(unsigned);

#include <string.h>
#include <new>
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
struct List
{
    List *next;
    List *prev;
};
struct ListHead : List
{
    __forceinline ListHead()
    {
        memset(this, 0, sizeof(List));
    }
};
struct Allocator
{
    void *FUN_0041CE80(unsigned, int);
};
struct EntryList
{
    virtual void f0();
    ListHead list;
    eastl::allocator allocator;
    EntryList() : allocator("EASTL list")
    {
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
    virtual Fesl::AchievementManagerImpl *Get();
};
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
    void FUN_0043B9A0(Fesl::TxnPacket *, int);
};
// Reads achievements and dispatches the completion callback.
// From src/ThirdParty_Fesl/0x0043B9A0_FUN_0043B9A0.cpp
// FUNCTION: 0x0043B9A0
void FeslHandler::FUN_0043B9A0(Fesl::TxnPacket *input, int unused)
{
    if (!input->HasError())
    {
        Fesl::NextChunkReader it(input);
        int storage[24];
        FUN_00421FB0((char *)storage);
        FeslU04Achievement *a = (FeslU04Achievement *)storage;
        if (it.FUN_004261B0(reinterpret_cast<Fesl::FeslUnknown_00421FB0 *>(a)))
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
            } while (it.FUN_004261B0(reinterpret_cast<Fesl::FeslUnknown_00421FB0 *>(a)));
        }
        if (!check.f1())
            FUN_0041E7B0(0x41434849, 0x45564e5a, 0);
        Fesl::AchievementManagerImpl *svc = reinterpret_cast<Manager *>(DAT_00C1D9E4)->Get();
        int result = svc->FUN_00437650(0);
        callback.FUN_00438090(Fesl::ListenerSlot(&Fesl::AchievementManagerListener::OnAwardsRetrieved), result);
    }
    else
    {
        unsigned code = input->GetStatus();
        Fesl::AchievementManagerImpl *svc = reinterpret_cast<Manager *>(DAT_00C1D9E4)->Get();
        int result = svc->FUN_00437650(code);
        callback.FUN_00438090(Fesl::ListenerSlot(&Fesl::AchievementManagerListener::OnAwardsRetrieved), result);
    }
}

typedef __int64 Pair;
struct FeslU04Entry
{
    int key, unk;
    Pair pair;
};
ServiceHubImpl *FUN_0041E250();
// Submits a list of pairs, optionally with keys, using temporary allocated
// storage.
// From src/ThirdParty_Fesl/0x00443D00_FUN_00443D00.cpp
// FUNCTION: 0x00443D00
void Fesl::UserManagerImpl::vf34(int pairsArg, int countArg, int keysArg, int valuesArg)
{
    Pair *pairs = reinterpret_cast<Pair *>(pairsArg);
    unsigned count = static_cast<unsigned>(countArg);
    int *keys = reinterpret_cast<int *>(keysArg);
    const int *values = reinterpret_cast<const int *>(valuesArg);
    int fieldsStorage[sizeof(TxnPacket) / sizeof(int)];
    TxnPacket *fields = reinterpret_cast<TxnPacket *>(fieldsStorage);
    if (!keys)
    {
        unsigned size = (count + 8) * 32;
        unsigned char *buffer = (unsigned char *)Fesl::Allocator::GetInstance()->vf07_Allocate(size, 2);
        new (fields) TxnPacket(buffer, size);
        static_cast<AccountService *>(FUN_0041E250()->GetService0())->vf28(fields, pairs, count, 0, 0, 0, 0);
        FUN_00443B80(fields, values);
        Fesl::Allocator::GetInstance()->vf08_Free(buffer, 2);
    }
    else
    {
        unsigned size = (count + 9) * 32;
        unsigned char *buffer = (unsigned char *)Fesl::Allocator::GetInstance()->vf07_Allocate(size, 2);
        new (fields) TxnPacket(buffer, size);
        FeslU04Entry *entries = (FeslU04Entry *)Fesl::Allocator::GetInstance()->vf07_Allocate(count * 16, 2);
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
        static_cast<AccountService *>(FUN_0041E250()->GetService0())
            ->vf24(fields, reinterpret_cast<unsigned *>(entries), count, 0, 0);
        FUN_00443B80(fields, values);
        Fesl::Allocator::GetInstance()->vf08_Free(entries, 2);
        Fesl::Allocator::GetInstance()->vf08_Free(buffer, 2);
    }
    fields->~TxnPacket();
}
