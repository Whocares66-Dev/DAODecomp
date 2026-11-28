#pragma pointers_to_members(full_generality, multiple_inheritance)
struct FUN_00435480_Class;
typedef void (FUN_00435480_Class::*MemberCallback)();
struct FUN_00424420_Type
{
    int data[16];
    FUN_00424420_Type();
    void Init();
};
struct FUN_004244C0_Class
{
    void Init();
};
struct Result
{
    void FUN_00433700(FUN_00424420_Type *, void *, MemberCallback, int, int);
};
struct Scheduler
{
    virtual Result *Run();
};
struct Provider;
struct Service
{
    virtual void f0();
    virtual Scheduler *GetScheduler();
    char pad[0x68];
    Provider *provider;
};
struct Provider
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
    virtual void f3c();
    virtual void f40();
    virtual void f44();
    virtual void f48();
    virtual void f4c();
    virtual void f50();
    virtual void f54();
    virtual void f58();
    virtual void f5c();
    virtual void f60();
    virtual void f64();
    virtual void f68();
    virtual void f6c();
    virtual void f70();
    virtual void f74();
    virtual void f78();
    virtual void f7c();
    virtual void f80();
    virtual void f84();
    virtual void f88();
    virtual void f8c();
    virtual void Make(FUN_00424420_Type *, void *, void *, void *, int, int);
};
struct FUN_004380E0_Class
{
    int data[16];
    void FUN_004380E0(void (*)(), int, int, int);
};
struct Context
{
    char pad0[0x30];
    FUN_004380E0_Class fallback;
    FUN_004380E0_Class *other;
    char pad74[12];
    Service *service;
    __forceinline FUN_004380E0_Class *GetEvent()
    {
        return other ? other : &fallback;
    }
};
void FUN_00437BA0();
struct FUN_00435480_Class
{
    char pad0[4];
    Context *context;
    char pad8[0x10];
    char unk18[0x80];
    char unk98[0x20];
    char unkB8[1];
    void FUN_00435480(int);
    void FUN_00434480();
};
__forceinline void Schedule(Scheduler *scheduler, FUN_00424420_Type *local, void *self, MemberCallback cb, int flags,
                            int timeout)
{
    scheduler->Run()->FUN_00433700(local, self, cb, flags, timeout);
}

#pragma pointers_to_members(full_generality, multiple_inheritance)
extern int DAT_00AE19D0;
typedef struct
{
    void *unk00;
    int unk04;
    short unk08;
    short pad0a;
    unsigned char *unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    unsigned char unk2c;
    char pad2d, pad2e, pad2f;
    int unk30;
    int unk34;
    int unk38;
    unsigned char unk3c;
    void *FUN_00424460(unsigned char *p, int value);
    void FUN_004244C0();
} FeslFields;

struct Mgr;
typedef void (Mgr::*Callback)();
struct Res
{
    void FUN_00433700(FeslFields *obj, void *self, Callback cb, int b, int c);
};
struct Sink
{
    virtual Res *Run();
};
struct Mid
{
    virtual void v0();
    virtual Sink *GetSink();
};
struct Slot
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
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void Put(FeslFields *o, int p);
};
struct Holder : Mid
{
    char pad[0x6c - 4];
    Slot *slot;
    char pad2[0x80 - 0x70];
};
struct Mgr2
{
    int unk00;
    struct Mgr3 *hd;
};
struct Mgr3
{
    char pad[0x80];
    Holder *h;
};
struct Mgr
{
    int unk00;
    Mgr3 *owner;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    void FUN_004358F0(int param);
    void FUN_00434A70();
};

struct B16
{
    int a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p;
};
struct B64
{
    B16 a, b, c, d;
};
struct Buf
{
    B64 x;
};

namespace Physics
{
class MemoryReadStream
{
  public:
    void vfunction8(const char *);
};
} // namespace Physics
struct FeslStorage
{
    char *begin;
    char *end;
    char *capacity;
    Physics::MemoryReadStream alloc;
    FeslStorage *FUN_0042A250(char *, char *);
};
struct List
{
    FeslStorage **first;
    FeslStorage **last;
    FeslStorage **end;
    Physics::MemoryReadStream alloc;
    void FUN_00434ED0(FeslStorage **, FeslStorage **);
};
void __fastcall FUN_00433890(List **);
extern char DAT_00C1DA14[];
extern char DAT_00C1DA15[];

struct FeslInterface
{
    virtual void unk00();
    virtual void unk04(__int64, int);
};
struct FeslObject
{
    int unk00;
    FeslInterface *unk04;
    void FUN_00436AA0(unsigned short value);
};

#include <string.h>
#include "Fesl/Allocator.h"

struct FeslBuffer
{
    char value;
    void FUN_00437540(const char *source);
};

