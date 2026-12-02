// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxAction.h"

// FUNCTION: 0x009317B0
void GASObjectInterface::Set__constructor__(GASStringContext *context, const GASFunctionRef &constructor)
{
    SetMemberRaw(context, context->GetBuiltin(GASBuiltin___constructor__), GASValue(constructor),
                 GASPropFlags::PropFlag_DontEnum | GASPropFlags::PropFlag_DontDelete);
}

// FUNCTION: 0x00931810
GASFunctionRef GASObjectInterface::Get_constructor(GASStringContext *context)
{
    GASValue value;
    if (GetMemberRaw(context, context->GetBuiltin(GASBuiltin_constructor), &value))
        return value.ToFunction(0);
    return 0;
}
