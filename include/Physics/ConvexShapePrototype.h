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

    int field_0xE0;
    int field_0xE4;
    int field_0xE8;
    int field_0xEC;
    int field_0xF0;
    void *field_0xF4;
    void *field_0xF8;
    MemoryStream *cookedMesh;
    int field_0x100;
    char pad1[0x110 - 0x104];
};
} // namespace Physics
