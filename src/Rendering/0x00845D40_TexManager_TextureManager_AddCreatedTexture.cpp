// Candidate for 0x00845D40 TexManager::TextureManager::AddCreatedTexture.

namespace std {
template<class K, class V>
struct map {
    void* operator[](void* name);
};
}

class ResourceHandle {
public:
    void operator=(void* other);
};

namespace Multithreading {
class SynchSafePointer {
public:
    void MakeWeak();
};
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
        handle->operator=(texture);
        Multithreading::SynchSafePointer* weak =
            (Multithreading::SynchSafePointer*)createdTextures.operator[](name);
        weak->MakeWeak();
    }
}
