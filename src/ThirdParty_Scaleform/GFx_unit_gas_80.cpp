// From src/ThirdParty_Scaleform/0x009C4430_FUN_009C4430.cpp
#include "GRefCountBaseImpl.h" // verified class header (tools/adopt.py)
#include "GASEnvironment.h"    // verified class header (tools/adopt.py)
// This header describes the first word through a smaller environment view.
#define GASEnvironment InterfaceEnvironmentView

#include "GASObjectInterface.h"
#undef GASEnvironment
struct InterfaceEnvironmentView
{
    char *unk0;
};

class GASObject : public GRefCountBaseImpl, public GASObjectInterface
{
  public:
    virtual bool SetMember(InterfaceEnvironmentView *, const GASValue &, const GASValue &, const GASPropFlags &);
    virtual bool SetMember(InterfaceEnvironmentView *, const GASString &, const GASValue &, const GASPropFlags &);
    virtual bool GetMember(InterfaceEnvironmentView *, const GASValue &, GASValue *);
    virtual bool GetMember(InterfaceEnvironmentView *, const GASString &, GASValue *);
    virtual bool FindMember(GASStringContext *, const GASString &, GASMember *);
    virtual bool DeleteMember(GASStringContext *, const GASString &);
    virtual bool SetMemberFlags(GASStringContext *, const GASString &, unsigned char);
    virtual void VisitMembers(GASStringContext *, MemberVisitor *, unsigned int) const;
    virtual bool HasMember(GASStringContext *, const GASString &, bool);
    virtual bool SetMemberRaw(GASStringContext *, const GASString &, const GASValue &, const GASPropFlags &);
    virtual bool GetMemberRaw(GASStringContext *, const GASString &, GASValue *);
    virtual void vf15();
    GASObject(int) throw();
    void vfunction16(GASEnvironment *, GASObject *);
    int pad18[6];
};

struct TransformFields
{
    int unk30;
    int unk34;
    int unk38;
    GASObject *unk3C;
    GASObject *volatile unk40;
    GASObject *volatile unk44;
    __forceinline TransformFields(GASObjectInterface *receiver, GASEnvironment *env, GASObject *&prototype)
        : unk30(0), unk34(0), unk38(0), unk3C(0), unk40(0), unk44(0)
    {
        reinterpret_cast<GASObject *>(receiver)->vfunction16(env, prototype);
    }
};

class GASTransformObject : public GASObject
{
  public:
    virtual bool SetMember(InterfaceEnvironmentView *, const GASString &, const GASValue &, const GASPropFlags &);
    virtual bool GetMember(InterfaceEnvironmentView *, const GASString &, GASValue *);
    TransformFields fields;

    __forceinline GASTransformObject(GASEnvironment *env, GASObject *&prototype) throw()
        : GASObject(0), fields(this, env, prototype)
    {
    }
};

struct TransformValue : GASValue
{
    GASValue *FUN_00982C80(int *);
    GASValue *FUN_00982B90(GASObject *);
};

struct PrototypeState
{
    GASObject *object;
    GASObject *unk4;
    unsigned char unk8;

    void FUN_00980BA0(GASObject *, unsigned char);
    void FUN_00980C30(unsigned char);
};

template <class T, class Env> class GASPrototype : public T
{
  public:
    virtual bool GetMember(InterfaceEnvironmentView *, const GASString &, GASValue *);
    virtual bool GetMemberRaw(GASStringContext *, const GASString &, GASValue *);
    virtual void vf6();
    virtual void vf18();
    virtual void vf19();
    PrototypeState unk48, unk54;
    void *unk60;

    GASPrototype(Env *, GASObject *, int *) throw();
    virtual ~GASPrototype() throw();
    bool FUN_009C3800(Env *, GASValue *);
};

typedef void(__thiscall *DispatchFn)(GASObjectInterface *, GASEnvironment *, void *, GASValue *, unsigned char *);

// Initializes the transform prototype and installs its object value as an
// environment property.
// FUNCTION: 0x009C4430
template <>
GASPrototype<GASTransformObject, GASEnvironment>::GASPrototype(GASEnvironment *env, GASObject *prototype,
                                                               int *value) throw()
    : GASTransformObject(env, prototype)
{
    unk48.FUN_00980BA0(0, 2);
    unk48.FUN_00980C30(1);
    unk54.FUN_00980BA0(0, 2);
    unk54.FUN_00980C30(1);
    unk60 = 0;

    TransformValue temp;
    temp.FUN_00982C80(value);
    FUN_009C3800(env, &temp);
    if (temp.type >= 5)
        temp.FUN_00983360();

    char *object = reinterpret_cast<char *>(unk48.object);
    GASObjectInterface *receiver = reinterpret_cast<GASObjectInterface *>(object + 0x10);
    void *name = reinterpret_cast<InterfaceEnvironmentView *>(env)->unk0 + 0x11C;
    unsigned char &flags = reinterpret_cast<unsigned char &>(prototype);
    flags = 3;
    DispatchFn &assign = (*reinterpret_cast<DispatchFn **>(object + 0x10))[12];
    assign((GASObjectInterface *volatile &)receiver, env, name, &temp.GASValue::GASValue(this), &flags);
    if (temp.type >= 5)
        temp.FUN_00983360();
}
