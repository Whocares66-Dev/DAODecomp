// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxAction.h"

// FUNCTION: 0x00982560
void GASFunctionCtorFunction::GlobalCtor(const GASFnCall &fn)
{
    GPtr<GASCFunctionObject> obj = *new GASCFunctionObject(fn.Env);
    fn.Result->SetAsObject(obj);
}

// FUNCTION: 0x009825B0
GASFunctionCtorFunction::GASFunctionCtorFunction(GASStringContext *) : GASCFunctionObject(GlobalCtor)
{
}

// FUNCTION: 0x00982850 GASFunctionCtorFunction::CreateNewObject
