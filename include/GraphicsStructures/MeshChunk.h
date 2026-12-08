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
template <class Index> struct MeshChunk_data
{
    VertexElement *vertexElements;
    unsigned int vertexSize, storedVertexCount, indexCount, primitiveType, indexFormat;
    Index *indexData;
    void *vertexData;
    unsigned int baseVertex, vertexByteOffset, minVertexIndex, vertexCount, startIndex, instanceCount;
    __declspec(align(16)) int boundingSphere[0x30 / 4];
    Math::AABB bounds;
    __forceinline ~MeshChunk_data()
    {
        ::operator delete(vertexElements);
        delete[] indexData;
        ::operator delete(vertexData);
    }
};
typedef MeshChunk_data<unsigned short> MeshData16;
typedef MeshChunk_data<unsigned int> MeshData32;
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
    char *indexData;  // +0x38, 16 or 32 bit indices
    char *vertexData; // +0x3C
    unsigned int baseVertex, vertexByteOffset, minVertexIndex, vertexCount, startIndex, instanceCount;
    int pad58[2];
    Math::Sphere boundingSphere; // +0x60
    // Constructed explicitly and destroyed through the index-width data view.
    // Raw storage prevents a second automatic construction/destruction.
    __declspec(align(16)) int bounds[0x140 / 4]; // +0x90, in-place Math::AABB
    bool hasBounds;                              // +0x1D0
};
} // namespace GraphicsStructures
