#pragma once
#include "Graphics/IMemoryFootprint.h"
#include <windows.h>

namespace Physics {
class ShapePrototype : public Graphics::IMemoryFootprint {
public:
    virtual ShapePrototype* Clone();
    virtual ~ShapePrototype();
    virtual void GetMemoryFootprint(int* size, int* other);
    void CopyCommonFieldsTo(void* dest);
};
class ShapeSubobject {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void* Slot8();
};
class ConvexShapePrototype : public ShapePrototype {
public:
    ConvexShapePrototype();
    virtual ~ConvexShapePrototype();
    virtual void GetMemoryFootprint(int* sizeOut, int* extraOut);
    virtual ConvexShapePrototype* Clone();
    char pad0[0xdc];
    int field_0xE0;
    int field_0xE4;
    int field_0xE8;
    int field_0xEC;
    int field_0xF0;
    void* field_0xF4;
    void* field_0xF8;
    ShapeSubobject* field_0xFC;
    int field_0x100;
    char pad1[0x110 - 0x104];
};
}

