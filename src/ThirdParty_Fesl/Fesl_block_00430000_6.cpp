#include <stdlib.h>
#include <stddef.h>
#include "Fesl/FeslAlloc.h"
#include <string.h>
#include "Fesl/Allocator.h"

typedef void (*Callback)();
void FUN_00437B70();
void FUN_00432060();
void FUN_004320B0();
void FUN_00431FE0();
void FUN_00432020();
void FUN_00437BA0();
void FUN_00432070();
void FUN_00431FF0();
void FUN_00432030();
int FUN_0041E7E0(int, int, int);
void __fastcall FUN_00438090(int *, int, Callback, int);
void __fastcall FUN_004380E0(int *, void *, Callback, int, int, int);

extern "C" int __cdecl printf(const char *, ...);

struct FeslObject
{
    void *FUN_0042FE80();
};
extern Fesl::Allocator *DAT_00C1D9E0;
extern void *DAT_00C1D9E4;
// Initializes the global FESL object using the configured allocator.

// Starts DirtySDK networking if the inner flag bit 0 at +0x12c is clear and
// NetConn is not open.

namespace DirtySDK
{
int __cdecl NetConnStatus(int selector, int value, void *buffer, int length);
int __cdecl NetConnStartup(const char *params);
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

typedef struct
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
    virtual void f38(int, int, int, int);
} Interface;
typedef struct
{
    int pad[9];
    Interface *unk24;
} Data;
typedef struct
{
    int unk0;
    Data *unk4;
} Context;
// Forwards arguments to the associated interface when present.

// Dispatches FUN_00431FC0 or FUN_00432090 via FUN_00438090 based on the byte
// flag at +0x18.

void FUN_00431FC0();
void FUN_00432090();

struct CallTarget
{
    void FUN_00438090(void (*cb)(), int arg);
};

struct Holder7C
{
    int unk0;
    int unk4;
    int unk8;
    int unkc;
};

struct Mid
{
    char pad0[0x30];
    char sub30[0x40];
    CallTarget *unk70;
    char pad74[0x8];
    Holder7C *unk7c;
    __forceinline CallTarget *GetTarget()
    {
        return unk70 ? unk70 : (CallTarget *)sub30;
    }
};

struct Wrap
{
    int pad0;
    Mid *mid;
    char pad8[0x10];
    unsigned char flag18;
};

void FUN_00431FD0();

struct FeslCallTarget
{
    void FUN_00437E20(void (*cb)(), int a, int b);
};

struct FeslHolder7C
{
    int unk0;
    int unk4;
};

struct FeslMid
{
    char pad0[0x30];
    char sub30[0x40];
    FeslCallTarget *unk70;
    char pad74[0x8];
    FeslHolder7C *unk7c;
};

struct FeslUnknown_00432C70
{
    int pad0;
    FeslMid *mid;
    int pad8;
    int padC;
    int unk10;

    void FUN_00432C70();
};

// Forwards FUN_00431FD0, mid->unk7c->unk4, and unk10 to the handler at
// mid->unk70 (or mid->sub30).

namespace FESL
{
void __cdecl Free(void *p,
                  unsigned int size); // 0x0041CE30 (2-arg form used by operator delete)
}

class FeslUnknown_004311C0
{
  public:
    virtual ~FeslUnknown_004311C0() throw()
    {
    }
    virtual void FUN_00431E50() = 0;
    virtual void FUN_00455850() = 0;
    static void operator delete(void *p, size_t size)
    {
        FESL::Free(p, (unsigned int)size);
    }
    int unk04;
    int unk08;
    int unk0C;
};

class FeslUnknown_0041D440
{
  public:
    virtual ~FeslUnknown_0041D440() throw()
    {
    }
    virtual void FUN_00434AF0() = 0;
};

// Compiler-generated scalar deleting destructor of a 0x18-byte
// multiple-inheritance Fesl class.
class FeslUnknown_00432CA0 : public FeslUnknown_004311C0, public FeslUnknown_0041D440
{
  public:
    FeslUnknown_00432CA0();
    virtual void FUN_00431E50(); // 0x00431E50
    virtual void FUN_00455850(); // 0x00455850 (Stub::NoOp_4)
    virtual void FUN_00434AF0(); // 0x00434AF0
    char unk14;
    char pad15[3];
};

FeslUnknown_00432CA0::FeslUnknown_00432CA0()
{
}

// Counts the number of 4-byte elements in [begin, end).

struct FeslContainer
{
    char pad0[0x0c];
    int *first;
    int *last;
    void FUN_004332E0(int value);
};
// Searches the pointer range and clears the matching entry.

// Tail-calls FUN_00433210 on the object at +0x48 of the global pointer, passing
// FUN_00437b60.

void FUN_00437b60();

class Obj48
{
  public:
    void FUN_00433210(void (*cb)());
};

struct Holder
{
    char pad0[0x48];
    Obj48 obj48;
};

extern Holder *DAT_00c1da20;

// Stand-in layout: +0x30..0x6F is an embedded object (its address is passed as
// `this`), +0x70 is a pointer to a sub-object that, when null, falls back to
// the embedded one.
struct FeslSub
{
    char pad0[0x40];
    void FUN_00433210(void (*cb)()); // 0x00433210: thiscall, one stack argument
};

