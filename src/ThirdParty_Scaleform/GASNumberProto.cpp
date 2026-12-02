// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxNumber.h"

template <> GASPrototype<GASNumberObject>::GASPrototype(GASStringContext *, GASObject *, const GASFunctionRef &);
template <>
void GASPrototype<GASNumberObject>::InitFunctionMembers(GASStringContext *, const GASNameFunction *, GASObject *);

extern const GASNameFunction DAT_00B50E84[];

// FUNCTION: 0x009B3010
void GASNumberProto::NumberToString(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Number, "Number");
    GASNumberObject *pthis = (GASNumberObject *)fn.ThisPtr;
    int radix = 10;
    GFxString str;

    if (fn.NArgs > 0)
        radix = (int)fn.Arg(0).ToNumber(fn.Env);

    fn.Result->SetString(fn.Env->CreateString(pthis->ToString(str, radix)));
}

// Number.prototype.valueOf
// FUNCTION: 0x009B2C90
void GAS_NumberValueOf(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Number, "Number");
    GASNumberObject *pthis = (GASNumberObject *)fn.ThisPtr;
    fn.Result->SetNumber(pthis->GetValue().ToNumber(fn.Env));
}

// FUNCTION: 0x009B3840
GASNumberProto::GASNumberProto(GASStringContext *psc, GASObject *prototype, const GASFunctionRef &constructor)
    : GASPrototype<GASNumberObject>(psc, prototype, constructor)
{
    InitFunctionMembers(psc, DAT_00B50E84, prototype);
}

// FUNCTION: 0x009B35B0 GASPrototype<GASNumberObject,GASEnvironment>::DoesImplement

const GASNameFunction DAT_00B50E84[] = {
    {"toString", &GASNumberProto::NumberToString}, {"valueOf", &GAS_NumberValueOf}, {0, 0}};
