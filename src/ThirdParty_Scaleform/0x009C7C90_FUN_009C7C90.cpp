#include "GASGlobalContext.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h"  // verified class header (tools/adopt.py)
namespace GMemory {
    void* __stdcall Alloc(unsigned size);
}

struct Obj;
struct Ops {
    void (__thiscall *add)(Obj*);
    void (__fastcall *release)(Obj*, int);
};

struct Obj {
    int unk0, unk4;
    Ops* ops;
};

struct Ptr { Obj* p; };

struct TempPtr : Ptr {
    TempPtr() {}
    ~TempPtr() throw() {
        if (p)
            p->ops->release(p, 0);
    }
};

struct GASGlobalContext;
struct GASStringContext {
    GASGlobalContext* global;
    unsigned char version;
};

struct GASPointCtorFunction;
struct Unknown980BD0 {
    void FUN_00980BD0(GASPointCtorFunction*, unsigned char);
};

__forceinline void* AllocateObject(unsigned size) {
    unsigned* words = static_cast<unsigned*>(GMemory::Alloc(size));
    if (words) {
        words[1] = 0x56471e89;
        words[2] = 0x9fe1234a;
    }
    return words;
}

struct GASPointCtorFunction {
    int unk0[13];
    static void* operator new(unsigned size) throw() { return AllocateObject(size); }
    GASPointCtorFunction(GASStringContext*) throw();
};

struct GASPointProto : Obj {
    int unkC[16];
    static void* operator new(unsigned size) throw() { return AllocateObject(size); }
    GASPointProto(GASStringContext*, Obj*, Unknown980BD0*) throw();
};

GASValue* __fastcall FUN_00982C80(GASValue*, void*, Unknown980BD0*);
struct GASString { void* node; };

typedef void (__thiscall *PublishMethod)(GASObjectInterface*, GASStringContext*, GASString*, GASValue*, const unsigned char&);
// Dispatch table for the package object interface at +0x10.
struct InterfaceOps {
    void* pad0[12];
    PublishMethod call;
};

struct Pair {
    const int* key;
    Ptr* value;
};

struct Table { void FUN_00928250(const Pair*); };
__declspec(nothrow) Ptr* __fastcall FUN_00939640(GASGlobalContext*, void*, Ptr*, unsigned);

__forceinline Obj* Lookup(GASGlobalContext* ctx, const TempPtr& temp, unsigned key) {
    return ((Ptr* (__thiscall *)(GASGlobalContext*, Ptr*, unsigned))FUN_00939640)(ctx, const_cast<TempPtr*>(&temp), key)->p;
}

// Registers the Point prototype and publishes its constructor in the package.
// FUNCTION: 0x009C7C90
Unknown980BD0* FUN_009C7C90(Unknown980BD0* destination, GASGlobalContext* context) {
    GASGlobalContext* ctx = context;
    int key;
    GASStringContext sc;
    sc.global = ctx;
    sc.version = 8;
    GASPointCtorFunction* ctor = new GASPointCtorFunction(&sc);
    Unknown980BD0* out = *reinterpret_cast<Unknown980BD0* volatile*>(&destination);
    out->FUN_00980BD0(ctor, 0);
    GASPointProto* proto = new GASPointProto(&sc, Lookup(ctx, TempPtr(), 1), out);
    if (proto)
        proto->ops->add(proto);

    Ptr p;
    p.p = proto;
    key = 14;
    Pair pair = {&key, &p};
    reinterpret_cast<Table*>(&ctx->m270)->FUN_00928250(&pair);
    if (p.p)
        p.p->ops->release(p.p, 0);

    void* package = *reinterpret_cast<void**>(ctx->pad27c + 4);
    const unsigned char flags = 0;
    InterfaceOps* dispatch = *reinterpret_cast<InterfaceOps**>(static_cast<char*>(package) + 0x10);
    GASValue value;
    dispatch->call(reinterpret_cast<GASObjectInterface*>(static_cast<char*>(*reinterpret_cast<void**>(ctx->pad27c + 4)) + 0x10), &sc, reinterpret_cast<GASString*>(ctx->pad14 + 0x34), ((GASValue* (__thiscall *)(GASValue*, Unknown980BD0*))FUN_00982C80)(&value, out), flags);
    if (value.type >= 5)
        value.FUN_00983360();
    if (proto)
        proto->ops->release(proto, 0);
    return destination;
}
