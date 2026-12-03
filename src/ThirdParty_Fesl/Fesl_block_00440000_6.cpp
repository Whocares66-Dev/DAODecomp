// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "ServiceHubImpl.h"
#include <string.h>
#include "Fesl/AccountService.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/FeslUnknown_00442250.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/UserManagerImpl.h"

namespace Physics
{
struct Fesl4406MemoryReadStream
{
    Fesl4406MemoryReadStream *vfunction8(const char *);
};
} // namespace Physics
void __stdcall FUN_0041CEC0(void *, int);
struct FeslBuffer
{
    char *begin, *current, *end;
    Physics::Fesl4406MemoryReadStream alloc;
    void FUN_00433270(const char *, const char *);
};
namespace Fesl
{
struct Fesl4406FeslDateTime
{
    int pad0[15];
    int unk3C[15];
    Fesl4406FeslDateTime *FUN_0043C3A0(const Fesl4406FeslDateTime &);
};
} // namespace Fesl
struct FeslRecord
{
    FeslBuffer buffer;
    Fesl::Fesl4406FeslDateTime date;
    void FUN_0043A510();
};
struct Range;
struct Fesl4406Pair
{
    void *first;
    bool second;
};
struct Fesl4406Obj
{
    Fesl4406Pair FUN_004408B0(const Range *);
};
struct Fesl4406ObjA
{
    char pad0[0x40];
    Fesl4406Obj tree;
    void FUN_00440D80(const Fesl::Fesl4406FeslDateTime &);
};
// Copies a date-time record into the keyed collection.

struct List
{
    List *next;
    List *prev;
    void FUN_0043A8C0();
};
struct FeslList
{
    FeslList *next;
    FeslList *prev;
    void Clear();
};
struct FeslDateTimeList
{
    FeslDateTimeList *next;
    FeslDateTimeList *prev;
    ~FeslDateTimeList();
};
struct FeslGroupList
{
    FeslGroupList *next;
    FeslGroupList *prev;
    ~FeslGroupList();
    void FUN_0043F110();
};
struct FeslContext
{
    void FUN_0042E390(int);
};
struct Service
{
    virtual FeslContext *get() = 0;
};
struct Manager
{
    virtual void f00() = 0;
    virtual void f04() = 0;
    virtual void f08() = 0;
    virtual void f0c() = 0;
    virtual void f10() = 0;
    virtual void f14() = 0;
    virtual void f18() = 0;
    virtual void f1c() = 0;
    virtual void f20() = 0;
    virtual void f24() = 0;
    virtual void f28() = 0;
    virtual void f2c() = 0;
    virtual void f30() = 0;
    virtual void f34() = 0;
    virtual void f38() = 0;
    virtual void f3c() = 0;
    virtual void f40() = 0;
    virtual void f44() = 0;
    virtual void f48() = 0;
    virtual void f4c() = 0;
    virtual void f50() = 0;
    virtual void f54() = 0;
    virtual void f58() = 0;
    virtual void f5c() = 0;
    virtual Service *get() = 0;
};
struct FeslObject
{
    void FUN_00441010();
};
// Clears lists and disconnects the object from its context.

// Removes the node 'key' from the tree when it is not the head sentinel.

// Copies the tree and its element count from another owner.

ServiceHubImpl *FUN_0041E250();
// Allocates a buffer, fills it through the service and submits the resulting
// fields.

// From src/ThirdParty_Fesl/0x00440D80_FUN_00440D80.cpp
// FUNCTION: 0x00440D80
void Fesl4406ObjA::FUN_00440D80(const Fesl::Fesl4406FeslDateTime &value)
{
    Physics::Fesl4406MemoryReadStream a;
    Physics::Fesl4406MemoryReadStream *p = a.vfunction8("EASTL basic_string");
    const char *s = (const char *)value.unk3C;
    FeslBuffer key;
    key.begin = 0;
    key.current = 0;
    key.end = 0;
    key.alloc.vfunction8((const char *)p);
    key.FUN_00433270(s, s + strlen(s));
    FeslRecord record;
    record.buffer.begin = 0;
    record.buffer.current = 0;
    record.buffer.end = 0;
    record.buffer.alloc.vfunction8((const char *)&key.alloc);
    record.buffer.FUN_00433270(key.begin, key.current);
    record.date.FUN_0043C3A0(value);
    tree.FUN_004408B0((const Range *)&record);
    record.FUN_0043A510();
    int size = key.end - key.begin;
    if (size > 1 && key.begin)
        ((void(__thiscall *)(Physics::Fesl4406MemoryReadStream *, void *, int))FUN_0041CEC0)(&key.alloc, key.begin,
                                                                                             size);
}

// From src/ThirdParty_Fesl/0x004411A0_FUN_004411A0.cpp
// FUNCTION: 0x004411A0
void __fastcall FUN_004411A0(char *p)
{
    List *a = (List *)(p + 0x7c);
    a->FUN_0043A8C0();
    a->next = a;
    a->prev = a;
    FeslGroupList *b = (FeslGroupList *)(p + 0x8c);
    b->~FeslGroupList();
    b->next = b;
    b->prev = b;
    FeslGroupList *c = (FeslGroupList *)(p + 0x5c);
    c->FUN_0043F110();
    c->next = c;
    c->prev = c;
    a = (List *)(p + 0x4c);
    a->FUN_0043A8C0();
    a->next = a;
    a->prev = a;
    b = (FeslGroupList *)(p + 0x6c);
    b->~FeslGroupList();
    b->next = b;
    b->prev = b;
    FeslList *d = (FeslList *)(p + 0xf8);
    d->Clear();
    d->next = d;
    d->prev = d;
    FeslDateTimeList *e = (FeslDateTimeList *)(p + 0xec);
    e->~FeslDateTimeList();
    e->next = e;
    e->prev = e;
    FeslContext *ctx = reinterpret_cast<Manager *>(DAT_00C1D9E4)->get()->get();
    if (ctx)
        ctx->FUN_0042E390((int)(p - 8));
    ((FeslObject *)(p - 8))->FUN_00441010();
    *(int *)(p + 0x40) = 2;
}

// From src/ThirdParty_Fesl/0x00442E80_FUN_00442E80.cpp
// FUNCTION: 0x00442E80
int Fesl::FeslUnknown_00442250::FUN_00442E80(const FeslUnknown_004424B0 &key)
{
    Iterator it = FUN_00442250(key);
    Node *node = static_cast<Node *>(it.node);
    if (node != &sentinel)
    {
        count = count - 1;
        FUN_004210E0(node);
        FUN_00425630(node, &sentinel);
        node->value.FeslUnknown_004424B0::~FeslUnknown_004424B0();
        allocator.Free(node, sizeof(Node));
        return 1;
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x00443C70_FUN_00443C70.cpp
// FUNCTION: 0x00443C70
void Fesl::UserManagerImpl::vf44(int a, int count, int values)
{
    int size = (count + 8) * 32;
    unsigned char *p = (unsigned char *)Fesl::Allocator::GetInstance()->vf07_Allocate(size, 2);
    TxnPacket src(p, size);
    static_cast<AccountService *>(FUN_0041E250()->GetService0())
        ->vf28(&src, 0, 0, 0, 0, reinterpret_cast<__int64 *>(a), count);
    FUN_00443B80(&src, reinterpret_cast<const int *>(values));
    Fesl::Allocator::GetInstance()->vf08_Free(p, 2);
}
