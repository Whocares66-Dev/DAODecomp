// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxObject.h"

// Emits GASFunctionObject::GetObjectType (returns Object_Function = 0x17, GASObjectInterface slot 2).
#pragma inline_depth(0)
GASObjectInterface::ObjectType ForceEmit_GASFunctionObject_GetObjectType(const GASFunctionObject* obj)
{
    return obj->GASFunctionObject::GetObjectType();
}
#pragma inline_depth()

// FUNCTION: 0x009206A0 GASFunctionObject::GetObjectType
