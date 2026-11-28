// FLAGS: /O2 /Ob1 /Oy /Gy /GF /MT /GR
#include <stdlib.h>
#include <stdio.h>
#include "Physics/IPhysicsTriggerReport.h"
#include "Physics/ISimulatable.h"
#include <string.h>
#include "Fesl/Allocator.h"

void operator delete(void *) throw();

struct ServiceHubImpl;
struct TitleParameters
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual int f12();
};
struct Provider
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual TitleParameters *f5();
};
extern Provider *DAT_00C1DA08;
struct FeslAllocator
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void *alloc(int, int);
};
extern FeslAllocator *DAT_00C1D9E0;
struct FeslObject
{
    virtual void f0();
    virtual void f1(void *);
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6(int);
};
FeslObject *FUN_00426D60(int);
void *FUN_00428400(int);
extern int DAT_00BF1DDC;
struct TransactorImpl
{
    char pad[0x24];
    FeslObject *unk24;
    void *transactionTransport;
    TransactorImpl(ServiceHubImpl *);
};
struct ServiceHubImpl
{
    char pad0[4];
    void *unk4;
    void *services[16];
    char pad48[0x94];
    FeslObject *unkDC;
    TransactorImpl *unkE0;
    void FUN_00430000();
};
// Initializes the transactor and registers its service interfaces.

struct Param
{
    int unk0;
};
class Owner
{
  public:
    char pad0[0x10];
    int unk10;
    Param *FUN_00425020(int);
    Param *FUN_0042FC80();
    bool FUN_00424CE0(void *, Param *);
    void FUN_00425060(Param *);
    bool FUN_004303C0(void *, int);
};
// Finds or acquires an entry and processes it.

struct Item
{
    unsigned identifier;
    int unk4;
    char pad8[0x48];
    unsigned unk50;
    int unk54;
    int unk58;
};
struct Request
{
    char pad0[0x1c];
    int unk1c;
    int unk20;
    unsigned unk24;
    int unk28;
};
struct Clock;
struct ClockVtable
{
    void *f0;
    void *f4;
    unsigned(__thiscall *time)(Clock *);
};
struct Clock
{
    ClockVtable *vtable;
};
struct Handler
{
    virtual void f0();
    virtual int get();
};
struct Service
{
    virtual void f0();
    virtual void add(Request *, unsigned);
    virtual void f8();
    virtual void fc();
    virtual void f10();
    virtual int make(int, Request *);
    virtual int start(Request *, int, int);
};
struct FeslLogger;
struct LoggerVtable
{
    void *pad[9];
    int(__thiscall *send)(FeslLogger *, Request *, int);
};
struct FeslLogger
{
    LoggerVtable *vtable;
};
extern Clock PTR_PTR_00bf1dd4;
extern FeslLogger *PTR_DAT_00bf1dec;
extern int DAT_00c1d9e4;
extern unsigned DAT_00c1da1c;
extern void *DAT_00c1da18;
extern "C" void *DAT_00ae16d4[];
void __cdecl FUN_00ad5350();
struct Manager
{
    char pad0[0x1c];
    unsigned unk1c;
    int submittedTransactionCount;
    int unk24;
    Service *transactionTransport;
    char pad2c[0x3394];
    Handler *unk33c0;
    Item *FUN_0042FC80();
    int FUN_0042FB90(Request *, const char *);
    int FUN_00430720(Request *);
};
// Starts a request and records its transaction and deadline.

void __cdecl operator delete(void *) throw();

namespace Physics
{
}

struct FUN_0041FDE0_context
{
    bool FUN_0041FDE0(const char *, char *, int);
    __int64 FUN_00424630(const char *, int, int);
};
struct FUN_00431280_context
{
    FUN_0041FDE0_context *unk0;
    char unk4[128];
    int unk84;
    __int64 unk88;
    char unk90[1024];
    char unk490[128];
    FUN_00431280_context(FUN_0041FDE0_context *);
};
// Reads login-related fields from the supplied message.

