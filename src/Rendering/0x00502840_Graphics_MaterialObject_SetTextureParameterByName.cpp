#include "Multithreading/SynchSafePointer.h"
namespace Multithreading {
}

namespace TexManager {
struct TextureManager {
    Multithreading::SynchSafePointer<void> Load(void* name, int flags, unsigned char allowAsync);
    static TextureManager* __cdecl Get();
};
}

namespace Graphics {
struct MaterialObject {
    void SetTextureParameter(unsigned int name, void* texture);
    void SetTextureParameterByName(void* name, void* resourceName);
};
}

// FUNCTION: 0x00502840
void Graphics::MaterialObject::SetTextureParameterByName(void* name, void* resourceName)
{
    Multithreading::SynchSafePointer<void> local = TexManager::TextureManager::Get()->Load(resourceName, 0, 1);
    SetTextureParameter((unsigned int)name, &local);
}
