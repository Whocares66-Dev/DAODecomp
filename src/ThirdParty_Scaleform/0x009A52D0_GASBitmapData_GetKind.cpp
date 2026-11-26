#include "gfx/GFxBitmapData.h"

// Emits GASBitmapData::GetObjectType (returns Object_BitmapData = 0x1A, GASObjectInterface slot 2).
#pragma inline_depth(0)
GASObjectInterface::ObjectType ForceEmit_GASBitmapData_GetObjectType(const GASBitmapData* obj)
{
    return obj->GASBitmapData::GetObjectType();
}
#pragma inline_depth()

// FUNCTION: 0x009A52D0 GASBitmapData::GetObjectType