namespace Fesl
{
struct Block
{
    int x[8];
};
class FeslDate
{
  public:
    virtual ~FeslDate();
    unsigned char a, b;
    unsigned short c;
    FeslDate(const FeslDate &o) : a(o.a), b(o.b), c(o.c)
    {
    }
};
class FeslDateTime : public FeslDate
{
  public:
    unsigned char d, e, f;
    int g;
    Block h, i;
    __forceinline FeslDateTime(const FeslDateTime &o) : FeslDate(o), d(o.d), e(o.e), f(o.f), g(o.g), h(o.h), i(o.i)
    {
    }
};
} // namespace Fesl

// From src/ThirdParty_Fesl/0x00435480_FUN_00435480.cpp
// Builds and schedules a request, or reports a missing argument.
// FUNCTION: 0x00435480
void FUN_00435480_Class::FUN_00435480(int arg)
{
    if (arg)
    {
        FUN_00424420_Type local;
        if (unkB8[0])
            context->service->provider->Make(&local, 0, 0, unkB8, arg, 0);
        else
            context->service->provider->Make(&local, unk18, unk98, 0, arg, 0);
        Schedule(context->service->GetScheduler(), &local, this, &FUN_00435480_Class::FUN_00434480, 0, 10000);
        ((FUN_004244C0_Class *)&local)->Init();
    }
    else
    {
        context->GetEvent()->FUN_004380E0(FUN_00437BA0, 0x15, 0, 0);
    }
}

// From src/ThirdParty_Fesl/0x004358F0_FUN_004358F0.cpp
// Initializes request fields, dispatches the request, and saves its handle.
// FUNCTION: 0x004358F0
void Mgr::FUN_004358F0(int param)
{
    if (unk1c == 0)
    {
        FeslFields f;
        Buf buf;
        f.FUN_00424460((unsigned char *)&buf, 0x100);
        owner->h->slot->Put(&f, param);
        Callback cb = &Mgr::FUN_00434A70;
        int zero = 0;
        Sink *s = owner->h->GetSink();
        s->Run()->FUN_00433700(&f, this, cb, zero, 10000);
        unk1c = f.unk24;
        f.FUN_004244C0();
    }
}

// From src/ThirdParty_Fesl/0x004361C0_FUN_004361C0.cpp
// Copies a string into a newly allocated entry and appends it to the list.
// FUNCTION: 0x004361C0
void __fastcall FUN_004361C0(List **self, int unused, FeslStorage *source)
{
    if (!*self)
    {
        FUN_00433890(self);
        if (!*self)
        {
            List *newList = (List *)Fesl::Allocator::GetInstance()->vf07_Allocate(16, 0);
            *self = newList;
            if (newList)
            {
                newList->first = 0;
                newList->last = 0;
                newList->end = 0;
                newList->alloc.vfunction8("EASTL vector");
            }
        }
    }
    FeslStorage *entry = (FeslStorage *)Fesl::Allocator::GetInstance()->vf07_Allocate(16, 0);
    FeslStorage *volatile copy = entry;
    if (entry)
    {
        entry->begin = 0;
        entry->end = 0;
        entry->capacity = 0;
        entry->alloc.vfunction8("EASTL basic_string");
        entry->begin = DAT_00C1DA14;
        entry->end = DAT_00C1DA14;
        entry->capacity = DAT_00C1DA15;
    }
    if (source != entry)
        entry->FUN_0042A250(source->begin, source->end);
    List *list = *self;
    if (list->last < list->end)
    {
        FeslStorage **p = list->last++;
        if (p)
            *p = entry;
    }
    else
    {
        list->FUN_00434ED0(list->last, (FeslStorage **)&copy);
    }
}

// From src/ThirdParty_Fesl/0x00436AA0_FUN_00436AA0.cpp
// Forwards a 16-bit value to the interface at offset 4.
// FUNCTION: 0x00436AA0
void FeslObject::FUN_00436AA0(unsigned short value)
{
    unk04->unk04(value, 2);
}

// From src/ThirdParty_Fesl/0x00437540_FUN_00437540.cpp
// FUNCTION: 0x00437540
void FeslBuffer::FUN_00437540(const char *source)
{
    if (source == 0)
    {
        value = 0;
        return;
    }
    strncpy(&value, source, 0x20);
}

// From src/ThirdParty_Fesl/0x00437A50_FUN_00437A50.cpp
// Copies a prefix, date and time fields, and two trailing blocks.
// FUNCTION: 0x00437A50
void *__fastcall FUN_00437A50(void *dst, int, const void *src)
{
    int *a = (int *)dst;
    const int *b = (const int *)src;
    a[0] = b[0];
    a[1] = b[1];
    a[2] = b[2];
    a[3] = b[3];
    ((Fesl::FeslDateTime *)(a + 4))->FeslDateTime::FeslDateTime(*(const Fesl::FeslDateTime *)(b + 4));
    return dst;
}
