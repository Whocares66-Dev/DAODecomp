#include "../../include/Physics/ConvexShapePrototype.h"

namespace ECMemory {
void operator_delete(void* p);
}

namespace Physics {
class ConvexShapeData {
public:
    virtual void Release(int freeMemory);
};
}

void* __cdecl operator_new(unsigned int size);

void* __cdecl memcpy(void* dst, const void* src, unsigned int count);

// From src/Physics/0x0081B720_Physics_ConvexShapePrototype_ConvexShapePrototype.cpp
// FUNCTION: 0x0081B720
Physics::ConvexShapePrototype::~ConvexShapePrototype()
{
    ECMemory::operator_delete(field_0xF4);
    void* q = field_0xF8;
    ECMemory::operator_delete(q);
    if (field_0xFC) {
        void** vt = *(void***)field_0xFC;
        ((void (__thiscall*)(void*, int))vt[0])(field_0xFC, 1);
    }
}

// From src/Physics/0x0081BC80_Physics_ConvexShapePrototype_Clone.cpp
// FUNCTION: 0x0081BC80
Physics::ConvexShapePrototype* Physics::ConvexShapePrototype::Clone()
{
    ConvexShapePrototype* result = new ConvexShapePrototype();
    ShapePrototype::CopyCommonFieldsTo(result);
    result->field_0xE0 = field_0xE0;
    result->field_0xE4 = field_0xE4;
    result->field_0xE8 = field_0xE8;
    result->field_0xEC = field_0xEC;
    result->field_0xF0 = field_0xF0;
    result->field_0x100 = field_0x100;
    if (field_0xFC != 0) {
        result->field_0xFC = (ShapeSubobject*)field_0xFC->Slot8();
    }
    if ((unsigned)field_0xE8 > 0u && (unsigned)field_0xE0 > 0u) {
        result->field_0xF4 = operator_new(field_0xE8 * field_0xE0);
        memcpy(result->field_0xF4, field_0xF4, field_0xE8 * field_0xE0);
    }
    if ((unsigned)field_0xEC > 0u && (unsigned)field_0xE4 > 0u) {
        result->field_0xF8 = operator_new(field_0xEC * field_0xE4 * 3);
        memcpy(result->field_0xF8, field_0xF8, field_0xE4 * field_0xEC * 3);
    }
    return result;
}

