#include "GRefCountBaseImpl.h"
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)

// From src/ThirdParty_Scaleform/0x009C95B0_FUN_009C95B0.cpp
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
    void release()
    {
        if (p)
            p->ops->release(p, 0);
    }
};
struct TempPtr : Ptr
{
    TempPtr() throw()
    {
    }
    Obj *Fetch(void *, unsigned) throw();
    ~TempPtr() throw()
    {
        release();
    }
};
Ptr *__fastcall FUN_00939640(void *, void *, Ptr *, unsigned) throw();
__forceinline Obj *TempPtr::Fetch(void *c, unsigned key) throw()
{
    return ((Ptr * (__thiscall *)(void *, Ptr *, unsigned)) FUN_00939640)(c, (Ptr *)this, key)->p;
}
class GASObject : public GRefCountBaseImpl, public GASObjectInterface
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
    virtual ~GASObject();
    virtual void vf00();
};
class GASFunctionObject : public GASObject
{
  public:
    int pad[6];
    virtual bool SetMember(GASEnvironment *, const GASValue &, const GASValue &, const GASPropFlags &);
    virtual bool GetMember(GASEnvironment *, const GASValue &, GASValue *);
    virtual bool GetMember(GASEnvironment *, const GASString &, GASValue *);
    virtual bool FindMember(GASStringContext *, const GASString &, GASMember *);
    virtual bool DeleteMember(GASStringContext *, const GASString &);
    virtual bool SetMemberFlags(GASStringContext *, const GASString &, unsigned char);
    virtual bool HasMember(GASStringContext *, const GASString &, bool);
    virtual void vf15();
};
class GASCFunctionObject : public GASFunctionObject
{
  public:
    GASCFunctionObject(int *) throw();
    int *field30;
    virtual ~GASCFunctionObject();
    virtual void vf00();
    static __forceinline void *operator new(unsigned size) throw()
    {
        void *p = GMemory::Alloc(size);
        if (p)
        {
            ((unsigned *)p)[1] = 0x56471e89;
            ((unsigned *)p)[2] = 0x9fe1234a;
        }
        return p;
    }
};
extern int FUN_009C88C0;
class GASColorTransformCtorFunction : public GASCFunctionObject
{
  public:
    virtual bool HasMember(GASStringContext *, const GASString &, bool);
    virtual bool SetMemberFlags(GASStringContext *, const GASString &, unsigned char);
    virtual bool DeleteMember(GASStringContext *, const GASString &);
    virtual bool FindMember(GASStringContext *, const GASString &, GASMember *);
    virtual bool GetMember(GASEnvironment *, const GASString &, GASValue *);
    virtual bool GetMember(GASEnvironment *, const GASValue &, GASValue *);
    virtual bool SetMember(GASEnvironment *, const GASValue &, const GASValue &, const GASPropFlags &);
    __forceinline GASColorTransformCtorFunction() throw() : GASCFunctionObject(&FUN_009C88C0)
    {
    }
    virtual ~GASColorTransformCtorFunction()
    {
    }
    virtual void vf00();
};
class GASColorTransformProto
{
  public:
    int pad[27];
    static __forceinline void *operator new(unsigned size) throw()
    {
        void *p = GMemory::Alloc(size);
        if (p)
        {
            ((unsigned *)p)[1] = 0x56471e89;
            ((unsigned *)p)[2] = 0x9fe1234a;
        }
        return p;
    }
    GASColorTransformProto(int *, int, int) throw();
};
struct Unknown980BD0
{
    void FUN_00980BD0(int, unsigned char);
};

struct Table
{
    void FUN_00928250(void *);
};
struct Context
{
    Ptr *FUN_00939640(TempPtr &, unsigned) throw();
    char pad0[0x50];
    int unk50;
    char pad54[0x21c];
    Table table;
    char pad274[0xc];
    void *unk280;
};
struct Pair
{
    int *a;
    Obj **b;
};
struct Ctx
{
    void *p;
    unsigned char kind;
};
struct Locals
{
    Ctx ctx;
    Pair pair;
    GASValue value;
};
// Registers a color transform constructor and prototype in the environment.
// FUNCTION: 0x009C95B0
Unknown980BD0 *FUN_009C95B0(Unknown980BD0 *out, Context *volatile context)
{
    Ptr hold;
    Locals locals;
    Context *ctx = context;
    locals.ctx.p = ctx;
    locals.ctx.kind = 8;
    GASColorTransformCtorFunction *ctor = new GASColorTransformCtorFunction;
    Unknown980BD0 *result = out;
    result->FUN_00980BD0((int)ctor, 0);
    GASColorTransformProto *proto =
        new GASColorTransformProto((int *)&locals.ctx, (int)TempPtr().Fetch(ctx, 1), (int)result);
    Obj *p = (Obj *)proto;
    if (p)
        p->ops->add(p);
    hold.p = p;
    int tag = 16;
    locals.pair.a = &tag;
    locals.pair.b = &hold.p;
    ctx->table.FUN_00928250(&locals.pair);
    hold.release();
    unsigned char flag = 0;
    void **v = *(void ***)((char *)ctx->unk280 + 16);
    typedef void(__thiscall * Call)(void *, int *, int *, void *, unsigned char *);
    ((Call)v[12])((char *)ctx->unk280 + 16, (int *)&locals.ctx, &ctx->unk50,
                  &locals.value.GASValue::GASValue(*reinterpret_cast<const GASFunctionRef *>((int *)result)), &flag);
    if ((unsigned char)locals.value.type >= 5)
        ((GASValue *)&locals.value)->FUN_00983360();
    if (p)
        p->ops->release(p, 0);
    return result;
}
