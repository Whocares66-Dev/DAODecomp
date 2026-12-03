#include "GraphicsStructures/ObjectNodeCrustBlueprint.h"
#include "GraphicsStructures/ObjectNodeCrust.h"
#include "GraphicsStructures/CrustHookMap.h"
#include "GraphicsStructures/ObjectNodeBlueprint.h"

// From
// src/Rendering/0x0058C5C0_GraphicsStructures_ObjectNodeCrustBlueprint_GetHookID.cpp
// FUNCTION: 0x0058C5C0
int GraphicsStructures::ObjectNodeCrustBlueprint::GetHookID()
{
    return hookId;
}
