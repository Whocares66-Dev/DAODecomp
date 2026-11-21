#include "Physics/RigidBodyPrototype.h"  // verified class header (tools/adopt.py)
namespace Physics {

}

namespace GraphicsStructures {
class PHYToBlueprintBuilder {
public:
    void BeginCollisionObject();
private:
    int pad0[7];
    Physics::RigidBodyPrototype* unk1C;
};
}

// FUNCTION: 0x005AED30
void GraphicsStructures::PHYToBlueprintBuilder::BeginCollisionObject()
{
    unk1C = new Physics::RigidBodyPrototype();
}
