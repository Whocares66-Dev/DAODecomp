#include "Physics/IPhysicsTriggerReport.h"

void __cdecl operator delete(void *) throw();

// From
// src/Physics/0x0067AA60_Physics_IPhysicsTriggerReport_scalardeletingdestructor.cpp
// FUNCTION: 0x0067AA60
Physics::IPhysicsTriggerReport *Physics::IPhysicsTriggerReport::DeletingDestructor(unsigned char flags)
{
    this->IPhysicsTriggerReport::~IPhysicsTriggerReport();
    if (flags & 1)
    {
        operator delete(this);
    }
    return this;
}
