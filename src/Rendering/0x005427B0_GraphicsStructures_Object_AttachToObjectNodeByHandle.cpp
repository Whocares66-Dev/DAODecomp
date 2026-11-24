#include "GraphicsStructures/ObjectNode.h"  // verified class header (tools/adopt.py)
class Quaternion;
namespace Graphics {
class IBaseObject : public IMemoryFootprint {
public:
    virtual void vf08();
    virtual void GetModelName();
    virtual void SetPlace();
    virtual void SetPlaceXYZ();
    virtual void SetPlaceTeleport();
    virtual void SetOrientation();
    virtual void SetTextureVariant();
    virtual void GetTexturedMeshNames();
    virtual void SetLightmapOnMeshNodes();
    virtual void ApplyLightmapRecords();
    virtual void vfunction12();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void IsInScene();
    virtual void AsAnimatable();
    virtual void vf4C();
    virtual void AsSimulatable();
    virtual void vf54();
    virtual void AsRenderable();
    virtual void vf5C();
    virtual void AsFaceAnimatable();
    virtual void GetSingleMeshInterface();
    virtual void GetNodesOfKind();
    virtual void GetCrustMap();
    virtual void FindRenderableNodeByName();
    virtual void HasNodeOfKind();
    virtual void FindCrustHookNodeByName();
    virtual void FindCrustHookNode();
    virtual void vf80();
    virtual void vf84();
    virtual void HasTriggerSubObject();
    virtual void SetKinematic();
    virtual void SetDynamic();
    virtual void SetRoom();
    virtual void SetRoomId();
    virtual void SetFlagBits();
    virtual void ClearFlagBits();
    virtual void GetFlags();
    virtual void SetRootNodeScale();
    virtual void SetUniformScale();
    virtual void vfB0();
    virtual void vfB4();
    virtual void GetBoundsBoxInterface();
    virtual void vfBC();
    virtual void CreateCopy();
    virtual void SetMorph();
    virtual void ApplyMorphByName();
    virtual void ClearMorph();
    virtual void AddMorphTargets();
    virtual void BindEmittersToPhysics();
    virtual void UnbindEmittersFromPhysics();
    virtual void AttachEffectObject();
    virtual void DetachEffectObject();
    virtual void ReleaseDependents();
    virtual void RebindDependents();
    virtual bool AttachToObjectNodeByHandle(unsigned int handle, const ECBase::ECString* name);
    virtual bool AttachToObjectNode(GraphicsStructures::Object* object, GraphicsStructures::ObjectNode* node, const ECBase::ECString* name, const Vector3* translation, const Quaternion* rotation);
};
}

namespace GraphicsStructures {

class ObjectRef {
public:
    virtual ~ObjectRef();
    virtual void vf04();
    virtual void GetAnimationTask();
    virtual void UpdateAnimationNow();
    virtual ObjectNode* FindNodeByName(const ECBase::ECString*);
};

class GraphicsStructuresManager {
public:
    static GraphicsStructuresManager* Get();
    virtual ~GraphicsStructuresManager();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual Object* FindObjectByHandle(unsigned int handle);
};

}

// FUNCTION: 0x005427B0
bool Graphics::IBaseObject::AttachToObjectNodeByHandle(unsigned int handle, const ECBase::ECString* nodeName)
{
    using namespace GraphicsStructures;
    Object* object = GraphicsStructuresManager::Get()->FindObjectByHandle(handle);
    if (object == 0) {
        return false;
    }
    ObjectNode* target = reinterpret_cast<ObjectRef*>(object)->FindNodeByName(nodeName);
    if (target == 0) {
        return false;
    }
    return AttachToObjectNode(object, target, nodeName, 0, 0);
}
