#pragma once
#include "Physics/ShapePrototype.h"
#include <string.h>

namespace Physics
{
class MemoryStream;
class MeshShapePrototype : public ShapePrototype
{
  public:
    MeshShapePrototype();
    virtual ~MeshShapePrototype();
    virtual void GetMemoryFootprint(int *sizeOut, int *extraOut);
    virtual MeshShapePrototype *Clone();
    void SetMesh(MemoryStream *mesh);
    MemoryStream *GetMesh();
    unsigned int vertexCount, triangleCount, vertexStrideBytes, indexSizeBytes, meshFlags;
    void *vertices;
    void *triangleIndices;
    MemoryStream *cookedMesh;
    int smoothSphereCollisions;
    float heightFieldVerticalExtent;
    int heightFieldVerticalAxis;
    bool hasHeightFieldAxis;
};
} // namespace Physics
