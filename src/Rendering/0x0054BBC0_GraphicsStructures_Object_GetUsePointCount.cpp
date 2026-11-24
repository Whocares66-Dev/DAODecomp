#include <vector>
#include "GraphicsStructures/ObjectNode.h"

namespace GraphicsStructures {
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
    if (!usePointsBuilt) {
        for (ObjectNode** it = ChildrenBegin(rootNode->children); it != ChildrenEnd(rootNode->children); ++it) {
            if ((*it)->GetKind() == 0xf)
                reinterpret_cast<ECBase::ECDynArray<unsigned>*>(&usePointNodes)->push_back(*reinterpret_cast<unsigned*>(it));
        }
        usePointsBuilt = true;
    }
    return reinterpret_cast<ECBase::ECDynArray<unsigned>*>(&usePointNodes)->size();
}
