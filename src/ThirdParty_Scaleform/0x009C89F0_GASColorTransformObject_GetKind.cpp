// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxColorTransform.h"

// FUNCTION: 0x009C89F0 GASColorTransformObject::GetObjectType
#pragma inline_depth(0)
GASObjectInterface::ObjectType EmitGASColorTransformObjectGetObjectType(const GASColorTransformObject* p)
{
    return p->GASColorTransformObject::GetObjectType();
}
#pragma inline_depth()
