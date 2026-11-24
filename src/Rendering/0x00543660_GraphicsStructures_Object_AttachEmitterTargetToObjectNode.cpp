// Candidate for 0x00543660 GraphicsStructures::Object::AttachEmitterTargetToObjectNode.
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/NodeAttachDependency.h"
#include "GraphicsStructures/ObjectNodeEmitterTarget.h"

// FUNCTION: 0x00543660
bool GraphicsStructures::Object::AttachEmitterTargetToObjectNode(const ECBase::ECString* emitterNodeName, Object* targetObject, ObjectNode* targetNode)
{
    bool result = false;
    ObjectNode* node = FindRootNodeByName(emitterNodeName);
    if (node != 0) {
        if (node->GetKind() == 6 || node->GetKind() == 0x13) {
            ObjectNodeEmitterTarget* target = *reinterpret_cast<ObjectNodeEmitterTarget**>((char*)node + 0x418);
            if (target != 0) {
                target->DeleteAttachDependency();
                if (targetObject != 0) {
                    NodeAttachDependency* dep = new NodeAttachDependency(target);
                    dep->Initialize(targetObject, targetNode, static_cast<const ECBase::ECString*>(targetNode->GetName()));
                    target->SetFollowObject(dep);
                }
                result = true;
            }
        }
    }
    return result;
}