struct Buffer
{
    char data[0x440];
    char *Copy(const char *source);
};

// Copies the first 0x400 bytes and then the trailing 0x40-byte region.

namespace Fesl
{
struct FeslDate
{
    int unk4, unk8, unkC;
    FeslDate();
};
} // namespace Fesl
struct Thing
{
    int pad0[0x148 / 4];
    Fesl::FeslDate date;
    Thing();
};

class FeslTextOwner
{
  public:
    int pad[0x49];
    void SetText(const char *s);
};
char *__cdecl strncpy(char *dst, const char *src, size_t count);

struct Data
{
    char pad[0x40];
    char **unk40;
    int unk44;
    void FUN_00431710(const char **strings, int count);
};
// Frees existing strings and copies up to four input strings.

struct FeslInner_00431820
{
    char pad00[0x74];
    int unk74;
};

struct FeslUnknown_00431820
{
    int unk00;
    FeslInner_00431820 *inner;

    int FUN_00431820();
};

struct FeslInner_00431830
{
    char pad00[0x78];
    int unk78;
};

struct FeslUnknown_00431830
{
    int unk00;
    FeslInner_00431830 *inner;

    int FUN_00431830();
};

struct FeslSub_00431850
{
    char pad00[0x10];
    int unk10;
};

struct FeslInner_00431850
{
    char pad00[0x7C];
    FeslSub_00431850 *unk7C;
};

struct FeslUnknown_00431850
{
    int unk00;
    FeslInner_00431850 *inner;

    int *FUN_00431850();
};

namespace Fesl
{
class FeslUnknown_0042C430
{
  public:
    virtual void vf00();
    virtual void FUN_00431AA0(unsigned key, int arg);
    void FUN_0042C430(unsigned key, int arg);
};
} // namespace Fesl

// Candidate for 0x00431F40 FUN_00431F40. Check: python tools/daocheck.py <this
// file>

namespace DirtySDK
{
int __cdecl NetConnStatus(int selector, int value, void *buffer, int length);
int __cdecl NetConnShutdown(int flags);
} // namespace DirtySDK

struct FeslInner
{
    char pad0[0x12c];
    unsigned char flags12c;
};

struct FeslOuter
{
    int unk0;
    FeslInner *unk4;
};

// Forwards a callback registration: FUN_00438090 on the receiver (+0x70 if set,
// else the sub-object at +0x30), with FUN_004320a0 and a word from the +0x7c
// block.

void FUN_004320a0();

struct CallTarget
{
    void FUN_00438090(void (*cb)(), int arg);
};

struct Holder7C
{
    int unk0;
    int unk4;
    int unk8;
};

struct Mid
{
    char pad0[0x30];
    char sub30[0x40];
    CallTarget *unk70;
    char pad74[0x8];
    Holder7C *unk7c;
};

struct Wrap
{
    int pad0;
    Mid *mid;
};

struct FeslContainer
{
    int pad0[19];
    int *first;
    int *last;
    void Remove(int value);
};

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

// Scalar deleting destructor of a 0x18-byte Fesl class (vftable 0x00AE4EF8).
class FeslUnknown_00433490 : public FeslUnknown_004311C0
{
  public:
    FeslUnknown_00433490();
    virtual ~FeslUnknown_00433490() throw()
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
    int unk14;
};

FeslUnknown_00433490::FeslUnknown_00433490()
{
}

#pragma pointers_to_members(full_generality, multiple_inheritance)
class OnlineFeatures;
typedef void (OnlineFeatures::*MemberCallback)(void *, int);

struct FeslFields;
struct Callback;
void FUN_00431FA0(Callback *, void *, int);

