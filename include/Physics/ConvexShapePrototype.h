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

    int vertexCount;
    int triangleCount;
    int vertexStrideBytes;
    int indexSizeBytes;
    int meshFlags;
    void *vertices;
    void *triangleIndices;
    MemoryStream *cookedMesh;
    int field_0x100;
    char pad1[0x110 - 0x104];
};
} // namespace Physics
