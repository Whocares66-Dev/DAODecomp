#include "Physics/PhysicsObject.h"

// The node header supplies private views of these types as well.
#define ECBase NodeArrays
#define Quaternion NodeQuaternion
#define Core NodeCore
#define PhysicsObject NodePhysicsObject
#define ReleaseNodePhysicsActor(arg) ReleaseNodePhysicsActor(arg); bool HasPhysicsNodes(); unsigned int GetPhysicsDescriptionNames(void*)
#include "GraphicsStructures/ObjectNode.h"
#undef ReleaseNodePhysicsActor
#undef PhysicsObject
#undef Core
#undef Quaternion
#undef ECBase

// The shape header supplies the name field used below.
#include "Physics/ShapePrototype.h"

template<> unsigned std::vector<unsigned>::size() const;
// the element range through the vector's own checked iterators, null when empty
template<class T> __forceinline T* RangeBegin(NodeArrays::ECDynArray<T>& v) { return v.size() != 0 ? &*v.begin() : 0; }
template<class T> __forceinline T* RangeEnd(NodeArrays::ECDynArray<T>& v) { return v.size() != 0 ? &*(v.end() - 1) + 1 : 0; }

// FUNCTION: 0x0054DB60
unsigned int GraphicsStructures::Object::GetPhysicsDescriptionNames(void* outNames)
{
    // ObjectNode.h's array header was included under the NodeArrays name above, apart from PhysicsObject.h's own.
    NodeArrays::ECDynArray<ObjectNodeStorage::WideString>* out = (NodeArrays::ECDynArray<ObjectNodeStorage::WideString>*)outNames;
    ((Object*)((char*)this - 0xC))->HasPhysicsNodes();
    NodeArrays::ECDynArray<ObjectNode*>* vec = reinterpret_cast<NodeArrays::ECDynArray<ObjectNode*>*>((char*)this + 0xA4);
    ObjectNode** cur = RangeBegin(*vec);
    for (;;) {
        ObjectNode** endp = RangeEnd(*vec);
        if (cur == endp) break;
        NodeArrays::ECDynArray<unsigned int>* shapes = reinterpret_cast<NodeArrays::ECDynArray<unsigned>*>((char*)(*cur)->blueprint->physicsDescription + 4);
        for (unsigned int i = 0; i < reinterpret_cast<const std::vector<unsigned>*>(shapes)->size(); ++i) {
            NodeArrays::ECDynArray<Physics::ShapePrototype*>* entries = reinterpret_cast<NodeArrays::ECDynArray<Physics::ShapePrototype*>*>(shapes);
            Physics::ShapePrototype* shape = (*entries)[i];
            out->push_back(shape->name8);
        }
        cur = cur + 1;
    }
    return out->size();
}