struct Payload
{
    unsigned words[4];
};
struct Callback
{
    void (*fn)(Callback *, void *, int);
    OnlineFeatures *context;
    Payload payload;
    __forceinline Callback(OnlineFeatures *p, MemberCallback method)
    {
        context = p;
        memset(&payload, 0, sizeof(payload));
        Payload source;
        memcpy(&source, &method, sizeof(method));
        source.words[2] = payload.words[2];
        source.words[3] = payload.words[3];
        fn = FUN_00431FA0;
        memcpy(&payload, &source, sizeof(payload));
    }
};

struct FUN_00433700_Class
{
    virtual void unk0();
    virtual void unk4();
    virtual void invoke(FeslFields *, const Callback &, int, int);
    void FUN_00433700(FeslFields *, OnlineFeatures *, MemberCallback, int, int);
};

struct Target
{
    void FUN_00433800();
};
struct Object
{
    int pad;
    Target target;
};
struct Holder
{
    Object *next;
};
struct Inner
{
    int pad[31];
    Holder *value;
};
struct Outer
{
    int pad;
    Inner *value;
    void FUN_00433870(int);
};

// Constructor of a Fesl class (name not known yet): stores its vftable, the
// owner pointer, two stream sub-objects with their buffers, two FeslDateTime
// members, then points the owner back at the first stream.

namespace Physics
{
class MemoryReadStream
{
  public:
    void *unk0;
    void *unk4;
    void vfunction8(void *p);
};
} // namespace Physics

// Stand-in from the matched Fesl_Buffer::Reset (0x00442DD0).
class Fesl_Buffer
{
  public:
    void *unk0;                       // +0x0
    void *unk4;                       // +0x4
    void *unk8;                       // +0x8
    Physics::MemoryReadStream stream; // +0xc
    unsigned char buf[0x20];          // +0x14
    Fesl_Buffer *Reset();
};

namespace Fesl
{
class FeslDateData
{
  public:
    FeslDateData()
    {
        unk4 = 1;
        unk5 = 1;
        unk8 = 0;
        unk6 = 0x7b2;
    }
    unsigned char unk4, unk5;
    unsigned short unk6;
    unsigned char unk8, unk9, unkA;
};
class FeslDateTime : public FeslDateData
{
  public:
    FeslDateTime();
};
} // namespace Fesl

// Stand-in for the object that receives a pointer to the first stream at +0x70.
class FeslOwner
{
  public:
    char pad0[0x70];
    class FeslStream *stream70;
};

// A stream: vftable, a buffer at +4 (reset on construction), two zeroed ints at
// +0x38/+0x3c.
class FeslStream
{
  public:
    virtual void vfunction0();
    Fesl_Buffer buffer; // +0x4
    int unk38;          // +0x38
    int unk3C;          // +0x3c
    FeslStream()
    {
        buffer.Reset();
        unk38 = 0;
        unk3C = 0;
    }
};

class FeslHolder
{
  public:
    FeslHolder(FeslOwner *owner);
    virtual void vfunction0();
    FeslOwner *owner;         // +0x4
    FeslStream stream1;       // +0x8
    FeslStream stream2;       // +0x48
    Fesl::FeslDateTime date1; // +0x88
    char pad94[4];            // +0x90
    Fesl::FeslDateTime date2; // +0x94
};

// Candidate for 0x00433A80 FUN_00433A80. Check: python tools/daocheck.py <this
// file>

struct FeslIndexTable
{
    int *items;
};

struct FeslIndexOwner
{
    int pad0;
    FeslIndexTable *table;

    int GetItem(int index);
};

struct FeslTarget
{
    void FUN_00433B10(int a, int b, int c, int d);
};

struct FeslWrapper
{
    int unk0;
    FeslTarget *target;
    void FUN_00433E30(int a, int b, int c, int d);
};

struct FeslArray_00433E40
{
    int **begin;
    int **end;
};

struct FeslUnknown_00433E40
{
    int unk00;
    FeslArray_00433E40 *array;

    int FUN_00433E40();
};

