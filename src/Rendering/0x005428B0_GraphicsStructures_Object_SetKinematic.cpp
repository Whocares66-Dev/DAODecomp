#include "Physics/PhysicsObject.h"  // verified class header (tools/adopt.py)
namespace Physics {

}

namespace GraphicsStructures {
class Object {
public:
    void SetKinematic();
private:
    int pad0[0x1b4 / 4];
    Physics::PhysicsObject* physicsObject;
};
}

// FUNCTION: 0x005428B0
void GraphicsStructures::Object::SetKinematic()
{
    if (physicsObject != 0)
        physicsObject->SetKinematic();
}
