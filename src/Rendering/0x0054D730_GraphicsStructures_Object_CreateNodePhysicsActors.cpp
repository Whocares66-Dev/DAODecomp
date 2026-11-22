// ObjectNode.h supplies private substitutes for types also defined by the physics header.
#include <xmmintrin.h>
#include <intrin.h>
#define std ObjectNodeStd
#define ECBase ObjectNodeECBase
#define Core ObjectNodeCore
#define Quaternion ObjectNodeQuaternion
#define IMemoryFootprint ObjectNodeMemoryFootprint
#define PhysicsObject ObjectNodePhysicsObject
#define Object ObjectNodeOwnerView
#include "GraphicsStructures/ObjectNode.h"
#undef Object
#undef PhysicsObject
#undef IMemoryFootprint
#undef Quaternion
#undef Core
#undef ECBase
#undef std

// ObjectNode.h has already provided the scalar placement new overload.
#define __PLACEMENT_NEW_INLINE
// This caller supplies the state argument to the partially recovered slot 0x38.
#define vf38() vf38(int state)
#include "Physics/PhysicsObject.h"
#undef vf38
namespace GraphicsStructures {
class Object {
public:
    virtual ~Object();
    void CreateNodePhysicsActors();
    bool HasPhysicsNodes();
private:
    int pad0[15];
    int blueprintRef;
    int pad1[5];
    ObjectNode* rootNode;
    int pad2[88];
    Physics::PhysicsObject* physicsObject;
};
}

namespace Stub {
void NoOp(int);
}

// FUNCTION: 0x0054D730
void GraphicsStructures::Object::CreateNodePhysicsActors()
{
    if (blueprintRef != 0 && physicsObject != 0) {
        physicsObject->vf38(1);
        Stub::NoOp(7);
        rootNode->CreatePhysicsActors(physicsObject);
        physicsObject->vf38(1);
        HasPhysicsNodes();
        Stub::NoOp(7);
    }
}

