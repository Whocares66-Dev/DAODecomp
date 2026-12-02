// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GASLoadVarsLoaderCtorFunction.h"
#include "gfx/GFxLoadVars.h"

void FUN_009BC410(const GASFnCall &fn);

// FUNCTION: 0x009BC8C0
GASLoadVarsLoaderCtorFunction::GASLoadVarsLoaderCtorFunction(GASStringContext *) : GASCFunctionObject(FUN_009BC410)
{
}

// FUNCTION: 0x009BD150 GASLoadVarsLoaderCtorFunction::Register
GASFunctionRef GASLoadVarsLoaderCtorFunction::Register(GASGlobalContext *gc)
{
    GASStringContext sc(gc, 8);
    GASFunctionRef ctor(*new GASLoadVarsLoaderCtorFunction(&sc));
    GPtr<GASObject> proto = *new GASLoadVarsProto(&sc, gc->GetPrototype(GASBuiltin_Object), ctor);
    gc->SetPrototype(GASBuiltin_LoadVars, proto);
    gc->pGlobal->SetMemberRaw(&sc, gc->GetBuiltin(GASBuiltin_LoadVars), GASValue(ctor));
    return ctor;
}
