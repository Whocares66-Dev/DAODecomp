// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR-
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
