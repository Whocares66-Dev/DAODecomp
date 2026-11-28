#include "GraphicsStructures/ObjectNodeSnaptoPointBlueprint.h"
#include "GraphicsStructures/ObjectNodeSnaptoPoint.h"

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
