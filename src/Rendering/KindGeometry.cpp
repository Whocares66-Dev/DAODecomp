#include "GraphicsStructures/SpeedTreeModel/KindGeometry.h"
#include "Graphics/GraphicsDriver.h"

// From
// src/Rendering/0x005354D0_GraphicsStructures_SpeedTreeModel_KindGeometry_KindGeometry.cpp
// FUNCTION: 0x005354D0
GraphicsStructures::SpeedTreeModel::KindGeometry::~KindGeometry()
{
    if (vertexElements != 0)
    {
        ::operator delete(vertexElements);
    }
    unsigned int n = indices.count;
    int *arr = (int *)indices.GetData();
    Graphics::GraphicsDriver *drv = Graphics::GetSubmitDriver();
    for (unsigned int i = 0; i < n; i++)
    {
        if (arr[i] != 0)
        {
            drv->DestroyBatch((Graphics::Batch *)arr[i]);
        }
    }
}
