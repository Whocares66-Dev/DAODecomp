#include "GraphicsStructures/ObjectNodeCrust.h"
#include "GraphicsStructures/ObjectNodeCrustBlueprint.h"

// FUNCTION: 0x005B3180
GraphicsStructures::ObjectNode* GraphicsStructures::ObjectNodeCrustBlueprint::InstantiateHook(
    void** cursor, void* a2, Object* owner, Object* target, void* a5, void* a6)
{
    ObjectNodeCrust* node = static_cast<ObjectNodeCrust*>(ObjectNodeCrust::Create(*cursor, owner, this));
    *cursor = static_cast<char*>(*cursor) + sizeof(ObjectNodeCrust);
    node->unk180 = hookId;
    InitNode(owner, a2, node, a6);

    const unsigned childCount = children.size();
    for (unsigned i = 0; i < childCount; ++i) {
        ObjectNode* child = children[i]->Instantiate((char**)cursor, a2, owner, target, (ObjectBlueprint*)a5, (int*)a6);
        if (child) {
            node->AddChild(child);
        }
    }

    owner->AddCrustNode(node);
    return node;
}
