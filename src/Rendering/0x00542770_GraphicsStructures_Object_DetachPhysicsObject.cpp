// Isolate the ObjectNode header's supporting stand-ins from the Physics SDK types.
#define std ObjectNodeStd
#define ECBase ObjectNodeECBase
#define Quaternion ObjectNodeQuaternion
#define IMemoryFootprint ObjectNodeMemoryFootprint
#define PhysicsObject ObjectNodePhysicsObject
#define Vector ObjectNodeVector
#define Object ObjectNodeOwner
#include "GraphicsStructures/ObjectNode.h"
#undef Object
#undef Vector
#undef PhysicsObject
#undef IMemoryFootprint
#undef Quaternion
#undef ECBase
#undef std

// ObjectNode.h already supplies scalar placement new.
#define __PLACEMENT_NEW_INLINE
namespace Physics { class PhysicsOwner; }
// Supply the owner argument for the header's unresolved virtual slot.
#define vf08() vf08(Physics::PhysicsOwner* owner)
#include "Physics/PhysicsObject.h"
#undef vf08

namespace GraphicsStructures {
class Object {
public:
    virtual ~Object();
    void* DetachPhysicsObject();
private:
    int pad0[0x54 / 4];
    ObjectNode* rootNode;
    int pad1[0x160 / 4];
    Physics::PhysicsObject* physicsObject;
};
}

// FUNCTION: 0x00542770
void* GraphicsStructures::Object::DetachPhysicsObject()
{
    if (physicsObject == 0) {
        return 0;
    }
    if (rootNode != 0) {
        rootNode->DetachPhysicsActors(physicsObject);
    }
    Physics::PhysicsObject* p = physicsObject;
    physicsObject = 0;
    p->vf08(0);
    return p;
}


