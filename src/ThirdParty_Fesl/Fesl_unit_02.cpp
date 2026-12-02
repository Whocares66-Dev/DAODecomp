struct TelemApiRef;
namespace DirtySDK
{
void TelemApiDestroy(TelemApiRef *);
}
struct FeslContainer
{
    void Remove(int);
};
extern FeslContainer *DAT_00C1DA20;
extern const int PTR_FUN_00AE1944, PTR_FUN_00AE1A8C, PTR_FUN_00AE199C, PTR_FUN_00AE1C50;
// These template tags identify observed interface vtables, not recovered class
// names.
template <const int &Table> struct FeslInterface;
template <> struct FeslInterface<PTR_FUN_00AE1944>
{
    virtual ~FeslInterface() throw()
    {
    }
};
template <> struct FeslInterface<PTR_FUN_00AE1A8C>
{
    virtual ~FeslInterface() throw()
    {
    }
    virtual void idle(unsigned) = 0;
};
template <> struct FeslInterface<PTR_FUN_00AE199C>
{
    virtual ~FeslInterface() throw()
    {
    }
    virtual void vf04() = 0;
};
struct FeslRegistry
{
    int unk0, unk4;
    FeslInterface<PTR_FUN_00AE1A8C> *listeners[16];
};
extern FeslRegistry *DAT_00C1D9E4;
template <const int &Table> struct FeslObject;
template <>
struct FeslObject<PTR_FUN_00AE1C50>
    : FeslInterface<PTR_FUN_00AE1944>, FeslInterface<PTR_FUN_00AE1A8C>, FeslInterface<PTR_FUN_00AE199C>
{
    virtual ~FeslObject() throw();
    virtual void idle(unsigned);
    virtual void vf04();
    TelemApiRef *unkC;
};
// Unregisters both interfaces and destroys the telemetry API instance.
// From src/ThirdParty_Fesl/0x0041E4B0_FUN_0041E4B0.cpp
// FUNCTION: 0x0041E4B0
FeslObject<PTR_FUN_00AE1C50>::~FeslObject() throw()
{
    FeslInterface<PTR_FUN_00AE1A8C> *listener = this;
    FeslInterface<PTR_FUN_00AE199C> *service = this;
    FeslRegistry *registry = DAT_00C1D9E4;
    int i = 0;
    do
    {
        if (registry->listeners[i] == listener)
        {
            registry->listeners[i] = 0;
            break;
        }
        ++i;
    } while (i < 16);
    DAT_00C1DA20->Remove((int)service);
    DirtySDK::TelemApiDestroy(unkC);
}

#include <stdio.h>
class TagFieldOwner
{
  public:
    const char *FUN_0041FC40(const char *);
    __int64 FUN_00424630(const char *, __int64);
};
namespace DirtySDK
{
int TagFieldGetNumber(const char *, int);
void TagFieldGetString(const char *, char *, int, const char *);
} // namespace DirtySDK
namespace Fesl
{
struct FeslU02FeslDateTime
{
    virtual ~FeslU02FeslDateTime();
    virtual void Set(const char *);
    int data[2];
};
} // namespace Fesl
struct FeslRecord
{
    __int64 ownerId;
    int ownerType;
    int unkC;
    char name[32];
    char groupName[32];
    Fesl::FeslU02FeslDateTime date, expireDate;
    int unk68, unk6C;
    char sourceType[32];
    __int64 sourceId;
};
struct FeslChunkFlag
{
    TagFieldOwner *owner;
    int index;
    bool FUN_00426790(FeslRecord *);
};
__forceinline bool ReadField(TagFieldOwner *owner, const char *key, char *dest)
{
    const char *field = owner->FUN_0041FC40(key);
    if (field)
    {
        DirtySDK::TagFieldGetString(field, dest, 32, "");
        return true;
    }
    dest[0] = 0;
    return false;
}
// Reads the next history record from its tag fields.
// From src/ThirdParty_Fesl/0x00426790_FUN_00426790.cpp
// FUNCTION: 0x00426790
bool FeslChunkFlag::FUN_00426790(FeslRecord *out)
{
    struct Buffer64
    {
        int data[16];
    };
    struct Buffer32
    {
        int data[8];
    };
    Buffer64 keybuf;
    Buffer32 datebuf;
    char *key = (char *)&keybuf;
    char *date = (char *)&datebuf;
    sprintf(key, "histories.%d.name", index);
    if (!ReadField(owner, key, out->name))
        return false;
    const char *field;
    sprintf(key, "histories.%d.groupName", index);
    ReadField(owner, key, out->groupName);
    date[0] = 0;
    sprintf(key, "histories.%d.date", index);
    ReadField(owner, key, date);
    out->date.Set(date);
    sprintf(key, "histories.%d.expireDate", index);
    ReadField(owner, key, date);
    out->expireDate.Set(date);
    sprintf(key, "histories.%d.sourceType", index);
    ReadField(owner, key, out->sourceType);
    sprintf(key, "histories.%d.sourceId", index);
    out->sourceId = owner->FUN_00424630(key, -1);
    sprintf(key, "histories.%d.ownerType", index);
    field = owner->FUN_0041FC40(key);
    out->ownerType = field ? DirtySDK::TagFieldGetNumber(field, 0) : 0;
    sprintf(key, "histories.%d.ownerId", index);
    out->ownerId = owner->FUN_00424630(key, -1);
    ++index;
    return true;
}

