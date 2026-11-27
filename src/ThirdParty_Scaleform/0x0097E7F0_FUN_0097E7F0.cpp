// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxCharacter.h"
#include "gfx/GFxAction.h"

inline GASFnCall::~GASFnCall() {}

// FUNCTION: 0x0097E7F0
bool GFxASCharacter::ExecuteCFunction(const GASCFunctionPtr function, const GASValueArray& params)
{
    if (function)
    {
        GASValue result;
        GASEnvironment* penv = GetASEnvironment();
        int nArgs = (int)params.size();
        if (nArgs > 0)
        {
            for (int i = nArgs - 1; i >= 0; --i)
                penv->Push(params[i]);
        }
        function(GASFnCall(&result, this, penv, nArgs, penv->GetTopIndex()));
        if (nArgs > 0)
        {
            penv->Drop(nArgs);
        }
        return true;
    }
    return false;
}
