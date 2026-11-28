#include "gfx/GRefCount.h"
#include "GASGlobalContext.h"   // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)

struct Argument;
struct Value
{
    unsigned char type;
    unsigned char pad1, pad2, pad3;
    int data;
    int rest1, rest2;
    void FUN_00983360();
    void FUN_00983480(const Value *);
};
struct ScaleformObject
{
    bool FUN_00920370(Argument *, const char *, Value *);
};

struct MatrixValues
{
    Value a, b, c, d, tx, ty;
};
// Reads the six matrix properties, supplying identity defaults.

struct Data
{
    int pad[0x1d8 / 4];
    int unk1D8;
    int unk1DC;
};
struct Input
{
    int pad[0x78 / 4];
    Data *unk78;
};
struct Interface
{
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0C();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1C();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2C();
    virtual void f30();
    virtual void f34(Data **, int *, void *);
};
struct Output
{
    int pad[4];
    Interface iface;
};
// Invokes the interface twice with adjacent fields and buffers.

struct Obj;
struct Ops
{
    void(__thiscall *add)(Obj *);
    void(__fastcall *release)(Obj *, int);
};

struct Obj
{
    int unk0, unk4;
    Ops *ops;
};

struct Ptr
{
    Obj *p;
};

struct TempPtr : Ptr
{
    TempPtr()
    {
    }
    ~TempPtr() throw()
    {
        if (p)
            p->ops->release(p, 0);
    }
};

struct GASGlobalContext;
struct GASStringContext
{
    GASGlobalContext *global;
    unsigned char version;
};

struct GASPointCtorFunction;
struct Unknown980BD0
{
    void FUN_00980BD0(GASPointCtorFunction *, unsigned char);
};

__forceinline void *AllocateObject(unsigned size)
{
    unsigned *words = static_cast<unsigned *>(GMemory::Alloc(size));
    if (words)
    {
        words[1] = 0x56471e89;
        words[2] = 0x9fe1234a;
    }
    return words;
}

struct GASPointCtorFunction
{
    int unk0[13];
    static void *operator new(unsigned size) throw()
    {
        return AllocateObject(size);
    }
    GASPointCtorFunction(GASStringContext *) throw();
};

struct GASPointProto : Obj
{
    int unkC[16];
    static void *operator new(unsigned size) throw()
    {
        return AllocateObject(size);
    }
    GASPointProto(GASStringContext *, Obj *, Unknown980BD0 *) throw();
};

GASValue *__fastcall FUN_00982C80(GASValue *, void *, Unknown980BD0 *);
struct GASString
{
    void *node;
};

typedef void(__thiscall *PublishMethod)(GASObjectInterface *, GASStringContext *, GASString *, GASValue *,
                                        const unsigned char &);
// Dispatch table for the package object interface at +0x10.
struct InterfaceOps
{
    void *pad0[12];
    PublishMethod call;
};

struct Pair
{
    const int *key;
    Ptr *value;
};

struct Table
{
    void FUN_00928250(const Pair *);
};
__declspec(nothrow) Ptr *__fastcall FUN_00939640(GASGlobalContext *, void *, Ptr *, unsigned);

__forceinline Obj *Lookup(GASGlobalContext *ctx, const TempPtr &temp, unsigned key)
{
    return ((Ptr * (__thiscall *)(GASGlobalContext *, Ptr *, unsigned)) FUN_00939640)(ctx, const_cast<TempPtr *>(&temp),
                                                                                      key)
        ->p;
}

// Registers the Point prototype and publishes its constructor in the package.

// From src/ThirdParty_Scaleform/0x009C4B20_FUN_009C4B20.cpp
// FUNCTION: 0x009C4B20
MatrixValues *__fastcall FUN_009C4B20(char *self, void *, Argument *arg, MatrixValues *out)
{
    ScaleformObject *object = (ScaleformObject *)(self + 0x10);
    Value v;
    if (!object->FUN_00920370(arg, "a", &out->a))
    {
        v.type = 4;
        v.data = 1;
        out->a.FUN_00983480(&v);
        if (v.type >= 5)
            v.FUN_00983360();
    }
    if (!object->FUN_00920370(arg, "b", &out->b))
    {
        v.type = 4;
        v.data = 0;
        out->b.FUN_00983480(&v);
        if (v.type >= 5)
            v.FUN_00983360();
    }
    if (!object->FUN_00920370(arg, "c", &out->c))
    {
        v.type = 4;
        v.data = 0;
        out->c.FUN_00983480(&v);
        if (v.type >= 5)
            v.FUN_00983360();
    }
    if (!object->FUN_00920370(arg, "d", &out->d))
    {
        v.type = 4;
        v.data = 1;
        out->d.FUN_00983480(&v);
        if (v.type >= 5)
            v.FUN_00983360();
    }
    if (!object->FUN_00920370(arg, "tx", &out->tx))
    {
        v.type = 4;
        v.data = 0;
        out->tx.FUN_00983480(&v);
        if (v.type >= 5)
            v.FUN_00983360();
    }
    if (!object->FUN_00920370(arg, "ty", &out->ty))
    {
        v.type = 4;
        v.data = 0;
        out->ty.FUN_00983480(&v);
        if (v.type >= 5)
            v.FUN_00983360();
    }
    return out;
}

// From src/ThirdParty_Scaleform/0x009C66E0_FUN_009C66E0.cpp
// FUNCTION: 0x009C66E0
void FUN_009C66E0(Input *input, Output *output, char *buffer)
{
    Data **data = &input->unk78;
    Interface *iface = &output->iface;
    iface->f34(data, &(*data)->unk1D8, buffer);
    iface->f34(data, &(*data)->unk1DC, buffer + 0x10);
}

// From src/ThirdParty_Scaleform/0x009C7C90_FUN_009C7C90.cpp
// FUNCTION: 0x009C7C90
Unknown980BD0 *FUN_009C7C90(Unknown980BD0 *destination, GASGlobalContext *context)
{
    GASGlobalContext *ctx = context;
    int key;
    GASStringContext sc;
    sc.global = ctx;
    sc.version = 8;
    GASPointCtorFunction *ctor = new GASPointCtorFunction(&sc);
    Unknown980BD0 *out = *reinterpret_cast<Unknown980BD0 *volatile *>(&destination);
    out->FUN_00980BD0(ctor, 0);
    GASPointProto *proto = new GASPointProto(&sc, Lookup(ctx, TempPtr(), 1), out);
    if (proto)
        proto->ops->add(proto);

    Ptr p;
    p.p = proto;
    key = 14;
    Pair pair = {&key, &p};
    reinterpret_cast<Table *>(&ctx->m270)->FUN_00928250(&pair);
    if (p.p)
        p.p->ops->release(p.p, 0);

    void *package = *reinterpret_cast<void **>(ctx->pad27c + 4);
    const unsigned char flags = 0;
    InterfaceOps *dispatch = *reinterpret_cast<InterfaceOps **>(static_cast<char *>(package) + 0x10);
    GASValue value;
    dispatch->call(
        reinterpret_cast<GASObjectInterface *>(static_cast<char *>(*reinterpret_cast<void **>(ctx->pad27c + 4)) + 0x10),
        &sc, reinterpret_cast<GASString *>(ctx->pad14 + 0x34),
        ((GASValue * (__thiscall *)(GASValue *, Unknown980BD0 *)) FUN_00982C80)(&value, out), flags);
    if (value.type >= 5)
        value.FUN_00983360();
    if (proto)
        proto->ops->release(proto, 0);
    return destination;
}
