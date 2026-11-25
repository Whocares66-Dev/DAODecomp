#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectBlueprint.h"

// FUNCTION: 0x00543DC0
void* GraphicsStructures::Object::GetFaceFXActor()
{
    return slot43()->Get()->faceFxActor;
}