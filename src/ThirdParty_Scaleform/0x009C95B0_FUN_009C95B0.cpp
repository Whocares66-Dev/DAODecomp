#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
namespace GMemory
{
void *__stdcall Alloc(unsigned) throw();
}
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
class GASObject
{
  public:
    virtual ~GASObject();
    virtual void vf00();
    int pad[3];
};
class GASFunctionObject : public GASObject, public GASObjectInterface
{
  public:
    int pad[6];
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual bool vf13(GASEnvironment *, char *, GASValue *);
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

struct FUN_00982C80
{
    int data[4];
    void *Run(int *);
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
    FUN_00982C80 value;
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
    ((Call)v[12])((char *)ctx->unk280 + 16, (int *)&locals.ctx, &ctx->unk50, locals.value.Run((int *)result), &flag);
    if ((unsigned char)locals.value.data[0] >= 5)
        ((GASValue *)&locals.value)->FUN_00983360();
    if (p)
        p->ops->release(p, 0);
    return result;
}
