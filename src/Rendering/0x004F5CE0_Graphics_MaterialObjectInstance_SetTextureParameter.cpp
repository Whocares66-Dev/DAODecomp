#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialParameterNames.h"

namespace TexManager {
    class TextureManager {
    public:
        Multithreading::SynchSafePointer<int> Load(const void* name, int flags, unsigned char allowAsync);
        static TextureManager* Get();
    };
}

// FUNCTION: 0x004F5CE0
void Graphics::MaterialObjectInstance::SetTextureParameter(const ECBase::ECString& name, const ECBase::ECString& resourceName)
{
    Graphics::MaterialParameterNames* names = Graphics::MaterialParameterNames::Get();
    unsigned int id = names->GetOrAddId((void*)&name);
    TexManager::TextureManager* tm = TexManager::TextureManager::Get();
    Multithreading::SynchSafePointer<int> texture = tm->Load(&resourceName, 0, 1);
    Multithreading::SynchSafePointer<int>& slot = textureParameters[id];
    slot = texture;
}
