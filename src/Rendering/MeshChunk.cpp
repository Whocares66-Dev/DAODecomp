// The original translation unit of the object 0x0057E3E0..0x0057E6A0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/MeshChunk.h"
#include "Math/AABBAssignment.h"

// FUNCTION: 0x0057E3E0
unsigned int GraphicsStructures::MeshChunk::GetVertexDataSize()
{
    return vertexCount * vertexSize;
}

// FUNCTION: 0x0057E3F0
unsigned int GraphicsStructures::MeshChunk::GetIndexDataSize()
{
    unsigned int count = indexCount;
    unsigned int format = indexFormat;
    if (format != 0)
    {
        if (format == 1)
            count = count * 2;
        else
            return 0;
    }
    return count * 2;
}

// FUNCTION: 0x0057E410
GraphicsStructures::MeshChunk::MeshChunk()
    : vertexElements(0), vertexSize(0), storedVertexCount(0), indexCount(0), vertexData(0), indexData(0), baseVertex(0),
      vertexByteOffset(0), minVertexIndex(0), vertexCount(0), startIndex(0), instanceCount(1)
{
    hasBounds = false;
}

// FUNCTION: 0x0057E4E0
GraphicsStructures::MeshChunk::~MeshChunk()
{
    delete[] vertexElements;
    delete[] vertexData;
    delete[] indexData;
}

// FUNCTION: 0x0057E590
void GraphicsStructures::MeshChunk::SetBounds(const Math::Sphere *sphere, const Math::AABB *aabb)
{
    hasBounds = true;
    boundingSphere = *sphere;
    bounds = *aabb;
}

// FUNCTION: 0x0057E600
void GraphicsStructures::MeshChunk::GetMemoryFootprint(int *size, int *extra)
{
    *size = 0;
    *extra = 0;
    *size += 0x1e0;
    *size += name.size() * 2;
    *size += CountVertexElements(vertexElements) * 0x18;
}

// FUNCTION: 0x0057E640
void GraphicsStructures::MeshChunk::GetBounds(Math::Sphere *outSphere, Math::AABB *outBox)
{
    *outSphere = boundingSphere;
    *outBox = bounds;
}
