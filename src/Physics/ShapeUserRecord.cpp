#include "Physics/ShapeUserRecord.h"


// From src/Physics/0x0081C750_Physics_ShapeUserRecord_ShapeUserRecord.cpp
// FUNCTION: 0x0081C750
Physics::ShapeUserRecord::ShapeUserRecord()
{
    volume = 1e+01f;
    owner = 0;
    allowEmitterSpawn = true;
}

// From src/Physics/0x0081C8D0_Physics_ShapeUserRecord_ResetOwner.cpp
// FUNCTION: 0x0081C8D0
void Physics::ShapeUserRecord::ResetOwner()
{
    owner = 0;
}

Physics::ShapeUserRecord::~ShapeUserRecord()
{
}
