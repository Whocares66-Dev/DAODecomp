// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxDate.h"

// FUNCTION: 0x009C2CE0 GASDate::GetObjectType
#pragma inline_depth(0)
GASObjectInterface::ObjectType EmitGASDateGetObjectType(const GASDate* p)
{
    return p->GASDate::GetObjectType();
}
#pragma inline_depth()
