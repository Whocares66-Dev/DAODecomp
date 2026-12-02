#include "Fesl/FeslUnknown_0041F960.h"
struct FeslItem
{
    int data[36];
};
struct FeslCountryList
{
    Fesl::FeslUnknown_0041F960 *field;
    int unk4;
    int number;
    FeslCountryList *FUN_00421930(Fesl::FeslUnknown_0041F960 *);
};
struct FeslObject
{
    int unk0, unk4;
    char FUN_00425C30(FeslItem *);
};
struct Vec;
struct FeslVectorData;
struct VectorRef
{
    int unk0;
};
void __fastcall FUN_00435990(VectorRef *, void *, int);
void __fastcall FUN_004359F0(VectorRef *, void *, FeslItem *);

typedef void(__thiscall *Callback)(void *, int);
struct Scheduler
{
    int unk0;
};
void __fastcall FUN_00438090(Scheduler *, void *, Callback, int);
void __fastcall FUN_00432000(void *, void *, int);
void __fastcall FUN_00431FE0(void *, void *, int);
int FUN_0041E7E0(int, int, int);
struct FeslRecordRec
{
    int unk0;
    VectorRef vec;
};
struct Target
{
    char pad0[0x30];
    Scheduler list;
    char pad34[60];
    Scheduler *other;
    char pad74[8];
    FeslRecordRec **inner;
};
struct Fn
{
    int unk0;
    Target *target;
    void FUN_00435EC0(Fesl::FeslUnknown_0041F960 *, int);
};

struct Object2
{
    virtual void f0();
    virtual void f1();
    virtual int get();
};
struct ObjectId
{
    virtual void f0();
    virtual void f1();
    virtual __int64 get();
};
struct Object10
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
    virtual ObjectId *get();
};
struct Object18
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
    virtual Object10 *get();
};
extern Object18 *DAT_00C1D9E4;
extern Object2 *__cdecl FUN_0041E260();
struct FeslContext
{
    char pad[0x68];
    __int64 value;
};

// The vtable at 0x00AE51B0 contains this wrapper; its class name is unknown.
static struct
{
    void FUN_00435360(int a, int b, int c, int d, int e);

    // From src/ThirdParty_Fesl/0x00435EA0_FUN_00435EA0.cpp
    // Forwards four arguments to the same object with a zero final flag.
    // FUNCTION: 0x00435EA0
    __declspec(noinline) void FUN_00435EA0(int a, int b, int c, int d)
    {
        FUN_00435360(a, b, c, d, 0);
    }
} feslObject;
void EmitWrapper(int a, int b, int c, int d)
{
    feslObject.FUN_00435EA0(a, b, c, d);
}

// From src/ThirdParty_Fesl/0x00435EC0_FUN_00435EC0.cpp
// Collects country records and dispatches the result or error.
// FUNCTION: 0x00435EC0
void Fn::FUN_00435EC0(Fesl::FeslUnknown_0041F960 *field, int unused)
{

    if (!field->GetStatus())
    {
        FeslCountryList list;
        FeslItem item;
        list.FUN_00421930(field);
        int count = 0;
        while (((FeslObject *)&list)->FUN_00425C30(&item))
            ++count;
        FeslRecordRec *record = *target->inner;
        ((void(__thiscall *)(VectorRef *, int))FUN_00435990)(&record->vec, count);
        list.unk4 = 0;
        while (((FeslObject *)&list)->FUN_00425C30(&item))
            ((void(__thiscall *)(VectorRef *, FeslItem *))FUN_004359F0)(&record->vec, &item);
        ((void(__thiscall *)(Scheduler *, Callback, int))FUN_00438090)(target->other ? target->other : &target->list,
                                                                       (Callback)FUN_00432000, (int)record);
    }
    else
    {
        Target *t = target;
        unsigned error = field->GetStatus();
        if (error == 0xa0 || error == 0xa3)
            FUN_0041E7E0(0x41434354, 0x45525252, error);
        ((void(__thiscall *)(Scheduler *, Callback, int))FUN_00438090)(t->other ? t->other : &t->list,
                                                                       (Callback)FUN_00431FE0, error);
    }
}

// From src/ThirdParty_Fesl/0x004371B0_FUN_004371B0.cpp
// Checks the current service state and compares its identifier with the stored
// identifier.
// FUNCTION: 0x004371B0
int __fastcall FUN_004371B0(FeslContext *self)
{
    if (FUN_0041E260() && (FUN_0041E260()->get() == 5 || FUN_0041E260()->get() == 4))
    {
        ObjectId *obj = DAT_00C1D9E4->get()->get();
        __int64 value = self->value;
        return value == obj->get();
    }
    return 0;
}
