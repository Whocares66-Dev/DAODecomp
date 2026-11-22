#include "Physics/PhysicsObject.h"  // verified class header (tools/adopt.py)
namespace Physics {

}

namespace GraphicsStructures {
class Object {
public:
    virtual ~Object();
    void AddGroupsMaskBits(unsigned int bits);
private:
    int pad0[(0x38 - 4) / 4];
    unsigned int groupsMask;
    bool groupsMaskPending;
    char pad1[0x1BC - 0x3D];
    Physics::PhysicsObject* physicsObject;
};
}

// FUNCTION: 0x005428F0
void GraphicsStructures::Object::AddGroupsMaskBits(unsigned int bits)
{
    GraphicsStructures::Object* self = reinterpret_cast<GraphicsStructures::Object*>(reinterpret_cast<char*>(this) - 0xC);
    Physics::PhysicsObject* p = self->physicsObject;
    self->groupsMask = self->groupsMask | bits;
    if (p != 0) {
        p->AddGroupsMaskBits(bits);
        self->groupsMaskPending = false;
        return;
    }
    self->groupsMaskPending = true;
}
