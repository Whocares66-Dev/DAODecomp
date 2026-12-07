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
    int *pa = a;
    int *pb = b;
    *pa = 0;
    *pb = 0;
    *pa += 0x200;
    ObjectNodeBlueprint::GetMemoryFootprint(&baseFirst, &baseSecond);
    *pa += baseFirst;
    *pb += baseSecond;
}

// From
// src/Rendering/0x005B0920_GraphicsStructures_ObjectNodeBone_ObjectNodeBone.cpp
// FUNCTION: 0x005B0920
void *GraphicsStructures::ObjectNodeBone::ConstructAt(void *where, void *owner, void *blueprint)
{
    GraphicsStructures::ObjectNodeBone *p =
        new (where) GraphicsStructures::ObjectNodeBone((Object *)owner, (ObjectNodeBlueprint *)blueprint);
    return p;
}

// FUNCTION: 0x005B09A0
GraphicsStructures::ObjectNode *GraphicsStructures::ObjectNodeBoneBlueprint::Instantiate(
    char **arenaCursor, void *context, Object *owner, Object *crustTarget, ObjectBlueprint *objectBlueprint,
    Graphics::GraphicsDriver *readerWord)
{
    Object *own = owner;
    char **cursor = arenaCursor;

    ObjectNode *node = static_cast<ObjectNode *>(ObjectNodeBone::ConstructAt(*cursor, own, this));
    *cursor += sizeof(ObjectNodeBone);
    InitNode(own, context, node, readerWord);
    node->instantiated = 1;
    if (boneIndex >= 0)
        own->RegisterBoneNode(boneIndex, node);
    else
        own->RegisterBoneNode(-1, node);

    unsigned count = children.size();
    for (unsigned i = 0; i < count; ++i)
    {
        ObjectNode *child = children[i]->Instantiate(cursor, context, own, crustTarget, objectBlueprint, readerWord);
        if (child)
            node->AddChild(child);
    }
    return node;
}
