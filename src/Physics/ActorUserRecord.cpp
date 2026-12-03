#include "Physics/ActorUserRecord.h"

// From src/Physics/0x0081C470_Physics_ActorUserRecord_ActorUserRecord.cpp
// FUNCTION: 0x0081C470
Physics::ActorUserRecord::ActorUserRecord()
{
    objectId = -1;
    owner = 0;
    soundMaterial = 0;
    roomId = -1;
}

// From src/Physics/0x0081C740_Physics_ActorUserRecord_ResetObjectAndOwner.cpp
// FUNCTION: 0x0081C740
void Physics::ActorUserRecord::ResetObjectAndOwner()
{
    owner = 0;
    objectId = -1;
}

Physics::ActorUserRecord::~ActorUserRecord()
{
}
