#include "ResourceHandle.h"  // verified class header (tools/adopt.py)
namespace std {
    template<class K, class V> struct map {
        V& operator[](const K&);
    };
}

namespace Multithreading {
    template<class T> class SynchSafePointer {
    public:
        ~SynchSafePointer() { Release(); }
        void Release();
        int unk0;
        int unk4;
    };
}

namespace Graphics {
    class MaterialParameterNames {
    public:
        unsigned int GetOrAddId(void* name);
        static MaterialParameterNames* Get();
    };

    class MaterialObjectInstance {
    public:
        char pad0[0x4c];
        std::map<unsigned int, ResourceHandle> textureParameters;
        void SetTextureParameter(const void* name, const void* resourceName);
    };
}

namespace TexManager {
    class TextureManager {
    public:
        Multithreading::SynchSafePointer<int> Load(const void* name, int flags, unsigned char allowAsync);
        static TextureManager* Get();
    };
}

// FUNCTION: 0x004F5CE0
void Graphics::MaterialObjectInstance::SetTextureParameter(const void* name, const void* resourceName)
{
    Graphics::MaterialParameterNames* names = Graphics::MaterialParameterNames::Get();
    name = (const void*)names->GetOrAddId((void*)name);
    TexManager::TextureManager* tm = TexManager::TextureManager::Get();
    Multithreading::SynchSafePointer<int> local = tm->Load(resourceName, 0, 1);
    ResourceHandle& h = textureParameters[*(const unsigned int*)&name];
    h = *(const ResourceHandle*)&local;
}
