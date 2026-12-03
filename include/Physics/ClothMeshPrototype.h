#pragma once
// Physics::ClothMeshPrototype: the cloth mesh description handed to
// PhysicsManager::CookClothMesh (0x008196F0), which copies it field by field
// into an NxClothMeshDesc. Size 0x38 (GetMemoryFootprint 0x00597B00).
// XMLToGff4Converter::CookClothMesh (0x00597B20) builds it on the stack and
// stores every field below.
#include "Graphics/IMemoryFootprint.h"
#include <stddef.h>

namespace Physics
{
class ClothMeshPrototype : public Graphics::IMemoryFootprint
{
  public:
    ClothMeshPrototype()
        : numVertices(0), numTriangles(0), pointStrideBytes(0), triangleStrideBytes(0), points(0), triangles(0),
          flags(0), vertexMassStrideBytes(0), vertexFlagStrideBytes(0), vertexMasses(0), vertexFlags(0), reserved30(0),
          weldingDistance(0.0001f)
    {
    }
    virtual void GetMemoryFootprint(int *size, int *extra);

    unsigned int numVertices;           // +0x04
    unsigned int numTriangles;          // +0x08
    unsigned int pointStrideBytes;      // +0x0C
    unsigned int triangleStrideBytes;   // +0x10, the index width (x3 in CookClothMesh)
    const void *points;                 // +0x14
    const void *triangles;              // +0x18
    unsigned int flags;                 // +0x1C
    unsigned int vertexMassStrideBytes; // +0x20
    unsigned int vertexFlagStrideBytes; // +0x24
    const void *vertexMasses;           // +0x28
    const void *vertexFlags;            // +0x2C
    unsigned int reserved30;            // +0x30, zeroed, never read by the cooker
    float weldingDistance;              // +0x34
};
} // namespace Physics
typedef char ClothMeshPrototype_size[sizeof(Physics::ClothMeshPrototype) == 0x38 ? 1 : -1];
typedef char ClothMeshPrototype_o34[offsetof(Physics::ClothMeshPrototype, weldingDistance) == 0x34 ? 1 : -1];
