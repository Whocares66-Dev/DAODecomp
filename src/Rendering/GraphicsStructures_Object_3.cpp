#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/CrustHookMap.h"

namespace GraphicsStructures {
class GraphicsStructuresManager {
public:
    static GraphicsStructuresManager* Get();
    virtual void vf00();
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
    virtual Object* GetObject(unsigned int handle);
};
}

namespace Umbra {
class Object {
public:
    void set(int key, bool value);
};
}

struct UmbraProxy {
    Umbra::Object* first;
    Umbra::Object* second;
    int pad;
    unsigned char flag;
};

// SetForceUpdate 0x00542960's body is in this unit: under /GL the caller then knows which registers it leaves alone,
// as the exe's register allocation shows.
__declspec(noinline) void GraphicsStructures::Object::SetForceUpdate(bool force)
{
    forceUpdate = force;
}

// FindNodeByName takes the name by address; the exe passes a temporary bound to a reference, whose address is taken
// again at the call (lea), not the constructor's returned this.
static __forceinline const ECBase::ECString* NameArgument(const ECBase::ECString& name) { return &name; }

// From src/Rendering/0x00542860_GraphicsStructures_Object_AttachEmitterTargetToObjectNode.cpp
// FUNCTION: 0x00542860
bool GraphicsStructures::Object::AttachEmitterTargetToObjectNode(const ECBase::ECString* emitterNodeName, unsigned int targetHandle, const ECBase::ECString* targetNodeName)
{
    GraphicsStructuresManager* manager = GraphicsStructuresManager::Get();
    Object* target = manager->GetObject(targetHandle);
    if (target == 0) {
        return false;
    }
    ObjectNode* targetNode = target->FindNodeByName(targetNodeName);
    if (targetNode == 0) {
        return false;
    }
    return AttachEmitterTargetToObjectNode(emitterNodeName, target, targetNode);
}

// From src/Rendering/0x00543B40_GraphicsStructures_Object_SyncUmbraProxyVisibility.cpp
// FUNCTION: 0x00543B40
void GraphicsStructures::Object::SyncUmbraProxyVisibility()
{
    UmbraProxy* p = (UmbraProxy *)(umbraProxy);
    if (p == 0) {
        return;
    }
    bool visible = (flags & 1) != 0 && (flags & 2) == 0;
    bool shadow = (flags & 0x4000) == 0x4000;
    p->first->set(0, visible);
    if (p->flag != 0) {
        p->first->set(8, shadow);
    }
    if (p->second != 0) {
        bool both = visible && shadow;
        p->second->set(0, both);
    }
}

// From src/Rendering/0x00543CC0_GraphicsStructures_Object_DetachEffectObject.cpp
// FUNCTION: 0x00543CC0
void GraphicsStructures::Object::DetachEffectObject(void* effectObject)
{
    ObjectNode* node;
    {
        node = FindNodeByName(NameArgument(L"GOB"));
    }
    ((Graphics::IBaseObject*)effectObject)->DetachFromNode(node);
    if (crustMap != 0) {
        Object* other = (Object*)((char*)effectObject - 8);
        CrustHookMap* cm = other->crustMap;
        other->SetForceUpdate(false);
        if (cm != 0) {
            cm->DetachObject(this);
        }
    }
}
