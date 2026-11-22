#include "../../include/GraphicsStructures/ObjectNodeUsePoint.h"

// From src/Rendering/0x005B05D0_GraphicsStructures_ObjectNodeUsePoint_ObjectNodeUsePoint.cpp
// FUNCTION: 0x005B05D0
void* GraphicsStructures::ObjectNodeUsePoint::Create(void* where, void* owner, void* blueprint)
{
    void* result = 0;
    void* p = where;
    result = new (where) GraphicsStructures::ObjectNodeUsePoint(owner, blueprint);
    return result;
}

// From src/Rendering/0x005B5CC0_GraphicsStructures_ObjectNodeUsePoint_GetMemoryFootprint.cpp
// FUNCTION: 0x005B5CC0
void GraphicsStructures::ObjectNodeUsePoint::GetMemoryFootprint(unsigned int* size, unsigned int* shared)
{
    unsigned int* puVar1 = size;
    unsigned int* puVar2 = shared;
    *puVar1 = 0;
    *puVar2 = 0;
    *puVar1 += 0x180;
    ObjectNode::GetMemoryFootprint((unsigned int*)&size, (unsigned int*)&shared);
    *puVar1 += *(unsigned int*)&size;
    *puVar2 += *(unsigned int*)&shared;
}



