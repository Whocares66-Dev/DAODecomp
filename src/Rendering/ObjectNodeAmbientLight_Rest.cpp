#include "GraphicsStructures/ObjectNodeAmbientLight.h"

static __forceinline double AbsSum2(float a, float b)
{
    return (float)fabs(a) + (float)fabs(b);
}

// From
// src/Rendering/0x0053C9E0_GraphicsStructures_ObjectNodeAmbientLight_GetMemoryFootprint.cpp
// FUNCTION: 0x0053C9E0
void GraphicsStructures::ObjectNodeAmbientLight::GetMemoryFootprint(int *nodeBytes, int *otherBytes)
{
    int *puVar1 = nodeBytes;
    int *puVar2 = otherBytes;
    *puVar1 = 0;
    *puVar2 = 0;
    *puVar1 = *puVar1 + 0x1b0;
    GraphicsStructures::ObjectNode::GetMemoryFootprint((int *)&nodeBytes, (int *)&otherBytes);
    *puVar1 = *puVar1 + (unsigned int)nodeBytes;
    *puVar2 = *puVar2 + (unsigned int)otherBytes;
}
