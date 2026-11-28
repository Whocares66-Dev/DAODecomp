#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)

// From src/ThirdParty_Scaleform/0x0099CCA0_FUN_0099CCA0.cpp
struct GASObject;

struct GASObject;
struct GASRefVTable
{
    void(__thiscall *AddRef)(GASObject *);
    void(__fastcall *Release)(GASObject *, int) throw();
};

void __fastcall FUN_00939640(void *, void *, GASObject **, int);
void __fastcall FUN_00980BA0(char *, void *, void *, unsigned char);
class GASObject : public GRefCountBaseImpl, public GASObjectInterface
{
  public:
    volatile int unk18;
    char unk1C[12];
    void *unk28;
    char unk2C;
    GASObject(GASEnvironment *) throw();
    virtual ~GASObject() throw();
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
    void FUN_0099ADF0() throw();
    void FUN_00920440(GASEnvironment *, GASObject *) throw();
};
// Constructs an object and initializes its reference from the environment.
// FUNCTION: 0x0099CCA0
GASObject::GASObject(GASEnvironment *env) throw()
{
    unk18 = 0;
    ((GASValue *)unk1C)->FUN_00980BA0(0, 0);
    unk28 = 0;
    unk2C = 0;
    FUN_0099ADF0();
    GASEnvironment *p = (GASEnvironment *)((char *)env + 0x78);
    typedef void(__thiscall * Lookup)(void *, GASObject **, int);
    ((Lookup)FUN_00939640)(*(void **)((char *)env + 0x78), (GASObject **)&env, 1);
    ((GASObject *)((char *)this + 0x10))->FUN_00920440(p, (GASObject *)env);
    if (env)
        ((GRefCountBaseImpl *)env)->Release();
}
