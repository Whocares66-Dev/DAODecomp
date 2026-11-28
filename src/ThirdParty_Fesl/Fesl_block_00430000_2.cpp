// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
// This unit uses the emitted key methods in 0x00431A30.
#pragma inline_depth(0)
#include "Fesl/FeslUnknown_004424B0.h"
#pragma inline_depth()
#include <intrin.h>
#include <stdlib.h>
#include <stdio.h>
#include <intrin.h>
#include <intrin.h>
#include <string.h>
#include "GraphicsStructures/ObjectNode.h"
#include <time.h>
#include "Fesl/Allocator.h"

class ServiceHubImpl;
struct FeslObject
{
    virtual void vf00();
    virtual void vf04(void *);
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18(int);
};

extern Fesl::Allocator *DAT_00C1D9E0;
extern int PTR_PTR_00BF1DE0;
struct TransactorImpl
{
    char pad0[0x24];
    FeslObject *unk24;
    void *transactionTransport;
    TransactorImpl(ServiceHubImpl *) throw();
};
FeslObject *FUN_00426D60(int);
void *FUN_004297C0(int);
class ServiceHubImpl
{
  public:
    char pad0[8];
    void *unk8[16];
    char pad48[0x6c];
    void *unkB4;
    char padB8[0x38];
    FeslObject *unkF0;
    TransactorImpl *unkF4;
    void FUN_00430100();
};
// Initializes the service hub's transactor and registers its interfaces.

#pragma pointers_to_members(full_generality, multiple_inheritance)

struct Service;
struct Context;

// The caller also uses this object through DAT_00C1D9E4.
typedef struct
{
    char pad0[4];
    Service *service;
    char pad8[0xEC];
    Context *context;

    void FUN_00430100();
    void FUN_00430210();
    void FUN_0041E3B0(int, void *);
} FeslManager;

typedef void (FeslManager::*Member)(int, void *);

struct Callback;
void FUN_00431FA0(Callback *, int, void *);

struct Callback
{
    void (*invoke)(Callback *, int, void *);
    FeslManager *object;
    unsigned words[4];

    __forceinline Callback(FeslManager *target, const void *member, unsigned size)
    {
        memset(words, 0, sizeof(words));
        object = target;
        invoke = FUN_00431FA0;
        memcpy(words, member, size);
    }
};

struct Service
{
    virtual void vf00();
    virtual void vf04(const char *host, int port, const Callback *);
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10(const char *, const char *, int port, const Callback *);
};

struct Handler
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08(int, int *);
};

struct Context
{
    char pad0[0x33C0];
    Handler *handler;
};

struct Source
{
    virtual void vf00();
    virtual const char *vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual const char *vf3C();
    virtual int vf40();
};

struct Manager
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual Source *vf0C();
};

struct Other
{
    char *FUN_00431850();
};

extern Manager *DAT_00C1DA08;
extern Other *DAT_00C1DA20;

// Starts a connection using the configured host and port or the fallback
// connection settings.

namespace Fesl
{
struct FeslDate
{
    int a, b;
    FeslDate();
    FeslDate &FUN_0041D9A0(const FeslDate &);
};
} // namespace Fesl
struct FUN_004313C0_Fields
{
    char a[128], b[32], c[128], d[4], e[4], f[32];
    Fesl::FeslDate date;
    char g[0x338 - 0x150];
    int h;
    char i, j;
    FUN_004313C0_Fields(const char *, const char *, const Fesl::FeslDate *, const char *, const char *, const char *,
                        char, char);
};
// Initializes fields and copies optional strings and date.

class FeslClock
{
  public:
    int FUN_0041DB20(__time64_t);
};
// Computes an adjusted clock value from the current UTC and local time.

namespace Fesl
{
struct FeslDateTime
{
    int pad[3];
    FeslDateTime();
    __int64 ToTime64();
    void FUN_0041DB20(__int64);
};
struct FeslOwner
{
    int pad[40];
    __int64 unkA0;
    void FUN_00431950(FeslDateTime *);
};
} // namespace Fesl
__int64 FUN_00420D40();
// Computes the difference between the supplied date and the current time.

struct FeslDateTime
{
    int data[3];
    FeslDateTime();
    __int64 ToTime64();
    void FUN_0041D9F0(int, int, int, int, int, int);
};

struct Owner
{
    int pad[0x28];
    __int64 unkA0;
    void FUN_004319A0(int, int, int, int, int, int);
};

