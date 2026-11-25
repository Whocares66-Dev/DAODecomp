#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialParameterNames.h"

// FUNCTION: 0x004F5D80
void Graphics::MaterialObjectInstance::SetTextureParameterFromHandle(void* name, void* textureHandle)
{
    Multithreading::SynchSafePointer<int>* texture = (Multithreading::SynchSafePointer<int>*)textureHandle;
    if (texture->target != 0) {
        MaterialParameterNames* names = MaterialParameterNames::Get();
        unsigned int id = names->GetOrAddId(name);
        Multithreading::SynchSafePointer<int>& slot = textureParameters[id];
        slot = *texture;
    }
}
