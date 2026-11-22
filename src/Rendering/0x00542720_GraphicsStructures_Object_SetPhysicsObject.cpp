// Isolate the ObjectNode header's legacy dependency declarations from the
// complete Physics declarations below. ObjectNode itself retains its real name.
#define std ObjectNodeStd
#define ECBase ObjectNodeECBase
#define Quaternion ObjectNodeQuaternion
#define IMemoryFootprint ObjectNodeMemoryFootprint
#define PhysicsObject ObjectNodePhysicsObject
#define Object ObjectNodeOwner
#define Vector ObjectNodeVector
#include "GraphicsStructures/ObjectNode.h"
#undef Vector
#undef Object
#undef PhysicsObject
#undef IMemoryFootprint
#undef Quaternion
#undef ECBase
#undef std
// ObjectNode.h already supplies the scalar placement-new definition.
#define __PLACEMENT_NEW_INLINE
// Slot 0x08 is still unspecified in this header; the call supplies its owner.
#define vf08() vf08(void* owner)
#include "Physics/PhysicsObject.h"
#undef vf08

namespace GraphicsStructures {
class Object {
public:
    void SetPhysicsObject(Physics::PhysicsObject* physicsObject);
private:
    int pad0[0x58 / 4];
    ObjectNode* rootNode;
    int pad1[(0x1BC - 0x5C) / 4];
    Physics::PhysicsObject* physicsObject;
};
}

// FUNCTION: 0x00542720
void GraphicsStructures::Object::SetPhysicsObject(Physics::PhysicsObject* physicsObject)
{
    if (this->physicsObject != physicsObject) {
        if (this->physicsObject) {
            delete this->physicsObject;
        }
        this->physicsObject = physicsObject;
        physicsObject->vf08((char*)this + 0xC);
        if (rootNode) {
            rootNode->AttachPhysicsActors(this->physicsObject);
        }
    }
}
