// The original translation unit of the object 0x0057E3E0..0x0057E6A0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Math/MathEpsilon.h"
#include "GraphicsStructures/MeshChunk.h"

// From
// src/Rendering/0x0057E3E0_GraphicsStructures_MeshChunk_GetVertexDataSize.cpp
// FUNCTION: 0x0057E3E0
unsigned int GraphicsStructures::MeshChunk::GetVertexDataSize()
{
    return vertexCount * vertexSize;
}

// From
// src/Rendering/0x0057E3F0_GraphicsStructures_MeshChunk_GetIndexDataSize.cpp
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

// From src/Rendering/0x0057E410_GraphicsStructures_MeshChunk_MeshChunk.cpp
// FUNCTION: 0x0057E410
GraphicsStructures::MeshChunk::MeshChunk()
    : vertexElements(0), vertexSize(0), storedVertexCount(0), indexCount(0), indexData(0), vertexData(0), baseVertex(0),
      vertexByteOffset(0), minVertexIndex(0), vertexCount(0), startIndex(0), instanceCount(1)
{
    ((Math::AABB *)bounds)->Math::AABB::AABB();
    hasBounds = false;
}

// From src/Rendering/0x0057E4E0_GraphicsStructures_MeshChunk_MeshChunk.cpp
// FUNCTION: 0x0057E4E0
GraphicsStructures::MeshChunk::~MeshChunk()
{
    if (indexFormat == 0)
        reinterpret_cast<MeshData16 *>(&vertexElements)->~MeshData16();
    else
        reinterpret_cast<MeshData32 *>(&vertexElements)->~MeshData32();
}

// From src/Rendering/0x0057E590_GraphicsStructures_MeshChunk_SetBounds.cpp
// FUNCTION: 0x0057E590
void GraphicsStructures::MeshChunk::SetBounds(const void *sphere, const void *aabb)
{
    hasBounds = true;
    boundingSphere = *(const Math::Sphere *)sphere;
    Math::AABB *box = reinterpret_cast<Math::AABB *>(bounds);
    const Math::AABB *source = static_cast<const Math::AABB *>(aabb);
    box->Math::CollisionObject::operator=(*source);
    box->min.v = source->min.v;
    box->max.v = source->max.v;
    box->center.v = source->center.v;
}

// From
// src/Rendering/0x0057E600_GraphicsStructures_MeshChunk_GetMemoryFootprint.cpp
// FUNCTION: 0x0057E600
void GraphicsStructures::MeshChunk::GetMemoryFootprint(int *size, int *extra)
{
    *size = 0;
    *extra = 0;
    *size += 0x1e0;
    *size += name.size() * 2;
    *size += CountVertexElements(vertexElements) * 0x18;
}

// From src/Rendering/0x0057E640_GraphicsStructures_MeshChunk_GetBounds.cpp
// FUNCTION: 0x0057E640
void GraphicsStructures::MeshChunk::GetBounds(void *outSphere, void *outBox)
{
    ((Math::Sphere *)outSphere)->operator=(boundingSphere);
    Math::AABB *box = reinterpret_cast<Math::AABB *>(bounds);
    Math::AABB *destination = static_cast<Math::AABB *>(outBox);
    destination->Math::CollisionObject::operator=(*box);
    destination->min.v = box->min.v;
    destination->max.v = box->max.v;
    destination->center.v = box->center.v;
}
