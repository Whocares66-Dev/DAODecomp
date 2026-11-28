// From src/ThirdParty_Scaleform/0x009BA680_FUN_009BA680.cpp
#include "GRefCountBase.h"
// Keep the context header's embedded reference-count declaration scoped
// separately.
namespace ContextDeclarations
{
#include "GASGlobalContext.h"
}
typedef ContextDeclarations::GASGlobalContext GASGlobalContext;
#include "GASEnvironment.h"
// This header carries a minimal environment dependency; use the full header
// above.
#define GASEnvironment GASObjectInterfaceEnvironment
#include "GASObjectInterface.h"
#undef GASEnvironment
#include "GRefCountBaseImpl.h"
class GASObject;
struct RefThing
{
    int pad[3];
    int *FUN_00419080();
};
class GASObject : public GRefCountBaseImpl, public GASObjectInterface
{
  public:
    GASObject(GASObject *) throw();
    virtual ~GASObject() throw();
    int pad18[6];
    virtual bool SetMember(GASObjectInterfaceEnvironment *, const GASValue &, const GASValue &, const GASPropFlags &);
    virtual bool SetMember(GASObjectInterfaceEnvironment *, const GASString &, const GASValue &, const GASPropFlags &);
    virtual bool GetMember(GASObjectInterfaceEnvironment *, const GASValue &, GASValue *);
    virtual bool GetMember(GASObjectInterfaceEnvironment *, const GASString &, GASValue *);
    virtual bool FindMember(GASStringContext *, const GASString &, GASMember *);
    virtual bool DeleteMember(GASStringContext *, const GASString &);
    virtual bool SetMemberFlags(GASStringContext *, const GASString &, unsigned char);
    virtual void VisitMembers(GASStringContext *, MemberVisitor *, unsigned int) const;
    virtual bool HasMember(GASStringContext *, const GASString &, bool);
    virtual bool SetMemberRaw(GASStringContext *, const GASString &, const GASValue &, const GASPropFlags &);
    virtual bool GetMemberRaw(GASStringContext *, const GASString &, GASValue *);
    virtual void vf15();
    void FUN_00920440(void *, GASObject *) throw();
};
void __fastcall FUN_00939640(GASGlobalContext *, void *, GASObject **, unsigned);
class GASColorObject : public GASObject
{
  public:
    int *volatile unk30;
    RefThing *volatile unk34;
    GASColorObject(GASEnvironment *, RefThing *) throw();
    virtual ~GASColorObject() throw();
};
// Constructs a color object and initializes its prototype and reference.
// FUNCTION: 0x009BA680
GASColorObject::GASColorObject(GASEnvironment *env, RefThing *ref) throw() : GASObject(0), unk30(0), unk34(0)
{
    unk34 = ref;
    if (ref)
    {
        int *p = ref->FUN_00419080();
        int *old = unk30;
        if (old && --*old == 0)
            GMemory::Free(old);
        unk30 = p;
    }
    else
    {
        int *old = unk30;
        if (old && --*old == 0)
            GMemory::Free(old);
        unk30 = 0;
    }
    ((void(__thiscall *)(GASGlobalContext *, GASObject **, unsigned))FUN_00939640)((GASGlobalContext *)env->unk78,
                                                                                   (GASObject **)&ref, 11);
    ((GASObject *)((char *)this + 0x10))->FUN_00920440(&env->unk78, (GASObject *)ref);
    if (ref)
        ((GASObjectInterface::Data *)ref)->unk8->release((GASObjectInterface::Data *)ref, 0);
}
