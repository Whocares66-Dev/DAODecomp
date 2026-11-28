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

// FUNCTION: 0x0055F7E0
GraphicsStructures::ObjectNode *GraphicsStructures::ObjectNodeAmbientLightBlueprint::Instantiate(
    char **cursor, void *aux, Object *owner, Object *crustTarget, ObjectBlueprint *objectBlueprint, int *arg6)
{
    ObjectNodeAmbientLight *node = static_cast<ObjectNodeAmbientLight *>(ConstructNode(*cursor, owner, this));
    *cursor += sizeof(ObjectNodeAmbientLight);
    memcpy(node->color.v, &color.x, sizeof(node->color.v));
    InitNode(owner, aux, node, arg6);
    node->instantiated = 1;
    node->useVariationTint = GetUseVariationTint();

    unsigned count = children.size();
    for (unsigned i = 0; i < count; ++i)
    {
        ObjectNodeBlueprint *blueprint = children[i];
        ObjectNode *child = blueprint->Instantiate(cursor, aux, owner, crustTarget, objectBlueprint, arg6);
        if (child)
            node->AddChild(child);
    }
    owner->AddLightNode(static_cast<ILight *>(node));
    return node;
}