struct FeslParent
{
    char pad0[0x30];
    FeslSub sub30;
    FeslSub *ptr70;
};

struct FeslOwner
{
    char pad0[4];
    FeslParent *parent; // +4
    char pad8[0xC];
    char flag14; // +0x14: set until the sub-object has been released
};

void FUN_00437b90();

struct RecordData
{
    char text[64];
    int unk40, unk44;
    unsigned char unk48;
    void FUN_00431710(int, int);
    __forceinline RecordData(const RecordData *src)
    {
        unk40 = 0;
        unk44 = 0;
        unk48 = 0;
        if (!src)
            text[0] = 0;
        else
            strncpy(text, src->text, 64);
        unk48 = src->unk48;
        FUN_00431710(src->unk40, src->unk44);
    }
};
struct CopyRecord
{
    int kind;
    RecordData data;
    CopyRecord *FUN_00433760(const RecordData *src);
};
// Copies a record's text and associated fields into a type 7 record.

namespace FESL
{
void Free(void *p, int size);
}
namespace Fesl
{
class FeslDate
{
  public:
    ~FeslDate();
    FeslDate *vfunction3(unsigned char flags);
};
} // namespace Fesl

struct ListData;
void FUN_004320B0();
void __fastcall FUN_0041F5E0(ListData *);
struct Object
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
};
struct State
{
    char pad0[0x24];
    Object *unk24;
    char pad28[0x4c];
    int unk74;
    int unk78;
    void FUN_00433B10(int, int, int, const char *);
};
struct Manager
{
    char pad[0x48];
    int unk48;
};
extern Manager *DAT_00C1DA20;
struct Provider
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
    virtual ListData *f14();
};
extern Provider *DAT_00C1DA08;
void __fastcall FUN_00433210(int *, void *, Callback);

struct Sub
{
    unsigned int value;
};
struct Inner
{
    char pad[0x10];
    Sub state;
};
struct Msg
{
    unsigned int a;
    unsigned int b;
};
struct Target
{
    virtual void vf0();
    virtual void Send(int id, Msg *m);
    char pad[0x78];
    Inner *inner;
    char pad2[0xAA];
    char flag;
    void FUN_00433B10(int a, int b, int c, const char *s);
};
struct Owner
{
    int unk0;
    Target *target;
};

__forceinline unsigned int Load(Sub *s)
{
    return *(volatile unsigned int *)&s->value;
}

