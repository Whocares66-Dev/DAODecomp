#include "gfx/GFxObject.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxObjectProto.h"

// From src/ThirdParty_Scaleform/0x009206B0_FUN_009206B0.cpp
// FUNCTION: 0x009206B0
bool GASCFunctionObject::IsNull() const
{
    return pFunction == 0;
}

// From src/ThirdParty_Scaleform/0x00980B60_FUN_00980B60.cpp
// FUNCTION: 0x00980B60
GASEnvironment* GASCFunctionObject::GetEnvironment(const GASFnCall& fn, GPtr<GFxASCharacter>* ptargetCh)
{
    return fn.Env;
}

// From src/ThirdParty_Scaleform/0x00980B70_FUN_00980B70.cpp
// FUNCTION: 0x00980B70
bool GASCFunctionObject::operator== (const GASFunctionObject& f) const
{
    return f.IsCFunction() && pFunction == static_cast<const GASCFunctionObject&>(f).pFunction;
}

// From src/ThirdParty_Scaleform/0x00981090_FUN_00981090.cpp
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
