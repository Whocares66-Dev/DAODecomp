#include "GraphicsStructures/ObjectNodeUsePointBlueprint.h"
#include "GraphicsStructures/ObjectNodeUsePoint.h"

// FUNCTION: 0x005B0580
unsigned GraphicsStructures::ObjectNodeUsePointBlueprint::GetNodeSize()
{
    return 384;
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
