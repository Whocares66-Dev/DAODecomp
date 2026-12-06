// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxNumber.h"

extern const GASNameFunction g_gasNumberFunctionTable[];

struct NumberConstant
{
    const char *Name;
    GASNumber (*GetValue)();
};

extern const NumberConstant g_gasNumberConstants[];

// FUNCTION: 0x009B2C60
void GASNumberObject::SetValue(GASEnvironment *env, const GASValue &value)
{
    Value = value.ToNumber(env);
}

// FUNCTION: 0x009B2C80
GASValue GASNumberObject::GetValue() const
{
    return GASValue(Value);
}

// Number.prototype.valueOf
// FUNCTION: 0x009B2C90
void GAS_NumberValueOf(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Number, "Number");
    GASNumberObject *pthis = (GASNumberObject *)fn.ThisPtr;
    fn.Result->SetNumber(pthis->GetValue().ToNumber(fn.Env));
}

// FUNCTION: 0x009B2D20
void GASNumberCtorFunction::GlobalCtor(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObject::Object_Number && !fn.ThisPtr->IsBuiltinPrototype())
    {
        GASNumberObject *nobj = static_cast<GASNumberObject *>(fn.ThisPtr);
        GASValue retVal = (fn.NArgs > 0) ? fn.Arg(0) : GASValue();
        nobj->SetValue(fn.Env, retVal);
        *fn.Result = retVal;
    }
    else
        fn.Result->SetNumber((fn.NArgs == 0) ? 0 : fn.Arg(0).ToNumber(fn.Env));
}

// FUNCTION: 0x009B2FA0
void GASNumberObject::CommonInit(GASEnvironment *penv)
{
    Set__proto__(penv->GetSC(), penv->GetPrototype(GASBuiltin_Number));
}

// FUNCTION: 0x009B2FF0
const char *GASNumberObject::ToString(GFxString &destStr, int radix) const
{
    return GASNumberUtil::ToString(Value, destStr, radix);
}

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

// FUNCTION: 0x009B30F0
GASNumberCtorFunction::GASNumberCtorFunction(GASStringContext *context) : GASCFunctionObject(GlobalCtor)
{
    GASObjectInterface *object = this;
    for (int i = 0; g_gasNumberConstants[i].Name; ++i)
    {
        const GASPropFlags flags(GASPropFlags::PropFlag_DontEnum | GASPropFlags::PropFlag_DontDelete |
                                 GASPropFlags::PropFlag_ReadOnly);
        GASValue value(g_gasNumberConstants[i].GetValue());
        object->SetMemberRaw(context, context->CreateConstString(g_gasNumberConstants[i].Name), value, flags);
    }
}

// FUNCTION: 0x009B3200
const char *GASNumberObject::GetTextValue(GASEnvironment *) const
{
    return ToString(StringValue, 10);
}

// FUNCTION: 0x009B3230 GASNumberObject::~GASNumberObject

// FUNCTION: 0x009B32A0
GASNumberObject::GASNumberObject(GASEnvironment *env) : GASObject(), Value(0)
{
    CommonInit(env);
}

// FUNCTION: 0x009B35B0 GASPrototype<GASNumberObject,GASEnvironment>::DoesImplement

const GASNameFunction g_gasNumberFunctionTable[] = {
    {"toString", &GASNumberProto::NumberToString}, {"valueOf", &GAS_NumberValueOf}, {0, 0}};

// FUNCTION: 0x009B3810
GASObject *GASNumberCtorFunction::CreateNewObject(GASEnvironment *penv) const
{
    return new GASNumberObject(penv);
}

// FUNCTION: 0x009B3840
GASNumberProto::GASNumberProto(GASStringContext *psc, GASObject *prototype, const GASFunctionRef &constructor)
    : GASPrototype<GASNumberObject>(psc, prototype, constructor)
{
    InitFunctionMembers(psc, g_gasNumberFunctionTable, prototype);
}

// FUNCTION: 0x009B3880
GASFunctionRef GASNumberCtorFunction::Register(GASGlobalContext *gc)
{
    GASStringContext sc(gc, 8);
    GASFunctionRef ctor(*new GASNumberCtorFunction(&sc));
    GPtr<GASObject> proto = *new GASNumberProto(&sc, gc->GetPrototype(GASBuiltin_Object), ctor);
    gc->SetPrototype(GASBuiltin_Number, proto);
    gc->pGlobal->SetMemberRaw(&sc, gc->GetBuiltin(GASBuiltin_Number), GASValue(ctor));
    return ctor;
}

const NumberConstant g_gasNumberConstants[] = {{"MAX_VALUE", &GASNumberUtil::MAX_VALUE},
                                               {"MIN_VALUE", &GASNumberUtil::MIN_VALUE},
                                               {"NaN", &GASNumberUtil::NaN},
                                               {"NEGATIVE_INFINITY", &GASNumberUtil::NEGATIVE_INFINITY},
                                               {"POSITIVE_INFINITY", &GASNumberUtil::POSITIVE_INFINITY},
                                               {0, 0}};

// FUNCTION: 0x009B32E0 GASPrototype<GASNumberObject,GASEnvironment>::GASPrototype

// FUNCTION: 0x009B33F0 GASPrototype<GASNumberObject,GASEnvironment>::GetMemberRaw

// FUNCTION: 0x009B3680 GASPrototype<GASNumberObject,GASEnvironment>::AddInterface
