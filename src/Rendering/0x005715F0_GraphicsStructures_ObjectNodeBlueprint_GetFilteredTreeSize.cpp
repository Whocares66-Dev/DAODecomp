#include "GraphicsStructures/ObjectNodeBlueprint.h"

// FUNCTION: 0x005715F0
int GraphicsStructures::ObjectNodeBlueprint::GetFilteredTreeSize()
{
    int size = 0;
    if (!vf34())
        size = GetNodeSize();
    for (unsigned int i = 0; i < children.size(); ++i)
        size += (*children.GetOrDefault(i))->GetFilteredTreeSize();
    return size;
}
