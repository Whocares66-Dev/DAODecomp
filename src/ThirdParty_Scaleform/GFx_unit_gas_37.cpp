#include <new>
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "gfx/GMemory.h"
#include "gfx/GRefCount.h"

// From src/ThirdParty_Scaleform/0x009A4D40_FUN_009A4D40.cpp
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
struct GASAsBroadcasterCtorFunction
{
    int pad[13];
    GASAsBroadcasterCtorFunction(Ctx *) throw();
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
struct GASAsBroadcasterProto : Obj
{
    int pad2[19];
    GASAsBroadcasterProto(int *, int, int) throw();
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
    char pad[0x5c];
    int unk64;
    char pad68[0x210];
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
// Initializes the broadcaster constructor and prototype in the context.
// FUNCTION: 0x009A4D40
Unknown980BD0 *FUN_009A4D40(Unknown980BD0 *volatile out, Context *volatile context)
{
    Ptr retained;
    Locals locals;
    Context *c = context;
    locals.storage.init.ctx.p = c;
    locals.storage.init.ctx.kind = 8;
    GASAsBroadcasterCtorFunction *ctor = new GASAsBroadcasterCtorFunction(&locals.storage.init.ctx);
    Unknown980BD0 *saved = out;
    saved->FUN_00980BD0((int)ctor, 0);
    GASAsBroadcasterProto *proto =
        new GASAsBroadcasterProto((int *)&locals.storage.init.ctx, (int)TempPtr().Fetch(c, 1), (int)saved);
    if (proto)
        proto->ops->add(proto);
    retained.p = proto;
    int key = 0x13;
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

// From src/ThirdParty_Scaleform/0x009AE260_FUN_009AE260.cpp
class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface
{
  public:
    virtual bool GetMemberRaw(GASStringContext *, const GASString &, GASValue *);
    virtual bool SetMemberRaw(GASStringContext *, const GASString &, const GASValue &, const GASPropFlags &);
    virtual bool HasMember(GASStringContext *, const GASString &, bool);
    virtual void VisitMembers(GASStringContext *, MemberVisitor *, unsigned int) const;
    virtual bool SetMemberFlags(GASStringContext *, const GASString &, unsigned char);
    virtual bool DeleteMember(GASStringContext *, const GASString &);
    virtual bool FindMember(GASStringContext *, const GASString &, GASMember *);
    virtual bool GetMember(GASEnvironment *, const GASString &, GASValue *);
    virtual bool GetMember(GASEnvironment *, const GASValue &, GASValue *);
    virtual bool SetMember(GASEnvironment *, const GASString &, const GASValue &, const GASPropFlags &);
    virtual bool SetMember(GASEnvironment *, const GASValue &, const GASValue &, const GASPropFlags &);
    int pad2[6];
    GASObject(int) throw();
    void vfunction16(void *, void *);
};
struct GASValue;
struct StyleSheetField
{
    int value;
    StyleSheetField(int **c, int a, GASObject *p) : value(0)
    {
        p->GASObject::vfunction16(c, (void *)a);
    }
};
class GASStyleSheetObject : public GASObject
{
  public:
    virtual void vf15();
    StyleSheetField unk30;
    bool FUN_009AC540(int **, GASValue *);
    GASStyleSheetObject(int **c, int &a) throw() : GASObject(0), unk30(c, a, (GASObject *)((char *)this + 0x10))
    {
    }
};
struct State
{
    void *object;
    int pad[2];
    void FUN_00980BA0(void *, unsigned char);
    void FUN_00980C30(unsigned char);
};
class GASEnvironment;
template <class T, class U> class GASPrototype : public T
{
  public:
    virtual bool GetMemberRaw(GASStringContext *, const GASString &, GASValue *);
    virtual void vf18();
    virtual void vf19();
    State unk34;
    State unk40;
    int unk4C;
    GASPrototype(int **, int, int *) throw();
    virtual ~GASPrototype() throw();
};
struct ProtoInterfaces
{
    void *table;
    void FUN_00924580(int);
};
void __fastcall FUN_00980BF0(State *);
// Frees the interface table and drops both constructor references; the base
// destructor runs after (inlined in the scalar deleting destructor at 0x009AE480).
template <class T, class U> GASPrototype<T, U>::~GASPrototype() throw()
{
    ProtoInterfaces *p = (ProtoInterfaces *)unk4C;
    if (p)
    {
        p->FUN_00924580(0);
        if (p->table)
            GMemory::Free(p->table);
        GMemory::Free(p);
    }
    FUN_00980BF0(&unk40);
    FUN_00980BF0(&unk34);
}
bool __fastcall FUN_009AC540(char *, void *, int **, GASValue *);
typedef void(__thiscall *DispatchFn)(GASObjectInterface *, int **, void *, void *, void *);
// Initializes the style sheet prototype and installs its object value.
// FUNCTION: 0x009AE260
template <>
GASPrototype<GASStyleSheetObject, GASEnvironment>::GASPrototype(int **context, int arg, int *value) throw()
    : GASStyleSheetObject(context, arg)
{
    unk34.FUN_00980BA0(0, 2);
    unk34.FUN_00980C30(1);
    unk40.FUN_00980BA0(0, 2);
    unk40.FUN_00980C30(1);
    unk4C = 0;
    GASValue temp;
    temp.GASValue::GASValue(*reinterpret_cast<const GASFunctionRef *>(value));
    FUN_009AC540(context, &temp);
    if (temp.type >= 5)
        temp.FUN_00983360();
    int **c = context;
    char *object = (char *)unk34.object;
    GASObjectInterface *iface = (GASObjectInterface *)(object + 0x10);
    void *name = (char *)*c + 0x11c;
    *(unsigned char *)&arg = 3;
    DispatchFn &method = *(DispatchFn *)(*(char **)(object + 0x10) + 0x30);
    method((GASObjectInterface *volatile &)iface, c, name, &temp.GASValue::GASValue(this), &arg);
    if (temp.type >= 5)
        temp.FUN_00983360();
}
