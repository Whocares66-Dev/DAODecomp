// These headers provide different partial declarations of the same support types.
#define wstring DependencyWideString
#define Object DependencyObject
#include "GraphicsStructures/Dependency.h"
#undef Object
#undef wstring

// Add the missing member declaration without changing the emitter layout.
#define emitterBlueprint emitterBlueprint; void UpdateParentTransform()
// This translation unit uses the unit-W accessor on the shared vector type.
#define Zero UnitW
#define IMemoryFootprint ObjectNodeIMemoryFootprint
#define ISimulatableNode ObjectNodeISimulatableNode
#define IAnimatableNode ObjectNodeIAnimatableNode
#include "GraphicsStructures/ObjectNode.h"
#undef IAnimatableNode
#undef ISimulatableNode
#undef IMemoryFootprint
#undef Zero
#undef emitterBlueprint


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
    typedef bool (__thiscall *DependencyPredicate)(Dependency*);
    ObjectNode* parent = 0;
    Object* node = this->owner;
    unsigned size;
    bool found;
    do {
        ECBase::ECDynArray<Dependency*>* deps = reinterpret_cast<ECBase::ECDynArray<Dependency*>*>(reinterpret_cast<char*>(node) + 0x1f8);
        unsigned i = 0;
        if (!deps->first) size = 0;
        else size = deps->last - deps->first;
        found = false;
        do {
            if (i >= size) break;
            Dependency* dep = (*deps)[i];
            if (dep && (*reinterpret_cast<DependencyPredicate**>(dep))[6](dep) && dep->targetNode) {
                parent = dep->targetNode;
                node = parent->owner;
                found = true;
            }
            ++i;
        } while (found != true);
    } while (found == true);
    if (parent != 0) {
        parent->GetWorldTranslationXYZ(reinterpret_cast<float*>(reinterpret_cast<char*>(this) + 0x470));
        parent->GetWorldRotation(reinterpret_cast<float*>(reinterpret_cast<char*>(this) + 0x4a0));
    } else {
        *(__m128*)reinterpret_cast<float*>(reinterpret_cast<char*>(this) + 0x470) = *(__m128*)&Vector3::Zero();
        const Math::Vector4f& u = Math::Vector4f::UnitW();
        reinterpret_cast<float*>(reinterpret_cast<char*>(this) + 0x4a0)[0] = u.x;
        reinterpret_cast<float*>(reinterpret_cast<char*>(this) + 0x4a0)[1] = u.y;
        reinterpret_cast<float*>(reinterpret_cast<char*>(this) + 0x4a0)[2] = u.z;
        reinterpret_cast<float*>(reinterpret_cast<char*>(this) + 0x4a0)[3] = u.w;
    }
}

