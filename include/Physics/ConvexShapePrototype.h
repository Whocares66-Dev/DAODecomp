#pragma once
#include "Physics/ShapePrototype.h"
#include <windows.h>

namespace Physics
{
class MemoryStream;
class ConvexShapePrototype : public ShapePrototype
{
  public:
    ConvexShapePrototype();
    virtual ~ConvexShapePrototype();
    virtual void GetMemoryFootprint(int *sizeOut, int *extraOut);
    virtual ConvexShapePrototype *Clone();

    void SetMesh(MemoryStream *mesh);
    MemoryStream *GetMesh();

    unsigned int numVertices;
    unsigned int numTriangles;
    unsigned int pointStrideBytes;
    unsigned int triangleIndexStride;
    unsigned int convexFlags;
    void *points;
    void *triangles;
    MemoryStream *cookedMesh;
    int smoothSphereCollisions;
    char pad1[0x110 - 0x104];
};
} // namespace Physics
