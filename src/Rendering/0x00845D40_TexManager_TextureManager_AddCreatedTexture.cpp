// Candidate for 0x00845D40 TexManager::TextureManager::AddCreatedTexture.

#include "ResourceHandle.h"  // verified class header (tools/adopt.py)
#include "Multithreading/SynchSafePointer.h"
namespace std {
template<class K, class V>
struct map {
    void* operator[](void* name);
};
}

namespace Multithreading {
}

namespace TexManager {

class TextureManager {
public:
    int pad0[0x34 / 4];
    std::map<void*, ResourceHandle> createdTextures;
    void AddCreatedTexture(void* name, void* texture);
};

}

// FUNCTION: 0x00845D40
void TexManager::TextureManager::AddCreatedTexture(void* name, void* texture)
{
    if (*(int*)texture != 0) {
        ResourceHandle* handle = (ResourceHandle*)createdTextures.operator[](name);
        handle->operator=(*(const ResourceHandle*)texture);
        Multithreading::SynchSafePointer<void>* weak =
            (Multithreading::SynchSafePointer<void>*)createdTextures.operator[](name);
        weak->MakeWeak();
    }
}
