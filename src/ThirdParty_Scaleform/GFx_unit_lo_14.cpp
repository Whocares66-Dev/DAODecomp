// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"

// Resolves a variable path and copies the resulting value when available.
// From src/ThirdParty_Scaleform/0x00933650_FUN_00933650.cpp
// FUNCTION: 0x00933650
bool GASEnvironment::GetVariable(const GetVarParams *pparams) const
{
    if (!pparams->pVarName->IsNotPath() && IsPath(*pparams->pVarName))
    {
        GASValue owner;
        GetVarParams params;
        params.pVarName = pparams->pVarName;
        params.pResult = pparams->pResult;
        params.pWithStack = pparams->pWithStack;
        params.ppLastTarget = pparams->ppLastTarget;
        params.pOwner = &owner;
        params.ExcludeFlags = pparams->ExcludeFlags;
        bool retVal = FindVariable(&params, false, 0);
        if (owner.IsUndefined())
        {
            if (!(pparams->ExcludeFlags & NoLogOutput))
                LogScriptError("Error: GetVariable failed: can't resolve the path \"%s\"\n",
                               pparams->pVarName->ToCStr());
            retVal = false;
        }
        else if (pparams->pOwner)
        {
            *pparams->pOwner = owner;
        }
        return retVal;
    }
    return GetVariableRaw(pparams);
}
