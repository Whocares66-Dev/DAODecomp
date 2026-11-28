// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxStage.h"

// Returns Object_Stage (0x18) for GASStageObject (and folded
// GASExternalInterface).
// FUNCTION: 0x009CB7A0 GASStageObject::GetObjectType
#pragma inline_depth(0)
GASObjectInterface::ObjectType EmitGASStageObjectGetObjectType(const GASStageObject *p)
{
    return p->GASStageObject::GetObjectType();
}
#pragma inline_depth()
