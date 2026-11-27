#include "gfx/GFxText.h"

// Emit the inline override without instantiating GASPrototype<GASTextFieldObject>.
#pragma inline_depth(0)
GASObjectInterface::ObjectType ForceEmit_GASTextFieldObject_GetObjectType(const GASTextFieldObject* object)
{
    return object->GASTextFieldObject::GetObjectType();
}
#pragma inline_depth()

// FUNCTION: 0x008CED90 GASTextFieldObject::GetObjectType
