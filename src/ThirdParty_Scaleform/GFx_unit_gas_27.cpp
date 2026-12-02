// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxObjectProto.h"

// FUNCTION: 0x0099D600
GASObjectCtorFunction::GASObjectCtorFunction(GASStringContext *psc) : GASCFunctionObject(GASObjectProto::GlobalCtor)
{
    int i = 0;
    if (StaticFunctionTable[i].Name)
    {
        GASPropFlags flags(GASPropFlags::PropFlag_ReadOnly | GASPropFlags::PropFlag_DontDelete |
                           GASPropFlags::PropFlag_DontEnum);
        do
        {
            SetMemberRaw(psc, psc->CreateConstString(StaticFunctionTable[i].Name),
                         GASValue(StaticFunctionTable[i].Function), flags);
            i++;
        } while (StaticFunctionTable[i].Name);
    }
}
