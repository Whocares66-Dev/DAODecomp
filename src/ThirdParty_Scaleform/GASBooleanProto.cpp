// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxBoolean.h"

extern const GASNameFunction g_gasBooleanFunctionTable[];

// FUNCTION: 0x009B9830
GASBooleanProto::GASBooleanProto(GASStringContext *psc, GASObject *prototype, const GASFunctionRef &constructor)
    : GASPrototype<GASBooleanObject>(psc, prototype, constructor)
{
    InitFunctionMembers(psc, g_gasBooleanFunctionTable, prototype);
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

const GASNameFunction g_gasBooleanFunctionTable[] = {
    {"toString", &GAS_BooleanToString}, {"valueOf", &GAS_BooleanValueOf}, {0, 0}};
