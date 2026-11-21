#include "Graphics/Texture.h"  // verified class header (tools/adopt.py)
namespace Graphics {

class MaterialObjectInstance {
public:
    void* GetTextureParameter(void* name);
};
}

struct ResourceHandle;

namespace Multithreading {
template <class T>
struct SynchSafePointer {
    T* ptr;
    int second;
    SynchSafePointer(void* p);
    ~SynchSafePointer() { Release(); }
    void Release();
    T* GetDword_0x0();
};
}

namespace GraphicsStructures {
class ObjectNodeTerrain {
public:
    bool UnlockMaskTextures();
};
}

// FUNCTION: 0x005B2E40
bool GraphicsStructures::ObjectNodeTerrain::UnlockMaskTextures()
{
    Multithreading::SynchSafePointer<ResourceHandle> p1((*(Graphics::MaterialObjectInstance**)((char*)this - 0x30))->GetTextureParameter((char*)this + 0x3c));
    Multithreading::SynchSafePointer<ResourceHandle> p2((*(Graphics::MaterialObjectInstance**)((char*)this - 0x30))->GetTextureParameter((char*)this + 0x58));
    Multithreading::SynchSafePointer<ResourceHandle> p3((*(Graphics::MaterialObjectInstance**)((char*)this - 0x30))->GetTextureParameter((char*)this + 0x74));
    if (p1.ptr != 0 && p2.ptr != 0 && p3.ptr != 0) {
        Graphics::Texture* t;
        t = (Graphics::Texture*)p1.GetDword_0x0();
        t->Unlock();
        t = (Graphics::Texture*)p2.GetDword_0x0();
        t->Unlock();
        t = (Graphics::Texture*)p3.GetDword_0x0();
        t->Unlock();
        return true;
    }
    return false;
}
