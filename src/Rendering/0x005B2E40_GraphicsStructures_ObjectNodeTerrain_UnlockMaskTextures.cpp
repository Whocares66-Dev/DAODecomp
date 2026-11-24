#include "Graphics/Texture.h"  // verified class header (tools/adopt.py)
#include "Multithreading/SynchSafePointer.h"
namespace Graphics {

class MaterialObjectInstance {
public:
    void* GetTextureParameter(void* name);
};
}

struct ResourceHandle;

namespace Multithreading {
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
    if (p1.target != 0 && p2.target != 0 && p3.target != 0) {
        Graphics::Texture* t;
        t = (Graphics::Texture*)p1.Get();
        t->Unlock();
        t = (Graphics::Texture*)p2.Get();
        t->Unlock();
        t = (Graphics::Texture*)p3.Get();
        t->Unlock();
        return true;
    }
    return false;
}
