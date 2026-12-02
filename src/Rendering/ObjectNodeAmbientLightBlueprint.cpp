#include "GraphicsStructures/ObjectNodeAmbientLight.h"
#include <new>

// FUNCTION: 0x0055F280
void *__cdecl GraphicsStructures::ObjectNodeAmbientLightBlueprint::ConstructNode(void *memory, void *owner,
                                                                                 void *blueprint)
{
    return new (memory)
        ObjectNodeAmbientLight(static_cast<Object *>(owner), static_cast<ObjectNodeBlueprint *>(blueprint));
}

// FUNCTION: 0x0055F410
GraphicsStructures::ObjectNodeAmbientLightBlueprint::ObjectNodeAmbientLightBlueprint() : color(0.0f, 0.0f, 0.0f, 0.0f)
{
}

// FUNCTION: 0x0055F440
unsigned GraphicsStructures::ObjectNodeAmbientLightBlueprint::GetNodeSize()
{
    return sizeof(ObjectNodeAmbientLight);
}

// FUNCTION: 0x0055F450
GraphicsStructures::ObjectNodeAmbientLightBlueprint::~ObjectNodeAmbientLightBlueprint()
{
}
