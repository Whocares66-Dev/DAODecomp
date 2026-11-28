#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
#include <new>

// From src/ThirdParty_Scaleform/0x0099CC40_FUN_0099CC40.cpp
// Candidate for 0x0099CC40 GASObject::GASObject. Check: python
// tools/daocheck.py <this file>

void __fastcall FUN_00980BA0(char *, void *, void *, unsigned char);

// The GASObject's state record at +0x18: a cleared flag, a 12-byte state set
// through FUN_00980BA0, two more fields.
struct GASObjectData
{
    __forceinline GASObjectData() throw();
    int unk18;
    int unk1C[3];
    int unk28;
    unsigned char unk2C;
};

class GASObject : public GRefCountBaseImpl, public GASObjectInterface
{
  public:
    GASObject(int *a, int b) throw();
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
    void vfunction16(int *a, int b);
    void FUN_0099ADF0();
    GASObjectData data;
};

// FUNCTION: 0x0099CC40
GASObject::GASObject(int *a, int b) throw()
{
    FUN_0099ADF0();
    ((GASObject *)((char *)this + 0x10))->vfunction16(a, b);
}

__forceinline GASObjectData::GASObjectData() throw()
{
    unk18 = 0;
    ((void(__thiscall *)(char *, void *, unsigned char))FUN_00980BA0)((char *)unk1C, 0, 0);
    unk28 = 0;
    unk2C = 0;
}

// From src/ThirdParty_Scaleform/0x009BD150_FUN_009BD150.cpp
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
struct GASLoadVarsLoaderCtorFunction
{
    int pad[13];
    GASLoadVarsLoaderCtorFunction(Ctx *) throw();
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
struct GASLoadVarsProto : Obj
{
    int pad2[21];
    GASLoadVarsProto(int *, int, int) throw();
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
;

struct Handler : GRefCountBaseImpl, GASObjectInterface
{
};
struct Context
{
    char pad[0x8c];
    int unk8C;
    char pad90[0x1e0];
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
// Initializes the load variables constructor and prototype in the context.
// FUNCTION: 0x009BD150
Unknown980BD0 *FUN_009BD150(Unknown980BD0 *volatile out, Context *volatile context)
{
    Ptr retained;
    Locals locals;
    Context *c = context;
    locals.storage.init.ctx.p = c;
    locals.storage.init.ctx.kind = 8;
    GASLoadVarsLoaderCtorFunction *ctor = new GASLoadVarsLoaderCtorFunction(&locals.storage.init.ctx);
    Unknown980BD0 *saved = out;
    saved->FUN_00980BD0((int)ctor, 0);
    GASLoadVarsProto *proto =
        new GASLoadVarsProto((int *)&locals.storage.init.ctx, (int)TempPtr().Fetch(c, 1), (int)saved);
    if (proto)
        proto->ops->add(proto);
    retained.p = proto;
    int key = 0x1f;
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
    (*slot)(h, (Value *)&locals.storage.init.ctx, &c->unk8C,
            &locals.temp.GASValue::GASValue(*reinterpret_cast<const GASFunctionRef *>((int *)out)), flag);
    if (locals.temp.type >= 5)
        ((Value *)&locals.temp)->FUN_00983360();
    if (proto)
        proto->ops->release(proto, 0);

    return out;
}
