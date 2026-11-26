#include "gfx/GFxRectangle.h"

// Emits GASRectangleObject::GetObjectType (returns Object_Rectangle = 0x11, GASObjectInterface slot 2).
#pragma inline_depth(0)
GASObjectInterface::ObjectType ForceEmit_GASRectangleObject_GetObjectType(const GASRectangleObject* obj)
{
    return obj->GASRectangleObject::GetObjectType();
}
#pragma inline_depth()

// FUNCTION: 0x009A79F0 GASRectangleObject::GetObjectType
