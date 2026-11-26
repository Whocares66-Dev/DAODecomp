#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNode.h"
#include "GraphicsStructures/ObjectNodeBlueprint.h"
#include "Physics/PhysicsObject.h"
#include "Physics/ShapePrototype.h"

template<> unsigned std::vector<unsigned>::size() const;
// the element range through the vector's own checked iterators, null when empty
template<class T> __forceinline T* RangeBegin(ECBase::ECDynArray<T>& v) { return v.size() != 0 ? &*v.begin() : 0; }
template<class T> __forceinline T* RangeEnd(ECBase::ECDynArray<T>& v) { return v.size() != 0 ? &*(v.end() - 1) + 1 : 0; }

// FUNCTION: 0x0054DB60
unsigned int GraphicsStructures::Object::GetPhysicsDescriptionNames(void* outNames)
{
    ECBase::ECDynArray<ECBase::ECString>* out = (ECBase::ECDynArray<ECBase::ECString>*)outNames;
    HasPhysicsNodes();
    ObjectNode** cur = RangeBegin(physicsNodes);
    for (;;) {
        ObjectNode** endp = RangeEnd(physicsNodes);
        if (cur == endp) break;
        // the physics description's shape array (+4): PhysicsDescription has no header yet
        ECBase::ECDynArray<Physics::ShapePrototype*>* shapes =
            reinterpret_cast<ECBase::ECDynArray<Physics::ShapePrototype*>*>((char*)(*cur)->blueprint->physicsDescription + 4);
        for (unsigned int i = 0; i < reinterpret_cast<const std::vector<unsigned>*>(shapes)->size(); ++i) {
            Physics::ShapePrototype* shape = (*shapes)[i];
            out->push_back(shape->name8);
        }
        cur = cur + 1;
    }
    return out->size();
}
