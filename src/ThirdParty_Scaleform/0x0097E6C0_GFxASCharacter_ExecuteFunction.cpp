// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxCharacter.h"
#include "gfx/GFxAction.h"

// FUNCTION: 0x0097E6C0
bool GFxASCharacter::ExecuteFunction(const GASFunctionRef& function, const GASValueArray& params)
{
    if (!function.IsNull())
    {
        GASValue result;
        GASEnvironment* penv = GetASEnvironment();
        int nArgs = (int)params.size();
        if (nArgs > 0)
        {
            for (int i = nArgs - 1; i >= 0; --i)
                penv->Push(params[i]);
        }
        function.Invoke(GASFnCall(&result, this, penv, nArgs, penv->GetTopIndex()));
        if (nArgs > 0)
        {
            penv->Drop(nArgs);
        }
        return true;
    }
    return false;
}
