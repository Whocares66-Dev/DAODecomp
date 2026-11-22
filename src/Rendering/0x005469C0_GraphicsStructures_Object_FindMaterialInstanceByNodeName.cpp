namespace ECBase { class ECString; }
namespace GraphicsStructures { typedef ECBase::ECString NodeLookupName; }

// ObjectNode.h supplies local string and container declarations.
#define std ObjectNodeStd
#define ECString ObjectNodeString
// The extended Object interface places the lookup in virtual slot 63.
#define ReleaseNodePhysicsActor(arg) ReleaseNodePhysicsActor(arg); \
    virtual void GetMorphSafePointer(); \
    virtual void CacheSoundMaterial(); \
    virtual const void* GetHeadBaseNodeName(); \
    virtual const void* GetNeckNodeName(); \
    virtual void GetMouthBaseNodeName(); \
    virtual void IntersectTriggerSegment(); \
    virtual Graphics::MaterialObjectInstance* FindMaterialInstanceByNodeName(ObjectNode*, const NodeLookupName&)
#include "GraphicsStructures/ObjectNode.h"
#undef ReleaseNodePhysicsActor
#undef ECString
#undef std

// Use the placement new already defined above and isolate the SDK intrinsics.
#define __PLACEMENT_NEW_INLINE
#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#include "ECBase/ECString.h"
#undef _interlockedbittestandreset
#undef _interlockedbittestandset

// FUNCTION: 0x005469C0
Graphics::MaterialObjectInstance* GraphicsStructures::Object::FindMaterialInstanceByNodeName(ObjectNode* node, const ECBase::ECString& nodeName)
{
    if (node != 0) {
        if (*reinterpret_cast<ECBase::ECString*>(node->GetName()) == nodeName) {
            return node->materialInstance;
        }
        if (node->children.size() != 0) {
            for (unsigned i = 0;; ++i) {
                if (!(i < node->children.size())) {
                    break;
                }
                Graphics::MaterialObjectInstance* r = this->FindMaterialInstanceByNodeName(node->children[i], nodeName);
                if (r != 0) {
                    return r;
                }
            }
        }
    }
    return 0;
}
