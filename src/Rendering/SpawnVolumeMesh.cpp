#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/SpawnVolumeMesh.h"
#include "GraphicsStructures/TriangleIndices16.h"

// FUNCTION: 0x00ACE770 `dynamic initializer for 'ECBase::ECDynArray<GraphicsStructures::TriangleIndices16>::s_default''
template <>
__declspec(selectany) GraphicsStructures::TriangleIndices16
    ECBase::ECDynArray<GraphicsStructures::TriangleIndices16>::s_default = GraphicsStructures::TriangleIndices16();

// From
// src/Rendering/0x00560490_GraphicsStructures_SpawnVolumeMesh_GetTriangle.cpp
// FUNCTION: 0x00560490
GraphicsStructures::TriangleIndices16 *GraphicsStructures::SpawnVolumeMesh::GetTriangle(unsigned int index)
{
    return &tris[index];
}
