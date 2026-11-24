#include "GraphicsStructures/ObjectNodeCrust.h"
#include "GraphicsStructures/ObjectNodeCrustBlueprint.h"
#include "GraphicsStructures/CrustHookMap.h"

// The matched 0x005B3020 source identifies this as a placement-new factory.

// FUNCTION: 0x005B3080
GraphicsStructures::ObjectNode* GraphicsStructures::ObjectNodeCrustBlueprint::Instantiate(char** cursor, void* auxiliary, Object* owner, Object* target, ObjectBlueprint* objectBlueprint, int* readerWord)
{
    if (target != 0) {
        unsigned int count = 0;
        ObjectNodeCrust* node = 0;
        CrustHookMap* map = target->crustMap;
        if (map != 0) {
            count = map->GetNodeCount(hookId);
            node = static_cast<ObjectNodeCrust*>(ObjectNodeCrust::Create(*cursor, owner, this));
            *cursor += sizeof(ObjectNodeCrust);
            InitNode(owner, auxiliary, node, readerWord);
            node->unk180 = -1;
        }

        for (unsigned int i = 0; i < count; ++i) {
            node->AddChild(InstantiateHook((void**)cursor, auxiliary, owner, target, objectBlueprint, readerWord));
        }
        if (count > 0) {
            owner->flag279 = 1;
        }
        return node;
    }
    return InstantiateHook((void**)cursor, auxiliary, owner, target, objectBlueprint, readerWord);
}
