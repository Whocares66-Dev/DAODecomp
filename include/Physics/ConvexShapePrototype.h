#pragma once
#include "Physics/ShapePrototype.h"
#include <windows.h>

namespace Physics
{

class ShapeSubobject
{
  public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void *Slot8();
};
class ConvexShapePrototype : public ShapePrototype
{
  public:
    ConvexShapePrototype();
    void SetMesh(void *mesh);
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
    ShapeSubobject *field_0xFC;
    int field_0x100;
    char pad1[0x110 - 0x104];
};
} // namespace Physics
