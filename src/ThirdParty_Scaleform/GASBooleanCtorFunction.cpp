// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxBoolean.h"
#include "gfx/GFxAction.h"

// FUNCTION: 0x00927150 std::ghash_set<enum GASBuiltinType,GPtr<GASObject> >::add<std::ghash_node<enum GASBuiltinType,GPtr<GASObject> > >

// From src/ThirdParty_Scaleform/0x009B92F0_FUN_009B92F0.cpp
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

// FUNCTION: 0x009B9430
GASBooleanCtorFunction::GASBooleanCtorFunction(GASStringContext *) : GASCFunctionObject(GlobalCtor)
{
}

// FUNCTION: 0x009B9800
GASObject *GASBooleanCtorFunction::CreateNewObject(GASEnvironment *penv) const
{
    return new GASBooleanObject(penv);
}

// From src/ThirdParty_Scaleform/0x009B9870_GASBooleanCtorFunction_Register.cpp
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
