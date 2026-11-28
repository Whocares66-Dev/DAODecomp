#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)

// From src/ThirdParty_Scaleform/0x009BDEF0_FUN_009BDEF0.cpp
class GASObject;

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
    GASObject(int) throw();
    void FUN_009CB2C0(int **, GASValue *);
    void FUN_00920440(GASEnvironment *, GASObject *);
    int pad18[6];
};
class GASStageObject : public GASObject
{
  public:
    GASStageObject(int **context, int &arg) throw() : GASObject(0)
    {
        ((GASObject *)((char *)this + 0x10))->FUN_00920440((GASEnvironment *)context, (GASObject *)arg);
    }
    virtual ~GASStageObject() throw();
    virtual void vf15();
};
struct State
{
    GASObject *object;
    int pad[2];
    void FUN_00980BA0(void *, unsigned char);
    void FUN_00980C30(unsigned char);
};
template <class T, class U> class GASPrototype : public T
{
  public:
    virtual bool GetMemberRaw(GASStringContext *, const GASString &, GASValue *);
    State unk30;
    State unk3C;
    int unk48;
    GASPrototype(int **, int, int *) throw();
    virtual ~GASPrototype() throw();
    virtual void vf18();
    virtual void vf19();
};
typedef void(__thiscall *DispatchFn)(GASObjectInterface *, int **, void *, void *, void *);
// Initializes the prototype and installs its object value.
// FUNCTION: 0x009BDEF0
template <>
GASPrototype<GASStageObject, GASEnvironment>::GASPrototype(int **context, int arg, int *value) throw()
    : GASStageObject(context, arg)
{
    unk30.FUN_00980BA0(0, 2);
    unk30.FUN_00980C30(1);
    unk3C.FUN_00980BA0(0, 2);
    unk3C.FUN_00980C30(1);
    unk48 = 0;
    GASValue temp;
    temp.GASValue::GASValue(*reinterpret_cast<const GASFunctionRef *>(value));
    FUN_009CB2C0(context, &temp);
    if (temp.type >= 5)
        temp.FUN_00983360();
    GASObject *object = unk30.object;
    __assume(object != 0);
    GASObjectInterface *iface = static_cast<GASObjectInterface *>(object);
    char *name = (char *)*context + 0x11c;
    *(unsigned char *)&arg = 3;
    value = (int *)iface;
    DispatchFn *method = (DispatchFn *)(*(char **)iface + 0x30);
    (*method)((GASObjectInterface *)value, context, name, &temp.GASValue::GASValue(this), &arg);
    if (temp.type >= 5)
        temp.FUN_00983360();
}