// Candidate for 0x00433E60 FUN_00433E60. Check: python tools/daocheck.py <this
// file>

struct FeslArrayOwner
{
    int **items; // first member: array of pointers
};

struct FeslLookup
{
    int unk0;
    FeslArrayOwner *owner; // at +4
    int Get(int index);
};

// Scalar deleting destructor of FeslUnknown_00433E80 (base vftable 0x00AE4B64,
// custom FESL::Free operator delete).

namespace FESL
{
void __cdecl Free(void *p, unsigned int size);
}

struct FeslBase_00AE4B64
{
    virtual void FUN_00433E40() = 0;
    virtual void FUN_00433A80() = 0;
    virtual void FUN_00431BC0() = 0;
    virtual void FUN_00431C20() = 0;
    virtual void FUN_00435C60() = 0;
    virtual ~FeslBase_00AE4B64()
    {
    }
    static void operator delete(void *p, size_t size)
    {
        FESL::Free(p, size);
    }
};

struct FeslArrayHolder_00433800
{
    void FUN_00433800();
    __forceinline ~FeslArrayHolder_00433800()
    {
        FUN_00433800();
    }
    void *array;
};

struct FeslUnknown_00433E80 : FeslBase_00AE4B64, FeslArrayHolder_00433800
{
    FeslUnknown_00433E80()
    {
    }
    virtual void FUN_00433E40(); // 0x00433E40
    virtual void FUN_00433A80(); // 0x00433A80
    virtual void FUN_00431BC0(); // 0x00431BC0
    virtual void FUN_00431C20(); // 0x00431C20
    virtual void FUN_00435C60(); // 0x00435C60
};

// From src/ThirdParty_Fesl/0x00430000_FUN_00430000.cpp
// FUNCTION: 0x00430000
void ServiceHubImpl::FUN_00430000()
{
    if (unk4)
        return;
    unk4 = FUN_00428400((int)this);
    unkDC = FUN_00426D60(DAT_00C1DA08->f5()->f12());
    unkDC->f6(0);
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    void *mem = DAT_00C1D9E0 ? DAT_00C1D9E0->alloc(0x36d0, 0) : malloc(0x36d0);
    TransactorImpl *p = mem ? &((TransactorImpl *)mem)->TransactorImpl::TransactorImpl(this) : 0;
    unkE0 = p;
    unkDC->f1(p ? (char *)p + 4 : 0);
    unkE0->unk24 = unkDC;
    unkE0->transactionTransport = &DAT_00BF1DDC;
    void *service = unkE0 ? (char *)unkE0 + 8 : 0;
    for (int i = 0; i < 16; ++i)
    {
        if (!services[i])
        {
            services[i] = service;
            return;
        }
    }
}

// From src/ThirdParty_Fesl/0x004303C0_FUN_004303C0.cpp
// FUNCTION: 0x004303C0
bool Owner::FUN_004303C0(void *arg, int key)
{
    Param *entry;
    if (key)
        entry = FUN_00425020(key);
    else if (unk10)
        entry = FUN_00425020(unk10);
    else
    {
        entry = FUN_0042FC80();
        if (entry)
            unk10 = entry->unk0;
    }
    if (entry)
    {
        if (FUN_00424CE0(arg, entry))
            FUN_00425060(entry);
        return true;
    }
    return false;
}

