#include "../../include/Physics/PhysicsTrigger.h"

void __cdecl operator delete(void*);

// From src/Physics/0x00838DE0_Physics_PhysicsTrigger_PhysicsTrigger.cpp
// FUNCTION: 0x00838DE0
Physics::PhysicsTrigger::PhysicsTrigger(int p)
{
    unk4 = p;
}

// From src/Physics/0x00838E00_Physics_PhysicsTrigger_PhysicsTrigger.cpp
// FUNCTION: 0x00838E00
Physics::PhysicsTrigger::~PhysicsTrigger()
{
    delete (Physics::IPhysicsTrigger*)unk4;
}

// From src/Physics/0x00838E90_Physics_PhysicsTrigger_scalardeletingdestructor.cpp
// FUNCTION: 0x00838E90
Physics::PhysicsTrigger* Physics::PhysicsTrigger::ScalarDelete(unsigned char flags)
{
    this->PhysicsTrigger::~PhysicsTrigger();
    if (flags & 1)
        operator delete(this);
    return this;
}
