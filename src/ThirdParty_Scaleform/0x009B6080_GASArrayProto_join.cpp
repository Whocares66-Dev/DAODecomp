// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxArray.h"

// FUNCTION: 0x009B6080
void GASArrayProto::join(const GASFnCall& fn)
{
    CHECK_THIS_PTR(fn, Array, "Array");
    GASArrayObject* pThis = (GASArrayObject*) fn.ThisPtr;
    GASSERT(pThis);

    const char* retVal;
    if (fn.NArgs == 0)
        retVal = pThis->JoinToString(fn.Env, ",");
    else
    {
        GASString sa(fn.Arg(0).ToString(fn.Env));
        retVal = pThis->JoinToString(fn.Env, sa.ToCStr());
    }
    fn.Result->SetString(fn.Env->CreateString(retVal));
}
