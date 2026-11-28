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
struct Achievement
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
    bool FUN_004261B0(Achievement *);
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
struct Node
{
    Node *next;
    Node *prev;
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
// FUNCTION: 0x0043B9A0
void FeslHandler::FUN_0043B9A0(Stub *input, int unused)
{
    if (!input->IsDwordSet_0x20())
    {
        FeslChunkFlag it((FeslTagOwner *)input);
        int storage[24];
        FUN_00421FB0((char *)storage);
        Achievement *a = (Achievement *)storage;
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
                Node *n = (Node *)alloc->FUN_0041CE80(0x80, 0);
                if (&n->value)
                    new (&n->value) Derived(d);
                n->next = (Node *)head;
                n->prev = (Node *)head->prev;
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
