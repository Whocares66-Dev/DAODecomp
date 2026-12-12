#pragma once
#include "dao_vc8_intrin.h"
#include <new>
#include <string.h>
#include <stddef.h>
#include <xmmintrin.h>
#include "Math/Sphere.h"
#include "Math/AABB.h"
#include "GraphicsStructures/VertexElement.h"
#include "Graphics/IMemoryFootprint.h"
#include "ECBase/ECString.h"
namespace GraphicsStructures
{
unsigned int __cdecl CountVertexElements(const VertexElement *);
class MeshChunk : public Graphics::IMemoryFootprint
{
  public:
    MeshChunk();
    virtual ~MeshChunk();
    virtual void GetMemoryFootprint(int *, int *);
    unsigned int GetVertexDataSize();
    unsigned int GetIndexDataSize();
    void SetBounds(const Math::Sphere *, const Math::AABB *);
    void GetBounds(Math::Sphere *, Math::AABB *);
    ECBase::ECString name;         // +0x04
    VertexElement *vertexElements; // +0x20
    unsigned int vertexSize, storedVertexCount, indexCount, primitiveType, indexFormat;
    char *vertexData; // +0x38
    char *indexData;  // +0x3C, 16 or 32 bit indices
    unsigned int baseVertex, vertexByteOffset, minVertexIndex, vertexCount, startIndex, instanceCount;
    int pad58[2];
    Math::Sphere boundingSphere; // +0x60
    Math::AABB bounds;           // +0x90
    bool hasBounds;              // +0x1D0
};
} // namespace GraphicsStructures
