#include "Graphics/IAnimatableNode.h"
#include "Physics/ISimulatableNode.h"
// Candidate for 0x00543660 GraphicsStructures::Object::AttachEmitterTargetToObjectNode.

// Keep the dependency header's string type and its separate owner-bearing layout.
#define Object DependencyOwner
#define Dependency OwnerDependency
#include "GraphicsStructures/Dependency.h"
#undef Dependency
#undef Object

// The node attachment uses offset 0x2C for the follower. Its header omits
// the out-of-line base constructor and initialization member.
#define ObjectNode AttachmentFollower
#define OnDetached() OnDetached(); Dependency(); void Initialize(void*, void*, const GraphicsStructures::DependencyNodeName*)
#define followerNode followerNode; __forceinline NodeAttachDependency(AttachmentFollower* follower) : followerNode(follower) {}
#include "GraphicsStructures/NodeAttachDependency.h"
#undef followerNode
#undef OnDetached
#undef ObjectNode

#define wstring NodeString
#define Object NodeOwner
#define IMemoryFootprint NodeMemoryFootprint
#define IAnimatableNode LegacyAnimatableNode
#define ISimulatableNode LegacySimulatableNode
#include "GraphicsStructures/ObjectNode.h"
#include "GraphicsStructures/ObjectNodeEmitterTarget.h"
#undef ISimulatableNode
#undef IAnimatableNode
#undef IMemoryFootprint
#undef Object
#undef wstring


void* operator new(unsigned int size);
void operator delete(void* p);

namespace GraphicsStructures {
class Object {
public:
    bool AttachEmitterTargetToObjectNode(const void* emitterNodeName, void* targetObject, void* targetNode);
private:
    void* FindRootNodeByName(const void* name);
};
}

// FUNCTION: 0x00543660
bool GraphicsStructures::Object::AttachEmitterTargetToObjectNode(const void* emitterNodeName, void* targetObject, void* targetNode)
{
    bool result = false;
    ObjectNode* node = (ObjectNode*)((Object*)((char*)this - 8))->FindRootNodeByName(emitterNodeName);
    if (node != 0) {
        if (node->GetKind() == 6 || node->GetKind() == 0x13) {
            ObjectNodeEmitterTarget* target = *reinterpret_cast<ObjectNodeEmitterTarget**>((char*)node + 0x418);
            if (target != 0) {
                target->DeleteAttachDependency();
                if (targetObject != 0) {
                    NodeAttachDependency* dep = new NodeAttachDependency(reinterpret_cast<AttachmentFollower*>(target));
                    const GraphicsStructures::DependencyNodeName* name = reinterpret_cast<const GraphicsStructures::DependencyNodeName*>(((ObjectNode*)targetNode)->GetName());
                    dep->Initialize(targetObject, targetNode, name);
                    target->SetFollowObject(dep);
                }
                result = true;
            }
        }
    }
    return result;
}

