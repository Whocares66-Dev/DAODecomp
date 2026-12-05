// The original translation unit of the object 0x005B0650..0x005B08E0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/ObjectNodeSnaptoPoint.h"
#include "GraphicsStructures/ObjectNodeUsePointBlueprint.h"
#include "GraphicsStructures/ObjectNodeUsePoint.h"
#include "GraphicsStructures/ObjectNodeSnaptoPointBlueprint.h"

// From
// src/Rendering/0x005B0650_GraphicsStructures_ObjectNodeSnaptoPoint_ObjectNodeSnaptoPoint.cpp
// FUNCTION: 0x005B0650
void *GraphicsStructures::ObjectNodeSnaptoPoint::Create(void *where, void *owner, void *blueprint)
{
    void *result = 0;
    void *p = where;
    result = new (where) GraphicsStructures::ObjectNodeSnaptoPoint(owner, blueprint);
    return result;
}

// FUNCTION: 0x005B0720
GraphicsStructures::ObjectNode *GraphicsStructures::ObjectNodeUsePointBlueprint::Instantiate(char **arenaCursor,
                                                                                             void *a, Object *owner,
                                                                                             Object *b,
                                                                                             ObjectBlueprint *c, int *d)
{
    ObjectNode *node = static_cast<ObjectNode *>(ObjectNodeUsePoint::Create(*arenaCursor, owner, this));
    *arenaCursor += 0x180;
    InitNode(owner, a, node, d);
    node->instantiated = 1;
    unsigned count = children.size();
    unsigned i = 0;
    if (count > 0)
    {
        do
        {
            ObjectNodeBlueprint *child = children[i];
            ObjectNode *sub = child->Instantiate(arenaCursor, a, owner, b, c, d);
            if (sub != 0)
            {
                node->AddChild(sub);
            }
            ++i;
        } while (i < count);
    }
    return node;
}

// FUNCTION: 0x005B0800
GraphicsStructures::ObjectNode *GraphicsStructures::ObjectNodeSnaptoPointBlueprint::Instantiate(
    char **cursor, void *auxiliary, Object *owner, Object *target, ObjectBlueprint *objectBlueprint, int *readerWord)
{
    ObjectNode *node = static_cast<ObjectNode *>(ObjectNodeSnaptoPoint::Create(*cursor, owner, this));
    *cursor += sizeof(ObjectNodeSnaptoPoint);
    InitNode(owner, auxiliary, node, readerWord);
    node->instantiated = true;
    unsigned int count = children.size();
    unsigned int i = 0;
    if (count > 0)
    {
        do
        {
            ObjectNodeBlueprint *blueprint = *children.GetOrDefault(i);
            ObjectNode *child = blueprint->Instantiate(cursor, auxiliary, owner, target, objectBlueprint, readerWord);
            if (child != 0)
            {
                node->AddChild(child);
            }
            ++i;
        } while (i < count);
    }
    return node;
}

// Overrides with the same code as a sibling class's (the linker folded each pair).
namespace GraphicsStructures
{
using namespace Graphics;
void GraphicsStructures::ObjectNodeSnaptoPoint::GetMemoryFootprint(int *size, int *shared)
{
    int *puVar1 = size;
    int *puVar2 = shared;
    *puVar1 = 0;
    *puVar2 = 0;
    *puVar1 += 0x180;
    ObjectNode::GetMemoryFootprint((int *)&size, (int *)&shared);
    *puVar1 += *(int *)&size;
    *puVar2 += *(int *)&shared;
}

} // namespace GraphicsStructures
// the exe folds this trivial body with bytes b880010000c3 (0x005B0580)
unsigned int GraphicsStructures::ObjectNodeSnaptoPointBlueprint::GetNodeSize()
{
    return 384;
}
