#include "Physics/ShapeUserRecord.h"

extern float DAT_00AE72F8;


// From src/Physics/0x0081C750_Physics_ShapeUserRecord_ShapeUserRecord.cpp
// FUNCTION: 0x0081C750
Physics::ShapeUserRecord::ShapeUserRecord()
{
    unk4 = DAT_00AE72F8;
    unk0 = 0;
    unk8 = true;
}

// From src/Physics/0x0081C8D0_Physics_ShapeUserRecord_ResetOwner.cpp
// FUNCTION: 0x0081C8D0
void Physics::ShapeUserRecord::ResetOwner()
{
    unk0 = 0;
}