// From src/ThirdParty_Fesl/0x00430720_FUN_00430720.cpp
// FUNCTION: 0x00430720
int Manager::FUN_00430720(Request *req)
{
    if (req->unk20)
        return -103;
    int kind = req->unk28;
    if (kind != unk33c0->get())
        return -105;
    Item *item = FUN_0042FC80();
    unsigned deadline = PTR_PTR_00bf1dd4.vtable->time(&PTR_PTR_00bf1dd4) + 10000;
    item->unk50 = deadline;
    if (!unk1c || deadline < unk1c)
        unk1c = deadline;
    item->unk4 = 1;
    transactionTransport->add(req, item->identifier);
    req->unk24 = item->identifier;
    req->unk1c = transactionTransport->start(req, 1, 0);
    volatile int result = 0;
    if (!(DAT_00c1da1c & 1))
    {
        DAT_00c1da1c |= 1;
        DAT_00c1da18 = DAT_00ae16d4;
        atexit(FUN_00ad5350);
    }
    FeslLogger *log = PTR_DAT_00bf1dec;
    int(__thiscall * *send)(FeslLogger *, Request *, int) = &log->vtable->send;
    int value = transactionTransport->make(DAT_00c1d9e4, req);
    item->unk58 = (*send)(log, req, value);
    if (!item->unk58)
        return FUN_0042FB90(req, "->O");
    ++submittedTransactionCount;
    return result;
}

// From src/ThirdParty_Fesl/0x00431160_FUN_00431160.cpp
// FUNCTION: 0x00431160
Physics::IPhysicsTriggerReport *Physics::IPhysicsTriggerReport::DeletingDestructor(unsigned char flags)
{
    this->IPhysicsTriggerReport::~IPhysicsTriggerReport();
    if (flags & 1)
    {
        operator delete(this);
    }
    return this;
}

// From src/ThirdParty_Fesl/0x004311A0_FUN_004311A0.cpp
// FUNCTION: 0x004311A0
Physics::ISimulatable *Physics::ISimulatable::DeletingDestructor(unsigned char flags)
{
    this->ISimulatable::~ISimulatable();
    if (flags & 1)
    {
        operator delete(this);
    }
    return this;
}

// From src/ThirdParty_Fesl/0x004311F0_FUN_004311F0.cpp
// FUNCTION: 0x004311F0
void *__fastcall FUN_004311F0(char *self, void *, const char *other)
{
    const char *src = other + 4;
    char *dst = self + 4;
    if (src == 0)
        *dst = 0;
    else
        strncpy(dst, src, 0x80);
    src = other + 0x84;
    dst = self + 0x84;
    if (src == 0)
        *dst = 0;
    else
        strncpy(dst, src, 0x20);
    src = other + 0xa4;
    dst = self + 0xa4;
    if (src == 0)
        *dst = 0;
    else
        strncpy(dst, src, 0x400);
    self[0x4a4] = other[0x4a4];
    return self;
}

// From src/ThirdParty_Fesl/0x00431280_FUN_00431280.cpp
// FUNCTION: 0x00431280
FUN_00431280_context::FUN_00431280_context(FUN_0041FDE0_context *p)
{
    unk0 = p;
    unk0->FUN_0041FDE0("lkey", unk4, 128);
    unk88 = unk0->FUN_00424630("userId", 0, 0);
    if (!unk0->FUN_0041FDE0("encryptedLoginInfo", unk90, 1024))
        unk90[0] = 0;
    unk0->FUN_0041FDE0("nuid", unk490, 128);
}

// From src/ThirdParty_Fesl/0x00431300_FUN_00431300.cpp
// FUNCTION: 0x00431300
char *Buffer::Copy(const char *source)
{
    if (source == 0)
    {
        data[0] = 0;
    }
    else
    {
        strncpy(data, source, 0x400);
    }

    const char *tail = (const char *)((unsigned int)source + 0x400);
    char *destination = data + 0x400;
    if (tail == 0)
    {
        *destination = 0;
        return data;
    }

    strncpy(destination, tail, 0x40);
    return data;
}

// From src/ThirdParty_Fesl/0x00431350_FUN_00431350.cpp
// FUNCTION: 0x00431350
Thing::Thing()
{
    Thing *p = this;
    unsigned char *b = (unsigned char *)p;
    b[0x33c] = 0;
    b[0x33d] = 0;
    b[0] = 0;
    b[0x80] = 0;
    b[0xa0] = 0;
    b[0x120] = 0;
    b[0x124] = 0;
    b[0x128] = 0;
    b[0x150] = 0;
    b[0x183] = 0;
    b[0x1b6] = 0;
    b[0x236] = 0;
    b[0x2b6] = 0;
    b[0x2f6] = 0;
    *(int *)(b + 0x338) = 1;
}

