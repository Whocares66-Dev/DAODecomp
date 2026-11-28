#include "Fesl/Allocator.h"
__int64 FUN_00420D40();
struct FeslValue
{
    int pad[6];
    void FUN_0041DB20(unsigned __int64);
};
struct FeslObject
{
    int pad0[0x22];
    FeslValue result;
    unsigned __int64 value;
    FeslValue *FUN_00431880();
};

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
    virtual void v13();
    virtual void v14();
    virtual void Forward(int arg);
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
    void FUN_00432510(int arg);
};

typedef void(__thiscall *Callback)(void *);
struct List;
struct Item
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
    virtual int GetKind();
    virtual void v10();
    virtual int Run();
};
struct Registry
{
    int unk00;
    Item **items;
    void FUN_00433210(Callback callback);
};
struct Owner
{
    virtual void v0();
    virtual void Done(int a, int b);
};
struct Provider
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
    virtual List *GetList();
};
struct Globals
{
    char pad[0x48];
    Registry reg;
};
extern Provider *DAT_00C1DA08;
extern Globals *DAT_00C1DA20;

void __fastcall FUN_0041F5C0(List *list);
unsigned __fastcall FUN_00433250(Registry *self);
void __fastcall FUN_00442700(void *);

namespace Fesl
{
struct FeslDate
{
    int unk4, unk8, unkC;
    FeslDate();
};

} // namespace Fesl
inline void *operator new(unsigned int, void *p)
{
    return p;
}
struct Thing
{
    int pad0[0x148 / 4];
    Fesl::FeslDate date;
    int pad154[(0x340 - 0x154) / 4];
    Thing();
};

struct Sub
{
    void FUN_004314F0(const Thing &t);
    void FUN_00433800();
    void FUN_00433890();
};
struct Holder
{
    Sub *a;
    Sub *b;
    Sub *c;
    Sub *d;
    char pad[0x92c - 0x10];
    void *buf;
    void FUN_00433A90();
};
struct Obj1
{
    void FUN_00433800();
};
struct Obj2
{
    void FUN_00433890();
};

// From src/ThirdParty_Fesl/0x00431880_FUN_00431880.cpp
// Updates the stored value using the current time and returns it.
// FUNCTION: 0x00431880
FeslValue *FeslObject::FUN_00431880()
{
    unsigned __int64 time = FUN_00420D40();
    result.FUN_0041DB20(value + time);
    return &result;
}

// From src/ThirdParty_Fesl/0x00432510_FUN_00432510.cpp
// Forwards the argument to virtual slot 15 of the inner object's target, if
// any.
// FUNCTION: 0x00432510
void FeslHolder::FUN_00432510(int arg)
{
    FeslInner *i = inner;
    if (i != 0)
        i->target->Forward(arg);
}

// From src/ThirdParty_Fesl/0x00433370_FUN_00433370.cpp
// FUNCTION: 0x00433370
int __fastcall FUN_00433370(Owner *self)
{
    FUN_0041F5C0(DAT_00C1DA08->GetList());
    Registry *reg = &DAT_00C1DA20->reg;
    reg->FUN_00433210((Callback)FUN_00442700);
    for (unsigned i = 0; i < FUN_00433250(reg); ++i)
    {
        Item *it = reg->items[i];
        if (it->GetKind() == 5)
            return it->Run();
    }
    self->Done(0, 0);
    return 0;
}

// From src/ThirdParty_Fesl/0x00433A90_FUN_00433A90.cpp
// FUNCTION: 0x00433A90
void Holder::FUN_00433A90()
{
    d->FUN_004314F0(Thing());
    ((Obj1 *)((char *)a + 4))->FUN_00433800();
    ((Obj2 *)((char *)b + 4))->FUN_00433890();
    ((Obj2 *)((char *)c + 4))->FUN_00433890();
    if (buf != 0)
    {
        Fesl::Allocator::GetInstance()->vf08_Free(buf, 0);
        buf = 0;
    }
    ((char *)this)[0x46c] = 0;
    ((char *)this)[0x86c] = 0;
}
