#include "GRefCountBaseImpl.h"    // verified class header (tools/adopt.py)
#include "GFxResource.h"          // verified class header (tools/adopt.py)
#include "GFxLogBase.h"           // verified class header (tools/adopt.py)
#include "CInstancePhysicsNode.h" // verified class header (tools/adopt.py)
#include "GASObjectInterface.h"   // verified class header (tools/adopt.py)
#include "gfx/GRefCount.h"
#include "GASGlobalContext.h" // verified class header (tools/adopt.py)

// From src/ThirdParty_Scaleform/0x0097F850_FUN_0097F850.cpp
struct GFxCharacterHandle
{
    int refs;
    ~GFxCharacterHandle();
};

class GFxCharacter : public GRefCountBaseImpl, public GFxLogBase<GFxCharacter>
{
  public:
    char pad14[0x58];
    virtual ~GFxCharacter() throw();
};
struct ResourcePtr
{
    GFxResource *p;
    ~ResourcePtr() throw()
    {
        if (p)
            p->Release();
    }
};
struct PhysicsPtr
{
    GFxCharacterHandle *p;
    ~PhysicsPtr() throw()
    {
        GFxCharacterHandle *q = p;
        if (q && --q->refs <= 0)
        {
            q->~GFxCharacterHandle();
            GMemory::Free(q);
        }
    }
};
struct HashSet
{
    int unk0;
    void FUN_0097F2A0();
    ~HashSet() throw()
    {
        FUN_0097F2A0();
    }
};
class GFxASCharacter : public GFxCharacter, public GASObjectInterface
{
  public:
    ResourcePtr resource;
    PhysicsPtr physics;
    int unk7c, unk80;
    void *unk84;
    HashSet unk88;
    virtual ~GFxASCharacter() throw();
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
};
// Clears character resources and destroys its base objects.
// FUNCTION: 0x0097F850
GFxASCharacter::~GFxASCharacter() throw()
{
    if (physics.p)
        ((CInstancePhysicsNode *)physics.p)->CInstancePhysicsNode::ClearPhysicsActor();
    if (unk84)
        GMemory::Free(unk84);
}

// From src/ThirdParty_Scaleform/0x009CA9B0_FUN_009CA9B0.cpp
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
    GASValue tmp;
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
                &locals.tmp.GASValue::GASValue(*reinterpret_cast<const GASFunctionRef *>((int *)out)), &flag);
    if (locals.tmp.type >= 5)
        ((GASValue *)&locals.tmp)->FUN_00983360();
    if (obj)
        obj->ops->release(obj, 0);
    return out;
}
