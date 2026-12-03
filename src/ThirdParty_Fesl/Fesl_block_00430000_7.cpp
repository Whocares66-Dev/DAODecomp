// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/DebugImpl.h"
#include <stdlib.h>
#include "Fesl/AllocatorImpl.h"
struct FeslObject;
struct FeslResult;
struct FeslResultVtable
{
    void *pad;
    int(__thiscall *get)(FeslResult *);
};
struct FeslResult
{
    FeslResultVtable *vtable;
};
struct FeslObjectVtable
{
    void *pad[4];
    FeslResult *(__thiscall *get)(FeslObject *);
};
struct FeslObject
{
    FeslObjectVtable *vtable;
};
struct FeslCallbacks
{
    void *table;
    void (*a)();
    void (*b)();
};
extern int DAT_00AE2DD4;
extern FeslCallbacks *DAT_00C1D9E0;
extern int DAT_00C1D9E4, DAT_00C1D9E8;
extern char DAT_00C1D9FC, DAT_00C1D9FD;
extern FeslObject *DAT_00C1DA08;
void FUN_0041CDD0();
void FUN_0041CDE0();

void FUN_00427E20();
void *FUN_00430B10();
int FUN_00435AA0(int, int);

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
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void Forward(int, int);
};
struct FeslInner
{
    char pad[0x24];
    FeslTarget *target;
};
struct FeslHolder
{
    int unk0;
    FeslInner *inner;
    void FUN_004324D0(int, int);
};

struct FeslCallbackThunk
{
    virtual void unused();
    virtual void invoke(int, void *);
};
struct FeslData
{
    int a, b, c, d;
    bool e;
};
struct LocalObject
{
    int pad0;
    FeslCallbackThunk *callback;
    int pad8[303];
    bool flag;
    int value;
};

void __stdcall FUN_0041CEC0(void *, int);

struct FeslEntry
{
    char *first;
    char *last;
    char *end;
    int unkC;
};
struct List
{
    FeslEntry **first;
    FeslEntry **last;
    FeslEntry **end;
    int unkC;
};

// From src/ThirdParty_Fesl/0x004310B0_FUN_004310B0.cpp
// Initializes Fesl services and checks the supplied object's configuration.
// FUNCTION: 0x004310B0
int FUN_004310B0(FeslObject *p)
{
    int status;
    if (!p || p != DAT_00C1DA08)
        status = -114;
    else
    {
        if (!DAT_00C1D9E0)
        {
            FeslCallbacks *c = (FeslCallbacks *)malloc(12);
            if (c)
            {
                c->table = &DAT_00AE2DD4;
                c->a = FUN_0041CDD0;
                c->b = FUN_0041CDE0;
                DAT_00C1D9E0 = c;
            }
            else
                DAT_00C1D9E0 = 0;
            DAT_00C1D9FC = 1;
        }
        if (!DAT_00C1D9E8)
        {
            Fesl::Debug::Init();
            DAT_00C1D9FD = 1;
        }
        FUN_00430B10();
        FeslResult *result = p->vtable->get(p);
        int x = DAT_00C1D9E4;
        status = FUN_00435AA0(x, result->vtable->get(result));
        if (status)
        {
            FUN_00427E20();
            status = -115;
        }
    }
    return status;
}

// From src/ThirdParty_Fesl/0x004324D0_FUN_004324D0.cpp
// Forwards two arguments to the inner target's virtual function when present.
// FUNCTION: 0x004324D0
void FeslHolder::FUN_004324D0(int a, int b)
{
    FeslInner *i = inner;
    if (i != 0)
        i->target->Forward(a, b);
}

// From src/ThirdParty_Fesl/0x00432B00_FUN_00432B00.cpp
// Dispatches a callback with the current value when enabled.
// FUNCTION: 0x00432B00
void __fastcall FUN_00432B00(LocalObject *self)
{
    if (self->flag)
    {
        FeslData data = {0, 0, 0, self->value, true};
        self->callback->invoke(0x12, &data);
    }
    else
    {
        self->callback->invoke(7, 0);
    }
}

// From src/ThirdParty_Fesl/0x00433890_FUN_00433890.cpp
// Releases each entry, its backing storage, and the containing list.
// FUNCTION: 0x00433890
void __fastcall FUN_00433890(List **self)
{
    if (*self)
    {
        List *list = *self;
        FeslEntry **end = list->last;
        for (FeslEntry **p = list->first; p != end; ++p)
        {
            FeslEntry *entry = *p;
            char *first = entry->first;
            if (entry->end - first > 1 && first)
                ((void(__thiscall *)(int *, void *, int))FUN_0041CEC0)(&entry->unkC, first, entry->end - first);
            Fesl::Allocator::GetInstance()->vf08_Free(*p, 0);
        }
        list = *self;
        if (list->first)
            ((void(__thiscall *)(int *, void *, int))FUN_0041CEC0)(&list->unkC, list->first,
                                                                   (list->end - list->first) * 4);
        Fesl::Allocator::GetInstance()->vf08_Free(*self, 0);
        *self = 0;
    }
}

int DAT_00AE2DD4 = 4311920;
