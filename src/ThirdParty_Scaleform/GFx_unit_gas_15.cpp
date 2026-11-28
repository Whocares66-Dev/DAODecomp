#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
#include <new>

// From src/ThirdParty_Scaleform/0x0096D660_GASMovieClipProto_GASMovieClipProto.cpp
class GASObject : public GASObjectInterface
{
  public:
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
};
class GASMovieClipObject : public GASObject
{
  public:
    virtual bool SetMember(GASEnvironment *, const GASValue &, const GASValue &, const GASPropFlags &);
    virtual bool GetMember(GASEnvironment *, const GASValue &, GASValue *);
    virtual bool GetMember(GASEnvironment *, const GASString &, GASValue *);
    virtual bool FindMember(GASStringContext *, const GASString &, GASMember *);
    virtual bool DeleteMember(GASStringContext *, const GASString &);
    virtual bool SetMemberFlags(GASStringContext *, const GASString &, unsigned char);
    virtual bool HasMember(GASStringContext *, const GASString &, bool);
    virtual bool SetMemberRaw(GASStringContext *, const GASString &, const GASValue &, const GASPropFlags &);
    virtual bool GetMemberRaw(GASStringContext *, const GASString &, GASValue *);
    virtual void vf15();
    void vfunction13(int *, void *, void *, void *) throw();
};

template <class T, class E> class GASPrototype : public GRefCountBaseImpl, public T
{
  public:
    GASPrototype(int *, int, int);
    virtual ~GASPrototype() throw();
};
class GASMovieClipProto : public GASPrototype<GASMovieClipObject, GASEnvironment>
{
  public:
    GASMovieClipProto(int *, int, int);
    void FUN_0096A330(int *, void *, int) throw();
    virtual void vf2();
};
extern int DAT_00B4D310;

inline void ReleaseValue(GASValue &value) throw()
{
    value.FUN_00983360();
}
// FUNCTION: 0x0096D660
GASMovieClipProto::GASMovieClipProto(int *env, int a, int b)
    : GASPrototype<GASMovieClipObject, GASEnvironment>(env, a, b)
{
    FUN_0096A330(env, &DAT_00B4D310, a);
    GASValue value;
    *(char *)&b = 3;
    value.type = 2;
    *(char *)&value.data0 = 1;
    GASMovieClipObject::vfunction13(env, (char *)*env + 0x1d4, &value, &b);
    if (value.type >= 5)
        ReleaseValue(value);
}

// From src/ThirdParty_Scaleform/0x009BF360_FUN_009BF360.cpp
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
struct GASSelectionCtorFunction
{
    int pad[13];
    GASSelectionCtorFunction(Ctx *) throw();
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
struct GASSelectionProto : Obj
{
    int pad2[16];
    GASSelectionProto(int *, int, int) throw();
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
    char pad[0x64];
    int unk64;
    char pad68[0x208];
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
// Initializes the selection constructor and prototype in the context.
// FUNCTION: 0x009BF360
Unknown980BD0 *FUN_009BF360(Unknown980BD0 *volatile out, Context *volatile context)
{
    Ptr retained;
    Locals locals;
    Context *c = context;
    locals.storage.init.ctx.p = c;
    locals.storage.init.ctx.kind = 8;
    GASSelectionCtorFunction *ctor = new GASSelectionCtorFunction(&locals.storage.init.ctx);
    Unknown980BD0 *saved = out;
    saved->FUN_00980BD0((int)ctor, 0);
    GASSelectionProto *proto =
        new GASSelectionProto((int *)&locals.storage.init.ctx, (int)TempPtr().Fetch(c, 1), (int)saved);
    if (proto)
        proto->ops->add(proto);
    retained.p = proto;
    int key = 0x15;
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
