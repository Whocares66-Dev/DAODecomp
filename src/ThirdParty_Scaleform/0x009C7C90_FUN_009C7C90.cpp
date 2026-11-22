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

struct GASValue {
    unsigned char type;
    int unk4, unk8, unkC;
    GASValue* FUN_00982C80(Unknown980BD0*);
    void FUN_00983360();
};

struct GASString { void* node; };
struct GASObjectInterface {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30(GASStringContext*, GASString*, GASValue*, const unsigned char*);
};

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
struct GASGlobalContext {
    int pad0[0x12];
    GASString pointName;
    int pad4C[0x89];
    Table table;
    int pad274[3];
    void* unk280;

    __declspec(nothrow) Ptr* FUN_00939640(Ptr* result, unsigned key);
};

__forceinline Obj* Lookup(GASGlobalContext* ctx, const TempPtr& temp, unsigned key) {
    return ctx->FUN_00939640(const_cast<TempPtr*>(&temp), key)->p;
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
    ctx->table.FUN_00928250(&pair);
    if (p.p)
        p.p->ops->release(p.p, 0);

    void* package = ctx->unk280;
    const unsigned char flags = 0;
    InterfaceOps* dispatch = *reinterpret_cast<InterfaceOps**>(static_cast<char*>(package) + 0x10);
    GASValue value;
    dispatch->call(reinterpret_cast<GASObjectInterface*>(static_cast<char*>(ctx->unk280) + 0x10), &sc, &ctx->pointName, value.FUN_00982C80(out), flags);
    if (value.type >= 5)
        value.FUN_00983360();
    if (proto)
        proto->ops->release(proto, 0);
    return destination;
}
