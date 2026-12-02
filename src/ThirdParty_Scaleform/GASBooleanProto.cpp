// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxBoolean.h"

template <> GASPrototype<GASBooleanObject>::GASPrototype(GASStringContext *, GASObject *, const GASFunctionRef &);
template <>
void GASPrototype<GASBooleanObject>::InitFunctionMembers(GASStringContext *, const GASNameFunction *, GASObject *);

extern const GASNameFunction DAT_00B51B84[];

// FUNCTION: 0x009B9830
GASBooleanProto::GASBooleanProto(GASStringContext *psc, GASObject *prototype, const GASFunctionRef &constructor)
    : GASPrototype<GASBooleanObject>(psc, prototype, constructor)
{
    InitFunctionMembers(psc, DAT_00B51B84, prototype);
}

// FUNCTION: 0x009B9750 GASPrototype<GASBooleanObject,GASEnvironment>::~GASPrototype
template GASPrototype<GASBooleanObject, GASEnvironment>::~GASPrototype();

// Boolean.prototype.toString
// FUNCTION: 0x009B91C0
void GAS_BooleanToString(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Boolean, "Boolean");
    GASBooleanObject *pthis = (GASBooleanObject *)fn.ThisPtr;
    fn.Result->SetString(pthis->GetValue().ToString(fn.Env));
}

// Boolean.prototype.valueOf
// FUNCTION: 0x009B9270
void GAS_BooleanValueOf(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Boolean, "Boolean");
    GASBooleanObject *pthis = (GASBooleanObject *)fn.ThisPtr;
    fn.Result->SetBool(pthis->GetValue().ToBool(fn.Env));
}

const GASNameFunction DAT_00B51B84[] = {{"toString", &GAS_BooleanToString}, {"valueOf", &GAS_BooleanValueOf}, {0, 0}};
