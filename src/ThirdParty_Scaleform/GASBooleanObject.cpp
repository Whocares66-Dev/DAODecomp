// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxBoolean.h"
#include "gfx/GFxAction.h"

extern const GASNameFunction g_gasBooleanFunctionTable[];

// FUNCTION: 0x00927150 std::ghash_set<enum GASBuiltinType,GPtr<GASObject> >::add<std::ghash_node<enum GASBuiltinType,GPtr<GASObject> > >

// FUNCTION: 0x009B9170
const char *GASBooleanObject::GetTextValue(GASEnvironment *) const
{
    return Value ? "true" : "false";
}

// FUNCTION: 0x009B9190
void GASBooleanObject::SetValue(GASEnvironment *env, const GASValue &value)
{
    Value = value.ToBool(env);
}

// FUNCTION: 0x009B91B0
GASValue GASBooleanObject::GetValue() const
{
    return GASValue(Value);
}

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

// FUNCTION: 0x009B92F0
void GASBooleanCtorFunction::GlobalCtor(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObject::Object_Boolean && !fn.ThisPtr->IsBuiltinPrototype())
    {
        GASBooleanObject *nobj = static_cast<GASBooleanObject *>(fn.ThisPtr);
        GASValue retVal = (fn.NArgs > 0) ? fn.Arg(0) : GASValue();
        nobj->SetValue(fn.Env, retVal);
        *fn.Result = retVal;
    }
    else
    {
        if (fn.NArgs == 0)
            fn.Result->SetBool(false);
        else
            fn.Result->SetBool(fn.Arg(0).ToBool(fn.Env));
    }
}

// FUNCTION: 0x009B93E0
void GASBooleanObject::CommonInit(GASEnvironment *penv)
{
    Set__proto__(penv->GetSC(), penv->GetPrototype(GASBuiltin_Boolean));
}

// FUNCTION: 0x009B9430
GASBooleanCtorFunction::GASBooleanCtorFunction(GASStringContext *) : GASCFunctionObject(GlobalCtor)
{
}

// FUNCTION: 0x009B9450
GASBooleanObject::GASBooleanObject(GASEnvironment *env) : Value(false)
{
    CommonInit(env);
}

// FUNCTION: 0x009B9480 GASPrototype<GASBooleanObject,GASEnvironment>::GASPrototype

// FUNCTION: 0x009B9750 GASPrototype<GASBooleanObject,GASEnvironment>::~GASPrototype
template GASPrototype<GASBooleanObject, GASEnvironment>::~GASPrototype();

// FUNCTION: 0x009B9800
GASObject *GASBooleanCtorFunction::CreateNewObject(GASEnvironment *penv) const
{
    return new GASBooleanObject(penv);
}

// FUNCTION: 0x009B9830
GASBooleanProto::GASBooleanProto(GASStringContext *psc, GASObject *prototype, const GASFunctionRef &constructor)
    : GASPrototype<GASBooleanObject>(psc, prototype, constructor)
{
    InitFunctionMembers(psc, g_gasBooleanFunctionTable, prototype);
}

const GASNameFunction g_gasBooleanFunctionTable[] = {
    {"toString", &GAS_BooleanToString}, {"valueOf", &GAS_BooleanValueOf}, {0, 0}};

// FUNCTION: 0x009B9870
GASFunctionRef GASBooleanCtorFunction::Register(GASGlobalContext *gc)
{
    GASStringContext sc(gc, 8);
    GASFunctionRef ctor(*new GASBooleanCtorFunction(&sc));
    GPtr<GASObject> proto = *new GASBooleanProto(&sc, gc->GetPrototype(GASBuiltin_Object), ctor);
    gc->SetPrototype(GASBuiltin_Boolean, proto);
    gc->pGlobal->SetMemberRaw(&sc, gc->GetBuiltin(GASBuiltin_Boolean), GASValue(ctor));
    return ctor;
}
