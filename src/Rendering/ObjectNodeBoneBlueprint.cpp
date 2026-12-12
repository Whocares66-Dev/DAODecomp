// The original translation unit of the object 0x005B08E0..0x005B0A90 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/ObjectNodeBone.h"
#include <new>

// FUNCTION: 0x005B08E0
void GraphicsStructures::ObjectNodeBoneBlueprint::GetMemoryFootprint(int *a, int *b)
{
    int baseFirst;
    int baseSecond;
    *a = 0;
    *b = 0;
    *a += sizeof(ObjectNodeBone);
    ObjectNodeBlueprint::GetMemoryFootprint(&baseFirst, &baseSecond);
    *a += baseFirst;
    *b += baseSecond;
}

// From
// src/Rendering/0x005B0920_GraphicsStructures_ObjectNodeBone_ObjectNodeBone.cpp
// FUNCTION: 0x005B0920
GraphicsStructures::ObjectNodeBone *GraphicsStructures::ObjectNodeBone::ConstructAt(void *where, Object *owner,
                                                                                    ObjectNodeBlueprint *blueprint)
{
    return new (where) ObjectNodeBone(owner, blueprint);
}

// FUNCTION: 0x005B09A0
GraphicsStructures::ObjectNode *GraphicsStructures::ObjectNodeBoneBlueprint::Instantiate(
    char **arenaCursor, void *context, Object *owner, Object *crustTarget, ObjectBlueprint *objectBlueprint,
    Graphics::GraphicsDriver *readerWord)
{
    ObjectNode *node = ObjectNodeBone::ConstructAt(*arenaCursor, owner, this);
    *arenaCursor += sizeof(ObjectNodeBone);
    InitNode(owner, context, node, readerWord);
    node->instantiated = 1;
    if (boneIndex >= 0)
        owner->RegisterBoneNode(boneIndex, node);
    else
        owner->RegisterBoneNode(-1, node);

    unsigned count = children.size();
    for (unsigned i = 0; i < count; ++i)
    {
        ObjectNode *child =
            children[i]->Instantiate(arenaCursor, context, owner, crustTarget, objectBlueprint, readerWord);
        if (child)
            node->AddChild(child);
    }
    return node;
}
