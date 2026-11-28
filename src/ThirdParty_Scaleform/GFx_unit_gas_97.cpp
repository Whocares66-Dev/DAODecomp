#include "GRefCountBaseImpl.h"
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)

// From src/ThirdParty_Scaleform/0x009CB330_FUN_009CB330.cpp
GASValue *__fastcall FUN_00982C30(GASValue *, void *, int *);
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
    virtual ~GASObject() throw();
};
class GASFunctionObject : public GASObject
{
  public:
    virtual bool SetMember(GASEnvironment *, const GASValue &, const GASValue &, const GASPropFlags &);
    virtual bool GetMember(GASEnvironment *, const GASValue &, GASValue *);
    virtual bool FindMember(GASStringContext *, const GASString &, GASMember *);
    virtual bool DeleteMember(GASStringContext *, const GASString &);
    virtual bool SetMemberFlags(GASStringContext *, const GASString &, unsigned char);
    virtual bool HasMember(GASStringContext *, const GASString &, bool);
    virtual void vf15();
    int pad[6];
};
class GASCFunctionObject : public GASFunctionObject
{
  public:
    GASCFunctionObject(int *) throw();
    int *p;
};
class Ctx;
class GASExternalInterfaceCtorFunction : public GASCFunctionObject
{
  public:
    virtual bool HasMember(GASStringContext *, const GASString &, bool);
    virtual bool SetMemberFlags(GASStringContext *, const GASString &, unsigned char);
    virtual bool DeleteMember(GASStringContext *, const GASString &);
    virtual bool FindMember(GASStringContext *, const GASString &, GASMember *);
    virtual bool GetMember(GASEnvironment *, const GASValue &, GASValue *);
    virtual bool SetMember(GASEnvironment *, const GASValue &, const GASValue &, const GASPropFlags &);
    virtual bool GetMember(GASEnvironment *, const GASString &, GASValue *);
    GASExternalInterfaceCtorFunction(Ctx *) throw();
};
class Obj
{
  public:
    bool FUN_00920270(Ctx *, const char *, GASValue *);
    bool FUN_009202F0(Ctx *, const char *, GASValue *, void *);
};
extern int FUN_009BE240;
struct Entry
{
    const char *name;
    int *function;
};
extern Entry DAT_00B54C50[];
// Initializes the external interface functions.
// FUNCTION: 0x009CB330
GASExternalInterfaceCtorFunction::GASExternalInterfaceCtorFunction(Ctx *ctx) throw() : GASCFunctionObject(&FUN_009BE240)
{
    Obj *object = (Obj *)(GASObjectInterface *)this;
    Ctx *saved = *(Ctx *volatile *)&ctx;
    GASValue value;
    value.type = 10;
    object->FUN_00920270(saved, "available", &value);
    if (value.type >= 5)
        value.FUN_00983360();
    for (int i = 0; DAT_00B54C50[i].name; ++i)
    {

        object->FUN_009202F0(
            saved, DAT_00B54C50[i].name,
            ((GASValue * (__thiscall *)(GASValue *, int *)) FUN_00982C30)(&value, DAT_00B54C50[i].function),
            (*(unsigned char *)&ctx = 7, &ctx));
        if (value.type >= 5)
            value.FUN_00983360();
    }
}
