#include "GraphicsStructures/ObjectNodeUsePoint.h"

// From
// src/Rendering/0x005B5CC0_GraphicsStructures_ObjectNodeUsePoint_GetMemoryFootprint.cpp
// FUNCTION: 0x005B5CC0
void GraphicsStructures::ObjectNodeUsePoint::GetMemoryFootprint(int *size, int *shared)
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

// FUNCTION: 0x005B0560
int GraphicsStructures::ObjectNodeUsePoint::GetKind()
{
    return 15;
}
