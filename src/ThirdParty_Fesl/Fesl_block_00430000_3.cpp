#include <stdlib.h>
#include <stdio.h>
#include <new>
#include <string.h>
#include "GraphicsStructures/ObjectNode.h"
#include "Fesl/Allocator.h"

extern void *DAT_00C1DA08;
void __fastcall FUN_0041F600(void *);
typedef void(__thiscall *Callback)(void *, int, int);

class ServiceHubImpl;
struct FeslObject;
struct FeslObj;
extern Fesl::Allocator *DAT_00C1D9E0;
struct FeslService
{
    FeslService(ServiceHubImpl *) throw();
    int pad[3];
};
class ServiceHubImpl
{
  public:
    char pad0[0x6c];
    FeslObj *unk6C;
    char pad70[0xc];
    FeslService *unk7C;
    char pad80[4];
    FeslObject *unk84;
    char pad88[0x44];
    int unkCC;
    void FUN_00430000();
};
extern ServiceHubImpl *DAT_00C1D9E4;
FeslObject *FUN_00427400(ServiceHubImpl *);
FeslObj *FUN_0042B8B0(int);
int FUN_00443550(int);
// Initializes the global service hub's service objects.

struct FeslBuf
{
    char pad[0x1c];
    int unk1C, unk20, unk24, unk28;
    void Reset();
};
struct FeslEntry
{
    int id, state;
    char pad8[0x30];
    FeslBuf *response;
    char pad3C[0x1c];
    int unk58;
};
struct Provider
{
    virtual void f0();
    virtual int f1();
};
struct Interface
{
    virtual void f0();
    virtual void f1(FeslBuf *, int);
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual int f5(int, FeslBuf *);
    virtual int f6(FeslBuf *, int, int);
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
    virtual int f9(FeslBuf *, int);
};
struct Clock
{
    void **vtable;
};
struct State
{
    virtual void f0();
    virtual void f1();
    virtual int f2();
};
extern Clock PTR_PTR_00bf1dd4;
extern int DAT_00c1d9e4;
extern State *DAT_00c1da20;
extern Service *FUN_00425C00();
extern void FUN_0042EBD0();
struct FeslContext
{
    char pad0[0x18];
    int unk18;
    char pad1C[4];
    int submittedTransactionCount;
    char pad24[4];
    Interface *iface;
    char pad2C[0x3394];
    Provider *provider;
    FeslEntry *FUN_0042FC80();
    void FUN_004209F0(FeslEntry *, unsigned);
    int FUN_0042FB90(FeslBuf *, const char *);
    void FUN_00425060(FeslEntry *);
    void FUN_00430430(FeslBuf *, FeslBuf *, unsigned);
};
// Starts a transaction and waits for its completion.

struct FeslData
{
    virtual void f0();
    int unk4;
    short unk8;
    short padA;
    int unkC, unk10, unk14, unk18, unk1C, unk20, unk24, unk28;
    char unk2C;
    int unk30, unk34, unk38;
    char unk3C;
};
void __fastcall FUN_0041F960(FeslData *);
struct FeslBlockList
{
    char pad[12];
    void *unkC;
    unsigned unk10, unk14;
    int unk18, unk1C, unk20;
    char pad24[12];
    int unk30;
    char pad34[4];
    int unk38;
    void FUN_0041FCF0(const void *, unsigned);
};
struct FeslObject
{
    int unk0, unk4;
    char pad8[0x30];
    FeslBlockList *unk38;
    void FUN_00422670(FeslData *);
    void FUN_00422640(FeslData *);
};
bool __fastcall FUN_0041D460(FeslObject *);
bool __fastcall FUN_0041D480(FeslObject *);
void __fastcall FUN_00422640(FeslObject *, int, FeslData *);
struct Table00425020
{
    FeslObject *Find(int);
};
struct TagFieldOwner;
struct FUN_00424FC0_Class
{
    bool FUN_00424B90(FeslData *);
};
struct Owner
{
    bool FUN_004303C0(FeslData *, int);
    void FUN_00425060(FeslObject *);
};
struct Protocol
{
    virtual void f0();
    virtual void f1();
    virtual int f2(FeslData *);
    virtual int f3(FeslData *);
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual bool f7(FeslData *);
    virtual bool f8(FeslData *);
};
struct Logger
{
    void **vtable;
};
extern Logger *DAT_00C1D9E8;
void FUN_0042F070(int *, const char *);
struct FeslReceiver
{
    char pad[0x14];
    int unk14;
    char pad18[12];
    Protocol *unk24;
    void FUN_00430D70(int *);
};
// Processes an incoming FESL transaction and its payload.

