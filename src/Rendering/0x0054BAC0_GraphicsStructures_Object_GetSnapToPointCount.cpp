#include <vector>
// Supply the missing Object member declaration without changing the shared layout.
#define ReleaseNodePhysicsActor(arg) ReleaseNodePhysicsActor(arg); unsigned GetSnapToPointCount()
#include "GraphicsStructures/ObjectNode.h"
#undef ReleaseNodePhysicsActor
// the element range through the vector's own checked iterators
template<class T> __forceinline T* CheckedBegin(ECBase::ECDynArray<T>& v) {
    return v.size()!=0 ? &*v.begin() : 0;
}
template<class T> __forceinline T* CheckedEnd(ECBase::ECDynArray<T>& v) {
    return v.size()!=0 ? &*(v.end()-1)+1 : 0;
}
namespace GraphicsStructures {
// Fields in the region described by Object::pad30.
struct SnapToPointState {
    char pad30[0x50-0x30];
    ObjectNode* rootNode;
    char pad54[0xb8-0x54];
    std::vector<unsigned> snapToPointNodes;
    char padC8[0xd9-0xc8];
    bool snapToPointsBuilt;
};
}
// FUNCTION: 0x0054BAC0
unsigned GraphicsStructures::Object::GetSnapToPointCount()
{
    SnapToPointState* state = reinterpret_cast<SnapToPointState*>(pad30);
    if (!state->snapToPointsBuilt) {
        for (ObjectNode** it=CheckedBegin(state->rootNode->children); it!=CheckedEnd(state->rootNode->children); ++it) {
            if ((*it)->GetKind()==0x10)
                state->snapToPointNodes.push_back(*reinterpret_cast<unsigned*>(it));
        }
        state->snapToPointsBuilt=true;
    }
    return state->snapToPointNodes.size();
}
