#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GFxLogBase.h"         // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
#include <new>

// From src/ThirdParty_Scaleform/0x00971A30_FUN_00971A30.cpp
class GFxCharacter : public GRefCountBaseImpl, public GFxLogBase<GFxCharacter>
{
  public:
    int pad[22];
    virtual ~GFxCharacter() throw();
};
class GFxASCharacter : public GFxCharacter, public GASObjectInterface
{
  public:
    virtual bool SetMember(GASEnvironment *, const GASString &, const GASValue &, const GASPropFlags &);
    int pad[10];
    virtual ~GFxASCharacter() throw();
};
class GFxButtonCharacter : public GFxASCharacter
{
  public:
    virtual bool SetMember(GASEnvironment *, const GASValue &, const GASValue &, const GASPropFlags &);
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
    void *unk9C;
    void *unkA0;
    int padA4[5];
    int *unkB8;
    void FUN_00951840(int);

    virtual ~GFxButtonCharacter() throw();
};
// Releases the button character's allocated data and associated objects.
// FUNCTION: 0x00971A30
GFxButtonCharacter::~GFxButtonCharacter() throw()
{
    GMemory::Free(unk9C);
    if (unkB8)
    {
        int *q = unkB8;
        ((void(__fastcall *)(int *, int))(*(void ***)(q + 2))[1])(q, 0);
    }
    GFxButtonCharacter *a = (GFxButtonCharacter *)&unkA0;
    a->FUN_00951840(0);
    if (unkA0)
        GMemory::Free(unkA0);
}

// From src/ThirdParty_Scaleform/0x009C0A90_FUN_009C0A90.cpp
class GSysAllocBase
{
  public:
    virtual void vfn0();
    virtual void *Alloc(unsigned);
};
extern GSysAllocBase *g_pGMemoryHeap;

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
struct GASStringContext
{
    void *p;
    unsigned char kind;
};
struct GFxMovieRoot;
struct GASMouseCtorFunction
{
    int pad[24];
    GASMouseCtorFunction(GASStringContext *, GFxMovieRoot *) throw();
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
struct Unknown980BD0;
struct GASMouseProto : Obj
{
    int pad2[16];
    GASMouseProto(GASStringContext *, Obj *, Unknown980BD0 *) throw();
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
    int value, unk4;
    unsigned char unk8;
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
    char pad[0x7c];
    int unk7c;
    char pad80[0x1f0];
    Table table;
    int unk274[2];
    GFxMovieRoot *movie;
    __forceinline GFxMovieRoot *GetMovie() const throw()
    {
        return movie;
    }
    int unk280[4];
    Handler *handler;
    TempPtr FUN_00939640(unsigned) throw();
};
struct Storage
{
    struct
    {
        GASStringContext ctx;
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
// Initializes the mouse constructor and prototype in the context.
// FUNCTION: 0x009C0A90
Unknown980BD0 FUN_009C0A90(Context *volatile context)
{
    Unknown980BD0 result;
    Ptr retained;
    Locals locals;
    Context *c = context;
    locals.storage.init.ctx.p = c;
    locals.storage.init.ctx.kind = 8;
    GASMouseCtorFunction *ctor = new GASMouseCtorFunction(&locals.storage.init.ctx, c->GetMovie());
    Unknown980BD0 *saved = &result;
    saved->FUN_00980BD0((int)ctor, 0);
    GASMouseProto *proto = new GASMouseProto(&locals.storage.init.ctx, TempPtr().Fetch(c, 1), saved);
    if (proto)
        proto->ops->add(proto);
    retained.p = proto;
    int key = 0x1b;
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
    (*slot)(h, (Value *)&locals.storage.init.ctx, &c->unk7c,
            &locals.temp.GASValue::GASValue(*reinterpret_cast<const GASFunctionRef *>((int *)&result)), flag);
    if (locals.temp.type >= 5)
        ((Value *)&locals.temp)->FUN_00983360();
    if (proto)
        proto->ops->release(proto, 0);

    return result;
}
