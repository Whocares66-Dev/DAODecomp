#include "Physics/PhysicsObject.h"  // verified class header (tools/adopt.py)
namespace Physics {

}

namespace GraphicsStructures {
class Object {
public:
    void SetGroupsMask(unsigned int mask);
private:
    int pad0[3];
    int pad1[8];
    unsigned int groupsMask;
    bool groupsMaskPending;
    int pad2[(0x1B0 - 0x34) / 4];
    Physics::PhysicsObject* physicsObject;
};
}

// FUNCTION: 0x00542920
void GraphicsStructures::Object::SetGroupsMask(unsigned int mask)
{
    Physics::PhysicsObject* p = physicsObject;
    groupsMask = mask;
    if (p != 0) {
        p->SetGroupsMask(mask);
        groupsMaskPending = false;
        return;
    }
    groupsMaskPending = true;
}
