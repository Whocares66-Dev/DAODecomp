#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialObjectManager.h"
#include "Graphics/MaterialObject.h"

// FUNCTION: 0x004F49B0
void Graphics::MaterialObjectInstance::SetMaterialObject(void* objectHandle)
{
    MaterialObjectManager::Handle* handle = (MaterialObjectManager::Handle*)objectHandle;
    if (!handle->Get()->IsValid()) {
        MaterialObjectManager* m = MaterialObjectManager::Get();
        materialObject = m->GetObject(MaterialObjectManager::GetDefaultMaterialName());
    } else {
        materialObject = *handle;
    }
    semantic = (MaterialSemantic*)materialObject.Get()->GetSemantic();
}
