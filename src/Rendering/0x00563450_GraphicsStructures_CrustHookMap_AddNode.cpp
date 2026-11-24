#include "GraphicsStructures/ObjectNodeCrust.h"  // verified class header (tools/adopt.py)
#include "GraphicsStructures/CrustHookMap.h"

// FUNCTION: 0x00563450
void GraphicsStructures::CrustHookMap::AddNode(void* node)
{
    int hookId = ((ObjectNodeCrust*)node)->GetHookID();
    NodeList* nodes = hooks.FindValue(hookId);
    if (nodes == 0) {
        nodes = new NodeList(0);
        hooks.entries.insert(Hooks::Tree::value_type(hookId, nodes));
    }
    nodes->push_back(reinterpret_cast<ObjectNodeCrust*&>(node));
}