// From src/ThirdParty_Fesl/0x004316E0_FUN_004316E0.cpp
// FUNCTION: 0x004316E0
void FeslTextOwner::SetText(const char *s)
{
    char *dst = (char *)((int)this + 0x124);
    if (s == 0)
    {
        *dst = '\0';
        return;
    }
    strncpy(dst, s, 4);
}

// From src/ThirdParty_Fesl/0x00431710_FUN_00431710.cpp
// FUNCTION: 0x00431710
void Data::FUN_00431710(const char **strings, int count)
{
    Data *self = this;
    int i = 0;
    int zero = i;
    if (self->unk44 > i)
    {
        for (int j = i; j < self->unk44; ++j)
            Fesl::Allocator::GetInstance()->vf08_Free(self->unk40[j], zero);
        Fesl::Allocator::GetInstance()->vf08_Free(self->unk40, 2);
        self->unk40 = (char **)zero;
        self->unk44 = zero;
    }
    if (count > i)
    {
        if (count > 4)
            count = 4;
        self->unk40 = (char **)Fesl::Allocator::GetInstance()->vf07_Allocate(count * 4, zero);
        for (; i < count; ++i)
        {
            const char *s = strings[i];
            char *p;
            if (!s)
                p = 0;
            else
            {
                unsigned len = (unsigned)strlen(s);
                p = (char *)Fesl::Allocator::GetInstance()->vf07_Allocate(len + 1, 0);
                strcpy(p, s);
            }
            self->unk40[i] = p;
        }
        self->unk44 = count;
    }
}

// From src/ThirdParty_Fesl/0x00431810_FUN_00431810.cpp
// FUNCTION: 0x00431810
unsigned int __fastcall FUN_00431810(void *param_1)
{
    void *value = *(void **)((char *)param_1 + 4);
    if (value == 0)
        return 0;
    return *(unsigned int *)((char *)value + 0x130);
}

