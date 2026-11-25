#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectBlueprint.h"

extern ECBase::ECString g_emptyString;

// FUNCTION: 0x00542FC0
const void* GraphicsStructures::Object::GetModelName()
{
    if (blueprint.IsValid()) {
        return &blueprint.Get()->name;
    }
    return &g_emptyString;
}