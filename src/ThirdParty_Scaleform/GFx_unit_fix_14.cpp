#include "gfx/GRefCount.h"
#include <stddef.h>
#include <new>
#include "GASGlobalContext.h" // verified class header (tools/adopt.py)

// From src/ThirdParty_Scaleform/0x009BFD20_FUN_009BFD20.cpp
struct CompareThing
{
    int value;
    bool operator!=(const CompareThing &other) const;
};
struct State_9BFD20
{
    void *unk0;
    void *unk4;
};
struct Unknown980BD0;
struct GASValue
{
    unsigned char type;
    CompareThing data;
    int unk08, unk0C;
    GASValue(int *param);
    GASValue(Unknown980BD0 *) throw();
    CompareThing *FUN_00983020(GASValue *dst, unsigned int flags);
    bool FUN_00980CF0(const CompareThing &other) const;
    void FUN_00983360();
};
struct Owner
{
    int pad[20];
    GASValue value;
    bool FUN_009BFD20();
};
extern int DAT_009BF730;
void __fastcall FUN_00980BF0(State_9BFD20 *state);
// Compares the embedded GASValue with a converted value, then releases both
// temporaries.
// FUNCTION: 0x009BFD20
bool Owner::FUN_009BFD20()
{
    State_9BFD20 state;
    CompareThing *result = GASValue(&DAT_009BF730).FUN_00983020((GASValue *)&state, 0);
    bool changed = value.FUN_00980CF0(*result);
    FUN_00980BF0(&state);
    GASValue *temporary = (GASValue *)((char *)&state + 12);
    if (temporary->type >= 5)
        temporary->FUN_00983360();
    return changed;
}

// From src/ThirdParty_Scaleform/0x009BFD70_FUN_009BFD70.cpp
struct State
{
    int a, b, c;
};
struct FUN_00980C80_owner
{
    int a, b, c;
    void FUN_00980E50(const FUN_00980C80_owner &);
};
struct Movie
{
    char pad[0x1f4];
    int unk1F4;
    char pad1[0x9c];
    unsigned char unk294;
};
struct Context_9BFD70
{
    char pad[0x78];
    Movie *unk78;
};
struct Result
{
    char pad[0x9cc];
    unsigned char unk9CC;
};
Result *__fastcall FUN_00930D10(Context_9BFD70 *);
void __fastcall FUN_00980BF0(State *);
struct GASObject
{
    void SetMember(Context_9BFD70 *, int *, GASValue *, void *);
};
struct GASMouseCtorFunction : GASObject
{
    char pad[0x40];
    FUN_00980C80_owner unk40;
    void FUN_009BFD70(Context_9BFD70 *, int *, GASValue *, void *);
};
// Updates the mouse state when the selected value matches, then forwards the
// call.
// FUNCTION: 0x009BFD70
void GASMouseCtorFunction::FUN_009BFD70(Context_9BFD70 *context, int *value, GASValue *arg, void *fourth)
{
    if (*value == context->unk78->unk1F4 && context->unk78->unk294 == 1)
    {
        State state;
        unk40.FUN_00980E50(*(FUN_00980C80_owner *)arg->FUN_00983020((GASValue *)&state, (unsigned int)context));
        FUN_00980BF0(&state);
        bool result = ((Owner *)((char *)this - 0x10))->FUN_009BFD20();
        FUN_00930D10(context)->unk9CC = result;
    }
    GASObject::SetMember(context, value, arg, fourth);
}

// From src/ThirdParty_Scaleform/0x009CB160_FUN_009CB160.cpp
struct Obj;
struct Ops
{
    void(__thiscall *add)(Obj *);
    void(__fastcall *release)(Obj *, int);
};
struct Obj
{
    int pad[2];
    Ops *ops;
};
struct Ptr
{
    Obj *p;
};
struct AutoPtr
{
    Obj *p;
    AutoPtr()
    {
    }
    ~AutoPtr() throw()
    {
        if (p)
            p->ops->release(p, 0);
    }
};
struct Ctx
{
    void *p;
    unsigned char type;
};
class GASImeCtorFunction
{
  public:
    int pad[13];
    GASImeCtorFunction(Ctx *) throw();
};
class GASImeProto
{
  public:
    int pad[19];
    GASImeProto(int *, int, int) throw();
};
struct Unknown980BD0
{
    void FUN_00980BD0(int, unsigned char);
};
Ptr *__fastcall FUN_00939640(void *, void *, Ptr *, unsigned) throw();
__forceinline Ptr *FetchPrototype(GASGlobalContext *context, const AutoPtr &out, unsigned key) throw()
{
    return ((Ptr * (__thiscall *)(GASGlobalContext *, const AutoPtr &, unsigned)) FUN_00939640)(context, out, key);
}
struct Table
{
    void FUN_00928250(void *);
};
struct ValueStorage
{
    int pad[4];
};
struct Value
{
    unsigned char type;
    int a, b, c;
    void FUN_00983360();
};
struct Manager
{
    char pad[16];
    void *vtable;
};
struct Pair
{
    int *key;
    Ptr *value;
};

