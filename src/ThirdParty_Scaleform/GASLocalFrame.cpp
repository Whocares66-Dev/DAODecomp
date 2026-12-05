// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"

// FUNCTION: 0x00933DD0
const GASValue *GASLocalFrame::GetArg(int index) const
{
    return &CallEnv->Bottom(CallFirstArgBottomIndex - index);
}

// From src/ThirdParty_Scaleform/0x00938D10_FUN_00938D10.cpp
// FUNCTION: 0x00938D10
void __fastcall FUN_00938D10(GASLocalFrame *self)
{
    for (GASStringHash<GASValue>::iterator iterVar = self->Variables.begin(); iterVar != self->Variables.end();
         ++iterVar)
    {
        GASValue &valueVar = iterVar->second;
        if (valueVar.IsFunction())
        {
            if (self->LocallyDeclaredFuncs.get(valueVar.V.FunctionValue.GetObjectPtr()) != 0)
                valueVar.V.FunctionValue.SetInternal(true);
        }
    }
    self->SuperThis = 0;
}
