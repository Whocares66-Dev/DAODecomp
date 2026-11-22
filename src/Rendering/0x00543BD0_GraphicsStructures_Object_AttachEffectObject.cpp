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
    virtual bool AttachToObjectNode(void* self, void* node, std::wstring* name, int a, int b);
};
}

namespace GraphicsStructures {
class CrustHookMap {
public:
    void AttachObject(void* obj);
};

class Object {
public:
    virtual ~Object();
    virtual void vfunction1();
    virtual void GetAnimationTask();
    virtual void UpdateAnimationNow();
    virtual void* FindNodeByName(std::wstring* name);
    void SetForceUpdate(bool force);
    bool AttachEffectObject(void* effectObject);
private:
    int padEC[0xEC / 4 - 1];
    unsigned short unkEC;
    bool forceUpdate;
    int pad0[(0x26c - 0xF0) / 4];
    int unk26C;
    int pad1;
    CrustHookMap* crustMap;
};
}

__declspec(noinline) void GraphicsStructures::Object::SetForceUpdate(bool force)
{
    forceUpdate = force;
}

// FUNCTION: 0x00543BD0
bool GraphicsStructures::Object::AttachEffectObject(void* effectObject)
{
    if (unk26C != 0) {
        GraphicsStructures::Object* other = effectObject ? (GraphicsStructures::Object*)((char*)effectObject - 8) : 0;
        CrustHookMap* cm = other->crustMap;
        if (cm != 0) {
            other->SetForceUpdate(true);
            cm->AttachObject((char*)this - 8);
        }
    }
    void* node;
    {
        std::wstring a(L"GOB");
        node = ((GraphicsStructures::Object*)((char*)this - 8))->FindNodeByName(&a);
    }
    std::wstring b(L"GOB");
    ((Graphics::IBaseObject*)effectObject)->AttachToObjectNode((char*)this - 8, node, &b, 0, 0);
    return true;
}
