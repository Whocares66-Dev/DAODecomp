#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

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
    virtual void AttachToObjectNodeByHandle();
    virtual void AttachToObjectNode(void* self, void* node, std::wstring* name, int a, int b);
    virtual void DetachFromObjectNodeByHandle();
    virtual bool DetachFromNode(void* node);
};
}

namespace GraphicsStructures {
class CrustHookMap {
public:
    void DetachObject(void* obj);
};

class Object {
public:
    virtual ~Object();
    virtual void vfunction1();
    virtual void GetAnimationTask();
    virtual void UpdateAnimationNow();
    virtual void* FindNodeByName(std::wstring* name);
    void SetForceUpdate(bool force);
    void DetachEffectObject(void* effectObject);
private:
    int padEC[0xEC / 4 - 1];
    unsigned short unkEC;
    bool forceUpdate;
    int pad0[(0x26c - 0xF0) / 4];
    CrustHookMap* unk26C;
    int pad1;
    CrustHookMap* crustMap;
};
}

__declspec(noinline) void GraphicsStructures::Object::SetForceUpdate(bool force)
{
    forceUpdate = force;
}

// FUNCTION: 0x00543CC0
void GraphicsStructures::Object::DetachEffectObject(void* effectObject)
{
    void* node;
    {
        std::wstring a(L"GOB");
        node = ((GraphicsStructures::Object*)((char*)this - 8))->FindNodeByName(&a);
    }
    ((Graphics::IBaseObject*)effectObject)->DetachFromNode(node);
    if (unk26C != 0) {
        GraphicsStructures::Object* other = (GraphicsStructures::Object*)((char*)effectObject - 8);
        CrustHookMap* cm = other->crustMap;
        other->SetForceUpdate(false);
        if (cm != 0) {
            cm->DetachObject((char*)this - 8);
        }
    }
}
