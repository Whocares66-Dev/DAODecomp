// Candidate for 0x005B2CC0 GraphicsStructures::ObjectNodeTerrain::LockMaskTextures.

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
    bool LockMaskTextures(int* width, int* height, int* pitch, void** bitsV, void** bitsA, void** bitsA2);
};
}

// FUNCTION: 0x005B2CC0
bool GraphicsStructures::ObjectNodeTerrain::LockMaskTextures(int* width, int* height, int* pitch, void** bitsV, void** bitsA, void** bitsA2)
{
    Multithreading::SynchSafePointer<Graphics::Texture> s1(((Graphics::MaterialObjectInstance*)*(void**)((char*)this - 0x30))->GetTextureParameter((char*)this + 0x3c));
    Multithreading::SynchSafePointer<Graphics::Texture> s2(((Graphics::MaterialObjectInstance*)*(void**)((char*)this - 0x30))->GetTextureParameter((char*)this + 0x58));
    Multithreading::SynchSafePointer<Graphics::Texture> s3(((Graphics::MaterialObjectInstance*)*(void**)((char*)this - 0x30))->GetTextureParameter((char*)this + 0x74));
    if (s1.target != 0 && s2.target != 0 && s3.target != 0) {
        s1.Get()->Lock(width, height, pitch, bitsV);
        s2.Get()->Lock(width, height, pitch, bitsA);
        s3.Get()->Lock(width, height, pitch, bitsA2);
        return true;
    }
    return false;
}