__forceinline GASImeProto *BuildProto(GASImeProto *p, int *ctx, int parent, int result)
{
    return new (p) GASImeProto(ctx, parent, result);
}
// Creates and registers the IME constructor and prototype.
// FUNCTION: 0x009CB160
Unknown980BD0 *FUN_009CB160(Unknown980BD0 *result, GASGlobalContext *context)
{
    int key;
    Ptr p;
    union {
        Value v;
        struct
        {
            Ctx ctx;
            Pair pair;
        } data;
    } u;
    *(void *volatile *)&u.data.ctx.p = context;
    u.data.ctx.type = 8;
    GASImeCtorFunction *ctor = (GASImeCtorFunction *)GMemory::Alloc(0x34);
    if (ctor)
    {
        ctor->pad[1] = 0x56471e89;
        ctor->pad[2] = 0x9fe1234a;
        ctor = new (ctor) GASImeCtorFunction(&u.data.ctx);
    }
    else
        ctor = 0;
    result->FUN_00980BD0((int)ctor, 0);
    GASImeProto *proto = (GASImeProto *)GMemory::Alloc(0x4c);
    proto = proto ? (proto->pad[1] = 0x56471e89, proto->pad[2] = 0x9fe1234a,
                     BuildProto(proto, (int *)&u.data.ctx, (int)FetchPrototype(context, AutoPtr(), 1)->p, (int)result))
                  : 0;
    if (proto)
        ((Obj *)proto)->ops->add((Obj *)proto);
    p.p = (Obj *)proto;
    key = 0x16;
    u.data.pair.key = &key;
    u.data.pair.value = &p;
    ((Table *)&context->m270)->FUN_00928250(&u.data.pair);
    if (p.p)
        p.p->ops->release(p.p, 0);
    char flag = 0;
    ValueStorage temp;
    typedef void(__thiscall * Call)(void *, Value *, int *, void *, char *);
    GASGlobalContext *saved = context;
    void *vt = (*(Manager **)(saved->pad27c + 8))->vtable;
call_again:
    ((Call) * (void **)((char *)vt + 0x30))(&(*(Manager **)(saved->pad27c + 8))->vtable, &u.v,
                                            (int *)(saved->pad14 + 0x54), new (&temp) GASValue(result), &flag);
    if (((Value *)&temp)->type >= 5)
        ((Value *)&temp)->FUN_00983360();
    if (proto)
        ((Obj *)proto)->ops->release((Obj *)proto, 0);
    return result;
}

// From src/ThirdParty_Scaleform/0x009CBBF0_FUN_009CBBF0.cpp
class GASExternalInterfaceCtorFunction
{
  public:
    int pad[13];
    GASExternalInterfaceCtorFunction(Ctx *) throw();
};
class GASExternalInterfaceProto
{
  public:
    int pad[19];
    GASExternalInterfaceProto(int *, int, int) throw();
};
struct Context
{
    Ptr *FUN_00939640(const AutoPtr &, unsigned) throw();
    char pad[0x80];
    int unk80;
    char pad84[0x1ec];
    Table table;
    char pad274[0x14];
    Manager *manager;
};

__forceinline GASExternalInterfaceProto *BuildProto(GASExternalInterfaceProto *p, int *ctx, int parent, int result)
{
    return new (p) GASExternalInterfaceProto(ctx, parent, result);
}
// Creates and registers the external interface constructor and prototype.
// FUNCTION: 0x009CBBF0
Unknown980BD0 *FUN_009CBBF0(Unknown980BD0 *result, Context *context)
{
    int key;
    Ptr p;
    union {
        Value v;
        struct
        {
            Ctx ctx;
            Pair pair;
        } data;
    } u;
    *(void *volatile *)&u.data.ctx.p = context;
    u.data.ctx.type = 8;
    GASExternalInterfaceCtorFunction *ctor = (GASExternalInterfaceCtorFunction *)GMemory::Alloc(0x34);
    if (ctor)
    {
        ctor->pad[1] = 0x56471e89;
        ctor->pad[2] = 0x9fe1234a;
        ctor = new (ctor) GASExternalInterfaceCtorFunction(&u.data.ctx);
    }
    else
        ctor = 0;
    result->FUN_00980BD0((int)ctor, 0);
    GASExternalInterfaceProto *proto = (GASExternalInterfaceProto *)GMemory::Alloc(0x4c);
    proto = proto ? (proto->pad[1] = 0x56471e89, proto->pad[2] = 0x9fe1234a,
                     BuildProto(proto, (int *)&u.data.ctx, (int)context->FUN_00939640(AutoPtr(), 1)->p, (int)result))
                  : 0;
    if (proto)
        ((Obj *)proto)->ops->add((Obj *)proto);
    p.p = (Obj *)proto;
    key = 0x1c;
    u.data.pair.key = &key;
    u.data.pair.value = &p;
    context->table.FUN_00928250(&u.data.pair);
    if (p.p)
        p.p->ops->release(p.p, 0);
    char flag = 0;
    ValueStorage temp;
    typedef void(__thiscall * Call)(void *, Value *, int *, void *, char *);
    Context *saved = context;
    void *vt = saved->manager->vtable;
call_again:
    ((Call) * (void **)((char *)vt + 0x30))(&saved->manager->vtable, &u.v, &saved->unk80, new (&temp) GASValue(result),
                                            &flag);
    if (((Value *)&temp)->type >= 5)
        ((Value *)&temp)->FUN_00983360();
    if (proto)
        ((Obj *)proto)->ops->release((Obj *)proto, 0);
    return result;
}
