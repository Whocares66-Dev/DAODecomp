#include "Graphics/Texture.h"  // verified class header (tools/adopt.py)
#include "Multithreading/SynchSafePointer.h"
namespace Graphics {

class MaterialObjectInstance {
public:
    void* GetTextureParameter(void* name);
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
    Multithreading::SynchSafePointer<Graphics::Texture> p1((*(Graphics::MaterialObjectInstance**)((char*)this - 0x30))->GetTextureParameter((char*)this + 0x3c));
    Multithreading::SynchSafePointer<Graphics::Texture> p2((*(Graphics::MaterialObjectInstance**)((char*)this - 0x30))->GetTextureParameter((char*)this + 0x58));
    Multithreading::SynchSafePointer<Graphics::Texture> p3((*(Graphics::MaterialObjectInstance**)((char*)this - 0x30))->GetTextureParameter((char*)this + 0x74));
    if (p1.target != 0 && p2.target != 0 && p3.target != 0) {
        Graphics::Texture* t;
        t = p1.Get();
        t->Unlock();
        t = p2.Get();
        t->Unlock();
        t = p3.Get();
        t->Unlock();
        return true;
    }
    return false;
}
