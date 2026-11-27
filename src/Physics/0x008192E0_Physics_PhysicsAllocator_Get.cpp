#include "Physics/PhysicsAllocator.h"

// FUNCTION: 0x008192E0 Physics::PhysicsAllocator::Get
Physics::PhysicsAllocator* (*GetPhysicsAllocator)() = &Physics::PhysicsAllocator::Get;
