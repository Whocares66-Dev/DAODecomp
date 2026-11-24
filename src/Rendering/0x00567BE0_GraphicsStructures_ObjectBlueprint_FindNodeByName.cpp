#include "GraphicsStructures/ObjectBlueprint.h"
#include "GraphicsStructures/ObjectNodeBlueprint.h"

// the exe calls the list's push_back out of line (0x0054B3E0)
namespace std {
template<> void list<GraphicsStructures::ObjectNodeBlueprint*>::push_back(GraphicsStructures::ObjectNodeBlueprint* const& value);
}

// FUNCTION: 0x00567BE0
GraphicsStructures::ObjectNodeBlueprint* GraphicsStructures::ObjectBlueprint::FindNodeByName(const ECBase::ECString& name)
{
    Core::ListQueue<ObjectNodeBlueprint*> queue(0);
    ObjectNodeBlueprint* node = rootNodeBlueprint;
    while (node) {
        if (*node->GetAddress_0xC0() == name)
            return node;
        ECBase::ECDynArray<ObjectNodeBlueprint*>& children = node->children;
        for (ObjectNodeBlueprint** it = children.Begin(); it != children.End(); ++it)
            queue.push_back(*it);
        node = queue.PopFront();
    }
    return 0;
}
