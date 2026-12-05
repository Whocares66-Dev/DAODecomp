// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"

#pragma inline_depth(0)
bool EmitGASValueIsPrimitive(const GASValue *v)
{
    return v->IsPrimitive();
}
#pragma inline_depth()

// FUNCTION: 0x00982910 GASValue::IsPrimitive
