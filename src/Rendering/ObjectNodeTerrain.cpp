#include "Graphics/MaterialObjectInstance.h"
#include "GraphicsStructures/ObjectNodeTerrain.h"
#include "Graphics/Texture.h"
#include "Multithreading/SynchSafePointer.h"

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
