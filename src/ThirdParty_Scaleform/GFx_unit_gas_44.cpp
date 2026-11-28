#include "gfx/GRefCount.h"
#include <intrin.h>
#include "GASGlobalContext.h"   // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
#include <new>
#include "GRefCountBaseImpl.h" // verified class header (tools/adopt.py)

// From src/ThirdParty_Scaleform/0x009AE150_FUN_009AE150.cpp
#pragma intrinsic(_ReadWriteBarrier)
class GASObject;
struct RefTarget
{
    void *unk0;
    void(__fastcall *unk4)(GASObject *, int);
};
struct GASStringContext;
class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface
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
    virtual void vf15();
    int pad18[6];
    GASObject(int) throw();
    void FUN_00920440(GASStringContext *, GASObject *);
};
struct GlobalLookup
{
    GPtr<GASObject> FUN_00939640(unsigned);
};
typedef GPtr<GASObject>(__thiscall *LookupObject)(GASGlobalContext *, unsigned);
struct GASStringContext
{
    GASGlobalContext *global;
};
struct Input
{
    int pad0[30];
    GASStringContext context;
};
void FUN_009A4920(GASStringContext *, GASObject *);
void FUN_009A42A0(Input *, GASObject *, GASObject *);
struct Zero
{
    int value;
    __forceinline Zero(int n) : value(n)
    {
    }
};
class GASStyleSheetObject : public GASObject
{
  public:
    virtual ~GASStyleSheetObject() throw();
    Zero unk30;
    GASStyleSheetObject(Input *) throw();
};
// Initializes the stylesheet object and its associated state.
// FUNCTION: 0x009AE150
GASStyleSheetObject::GASStyleSheetObject(Input *input) throw() : GASObject(0), unk30(0)
{
    GASObject *object = (GASObject *)((char *)this + 16);
    {
        GPtr<GASObject> ptr = ((GlobalLookup *)input->context.global)->FUN_00939640(0x21);
        _ReadWriteBarrier();
        object->GASObject::FUN_00920440(&input->context, ptr.GetPtr());
    }
    FUN_009A4920(&input->context, object);
    FUN_009A42A0(input, object, object);
}

// From src/ThirdParty_Scaleform/0x009AEBC0_FUN_009AEBC0.cpp
class GASMovieClipLoader
{
  public:
    GASMovieClipLoader(int);
    virtual ~GASMovieClipLoader();
    int pad[3];
};
namespace
{
class __declspec(novtable) GASObject
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void SetMember();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
};
class StatusWindowLoader : public GASMovieClipLoader, public GASObject
{
  public:
    int pad[8];
    int unk34;
    int *unk38;
    StatusWindowLoader(int, int *, int);
};
// FUNCTION: 0x009AEBC0
StatusWindowLoader::StatusWindowLoader(int a, int *b, int c) : GASMovieClipLoader(c), GASObject()
{
    unk34 = a;
    unk38 = b;
}
} // namespace

// From src/ThirdParty_Scaleform/0x009B5AB0_FUN_009B5AB0.cpp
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
struct GASStringCtorFunction
{
    int pad[13];
    GASStringCtorFunction(Ctx *) throw();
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
struct GASStringProto : Obj
{
    int pad2[17];
    GASStringProto(int *, int, int) throw();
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
    char pad[0x1c];
    int unk64;
    char pad68[0x250];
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
// Initializes the string constructor and prototype in the context.
// FUNCTION: 0x009B5AB0
Unknown980BD0 *FUN_009B5AB0(Unknown980BD0 *volatile out, Context *volatile context)
{
    Ptr retained;
    Locals locals;
    Context *c = context;
    locals.storage.init.ctx.p = c;
    locals.storage.init.ctx.kind = 8;
    GASStringCtorFunction *ctor = new GASStringCtorFunction(&locals.storage.init.ctx);
    Unknown980BD0 *saved = out;
    saved->FUN_00980BD0((int)ctor, 0);
    GASStringProto *proto = new GASStringProto((int *)&locals.storage.init.ctx, (int)TempPtr().Fetch(c, 1), (int)saved);
    if (proto)
        proto->ops->add(proto);
    retained.p = proto;
    int key = 0x3;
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
