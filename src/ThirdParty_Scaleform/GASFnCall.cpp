// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxAction.h"

// The two constructors and the destructor are inline; their out-of-line copies are emitted here.
#pragma inline_depth(0)
void ForceEmit_GASFnCall(GASValue *result, GASObjectInterface *pthis, const GASValue &thisValue, GASEnvironment *penv)
{
    GASFnCall call1(result, pthis, penv, 0, 0);
    GASFnCall call2(result, thisValue, penv, 0, 0);
}
void ForceEmit_GASFnCallDtor(GASFnCall *call)
{
    call->GASFnCall::~GASFnCall();
}
#pragma inline_depth()

// FUNCTION: 0x00931680 GASFnCall::GASFnCall

// FUNCTION: 0x009316C0 GASFnCall::GASFnCall

// FUNCTION: 0x00931740 GASFnCall::~GASFnCall

// FUNCTION: 0x00982E10
bool GASFnCall::IsVerboseActionErrors() const
{
    return Env->IsVerboseActionErrors();
}

// FUNCTION: 0x00982E20
bool GASFnCall::CheckThisPtr(UInt type) const
{
    if (ThisPtr && ThisPtr->GetObjectType() == (GASObjectInterface::ObjectType)type)
        return true;
    return false;
}

// FUNCTION: 0x00982E40
void GASFnCall::ThisPtrError(const char *className, const char *psrcfile, int line) const
{
    GUNUSED2(psrcfile, line);
    Env->LogScriptError("Error: Null or invalid 'this' is used for a method of %s class.\n", className);
}
