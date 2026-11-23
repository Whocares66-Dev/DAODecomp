#include "GraphicsStructures/SpawnVolumeMesh.h"

// FUNCTION: 0x00560490
GraphicsStructures::TriangleIndices16* GraphicsStructures::SpawnVolumeMesh::GetTriangle(unsigned int index)
{
    return tris.GetOrDefault(index);
}
