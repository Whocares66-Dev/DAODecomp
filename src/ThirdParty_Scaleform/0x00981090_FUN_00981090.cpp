#include "gfx/GFxAction.h"
#include "gfx/GFxObject.h"
#include "gfx/GFxObjectProto.h"

// FUNCTION: 0x00981090
void GASCFunctionObject::Invoke(const GASFnCall& fn, GASLocalFrame* localFrame, const char* pmethodName) throw()
{
    if (pFunction)
    {
        GASObjectInterface* pthis = fn.ThisPtr;
        if (pthis && pthis->IsSuper())
        {
            GASSuperObject& super = static_cast<GASSuperObject&>(*pthis);
            GASFnCall fnCall(fn.Result, super.GetRealThis(), fn.Env, fn.NArgs, fn.FirstArgBottomIndex);
            pFunction(fnCall);
            super.ResetAltProto();
        }
        else
            pFunction(fn);
    }
}
