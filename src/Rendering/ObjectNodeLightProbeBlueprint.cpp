#include <new>
#include "GraphicsStructures/ObjectNodeLightProbe.h" // verified class header (tools/adopt.py)
#include "GraphicsStructures/ObjectNodeLightProbe.h"
#include <intrin.h>

// From src/Rendering/0x0055F2E0_GraphicsStructures_ObjectNodeLightProbeBlueprint_ConstructNode.cpp
// FUNCTION: 0x0055F2E0
void* __cdecl GraphicsStructures::ObjectNodeLightProbeBlueprint::ConstructNode(
    void* memory, void* owner, void* blueprint)
{
    return new (memory) ObjectNodeLightProbe((Object*)owner, (ObjectNodeBlueprint*)blueprint);
}

// From src/Rendering/0x0055F910_GraphicsStructures_ObjectNodeLightProbeBlueprint_Instantiate.cpp
// FUNCTION: 0x0055F910
GraphicsStructures::ObjectNode* GraphicsStructures::ObjectNodeLightProbeBlueprint::Instantiate(
    char** cursor, void* context, Object* owner, Object* crustTarget, ObjectBlueprint* objectBlueprint, int* readerWord)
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
