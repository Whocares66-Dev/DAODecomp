// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxTransform.h"

// FUNCTION: 0x008CFEE0 GASTransformObject::GetObjectType
#pragma inline_depth(0)
GASObjectInterface::ObjectType EmitGASTransformObjectGetObjectType(const GASTransformObject* p)
{
    return p->GASTransformObject::GetObjectType();
}
#pragma inline_depth()
