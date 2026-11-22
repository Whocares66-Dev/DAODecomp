#include "Physics/PhysicsObject.h"

namespace Physics {
class PhysicsSceneFactory : public PhysicsScene {
public:
    PhysicsObject* CreatePhysicsObject(int a, void* owner);
};

// FUNCTION: 0x0082C400
PhysicsObject* PhysicsSceneFactory::CreatePhysicsObject(int a, void* owner)
{
    return new PhysicsObject(this, owner);
}
}
