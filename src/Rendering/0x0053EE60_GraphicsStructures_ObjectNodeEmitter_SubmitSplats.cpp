#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "GraphicsStructures/SplatObject.h"
#include "Graphics/MaterialObjectInstance.h"

// FUNCTION: 0x0053EE60
void GraphicsStructures::ObjectNodeEmitter::SubmitSplats(void* drawContext)
{
    SplatObject* splats = splatObject;
    if (splats != 0 && splats->arr.size != 0) {
        // +0 is the MaterialObjectManager::CreateInstance result (SplatObject::SplatObject 0x00541C49)
        static_cast<Graphics::MaterialObjectInstance*>(splats->materialInstance)->Render(splats->unk4, drawContext, (void*)1);
    }
}