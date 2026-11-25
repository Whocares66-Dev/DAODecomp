#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "GraphicsStructures/Dependency.h"
#include "GraphicsStructures/Object.h"
#include "Math/VectorUA4f.h"

namespace GraphicsStructures {
struct __declspec(align(16)) Vector3 {
    float x, y, z, w;
    Vector3() : x(0), y(0), z(0) {}
    static __forceinline Vector3& Zero() {
        static Vector3 s_vector;
        return s_vector;
    }
};
}
// FUNCTION: 0x00540300
void GraphicsStructures::ObjectNodeEmitter::UpdateParentTransform()
{
    ObjectNode* parent = 0;
    Object* node = this->owner;
    unsigned size;
    bool found;
    do {
        ECBase::ECDynArray<Dependency*>* deps = &node->dependencies;
        unsigned i = 0;
        size = deps->size();
        found = false;
        do {
            if (i >= size) break;
            Dependency* dep = (*deps)[i];
            if (dep && dep->IsObjectAttachment() && dep->targetNode) {
                parent = dep->targetNode;
                node = parent->owner;
                found = true;
            }
            ++i;
        } while (found != true);
    } while (found == true);
    if (parent != 0) {
        parent->GetWorldTranslationXYZ(&inheritPosition.x);
        parent->GetWorldRotation(&inheritRotation.x);
    } else {
        *(__m128*)&inheritPosition = *(__m128*)&Vector3::Zero();
        const Math::VectorUA4f& u = *Math::VectorUA4f::UnitW();
        inheritRotation.x = u.x;
        inheritRotation.y = u.y;
        inheritRotation.z = u.z;
        inheritRotation.w = u.w;
    }
}