struct FeslService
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
    virtual void f3C();
    virtual void f40();
    virtual void f44();
    virtual void *f48();
};
extern FeslService *volatile DAT_00C1D9E4;

struct Arg
{
    int value;
};
void __fastcall FUN_004437C0(void *, Arg, Arg, Arg, Arg);
__forceinline Arg arg(int x)
{
    Arg a = {x};
    return a;
}
struct FUN_00431A30
{
    char pad0[0x84];
    char unk84[0x80];
    void run(const char *, int, int, int);
};
__forceinline void Forward(FeslService *svc, Fesl::FeslUnknown_004424B0 *p, int b, int c, int a)
{
    FUN_004437C0(svc->f48(), arg((int)p), arg(b), arg(c), arg(a));
}
__forceinline void CopyName(char *dst, const char *name)
{
    if (!name)
        *dst = 0;
    else
        strncpy(dst, name, 0x80);
}
// Copies a name and forwards the remaining arguments through the service.

struct Inner
{
    int pad[4];
    int mode;
};
struct Mid
{
    int pad[2];
    int state;
};

struct FeslObj
{
    virtual void vf0();
    virtual void Notify(int code, int arg);
    char pad[0x20];
    Mid *mid;
    char pad2[0x54];
    Inner *inner;
    void Run();
};

// Dispatches a notification (0x10 or 0x12) if the state is in a fixed list.

struct NamedItem
{
    char pad[0x80];
    char name[1];
};

struct NamedList
{
    virtual unsigned int GetCount();
    virtual NamedItem *GetAt(unsigned int index);
    NamedItem *FindByName(const char *name);
};

// Linear search of the list for the item whose name (at +0x80) equals the given
// string.

struct FeslTarget
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
};
struct FeslInner
{
    char pad[0x24];
    FeslTarget *target;
};
struct FeslOuter
{
    int unk0;
    FeslInner *inner;
    void FUN_00432490();
};

struct Data
{
    int pad[40];
    char text[128];
};
struct Holder
{
    int pad[3];
    Data *data;
};
struct Client
{
    virtual void vf0();
    virtual void Send(int, void *);
    int pad[30];
    Holder *holder;
};
struct Request
{
    int a, b, c, d;
    char e;
};
struct FeslContext
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    Client *client;
    int pad[4];
    char flag18, flag19;
    char pad1a[2];
    int value;
    void FUN_00432B80();
};

struct FeslAllocator
{
    void *FUN_0041CE80(unsigned, int);
};
struct FeslBuffer
{
    char *begin;
    char *current;
    char *end;
    void FUN_00433270(const char *, const char *);
};
extern char DAT_00C1DA14;
extern char DAT_00C1DA15;

#include <stddef.h>
#include "Fesl/FeslAlloc.h"

namespace FESL
{
void __cdecl Free(void *p,
                  unsigned int size); // 0x0041CE30 (2-arg form used by operator delete)
}

struct FeslData_00431710
{
    void FUN_00431710(const char **strings, int count);
};

class FeslUnknown_004311C0
{
  public:
    virtual ~FeslUnknown_004311C0() throw()
    {
    }
    virtual void vf04() = 0;
    virtual void vf08() = 0;
    static void operator delete(void *p, size_t size)
    {
        FESL::Free(p, (unsigned int)size);
    }
    int unk04;
    int unk08;
    int unk0C;
};

// Scalar deleting destructor of a 0x60-byte Fesl class (vftable 0x00AE4EA0).
class FeslUnknown_004337B0 : public FeslUnknown_004311C0
{
  public:
    FeslUnknown_004337B0();
    virtual ~FeslUnknown_004337B0() throw()
    {
        if (unk10)
        {
            unk10->FUN_00431710(0, 0);
            Fesl::Allocator::GetInstance()->vf08_Free(unk10, 0);
        }
    }
    virtual void vf04();
    virtual void vf08();
    FeslData_00431710 *unk10;
    char pad14[0x4C];
};

FeslUnknown_004337B0::FeslUnknown_004337B0()
{
}

