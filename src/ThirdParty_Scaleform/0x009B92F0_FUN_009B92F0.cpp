// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxBoolean.h"

// FUNCTION: 0x009B92F0
void GASBooleanCtorFunction::GlobalCtor(const GASFnCall& fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObject::Object_Boolean && !fn.ThisPtr->IsBuiltinPrototype())
    {
        GASBooleanObject* nobj = static_cast<GASBooleanObject*>(fn.ThisPtr);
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