// From src/ThirdParty_Fesl/0x00431820_FUN_00431820.cpp
// Returns inner->unk74 when inner at +0x04 is non-null, else 0.
// FUNCTION: 0x00431820
int FeslUnknown_00431820::FUN_00431820()
{
    if (inner != 0)
    {
        return inner->unk74;
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x00431830_FUN_00431830.cpp
// Returns inner->unk78 when inner at +0x04 is non-null, else 0.
// FUNCTION: 0x00431830
int FeslUnknown_00431830::FUN_00431830()
{
    if (inner != 0)
    {
        return inner->unk78;
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x00431850_FUN_00431850.cpp
// Returns &inner->unk7C->unk10 when inner at +0x04 is non-null, else 0.
// FUNCTION: 0x00431850
int *FeslUnknown_00431850::FUN_00431850()
{
    if (inner != 0)
    {
        return &inner->unk7C->unk10;
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x00431AA0_FUN_00431AA0.cpp
// Virtual thunk forwarding to FeslUnknown_0042C430::FUN_0042C430.
// FUNCTION: 0x00431AA0
void Fesl::FeslUnknown_0042C430::FUN_00431AA0(unsigned key, int arg)
{
    FUN_0042C430(key, arg);
}

// From src/ThirdParty_Fesl/0x00431F40_FUN_00431F40.cpp
// Shuts down the DirtySDK connection unless the flag at +0x12c of the inner
// object is set.
// FUNCTION: 0x00431F40
void __fastcall FUN_00431F40(FeslOuter *self)
{
    if ((self->unk4->flags12c & 1) == 0)
    {
        int status = DirtySDK::NetConnStatus(0x6f70656e, 0, 0, 0);
        if (status != 0)
        {
            DirtySDK::NetConnShutdown(0);
        }
    }
}

// From src/ThirdParty_Fesl/0x00432C50_FUN_00432C50.cpp
// FUNCTION: 0x00432C50
void __fastcall FUN_00432c50(Wrap *p)
{
    Mid *m = p->mid;
    int v = m->unk7c->unk8;
    CallTarget *t = m->unk70;
    if (t == 0)
    {
        t = (CallTarget *)m->sub30;
    }
    t->FUN_00438090(FUN_004320a0, v);
}

// From src/ThirdParty_Fesl/0x00433310_FUN_00433310.cpp
// Removes a matching value from the container's first slot.
// FUNCTION: 0x00433310
void FeslContainer::Remove(int value)
{
    if (value != 0)
    {
        int *p = first;
        if (p != last)
        {
            for (;;)
            {
                if (*p == value)
                    break;
                ++p;
                if (p != last)
                    continue;
                else
                    return;
            }
            *p = 0;
        }
    }
}

// From src/ThirdParty_Fesl/0x00433490_FUN_00433490.cpp
// FUNCTION: 0x00433490 FeslUnknown_00433490::`scalar deleting destructor'

// From src/ThirdParty_Fesl/0x00433700_FUN_00433700.cpp
// Wraps the context and member callback and forwards the request to virtual
// slot 2.
// FUNCTION: 0x00433700
void FUN_00433700_Class::FUN_00433700(FeslFields *request, OnlineFeatures *context, MemberCallback method, int flags,
                                      int timeout)
{
    Callback callback(context, method);
    invoke(request, callback, flags, timeout);
}

// From src/ThirdParty_Fesl/0x00433870_FUN_00433870.cpp
// FUNCTION: 0x00433870
void Outer::FUN_00433870(int)
{
    value->value->next->target.FUN_00433800();
}

// From src/ThirdParty_Fesl/0x00433970_FUN_00433970.cpp
// FUNCTION: 0x00433970
FeslHolder::FeslHolder(FeslOwner *p) : owner(p)
{
    if (owner != 0)
    {
        owner->stream70 = &stream1;
    }
}

// From src/ThirdParty_Fesl/0x004339E0_FUN_004339E0.cpp
// FUNCTION: 0x004339E0
__int64 __fastcall FUN_004339E0(void *param1)
{
    return *(__int64 *)((char *)param1 + 0xa0);
}

// From src/ThirdParty_Fesl/0x00433A80_FUN_00433A80.cpp
// FUNCTION: 0x00433A80
int FeslIndexOwner::GetItem(int index)
{
    return table->items[index];
}

// From src/ThirdParty_Fesl/0x00433E30_FUN_00433E30.cpp
// FUNCTION: 0x00433E30
void FeslWrapper::FUN_00433E30(int a, int b, int c, int d)
{
    if (target)
        target->FUN_00433B10(a, b, c, d);
}

// From src/ThirdParty_Fesl/0x00433E40_FUN_00433E40.cpp
// Returns element count (end - begin) of pointer array at +0x04 when non-null,
// else 0.
// FUNCTION: 0x00433E40
int FeslUnknown_00433E40::FUN_00433E40()
{
    FeslArray_00433E40 *a = array;
    if (a != 0)
    {
        return (int)(a->end - a->begin);
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x00433E60_FUN_00433E60.cpp
// FUNCTION: 0x00433E60
int FeslLookup::Get(int index)
{
    return *owner->items[index];
}

// From src/ThirdParty_Fesl/0x00433E80_FUN_00433E80.cpp
// Destroys secondary base at +4 via FUN_00433800, restores base vftable
// 0x00AE4B64, and calls FESL::Free(this, 8) if bit 0 is set.
// FUNCTION: 0x00433E80 FeslUnknown_00433E80::`scalar deleting destructor'
FeslUnknown_00433E80 *Emit_00433E80()
{
    return new FeslUnknown_00433E80;
}
