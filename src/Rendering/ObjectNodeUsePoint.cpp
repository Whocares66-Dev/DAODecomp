#include "../../include/GraphicsStructures/ObjectNodeUsePoint.h"
#ifndef __PLACEMENT_NEW_INLINE
#define __PLACEMENT_NEW_INLINE
inline void operator delete(void*, void*) throw() {}
#endif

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
void GraphicsStructures::ObjectNodeUsePoint::GetMemoryFootprint(int* size, int* shared)
{
    int* puVar1 = size;
    int* puVar2 = shared;
    *puVar1 = 0;
    *puVar2 = 0;
    *puVar1 += 0x180;
    ObjectNode::GetMemoryFootprint((int*)&size, (int*)&shared);
    *puVar1 += *(int*)&size;
    *puVar2 += *(int*)&shared;
}