namespace Fesl
{
class FeslDate
{
  public:
    void __thiscall FeslDate_reset();
};
} // namespace Fesl

struct NamedItem
{
    char pad[0x84];
    int unk84;
};
struct Date
{
    int unk0;
    signed char unk4, unk5;
    short unk6;
};
struct NamedList
{
    NamedItem *FindByName(const char *);
    bool FUN_00431BC0(const char *, int, int, int);
};
struct FeslInterface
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
    virtual Date *f74();
};
FeslInterface *FUN_0041E260();
// Compares the current date against a named item's threshold and the supplied
// date.

struct FeslTarget
{
    virtual void unk0();
    virtual void Call(int a, int b);
};

struct FeslHolder
{
    int unk0;
    FeslTarget *target;
    void FUN_00431E40();
};

struct Data
{
    int a, b, c, d;
    char e;
};
struct FUN_00432D80
{
    int pad[4];
    Data value;
    unsigned char initialized;
    void Set(const Data *p);
};

struct Inner
{
    void FUN_00433B10(int, int, int, int);
};

struct Wrapper
{
    int unk0;
    Inner *inner;
    void FUN_00433E10(int param1, int param2);
};

// From src/ThirdParty_Fesl/0x00430320_FUN_00430320.cpp
// FUNCTION: 0x00430320
void FUN_00430320()
{
    ServiceHubImpl *first = DAT_00C1D9E4;
    first->unk84 = FUN_00427400(DAT_00C1D9E4);
    ServiceHubImpl *hub = DAT_00C1D9E4;
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    void *mem = DAT_00C1D9E0 ? DAT_00C1D9E0->vf07_Allocate(12, 0) : malloc(12);
    DAT_00C1D9E4->unk7C = mem ? new (mem) FeslService(hub) : 0;
    ServiceHubImpl *second = DAT_00C1D9E4;
    second->unk6C = FUN_0042B8B0((int)DAT_00C1D9E4);
    ServiceHubImpl *third = DAT_00C1D9E4;
    third->unkCC = FUN_00443550((int)DAT_00C1D9E4);
    DAT_00C1D9E4->FUN_00430000();
}

// From src/ThirdParty_Fesl/0x00430430_FUN_00430430.cpp
// FUNCTION: 0x00430430
void FeslContext::FUN_00430430(FeslBuf *request, FeslBuf *response, unsigned delay)
{
    response->Reset();
    if (request->unk20)
    {
        response->unk20 = -103;
        return;
    }
    int kind = request->unk28;
    if (kind != provider->f1())
    {
        response->unk20 = -105;
        return;
    }
    if (unk18)
    {
        response->unk20 = -109;
        return;
    }
    FeslEntry *entry = FUN_0042FC80();
    entry->response = response;
    FUN_004209F0(entry, delay);
    iface->f1(request, entry->id);
    request->unk24 = entry->id;
    response->unk24 = entry->id;
    entry->state = 1;
    request->unk1C = iface->f6(request, 1, 0);
    Service *service = FUN_00425C00();
    entry->unk58 = service->f9(request, iface->f5(DAT_00c1d9e4, request));
    if (!entry->unk58)
    {
        if (FUN_0042FB90(request, "->B"))
        {
            response->unk20 = -111;
            return;
        }
    }
    else
        ++submittedTransactionCount;
    FUN_0042EBD0();
    ((void(__thiscall *)(Clock *, int))PTR_PTR_00bf1dd4.vtable[1])(&PTR_PTR_00bf1dd4, 10);
    while (DAT_00c1da20->f2())
    {
        if (entry->state == 2 || entry->state == 0)
        {
            FUN_00425060(entry);
            return;
        }
        FUN_0042EBD0();
        ((void(__thiscall *)(Clock *, int))PTR_PTR_00bf1dd4.vtable[1])(&PTR_PTR_00bf1dd4, 10);
    }
}