#pragma pointers_to_members(full_generality, multiple_inheritance)
struct FeslU02ClassA;
typedef void (FeslU02ClassA::*Callback)();
struct FeslU02Type
{
    int data[16];
    FeslU02Type();
};
struct FeslU02Class
{
    void Init();
};
namespace Fesl
{
struct FeslDate
{
    virtual ~FeslDate() throw()
    {
    }
    unsigned char a, b;
    unsigned short c;
    __forceinline FeslDate(const FeslDate &x)
    {
        unsigned month = x.a;
        unsigned char day = x.b;
        struct
        {
            unsigned short value;
        } year = {x.c};
        __assume(month >= 1 && month <= 12);
        a = month;
        b = day;
        c = year.value;
    }
};
} // namespace Fesl
struct FeslU02Input
{
    char pad0[0x80];
    int unk80;
    char pad84[0x1c];
    int unka0;
    char pada4[0x7c];
    int unk120, unk124, unk128;
    char pad12c[0x1c];
    Fesl::FeslDate unk148;
    char pad150[0x1ec];
    unsigned char unk33c, unk33d;
};
struct Handler
{
    void FUN_004314F0(FeslU02Input *);
};
struct Service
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
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20(FeslU02Type *, FeslU02Input *, int *, unsigned, unsigned, int *, Fesl::FeslDate *, int, int, int,
                     int, int, int, int, int *, int *, int *, void *);
};
struct FeslU02Result;
struct Scheduler
{
    virtual FeslU02Result *run();
};
struct FeslU02Context
{
    char pad[0x6c];
    union {
        Service *service;
        Scheduler *scheduler;
    };
};
struct FeslU02Owner
{
    char pad[0x7c];
    struct
    {
        char pad[0xc];
        Handler *handler;
    } *unk7c;
    FeslU02Context *unk80;
    char pad84[0x80];
    char unk104;
};
struct FeslU02ClassA
{
    char pad[4];
    FeslU02Owner *owner;
    char pad8[8];
    void *unk10;
    char pad14[6];
    bool unk1a;
    void FUN_00436020(FeslU02Input *, bool);
    void FUN_00435620();
};
struct FeslU02Result
{
    void FUN_00433700(FeslU02Type *, void *, Callback, int, int);
};
// Starts a Fesl request for the supplied input.
// From src/ThirdParty_Fesl/0x00436020_FUN_00436020.cpp
// FUNCTION: 0x00436020
void FeslU02ClassA::FUN_00436020(FeslU02Input *input, bool flag)
{
    if (!unk10)
    {
        FeslU02Type local;
        unk1a = flag;
        if (input != (FeslU02Input *)owner->unk7c->handler)
            owner->unk7c->handler->FUN_004314F0(input);
        int dateStorage[2];
        Fesl::FeslDate *date = (Fesl::FeslDate *)dateStorage;
        date->FeslDate::FeslDate(input->unk148);
        Service *service = owner->unk80->service;
        service->f20(&local, input, &input->unk80, input->unk33c, input->unk33d, &input->unka0, date, 0, 0, 1, 0, 0, 0,
                     0, &input->unk128, &input->unk120, &input->unk124, owner->unk104 ? &owner->unk104 : 0);
        Callback cb = &FeslU02ClassA::FUN_00435620;
        int zero = 0;
        Scheduler *sched = owner->unk80->scheduler;
        sched->run()->FUN_00433700(&local, this, cb, zero, 20000);
        unk10 = (void *)local.data[9];
        date->FeslDate::~FeslDate();
        ((FeslU02Class *)&local)->Init();
    }
}

#include <string.h>
namespace Physics
{
struct FeslU02MemoryReadStream
{
    void vfunction8(int);
};
} // namespace Physics
struct FeslU02Node
{
    FeslU02Node *volatile next;
    FeslU02Node *volatile prev;
    volatile int unk8;
    volatile int unkC;
};
typedef struct
{
    int unk0;
    FeslU02Node node;
    int unk14;
    Physics::FeslU02MemoryReadStream stream;
} Layout;
// Initializes the embedded list and the object at offset 0x18.
// From src/ThirdParty_Fesl/0x004422F0_FUN_004422F0.cpp
// FUNCTION: 0x004422F0
Layout *__fastcall FUN_004422F0(Layout *self, void *, int arg)
{
    memset(&self->node, 0, 16);
    self->unk14 = 0;
    self->stream.vfunction8((volatile int &)arg);
    self->node.prev = &self->node;
    self->node.next = &self->node;
    self->node.unk8 = 0;
    *(char *)&self->node.unkC = 0;
    self->unk14 = 0;
    return self;
}
