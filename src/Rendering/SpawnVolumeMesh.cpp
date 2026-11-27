#include "GraphicsStructures/SpawnVolumeMesh.h"
#include "Math/Vector4f.h"
#include "GraphicsStructures/SpawnVolume.h"
#include <vector>
#include "GraphicsStructures/Array.h"
#include "GraphicsStructures/TriangleIndices16.h"

// From
// src/Rendering/0x00560490_GraphicsStructures_SpawnVolumeMesh_GetTriangle.cpp
// FUNCTION: 0x00560490
GraphicsStructures::TriangleIndices16 *
GraphicsStructures::SpawnVolumeMesh::GetTriangle(unsigned int index) {
  return tris.GetOrDefault(index);
}

// From
// src/Rendering/0x0058E3A0_GraphicsStructures_SpawnVolumeMesh_SpawnVolumeMesh.cpp
// FUNCTION: 0x0058E3A0
GraphicsStructures::SpawnVolumeMesh::SpawnVolumeMesh()
    : verts(0), normals(0), tris(0) {}
