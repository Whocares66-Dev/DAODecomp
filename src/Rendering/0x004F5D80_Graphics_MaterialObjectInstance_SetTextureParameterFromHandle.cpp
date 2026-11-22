#include "ResourceHandle.h"  // verified class header (tools/adopt.py)
namespace Multithreading {
    struct SynchSafePointer {
        int unk0;
    };
}

namespace std {
    template<class K, class V> struct map {
        V& operator[](const K& key);
    };
}


namespace Graphics {
    struct MaterialParameterNames {
        static MaterialParameterNames* Get();
        unsigned int GetOrAddId(void* name);
    };

    class MaterialObjectInstance {
    public:
        int pad0[0x13];
        std::map<unsigned int, Multithreading::SynchSafePointer> textureParameters;
        void SetTextureParameterFromHandle(void* name, ResourceHandle* texture_handle);
    };
}

// FUNCTION: 0x004F5D80
void Graphics::MaterialObjectInstance::SetTextureParameterFromHandle(void* name, ResourceHandle* texture_handle)
{
    if (texture_handle->target != 0) {
        MaterialParameterNames* names = MaterialParameterNames::Get();
        unsigned int id = names->GetOrAddId(name);
        ResourceHandle* h = (ResourceHandle*)&textureParameters[id];
        h->operator=(*texture_handle);
    }
}
