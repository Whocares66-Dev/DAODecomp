// Supply the missing nonvirtual lookup alongside the existing Object member.
#define ReleaseNodePhysicsActor(argument) ReleaseNodePhysicsActor(argument); void* FindRootNodeByName(const void* name)
#include "GraphicsStructures/ObjectNode.h"
#undef ReleaseNodePhysicsActor

namespace GraphicsStructures {
class ObjectHeadBase : public Object {
public:
    virtual void GetMorphSafePointer();
    virtual void CacheSoundMaterial();
    virtual const void* GetHeadBaseNodeName();
};
}

// FUNCTION: 0x00543410
void GraphicsStructures::Object::vf39()
{
    const void* name = static_cast<ObjectHeadBase*>(this)->GetHeadBaseNodeName();
    ObjectNode* node = static_cast<ObjectNode*>(FindRootNodeByName(name));
    if (node != 0) {
        node->ResetToRestPose();
    }
}

