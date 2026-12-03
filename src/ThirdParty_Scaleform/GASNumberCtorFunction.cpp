// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxNumber.h"

struct NumberConstant
{
    const char *Name;
    GASNumber (*GetValue)();
};

extern const NumberConstant g_gasNumberConstants[];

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

// FUNCTION: 0x009B3810
GASObject *GASNumberCtorFunction::CreateNewObject(GASEnvironment *penv) const
{
    return new GASNumberObject(penv);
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
