#include "Physics/ShapeUserRecord.h"

extern float DAT_00AE72F8;

// From src/Physics/0x0081C750_Physics_ShapeUserRecord_ShapeUserRecord.cpp
// FUNCTION: 0x0081C750
Physics::ShapeUserRecord::ShapeUserRecord()
{
    volume = DAT_00AE72F8;
    owner = 0;
    allowEmitterSpawn = true;
}

// From src/Physics/0x0081C8D0_Physics_ShapeUserRecord_ResetOwner.cpp
// FUNCTION: 0x0081C8D0
void Physics::ShapeUserRecord::ResetOwner()
{
    owner = 0;
}
