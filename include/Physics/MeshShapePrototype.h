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
    void SetMesh(void *mesh);
    void SetMesh(const void *mesh);
    MemoryStream *GetMesh();
    MeshShapePrototype *ScalarDelete(unsigned char flags);
    int vertexCount, triangleCount, vertexStrideBytes, indexSizeBytes, meshFlags;
    char *vertices;
    char *triangleIndices;
    MemoryStream *cookedMesh;
    int smoothSphereCollisions;
    float heightFieldVerticalExtent;
    int heightFieldVerticalAxis;
    bool hasHeightFieldAxis;
};
} // namespace Physics
