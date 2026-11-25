#include "Physics/PhysicsScene.h"
#include "Physics/PhysicsTrigger.h"

// FUNCTION: 0x00821AD0
Physics::PhysicsTrigger* Physics::PhysicsScene::CreateTrigger(int a, int b)
{
    return new PhysicsTrigger((int)CreateActor((RigidBodyPrototype*)a));
}