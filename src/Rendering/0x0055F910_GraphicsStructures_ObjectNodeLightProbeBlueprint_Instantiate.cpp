#include "GraphicsStructures/ObjectNodeLightProbe.h"
#include <intrin.h>

// FUNCTION: 0x0055F910
GraphicsStructures::ObjectNode* GraphicsStructures::ObjectNodeLightProbeBlueprint::Instantiate(char** cursor, void* context, Object* owner, Object* crustTarget, ObjectBlueprint* objectBlueprint, int* readerWord)
{
    ObjectNodeLightProbe* node = (ObjectNodeLightProbe*)ConstructNode(*cursor, owner, this);
    *cursor = *cursor + sizeof(ObjectNodeLightProbe);
    InitNode(owner, context, node, readerWord);
    node->instantiated = 1;
    node->useVariationTint = GetUseVariationTint();
    unsigned count = children.size();
    for (unsigned i = 0; i < count; ++i) {
        ObjectNodeBlueprint* child = children[i];
        ObjectNode* c = child->Instantiate(cursor, context, owner, crustTarget, objectBlueprint, readerWord);
        if (c != 0) {
            _ReadWriteBarrier();
            node->AddChild(c);
        }
    }
    _ReadWriteBarrier();
    ObjectNodeLightProbe* result = node;
    owner->AddLightNode(&static_cast<ILight&>(*result));
    return result;
}