// From src/ThirdParty_Fesl/0x00430100_FUN_00430100.cpp
// FUNCTION: 0x00430100
void ServiceHubImpl::FUN_00430100()
{
    if (unkB4)
        goto done;
    unkF0 = FUN_00426D60(0x1fa0);
    unkF0->vf18(0);
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    void *p;
    if (DAT_00C1D9E0)
        p = DAT_00C1D9E0->vf07_Allocate(0x36d0, 0);
    else
        p = malloc(0x36d0);
    unkF4 = p ? new (p) TransactorImpl(this) : 0;
    unkF0->vf04(unkF4 ? (char *)unkF4 + 4 : 0);
    unkF4->unk24 = unkF0;
    unkF4->transactionTransport = &PTR_PTR_00BF1DE0;
    void *q = unkF4 ? (char *)unkF4 + 8 : 0;
    for (int i = 0; i < 16; ++i)
    {
        if (!unk8[i])
        {
            unk8[i] = q;
            void *result = FUN_004297C0((int)this);
            _ReadWriteBarrier();
            unkB4 = result;
        done:
            _ReadWriteBarrier();
            return;
        }
    }
    unkB4 = FUN_004297C0((int)this);
}

// From src/ThirdParty_Fesl/0x00430210_FUN_00430210.cpp
// FUNCTION: 0x00430210
void FeslManager::FUN_00430210()
{
    FUN_00430100();
    context->handler->vf08(1, 0);

    Source *source = DAT_00C1DA08->vf0C();
    const char *host = source->vf3C();
    int port = source->vf40();
    if (*host)
    {
        if (port <= 0)
            port = 14300;
        Member method = &FeslManager::FUN_0041E3B0;
        Callback callback(this, &method, sizeof(method));
        service->vf04(host, port, &callback);
    }
    else
    {
        char *settings = DAT_00C1DA20->FUN_00431850();
        Member method = &FeslManager::FUN_0041E3B0;
        Callback callback(this, &method, sizeof(method));
        Service *connection = service;
        connection->vf10(source->vf04(), settings + 0x44A, port, &callback);
    }
}

// From src/ThirdParty_Fesl/0x004313C0_FUN_004313C0.cpp
// FUNCTION: 0x004313C0
FUN_004313C0_Fields::FUN_004313C0_Fields(const char *p1, const char *p2, const Fesl::FeslDate *p3, const char *p4,
                                         const char *p5, const char *p6, char p7, char p8)
{
    i = p7;
    j = p8;
    a[0] = 0;
    b[0] = 0;
    c[0] = 0;
    d[0] = 0;
    e[0] = 0;
    f[0] = 0;
    if (p1)
        strncpy(a, p1, 128);
    if (p2)
        strncpy(b, p2, 32);
    if (p6)
        strncpy(c, p6, 128);
    if (p5)
        strncpy(d, p5, 4);
    if (p3)
        date.FUN_0041D9A0(*p3);
    if (p4)
        strncpy(f, p4, 32);
    g[0] = 0;
    g[0x33] = 0;
    g[0x66] = 0;
    g[0xe6] = 0;
    g[0x166] = 0;
    g[0x1a6] = 0;
    h = 1;
}

