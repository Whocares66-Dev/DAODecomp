#include "ResourceHandle.h"  // verified class header (tools/adopt.py)
#include "Multithreading/SynchSafePointer.h"
namespace std {
template<class K, class V> struct map {
    int pad0[1];
    V* operator[](void* key);
};
}

class SmartHandle;

namespace Multithreading {
}

namespace TexManager {

class TextureManager {
public:
    int pad0;
    std::map<int, SmartHandle> IMemoryFootprint_data;
    void AddNamedTexture(void* name, void* texture);
};

}

// FUNCTION: 0x00845D00
void TexManager::TextureManager::AddNamedTexture(void* name, void* texture)
{
    if (*(int*)texture != 0) {
        ResourceHandle* h = (ResourceHandle*)IMemoryFootprint_data.operator[](name);
        h->operator=(*(const ResourceHandle*)texture);
        Multithreading::SynchSafePointer<void>* p = (Multithreading::SynchSafePointer<void>*)IMemoryFootprint_data.operator[](name);
        p->MakeWeak();
    }
}
