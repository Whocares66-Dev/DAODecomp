// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxButton.h"

#pragma inline_depth(0)
GASObjectInterface::ObjectType EmitGASButtonObject_GetObjectType(const GASButtonObject *object)
{
    return object->GASButtonObject::GetObjectType();
}
#pragma inline_depth()

// FUNCTION: 0x0096FF80 GASButtonObject::GetObjectType
