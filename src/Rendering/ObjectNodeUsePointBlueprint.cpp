// The original translation unit of the object 0x005B0560..0x005B08E0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/ObjectNodeUsePointBlueprint.h"
#include "GraphicsStructures/ObjectNodeSnaptoPointBlueprint.h"
#include "GraphicsStructures/ObjectNodeUsePoint.h"
#include "GraphicsStructures/ObjectNodeSnaptoPoint.h"
#include <new>

// FUNCTION: 0x005B0560
int GraphicsStructures::ObjectNodeUsePoint::GetKind()
{
    return 15;
}

// FUNCTION: 0x005B0580
unsigned GraphicsStructures::ObjectNodeUsePointBlueprint::GetNodeSize()
{
    return sizeof(ObjectNodeUsePoint);
}

// FUNCTION: 0x005B0590
void GraphicsStructures::ObjectNodeUsePointBlueprint::GetMemoryFootprint(int *bytes, int *extra)
{
    int baseBytes, baseExtra;
    *bytes = 0;
    *extra = 0;
    *bytes += sizeof(ObjectNodeUsePointBlueprint);
    ObjectNodeBlueprint::GetMemoryFootprint(&baseBytes, &baseExtra);
    *bytes += baseBytes;
    *extra += baseExtra;
}

// FUNCTION: 0x005B05D0
GraphicsStructures::ObjectNodeUsePoint *GraphicsStructures::ObjectNodeUsePoint::Create(void *where, Object *owner,
                                                                                       ObjectNodeBlueprint *blueprint)
{
    return new (where) ObjectNodeUsePoint(owner, blueprint);
}

// FUNCTION: 0x005B0650
GraphicsStructures::ObjectNodeSnaptoPoint *GraphicsStructures::ObjectNodeSnaptoPoint::Create(
    void *where, Object *owner, ObjectNodeBlueprint *blueprint)
{
    return new (where) ObjectNodeSnaptoPoint(owner, blueprint);
}

// FUNCTION: 0x005B0720
GraphicsStructures::ObjectNode *GraphicsStructures::ObjectNodeUsePointBlueprint::Instantiate(
    char **cursor, unsigned int *auxiliary, Object *owner, Object *target, ObjectBlueprint *objectBlueprint,
    Graphics::GraphicsDriver *driver)
{
    ObjectNode *node = ObjectNodeUsePoint::Create(*cursor, owner, this);
    *cursor += sizeof(ObjectNodeUsePoint);
    InitNode(owner, auxiliary, node, driver);
    node->instantiated = 1;
    unsigned count = children.size();
    unsigned i = 0;
    if (count > 0)
    {
        do
        {
            ObjectNodeBlueprint *child = children[i];
            ObjectNode *childNode = child->Instantiate(cursor, auxiliary, owner, target, objectBlueprint, driver);
            if (childNode != 0)
            {
                node->AddChild(childNode);
            }
            ++i;
        } while (i < count);
    }
    return node;
}

// FUNCTION: 0x005B0800
GraphicsStructures::ObjectNode *GraphicsStructures::ObjectNodeSnaptoPointBlueprint::Instantiate(
    char **cursor, unsigned int *auxiliary, Object *owner, Object *target, ObjectBlueprint *objectBlueprint,
    Graphics::GraphicsDriver *driver)
{
    ObjectNode *node = ObjectNodeSnaptoPoint::Create(*cursor, owner, this);
    *cursor += sizeof(ObjectNodeSnaptoPoint);
    InitNode(owner, auxiliary, node, driver);
    node->instantiated = true;
    unsigned int count = children.size();
    unsigned int i = 0;
    if (count > 0)
    {
        do
        {
            ObjectNodeBlueprint *blueprint = children[i];
            ObjectNode *child = blueprint->Instantiate(cursor, auxiliary, owner, target, objectBlueprint, driver);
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
void GraphicsStructures::ObjectNodeSnaptoPoint::GetMemoryFootprint(int *size, int *shared)
{
    int baseFirst;
    int baseSecond;
    *size = 0;
    *shared = 0;
    *size += sizeof(ObjectNodeSnaptoPoint);
    ObjectNode::GetMemoryFootprint(&baseFirst, &baseSecond);
    *size += baseFirst;
    *shared += baseSecond;
}

// the exe folds this trivial body with bytes b880010000c3 (0x005B0580)
unsigned int GraphicsStructures::ObjectNodeSnaptoPointBlueprint::GetNodeSize()
{
    return sizeof(ObjectNodeSnaptoPoint);
}

// folded in the exe with GraphicsStructures::ObjectNodeUsePointBlueprint::GetMemoryFootprint (0x005B0590)
void GraphicsStructures::ObjectNodeSnaptoPointBlueprint::GetMemoryFootprint(int *bytes, int *extra)
{
    int baseBytes, baseExtra;
    *bytes = 0;
    *extra = 0;
    *bytes += sizeof(ObjectNodeSnaptoPointBlueprint);
    ObjectNodeBlueprint::GetMemoryFootprint(&baseBytes, &baseExtra);
    *bytes += baseBytes;
    *extra += baseExtra;
}
