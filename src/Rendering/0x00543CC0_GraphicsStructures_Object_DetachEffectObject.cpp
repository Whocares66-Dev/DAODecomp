#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/CrustHookMap.h"

// SetForceUpdate 0x00542960's body is in this unit: under /GL the caller then knows which registers it leaves alone,
// as the exe's register allocation shows.
__declspec(noinline) void GraphicsStructures::Object::SetForceUpdate(bool force)
{
    forceUpdate = force;
}

// FindNodeByName takes the name by address; the exe passes a temporary bound to a reference, whose address is taken
// again at the call (lea), not the constructor's returned this.
static __forceinline const ECBase::ECString* NameArgument(const ECBase::ECString& name) { return &name; }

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