// From src/ThirdParty_Fesl/0x00430D70_FUN_00430D70.cpp
// FUNCTION: 0x00430D70
void FeslReceiver::FUN_00430D70(int *msg)
{
    int payload = msg[2];
    FeslData data;
    data.unk4 = 0;
    data.unk8 = 0;
    data.unkC = 0;
    data.unk14 = 0;
    data.unk10 = 0;
    data.unk24 = 0;
    data.unk20 = 0;
    data.unk1C = 0;
    data.unk18 = 0;
    data.unk28 = 4;
    data.unk2C = 0;
    data.unk34 = 0;
    data.unk30 = 0;
    data.unk38 = 0;
    data.unk3C = 0;
    FUN_0041F960(&data);
    data.unkC = payload;
    data.unk38 = 1;
    data.unk10 = msg[3];
    data.unk1C = msg[1];
    data.unk18 = msg[0];
    data.unk4 = msg[6];
    data.unk8 = *(short *)(msg + 7);
    data.unk20 = unk24->f3(&data);
    int key = unk24->f2(&data);
    data.unk24 = key;
    if (unk24->f8(&data))
    {
        if (!((Owner *)((char *)this - 4))->FUN_004303C0(&data, key))
            FUN_0042F070(msg, "<-[bad]");
    }
    else if (key && !unk24->f7(&data))
    {
        Owner *owner = (Owner *)((char *)this - 4);
        FeslObject *entry = ((Table00425020 *)owner)->Find(key);
        if (!entry)
        {
            FUN_0042F070(msg, "<-U");
            if (!((FUN_00424FC0_Class *)owner)->FUN_00424B90(&data))
                ((void(__cdecl *)(Logger *, int, const char *, ...))DAT_00C1D9E8->vtable[5])(
                    DAT_00C1D9E8, 0, "Error: Unknown inbound txn (tid %d not found).  Dropping txn...\n", key);
        }
        else if (entry->unk38)
        {
            FUN_0042F070(msg, "<-B");
            entry->unk38->unk1C = data.unk1C;
            entry->unk38->unk18 = data.unk18;
            entry->unk38->unk20 = data.unk20;
            FeslBlockList *block = entry->unk38;
            if (!block->unk38)
                block->FUN_0041FCF0((void *)msg[2], msg[3]);
            else if (block->unk10 < (unsigned)msg[3])
            {
                if (block->unk30)
                    block->FUN_0041FCF0((void *)msg[2], msg[3]);
                else
                    block->unk20 = -100;
            }
            else
            {
                block->unk14 = msg[3];
                memcpy(entry->unk38->unkC, (void *)msg[2], msg[3]);
            }
            entry->unk4 = 2;
        }
        else
        {
            FUN_0042F070(msg, FUN_0041D460(entry) ? "<-N" : "<-O");
            if (FUN_0041D460(entry))
            {
                ++unk14;
                entry->FUN_00422640(&data);
                --unk14;
            }
            else if (FUN_0041D480(entry))
            {
                ++unk14;
                entry->FUN_00422670(&data);
                --unk14;
            }
            owner->FUN_00425060(entry);
        }
    }
    else
    {
        FUN_0042F070(msg, "<-A");
        ((FUN_00424FC0_Class *)((char *)this - 4))->FUN_00424B90(&data);
    }
    FUN_0041F960(&data);
}

// From src/ThirdParty_Fesl/0x004314E0_FUN_004314E0.cpp
// FUNCTION: 0x004314E0
void Fesl::FeslDate::FeslDate_reset()
{
    *(void **)((char *)this + 0x148) = (void *)0x00AE8840;
}

