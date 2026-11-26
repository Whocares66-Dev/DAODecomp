#include "Physics/PhysicsWorld.h"

// FUNCTION: 0x008372B0
void Physics::PhysicsWorld::AddRadialImpulse(unsigned int index, const float* position, float magnitude, float radius)
{
    scenes[index]->AddRadialImpulse(position, magnitude, radius);
}
