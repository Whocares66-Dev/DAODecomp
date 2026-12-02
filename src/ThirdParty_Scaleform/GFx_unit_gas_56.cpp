// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxArray.h"

extern const GASNameNumber DAT_00B518A0[];

// FUNCTION: 0x009B8E70
GASArrayCtorFunction::GASArrayCtorFunction(GASStringContext *psc) : GASCFunctionObject(GlobalCtor)
{
    for (int i = 0; DAT_00B518A0[i].Name; i++)
        SetConstMemberRaw(psc, DAT_00B518A0[i].Name, GASValue(DAT_00B518A0[i].Number),
                          GASPropFlags::PropFlag_DontDelete | GASPropFlags::PropFlag_DontEnum);
}