// From src/ThirdParty_Fesl/0x00431870_FUN_00431870.cpp
// FUNCTION: 0x00431870
void *GraphicsStructures::ObjectNode::GetOwnerSimulatable()
{
    Object *simulatableOwner = reinterpret_cast<ObjectNode *>(reinterpret_cast<char *>(this) - 0x14C)->owner;
    if (simulatableOwner != 0)
    {
        return reinterpret_cast<char *>(simulatableOwner) + 0x134;
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x00431BC0_FUN_00431BC0.cpp
// FUNCTION: 0x00431BC0
bool NamedList::FUN_00431BC0(const char *name, int a, int b, int c)
{
    NamedItem *item = FindByName(name);
    if (!item)
        return false;
    int threshold = item->unk84;
    Date *date = FUN_0041E260()->f74();
    int year = date->unk6 - c;
    int month = date->unk4 - b;
    if (year < threshold)
        return false;
    return (year != threshold || (month >= 0 && (month != 0 || date->unk5 - a >= 0))) ? true : false;
}

// From src/ThirdParty_Fesl/0x00431C80_FUN_00431C80.cpp
// FUNCTION: 0x00431C80
void __fastcall FUN_00431C80(void **self, void *, int value)
{
    void *p = ((void *(__thiscall *)(void *))(*(void ***)DAT_00C1DA08)[14])(DAT_00C1DA08);
    FUN_0041F600(p);
    ((void(__thiscall *)(void *, int, int))(*(void ***)self[1])[1])(self[1], 3, value);
}

// From src/ThirdParty_Fesl/0x00431CB0_FUN_00431CB0.cpp
// FUNCTION: 0x00431CB0
void __fastcall FUN_00431CB0(void **self, void *, int)
{
    void *p = ((void *(__thiscall *)(void *))(*(void ***)DAT_00C1DA08)[14])(DAT_00C1DA08);
    FUN_0041F600(p);
    ((void(__thiscall *)(void *, int, int))(*(void ***)self[1])[1])(self[1], 4, 0);
}

// From src/ThirdParty_Fesl/0x00431D60_FUN_00431D60.cpp
// FUNCTION: 0x00431D60
void __fastcall FUN_00431D60(void **object)
{
    void *target = object[1];
    Callback *vtable = *(Callback **)target;
    vtable[1](target, 9, 0);
}

// From src/ThirdParty_Fesl/0x00431E30_FUN_00431E30.cpp
// FUNCTION: 0x00431E30
void __fastcall FUN_00431E30(void **context)
{
    void *callback = context[1];
    void **vtable = *(void ***)callback;
    ((void(__thiscall *)(void *, int, int))vtable[1])(callback, 7, 0);
}

// From src/ThirdParty_Fesl/0x00431E40_FUN_00431E40.cpp
// FUNCTION: 0x00431E40
void FeslHolder::FUN_00431E40()
{
    target->Call(0xc, 0);
}

// From src/ThirdParty_Fesl/0x00431EA0_FUN_00431EA0.cpp
// FUNCTION: 0x00431EA0
void __fastcall FUN_00431EA0(void *object)
{
    if (*((char *)object + 0x14))
    {
        void *target = *(void **)((char *)object + 4);
        (*(Callback **)target)[1](target, 15, 0);
    }
}

// From src/ThirdParty_Fesl/0x00432D80_FUN_00432D80.cpp
// Copies a supplied value or initializes an empty value.
// FUNCTION: 0x00432D80
void FUN_00432D80::Set(const Data *p)
{
    if (p)
    {
        const Data *src = (const Data *)(~((p->a != 0) ? ~0u : 0u) & (unsigned)p);
        value = *src;
    }
    else
    {
        Data temp = {0, 0, 0, 0, 0};
        value = temp;
    }
    initialized = 1;
}

// From src/ThirdParty_Fesl/0x00433E10_FUN_00433E10.cpp
// Forwards two arguments to the inner Fesl object with two zero flags.
// FUNCTION: 0x00433E10
void Wrapper::FUN_00433E10(int param1, int param2)
{
    if (inner)
        inner->FUN_00433B10(0, 0, param1, param2);
}
