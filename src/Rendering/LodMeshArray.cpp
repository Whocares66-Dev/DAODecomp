#include "GraphicsStructures/SpeedTreeModel/LodMeshArray.h"

// From
// src/Rendering/0x0052D100_GraphicsStructures_SpeedTreeModel_LodMeshArray_GetAt.cpp
// FUNCTION: 0x0052D100
void *GraphicsStructures::SpeedTreeModel::LodMeshArray::GetAt(unsigned int index)
{
    if (index >= count)
    {
        return &s_default;
    }
    return (void *)((char *)data + index * 4);
}

void *GraphicsStructures::SpeedTreeModel::LodMeshArray::s_default;