// From src/ThirdParty_Fesl/0x00431F10_FUN_00431F10.cpp
// FUNCTION: 0x00431F10
int __fastcall FUN_00431F10(FeslOuter *self)
{
    if ((self->unk4->flags12c & 1) == 0)
    {
        if (DirtySDK::NetConnStatus(0x6f70656e, 0, 0, 0) == 0)
        {
            return DirtySDK::NetConnStartup(0);
        }
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x00432590_FUN_00432590.cpp
// FUNCTION: 0x00432590
void __fastcall FUN_00432590(Context *self, void *, int a, int b, int c)
{
    Data *p = self->unk4;
    if (p)
        p->unk24->f38(a, b, 0, c);
}

// From src/ThirdParty_Fesl/0x00432700_FUN_00432700.cpp
// FUNCTION: 0x00432700
void __fastcall FUN_00432700(int *self, int, int op, int error)
{
    if (error == 0xa0 || error == 0xa3)
        FUN_0041E7E0(0x41434354, 0x45525252, error);
    if (op == 2)
    {
        int *p = (int *)self[0x70 / 4];
        if (!p)
            p = self + 0x30 / 4;
        ((void(__thiscall *)(int *, Callback, int))FUN_00438090)(p, FUN_00437B70, error);
        return;
    }
    if (op == 3)
    {
        int *p = (int *)self[0x70 / 4];
        if (!p)
            p = self + 0x30 / 4;
        ((void(__thiscall *)(int *, Callback, int))FUN_00438090)(p, FUN_00432060, error);
        return;
    }
    if (op == 4)
    {
        int *p = (int *)self[0x70 / 4];
        if (!p)
            p = self + 0x30 / 4;
        ((void(__thiscall *)(int *, Callback, int))FUN_00438090)(p, FUN_004320B0, error);
        return;
    }
    if (op == 5)
    {
        int *p = (int *)self[0x70 / 4];
        if (!p)
            p = self + 0x30 / 4;
        ((void(__thiscall *)(int *, Callback, int))FUN_00438090)(p, FUN_00431FE0, error);
        return;
    }
    if (op == 6)
    {
        ((void(__thiscall *)(int *, Callback, int, int, int))FUN_004380E0)(
            self[0x70 / 4] ? (int *)self[0x70 / 4] : self + 0x30 / 4, FUN_00432020, error, 0, 0);
        return;
    }
    if (op == 7)
    {
        ((void(__thiscall *)(int *, Callback, int, int, int))FUN_004380E0)(
            self[0x70 / 4] ? (int *)self[0x70 / 4] : self + 0x30 / 4, FUN_00437BA0, error, 0, 0);
        return;
    }
    if (op == 8)
    {
        int *p = (int *)self[0x70 / 4];
        if (!p)
            p = self + 0x30 / 4;
        ((void(__thiscall *)(int *, Callback, int))FUN_00438090)(p, FUN_00432070, error);
        return;
    }
    if (op == 9)
    {
        int *p = (int *)self[0x70 / 4];
        if (!p)
            p = self + 0x30 / 4;
        ((void(__thiscall *)(int *, Callback, int))FUN_00438090)(p, FUN_00431FF0, error);
        return;
    }
    if (op == 10)
    {
        int *p = (int *)self[0x70 / 4];
        if (!p)
            p = self + 0x30 / 4;
        ((void(__thiscall *)(int *, Callback, int))FUN_00438090)(p, FUN_00432030, error);
    }
}

// From src/ThirdParty_Fesl/0x00432C10_FUN_00432C10.cpp
// FUNCTION: 0x00432C10
void __fastcall FUN_00432C10(Wrap *p)
{
    Mid *m = p->mid;
    int v = m->unk7c->unkc;
    if (p->flag18 != 0)
    {
        m->GetTarget()->FUN_00438090(FUN_00431FC0, v);
    }
    else
    {
        m->GetTarget()->FUN_00438090(FUN_00432090, v);
    }
}

// From src/ThirdParty_Fesl/0x00432C70_FUN_00432C70.cpp
// FUNCTION: 0x00432C70
void FeslUnknown_00432C70::FUN_00432C70()
{
    FeslMid *m = mid;
    int a = m->unk7c->unk4;
    (m->unk70 ? m->unk70 : (FeslCallTarget *)m->sub30)->FUN_00437E20(FUN_00431FD0, a, unk10);
}

// From src/ThirdParty_Fesl/0x00432CA0_FUN_00432CA0.cpp
// FUNCTION: 0x00432CA0 FeslUnknown_00432CA0::`scalar deleting destructor'

// From src/ThirdParty_Fesl/0x004332E0_FUN_004332E0.cpp
// FUNCTION: 0x004332E0
void FeslContainer::FUN_004332E0(int value)
{
    if (value)
    {
        int *p = first;
        if (p != last)
        {
            do
            {
                if (*p == value)
                {
                    *p = 0;
                    return;
                }
                ++p;
            } while (p != last);
        }
    }
}

// From src/ThirdParty_Fesl/0x00433580_FUN_00433580.cpp
// FUNCTION: 0x00433580
void __stdcall FUN_00433580(int unused)
{
    DAT_00c1da20->obj48.FUN_00433210(FUN_00437b60);
}

// From src/ThirdParty_Fesl/0x004335A0_FUN_004335A0.cpp
// FUNCTION: 0x004335A0
void __fastcall FUN_004335A0(FeslOwner *self)
{
    if (self->flag14 != 0)
    {
        FeslParent *p = self->parent;
        FeslSub *target = p->ptr70;
        if (target == 0)
        {
            target = &p->sub30;
        }
        target->FUN_00433210(FUN_00437b90);
        self->flag14 = 0;
    }
}

// From src/ThirdParty_Fesl/0x00433760_FUN_00433760.cpp
// FUNCTION: 0x00433760
CopyRecord *CopyRecord::FUN_00433760(const RecordData *src)
{
    kind = 7;
    data.RecordData::RecordData(src);
    return this;
}

// From src/ThirdParty_Fesl/0x00433DE0_FUN_00433DE0.cpp
// FUNCTION: 0x00433DE0
Fesl::FeslDate *Fesl::FeslDate::vfunction3(unsigned char flags)
{
    this->~FeslDate();
    if ((flags & 1) != 0)
        FESL::Free(this, 0xa8);
    return this;
}

// From src/ThirdParty_Fesl/0x00433EC0_FUN_00433EC0.cpp
// Handles the active object and unregisters the callback.
// FUNCTION: 0x00433EC0
void __fastcall FUN_00433EC0(State *self)
{
    if (self->unk24 && (self->unk74 || self->unk78))
    {
        self->FUN_00433B10(0, 0, 5, "");
        Object *obj = self->unk24;
        if (obj)
            obj->f3();
    }
    ((void(__thiscall *)(int *, Callback))FUN_00433210)(&DAT_00C1DA20->unk48, FUN_004320B0);
    FUN_0041F5E0(DAT_00C1DA08->f14());
}

// From src/ThirdParty_Fesl/0x00433F20_FUN_00433F20.cpp
// Sends a state message through the target unless it is busy.
// FUNCTION: 0x00433F20
struct Fn : Owner
{
    bool Run(unsigned int param);
};
bool Fn::Run(unsigned int param)
{
    Target *t = target;
    unsigned int st = Load(&t->inner->state);
    if ((st == 0 || st == 1) && t->flag == 0)
    {
        if (st == 1)
        {
            Msg m;
            m.a = st;
            m.b = param;
            t->Send(0x10, &m);
            return true;
        }
        t->FUN_00433B10(-220, 2, 5, "");
        return true;
    }
    return false;
}
