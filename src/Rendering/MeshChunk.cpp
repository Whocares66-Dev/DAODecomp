#include "../../include/GraphicsStructures/MeshChunk.h"
// Keep the executable's out-of-line wide-string lifetime operations.
template<> std::basic_string<wchar_t>::basic_string();
template<> std::basic_string<wchar_t>::~basic_string();
inline Math::Sphere::~Sphere() {}
// From src/Rendering/0x0057E3E0_GraphicsStructures_MeshChunk_GetVertexDataSize.cpp
// FUNCTION: 0x0057E3E0
unsigned int GraphicsStructures::MeshChunk::GetVertexDataSize()
{
    return vertexCount * vertexSize;
}

// From src/Rendering/0x0057E3F0_GraphicsStructures_MeshChunk_GetIndexDataSize.cpp
// FUNCTION: 0x0057E3F0
unsigned int GraphicsStructures::MeshChunk::GetIndexDataSize()
{
    unsigned int count = indexCount;
    unsigned int format = indexFormat;
    if (format != 0) {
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
    : vertexElements(0), vertexSize(0), unk28(0), indexCount(0),
      indexData(0), vertexData(0), unk40(0), unk44(0), unk48(0),
      vertexCount(0), unk50(0), unk54(1)
{
    ((Math::AABB*)bounds)->Math::AABB::AABB();
    hasBounds = false;
}

// From src/Rendering/0x0057E4E0_GraphicsStructures_MeshChunk_MeshChunk.cpp
// FUNCTION: 0x0057E4E0
GraphicsStructures::MeshChunk::~MeshChunk()
{
    unsigned int format;
    memcpy(&format, (unsigned char*)&vertexElements + offsetof(MeshData32, indexFormat), sizeof(format));
    if (format == 0)
        reinterpret_cast<MeshData16*>(&vertexElements)->~MeshData16();
    else
        reinterpret_cast<MeshData32*>(&vertexElements)->~MeshData32();
}
// From src/Rendering/0x0057E590_GraphicsStructures_MeshChunk_SetBounds.cpp
// FUNCTION: 0x0057E590
void GraphicsStructures::MeshChunk::SetBounds(const void* sphere, const void* aabb)
{
    hasBounds = true;
    boundingSphere = *(const Math::Sphere*)sphere;
    Math::CollisionObject* co = (Math::CollisionObject*)bounds;
    co->operator=((void*)aabb);
    const __m128* src = (const __m128*)((const char*)aabb + 0x110);
    __m128* dst = (__m128*)((char*)co + 0x110);
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

// From src/Rendering/0x0057E600_GraphicsStructures_MeshChunk_GetMemoryFootprint.cpp
// FUNCTION: 0x0057E600
void GraphicsStructures::MeshChunk::GetMemoryFootprint(int* size, int* extra)
{
    *size = 0;
    *extra = 0;
    *size += 0x1e0;
    *size += name.size() * 2;
    *size += CountVertexElements(vertexElements) * 0x18;
}

// From src/Rendering/0x0057E640_GraphicsStructures_MeshChunk_GetBounds.cpp
// FUNCTION: 0x0057E640
void GraphicsStructures::MeshChunk::GetBounds(void* outSphere, void* outBox)
{
    ((Math::Sphere*)outSphere)->operator=(boundingSphere);
    Math::CollisionObject* b = (Math::CollisionObject*)bounds;
    ((Math::CollisionObject*)outBox)->operator=(b);
    __m128* src = (__m128*)((char*)b + 0x110);
    __m128* dst = (__m128*)((char*)outBox + 0x110);
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

inline Math::CollisionObject::~CollisionObject() {}
