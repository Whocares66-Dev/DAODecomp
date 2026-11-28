#include "gfx/GRefCount.h"
#include "GASGlobalContext.h"   // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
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
struct TempPtr : Ptr
{
    TempPtr() throw()
    {
    }
    Obj *Fetch(void *, unsigned) throw();
    ~TempPtr() throw()
    {
        if (p)
            p->ops->release(p, 0);
    }
};
struct FUN_00982C80
{
    unsigned char type, pad1, pad2, pad3;
    int a, b, c;
    void *Run(int *);
};
struct Unknown980BD0
{
    void FUN_00980BD0(int, unsigned char);
};
struct GASCapabilitiesCtorFunction
{
    static __forceinline void *operator new(size_t, void *p) throw()
    {
        return p;
    }
    int pad[13];
    GASCapabilitiesCtorFunction(int *) throw();
};
struct GASObjectProto
{
    static __forceinline void *operator new(size_t, void *p) throw()
    {
        return p;
    }
    int pad[19];
    GASObjectProto(int *, int, int) throw();
};
class GASObject : public GRefCountBaseImpl, public GASObjectInterface
{
};
Ptr *__fastcall FUN_00939640(void *, void *, Ptr *, unsigned) throw();
__forceinline Obj *TempPtr::Fetch(void *c, unsigned key) throw()
{
    return ((Ptr * (__thiscall *)(void *, Ptr *, unsigned)) FUN_00939640)(c, this, key)->p;
}
struct Table
{
    void FUN_00928250(void *);
};
struct Pair
{
    int *type;
    Ptr *ptr;
};
struct GASStringContext
{
    GASGlobalContext *context;
    unsigned char type;
};
struct Locals
{
    GASStringContext env;
    Pair pair;
    FUN_00982C80 tmp;
};
// Builds a capabilities constructor and prototype, then registers them in the
// context.
// FUNCTION: 0x009CA9B0
Unknown980BD0 *FUN_009CA9B0(Unknown980BD0 *out, GASGlobalContext *volatile context)
{
    Ptr retained;
    Locals locals;

    GASGlobalContext *self = context;
    locals.env.context = self;
    locals.env.type = 8;

    GASCapabilitiesCtorFunction *ctor = (GASCapabilitiesCtorFunction *)GMemory::Alloc(0x34);
    if (ctor)
    {
        ctor->pad[1] = 0x56471e89;
        ctor->pad[2] = 0x9fe1234a;
        ctor = new (ctor) GASCapabilitiesCtorFunction((int *)&locals.env);
    }
    else
    {
        ctor = 0;
    }
    out->FUN_00980BD0((int)ctor, 0);

    GASObjectProto *proto = (GASObjectProto *)GMemory::Alloc(0x4c);
    proto = proto ? (proto->pad[1] = 0x56471e89, proto->pad[2] = 0x9fe1234a,
                     new (proto) GASObjectProto((int *)&locals.env, (int)TempPtr().Fetch(self, 1), (int)out))
                  : 0;
    Obj *obj = (Obj *)proto;
    if (obj)
        obj->ops->add(obj);

    retained.p = obj;
    int zero = 0x11;
    locals.pair.type = &zero;
    locals.pair.ptr = &retained;
    ((Table *)&self->m270)->FUN_00928250(&locals.pair);
    if (retained.p)
        retained.p->ops->release(retained.p, 0);

    unsigned char flag = 0;
    typedef void(__thiscall * SetMember)(GASObjectInterface *, GASStringContext *, int *, void *, unsigned char *);
    GASObject **target = (GASObject **)(self->pad27c + 8);
    SetMember *methods = *(SetMember **)((char *)*target + 0x10);
    methods[12]((GASObjectInterface *)((char *)*target + 0x10), &locals.env, (int *)(self->pad14 + 0x40),
                locals.tmp.Run((int *)out), &flag);
    if (locals.tmp.type >= 5)
        ((GASValue *)&locals.tmp)->FUN_00983360();
    if (obj)
        obj->ops->release(obj, 0);
    return out;
}
