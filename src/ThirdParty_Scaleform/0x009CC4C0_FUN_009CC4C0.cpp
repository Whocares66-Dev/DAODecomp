#include "GASEnvironment.h"
// These headers use the same internal names for independently defined types.
#define State FnCallState
#define GFxLogConstants FnCallLogConstants
#define GFxLogBase FnCallLogBase
#include "GASFnCall.h"
#undef GFxLogBase
#undef GFxLogConstants
#undef State

void *__stdcall FUN_00419220(unsigned size) throw();
struct ScaleformObject;
struct RefThing;

struct RefObj
{
    int pad0[3];
    int refs;
    void FUN_009802B0() throw();

    __forceinline void Release() throw()
    {
        --refs;
        if (refs == 0)
            FUN_009802B0();
    }
};

struct Counted
{
    RefObj *p;
    Counted() throw()
    {
    }
    __forceinline ~Counted() throw()
    {
        p->Release();
    }
};

struct FunctionReference : FnCallState
{
    FunctionReference() throw()
    {
    }
    __forceinline ~FunctionReference() throw()
    {
        FUN_00980BF0();
    }
};

// Argument values occupy 16-byte stack slots. GASValue also describes
// the 12-byte function reference returned by the conversion routine.
struct TimerValue : Value
{
    Counted *FUN_00983980(Counted *, GASEnvironment *, int) const throw();
    RefThing *FUN_00983120(GASEnvironment *) throw();
    struct GFxASCharacter *FUN_00982CA0(GASEnvironment *) throw();
    double FUN_00983A20(GASEnvironment *) throw();
    void FUN_00983480(const Value *) throw();
};

struct TimerArguments : GASFnCall
{
    __forceinline bool HasArguments(int index) const
    {
        return unk1C > index;
    }
    TimerValue *FUN_00983430(unsigned index) throw();
};

struct Result
{
    int refs;
    void FUN_0097B320();
};

struct GFxASCharacter;
struct GFxCharacter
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
    virtual void f20();
    virtual GFxASCharacter *get();
};

struct GFxASCharacter : GFxCharacter
{
    Result *FUN_0097DC20();
};

struct Source
{
    RefObj **unk0;
};

struct TimerEnvironment : GASEnvironment
{
    __forceinline Source *GetSource()
    {
        return reinterpret_cast<Source *>(&unk78);
    }
    __forceinline GFxCharacter *GetProvider()
    {
        return static_cast<GFxCharacter *>(unk74);
    }
};

struct Item
{
    int pad0[8];
    GFxArrayData array;
    int interval;
    float unk30;
    unsigned sequence;
    Result *result;
    int unk3C;

    Item *FUN_009CBE80(const GASValue *, Source *) throw();
    Item *FUN_009CBEE0(RefThing *, const Counted *) throw();
    Item *FUN_009CBF60(GFxASCharacter *, const Counted *) throw();
    void FUN_00956050();
    void FUN_009CBD50(ScaleformObject *);
};

struct ScaleformObject
{
    unsigned Add(Item *);
};

ScaleformObject *__fastcall FUN_00930D10(GASEnvironment *);

// Registers a timer for a function or named method and returns its numeric ID.
// FUNCTION: 0x009CC4C0
void FUN_009CC4C0(GASFnCall *call)
{
    Value *out = reinterpret_cast<Value *>(call->unk04);
    out->FUN_00983360();
    out->type = 0;
    if (call->unk1C < 2)
        return;

    int intervalIndex = 1;
    Item *item;
    unsigned char type = static_cast<TimerArguments *>(call)->FUN_00983430(0)->type;
    if (type == 8)
        goto makeFunction;
    if (type == 11)
    {
    makeFunction:
        Item *p = static_cast<Item *>(FUN_00419220(sizeof(Item)));
        item = p ? p->FUN_009CBE80(reinterpret_cast<GASValue *>(static_cast<TimerArguments *>(call)->FUN_00983430(0))
                                       ->FUN_00983020(reinterpret_cast<GASValue *>(&FunctionReference()), call->unk18),
                                   reinterpret_cast<TimerEnvironment *>(call->unk18)->GetSource())
                 : 0;
    }
    else if (static_cast<TimerArguments *>(call)->FUN_00983430(0)->type == 6)
    {
        Item *p = static_cast<Item *>(FUN_00419220(sizeof(Item)));
        item = p ? p->FUN_009CBEE0(static_cast<TimerArguments *>(call)->FUN_00983430(0)->FUN_00983120(
                                       reinterpret_cast<GASEnvironment *>(call->unk18)),
                                   static_cast<TimerArguments *>(call)->FUN_00983430(1)->FUN_00983980(
                                       &Counted(), reinterpret_cast<GASEnvironment *>(call->unk18), -1))
                 : 0;
        intervalIndex = 2;
    }
    else if (static_cast<TimerArguments *>(call)->FUN_00983430(0)->type == 7)
    {
        Item *p = static_cast<Item *>(FUN_00419220(sizeof(Item)));
        item = p ? p->FUN_009CBF60(static_cast<TimerArguments *>(call)->FUN_00983430(0)->FUN_00982CA0(
                                       reinterpret_cast<GASEnvironment *>(call->unk18)),
                                   static_cast<TimerArguments *>(call)->FUN_00983430(1)->FUN_00983980(
                                       &Counted(), reinterpret_cast<GASEnvironment *>(call->unk18), -1))
                 : 0;
        intervalIndex = 2;
    }
    else
    {
        return;
    }

    int i = intervalIndex;
    if (!static_cast<TimerArguments *>(call)->HasArguments(i))
    {
        if (item)
        {
            item->FUN_00956050();
            GMemory::Free(item);
        }
        return;
    }

    GFxCharacter *provider = reinterpret_cast<TimerEnvironment *>(call->unk18)->GetProvider();
    if (provider)
    {
        Result *handle = provider->get()->FUN_0097DC20();
        if (handle)
            ++handle->refs;
        Result *old = item->result;
        if (old && --old->refs <= 0)
        {
            old->FUN_0097B320();
            GMemory::Free(old);
        }
        item->result = handle;
    }

    TimerValue *number = static_cast<TimerArguments *>(call)->FUN_00983430(i);
    item->interval = (int)number->FUN_00983A20(reinterpret_cast<GASEnvironment *>(call->unk18));
    ++i;
    if (i < call->unk1C)
    {
        GFxArrayData *array = &item->array;
        do
        {
            TimerValue *value = static_cast<TimerArguments *>(call)->FUN_00983430(i);
            unsigned n = array->size + 1;
            array->FUN_00924320(n);
            (static_cast<TimerValue *>(array->data) + n - 1)->FUN_00983480(value);
            ++i;
        } while (i < call->unk1C);
    }

    ScaleformObject *owner = FUN_00930D10(reinterpret_cast<GASEnvironment *>(call->unk18));
    int id = owner->Add(item);
    out = reinterpret_cast<Value *>(call->unk04);
    if (out->type >= 5)
        out->FUN_00983360();
    out->type = 3;
    *reinterpret_cast<double *>(out->pad + 3) = (double)id;
    item->FUN_009CBD50(owner);
}
