#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)

// From src/ThirdParty_Scaleform/0x0099DB50_FUN_0099DB50.cpp
struct GASObject;
typedef void(__thiscall *Invoke)(GASObjectInterface *, int **, void *, GASValue *, void *);
struct Dispatch
{
    void *pad[12];
    Invoke invoke;
};
struct State
{
    GASObject *object;
    int unk4;
    int unk8;
    void FUN_00980BA0(void *, unsigned char) throw();
    void FUN_00980C30(unsigned char) throw();
};
union Arg {
    GASValue *value;
    unsigned char type;
};

struct GASObject : GRefCountBaseImpl, GASObjectInterface
{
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
    int pad18[6];
    virtual bool GetMemberRaw(GASStringContext *, const GASString &, GASValue *);
    virtual void vf15();
    GASObject(int **) throw();
    void FUN_009CB2C0(int **, Arg) throw();
};
template <class T, class U> struct GASPrototype : T
{
    State unk30;
    State unk3C;
    int unk48;
    GASPrototype(int **, int *) throw();
    virtual ~GASPrototype() throw();
};
struct GASEnvironment;
// Initializes the prototype and binds its object value.
// FUNCTION: 0x0099DB50
template <> GASPrototype<GASObject, GASEnvironment>::GASPrototype(int **context, int *p) throw() : GASObject(context)
{
    unk30.FUN_00980BA0(0, 2);
    unk30.FUN_00980C30(1);
    unk3C.FUN_00980BA0(0, 2);
    unk3C.FUN_00980C30(1);
    unk48 = 0;
    GASValue v;
    v.GASValue::GASValue(*reinterpret_cast<const GASFunctionRef *>(p));
    Arg arg;
    arg.value = &v;
    FUN_009CB2C0(context, arg);
    if (v.type >= 5)
        v.FUN_00983360();
    GASObject *object = unk30.object;
    __assume(object != 0);
    GASObjectInterface *iface = static_cast<GASObjectInterface *>(object);
    char *c = (char *)*context + 0x11c;
    unsigned char flags = 3;
    p = (int *)iface;
    Invoke *invoke = &(*(Dispatch **)iface)->invoke;
    (*invoke)((GASObjectInterface *)p, context, c, &v.GASValue::GASValue(this), &flags);
    if (v.type >= 5)
        v.FUN_00983360();
}
