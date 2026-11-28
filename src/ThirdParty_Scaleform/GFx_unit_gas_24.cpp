#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
#include <new>

// From src/ThirdParty_Scaleform/0x009827C0_FUN_009827C0.cpp
struct State
{
    int a, b, c;
    ~State() throw();
};
void __fastcall FUN_00980BF0(State *);
inline State::~State() throw()
{
    FUN_00980BF0(this);
}
struct Holder
{
    int x;
    ~Holder() throw();
    void FUN_00924F90();
};
inline Holder::~Holder() throw()
{
    FUN_00924F90();
}
struct Table;
void __fastcall FUN_00926390(Table **);
struct Hash
{
    Table *table;
    void FUN_00924580(int);
};

struct GASObject : GRefCountBaseImpl, GASObjectInterface
{
    virtual bool SetMember(GASEnvironment *, const GASValue &, const GASValue &, const GASPropFlags &);
    virtual bool SetMember(GASEnvironment *, const GASString &, const GASValue &, const GASPropFlags &);
    virtual bool GetMember(GASEnvironment *, const GASValue &, GASValue *);
    virtual bool GetMember(GASEnvironment *, const GASString &, GASValue *);
    virtual bool FindMember(GASStringContext *, const GASString &, GASMember *);
    virtual bool DeleteMember(GASStringContext *, const GASString &);
    virtual bool SetMemberFlags(GASStringContext *, const GASString &, unsigned char);
    virtual void VisitMembers(GASStringContext *, MemberVisitor *, unsigned int) const;
    virtual bool HasMember(GASStringContext *, const GASString &, bool);
    virtual bool SetMemberRaw(GASStringContext *, const GASString &, const GASValue &, const GASPropFlags &);
    virtual bool GetMemberRaw(GASStringContext *, const GASString &, GASValue *);
    virtual void vf15();
    virtual void vf18();
    virtual void vf19();
    Holder holder;
    State state;
    Hash *hash;
    int pad;
    virtual ~GASObject() throw();
};
inline GASObject::~GASObject() throw()
{
    Hash *p = hash;
    if (p)
    {
        FUN_00926390(&p->table);
        GMemory::Free(p);
    }
}
struct GASEnvironment;
template <class T, class U> struct GASPrototype : T
{
    virtual bool GetMemberRaw(GASStringContext *, const GASString &, GASValue *);
    virtual void vf18();
    virtual void vf19();
    State state1;
    State state2;
    Hash *hash2;
    virtual ~GASPrototype() throw();
};
// Releases the prototype's owned tables and state.
// FUNCTION: 0x009827C0
template <> GASPrototype<GASObject, GASEnvironment>::~GASPrototype() throw()
{
    Hash *p = hash2;
    if (p)
    {
        p->FUN_00924580(0);
        if (p->table)
            GMemory::Free(p->table);
        GMemory::Free(p);
    }
}

// From src/ThirdParty_Scaleform/0x009BC050_FUN_009BC050.cpp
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
struct TempPtr
{
    Obj *p;
    TempPtr() throw()
    {
    }
    Obj *Fetch(void *, unsigned) throw();
    operator Obj *() const throw()
    {
        return p;
    }
    ~TempPtr() throw()
    {
        if (p)
            p->ops->release(p, 0);
    }
};
struct Ctx
{
    void *p;
    unsigned char kind;
};
struct GASMovieClipLoaderCtorFunction
{
    int pad[13];
    GASMovieClipLoaderCtorFunction(Ctx *) throw();
    static void *operator new(unsigned n) throw()
    {
        void *p = GMemory::Alloc(n);
        if (p)
        {
            ((int *)p)[1] = 0x56471e89;
            ((int *)p)[2] = 0x9fe1234a;
        }
        return p;
    }
};
struct GASMovieClipLoaderProto : Obj
{
    int pad2[17];
    GASMovieClipLoaderProto(int *, int, int) throw();
    static void *operator new(unsigned n) throw()
    {
        void *p = GMemory::Alloc(n);
        if (p)
        {
            ((int *)p)[1] = 0x56471e89;
            ((int *)p)[2] = 0x9fe1234a;
        }
        return p;
    }
};
struct Unknown980BD0
{
    void FUN_00980BD0(int, unsigned char);
};
Ptr *__fastcall FUN_00939640(void *, void *, Ptr *, unsigned) throw();
__forceinline Obj *TempPtr::Fetch(void *c, unsigned key) throw()
{
    return ((Ptr * (__thiscall *)(void *, Ptr *, unsigned)) FUN_00939640)(c, (Ptr *)this, key)->p;
}
struct Table
{
    void FUN_00928250(void *);
};
struct Value
{
    unsigned char type;
    char a, b, c;
    int data[2];
    void FUN_00983360();
};

struct Handler : GRefCountBaseImpl, GASObjectInterface
{
};
struct Context
{
    char pad[0x84];
    int unk64;
    char pad68[0x1e8];
    Table table;
    char pad274[0x1c];
    Handler *handler;
    TempPtr FUN_00939640(unsigned) throw();
};
struct Storage
{
    struct
    {
        Ctx ctx;
    } init;
};
struct Pair
{
    int *key;
    Ptr *value;
};
struct Locals
{
    Storage storage;
    Pair pair;
    GASValue temp;
};
// Initializes the movie clip loader constructor and prototype in the context.
// FUNCTION: 0x009BC050
Unknown980BD0 *FUN_009BC050(Unknown980BD0 *volatile out, Context *volatile context)
{
    Ptr retained;
    Locals locals;
    Context *c = context;
    locals.storage.init.ctx.p = c;
    locals.storage.init.ctx.kind = 8;
    GASMovieClipLoaderCtorFunction *ctor = new GASMovieClipLoaderCtorFunction(&locals.storage.init.ctx);
    Unknown980BD0 *saved = out;
    saved->FUN_00980BD0((int)ctor, 0);
    GASMovieClipLoaderProto *proto =
        new GASMovieClipLoaderProto((int *)&locals.storage.init.ctx, (int)TempPtr().Fetch(c, 1), (int)saved);
    if (proto)
        proto->ops->add(proto);
    retained.p = proto;
    int key = 0x1d;
    locals.pair.key = &key;
    locals.pair.value = &retained;
    c->table.FUN_00928250(&locals.pair);
    if (retained.p)
        retained.p->ops->release(retained.p, 0);
    unsigned char *flag = (unsigned char *)&context;
    typedef void(__thiscall * Call)(void *, Value *, void *, void *, unsigned char *);
    Handler *global = c->handler;
    __assume(global);
    GASObjectInterface *h = global;
    *flag = 0;

    Call *slot = (Call *)((char *)*(void **)h + 0x30);
    (*slot)(h, (Value *)&locals.storage.init.ctx, &c->unk64,
            &locals.temp.GASValue::GASValue(*reinterpret_cast<const GASFunctionRef *>((int *)out)), flag);
    if (locals.temp.type >= 5)
        ((Value *)&locals.temp)->FUN_00983360();
    if (proto)
        proto->ops->release(proto, 0);

    return out;
}
