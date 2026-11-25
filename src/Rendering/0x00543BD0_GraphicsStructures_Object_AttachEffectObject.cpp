#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/CrustHookMap.h"

// SetForceUpdate 0x00542960's body is in this unit: under /GL the caller then knows it leaves edx alone, and keeps the
// crust map there across the call, as the exe does.
__declspec(noinline) void GraphicsStructures::Object::SetForceUpdate(bool force)
{
    forceUpdate = force;
}

// The callees take the name by address; the exe passes a temporary bound to a reference, whose address is taken
// again at the call (lea), not the constructor's returned this.
static __forceinline const ECBase::ECString* NameArgument(const ECBase::ECString& name) { return &name; }

// FUNCTION: 0x00543BD0
bool GraphicsStructures::Object::AttachEffectObject(void* effectObject)
{
    if (crustMap != 0) {
        Object* other = effectObject ? (Object*)((char*)effectObject - 8) : 0;
        CrustHookMap* cm = other->crustMap;
        if (cm != 0) {
            other->SetForceUpdate(true);
            cm->AttachObject(this);
        }
    }
    ObjectNode* node;
    {
        node = FindNodeByName(NameArgument(L"GOB"));
    }
    ((Graphics::IBaseObject*)effectObject)->AttachToObjectNode(this, node, NameArgument(L"GOB"), 0, 0);
    return true;
}
