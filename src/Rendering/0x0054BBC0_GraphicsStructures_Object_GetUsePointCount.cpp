#include <vector>
// Candidate for 0x0054BBC0 GraphicsStructures::Object::GetUsePointCount.
// Supply the missing nonvirtual member declaration while retaining Object's layout.
#define ReleaseNodePhysicsActor(arg) ReleaseNodePhysicsActor(arg); unsigned GetUsePointCount()
#include "GraphicsStructures/ObjectNode.h"
#undef ReleaseNodePhysicsActor

namespace GraphicsStructures {
struct UsePointFields {
    int pad30[(0x50 - 0x30) / 4];
    ObjectNode* rootNode;
    int pad54[(0xc8 - 0x54) / 4];
    ECBase::ECDynArray<unsigned> usePointNodes;
    char padD8[2];
    bool usePointsBuilt;
};


static __forceinline ObjectNode** ChildrenBegin(ECBase::ECDynArray<ObjectNode*>& children)
{
    if (children.size()) return &*children.begin();
    return 0;
}

static __forceinline ObjectNode** ChildrenEnd(ECBase::ECDynArray<ObjectNode*>& children)
{
    return children.size() ? &*(children.end() - 1) + 1 : 0;
}
}

// FUNCTION: 0x0054BBC0
unsigned int GraphicsStructures::Object::GetUsePointCount()
{
    UsePointFields& fields = *reinterpret_cast<UsePointFields*>(pad30);
    if (!fields.usePointsBuilt) {
        for (ObjectNode** it = ChildrenBegin(fields.rootNode->children); it != ChildrenEnd(fields.rootNode->children); ++it) {
            if ((*it)->GetKind() == 0xf)
                fields.usePointNodes.push_back(*reinterpret_cast<unsigned*>(it));
        }
        fields.usePointsBuilt = true;
    }
    return fields.usePointNodes.size();
}