// From src/ThirdParty_Fesl/0x00431840_FUN_00431840.cpp
// FUNCTION: 0x00431840
void *GraphicsStructures::ObjectNode::GetOwnerSimulatable()
{
    if (reinterpret_cast<ObjectNode *>(reinterpret_cast<char *>(this) - 0x14c)->owner != 0)
    {
        return reinterpret_cast<char *>(reinterpret_cast<ObjectNode *>(reinterpret_cast<char *>(this) - 0x14c)->owner) +
               0x84;
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x004318B0_FUN_004318B0.cpp
// FUNCTION: 0x004318B0
FeslClock *__fastcall FUN_004318B0(char *self)
{
    __time64_t now = _time64(0);
    tm utc = *_gmtime64(&now);
    __time64_t local = _mktime64(&utc);
    int offset = (int)_difftime64(local, now);
    __int64 result = *(__int64 *)(self + 0xa0) - offset + now;
    if (utc.tm_isdst)
        result += 3600;
    FeslClock *clock = (FeslClock *)(self + 0x94);
    clock->FUN_0041DB20(result);
    return clock;
}

// From src/ThirdParty_Fesl/0x00431950_FUN_00431950.cpp
// FUNCTION: 0x00431950
void Fesl::FeslOwner::FUN_00431950(FeslDateTime *other)
{
    FeslDateTime local;
    local.FUN_0041DB20(FUN_00420D40());
    unkA0 = other->ToTime64() - local.ToTime64();
}

// From src/ThirdParty_Fesl/0x004319A0_FUN_004319A0.cpp
// FUNCTION: 0x004319A0
void Owner::FUN_004319A0(int a, int b, int c, int d, int e, int f)
{
    FeslDateTime date;
    date.FUN_0041D9F0(a, b, c, d, e, f);
    __int64 value = date.ToTime64() - FUN_00420D40();
    unkA0 = value;
}

// From src/ThirdParty_Fesl/0x00431A10_FUN_00431A10.cpp
// FUNCTION: 0x00431A10
int __fastcall FUN_00431A10(void *param)
{
    int value = *(int *)((char *)param + 4);
    if (value != 0)
    {
        value = *(int *)((char *)value + 0x7c);
        value += 0x10;
        if (value != 0)
            return value + 0x44a;
    }
    return 0;
}

#pragma inline_depth(0)
// Verify the out-of-line key methods used by this caller.
// FUNCTION: 0x00442230 Fesl::FeslUnknown_004424B0::`scalar deleting destructor'
// FUNCTION: 0x004424B0 Fesl::FeslUnknown_004424B0::FeslUnknown_004424B0
// FUNCTION: 0x004424E0 Fesl::FeslUnknown_004424B0::~FeslUnknown_004424B0

// FUNCTION: 0x00431A30
void FUN_00431A30::run(const char *name, int a, int b, int c)
{
    CopyName(unk84, name);
    typedef Fesl::FeslUnknown_004424B0 Key;
    union {
        __int64 alignment;
        unsigned words[sizeof(Key) / sizeof(unsigned)];
    } storage;
    Key *key = reinterpret_cast<Key *>(storage.words);
    // VC8 allows explicit construction in this aligned local storage.
    key->Key::FeslUnknown_004424B0(0, 0);
    Forward(DAT_00C1D9E4, key, b, c, a);
    key->Key::~Key();
    _ReadWriteBarrier();
}
#pragma inline_depth()

// From src/ThirdParty_Fesl/0x00431AB0_FUN_00431AB0.cpp
// FUNCTION: 0x00431AB0
void FeslObj::Run()
{
    int list[10] = {7, 8, 9, 10, 11, 12, 13, 14, 15, -1};
    for (int i = 0; list[i] != -1; i++)
    {
        if (mid->state == list[i])
        {
            if (inner->mode == 1)
            {
                Notify(0x10, 0);
                return;
            }
            Notify(0x12, 0);
            return;
        }
    }
}

// From src/ThirdParty_Fesl/0x00431B50_FUN_00431B50.cpp
// FUNCTION: 0x00431B50
NamedItem *NamedList::FindByName(const char *name)
{
    for (unsigned int i = 0; i < GetCount(); i++)
    {
        NamedItem *item = GetAt(i);
        if (strcmp(item->name, name) == 0)
            return item;
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x00432490_FUN_00432490.cpp
// Forwards to virtual slot 7 of the target when the inner object exists.
// FUNCTION: 0x00432490
void FeslOuter::FUN_00432490()
{
    FeslInner *p = inner;
    if (p != 0)
        p->target->v7();
}

// From src/ThirdParty_Fesl/0x00432B80_FUN_00432B80.cpp
// Clears a pending text field or sends a request based on the pending flags.
// FUNCTION: 0x00432B80
void FeslContext::FUN_00432B80()
{
    if (flag18)
    {
        strncpy(client->holder->data->text, "", 128);
        flag18 = 0;
        vf4c();
    }
    else if (flag19)
    {
        Request r;
        r.d = value;
        r.a = 0;
        r.b = 0;
        r.c = 0;
        r.e = 1;
        client->Send(0x12, &r);
    }
    else
    {
        client->Send(7, 0);
    }
}

// From src/ThirdParty_Fesl/0x00433270_FUN_00433270.cpp
// FUNCTION: 0x00433270
void FeslBuffer::FUN_00433270(const char *first, const char *last)
{
    unsigned count = (unsigned)(last - first) + 1;
    if (count > 1)
    {
        begin = (char *)((FeslAllocator *)((char *)this + 12))->FUN_0041CE80(count, 0);
        current = begin;
        end = begin + count;
    }
    else
    {
        begin = &DAT_00C1DA14;
        current = &DAT_00C1DA14;
        end = &DAT_00C1DA15;
    }
    char *dst = begin;
    memmove(dst, first, (unsigned)(last - first));
    current = dst + (last - first);
    *current = 0;
}

// From src/ThirdParty_Fesl/0x004337B0_FUN_004337B0.cpp
// FUNCTION: 0x004337B0 FeslUnknown_004337B0::`scalar deleting destructor'
