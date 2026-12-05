#include "PCH/CorePCH.h"
#include "WStringMap.h"
#include "Multithreading/SynchSafePointer.h"

namespace Graphics
{
class Texture;
}

// The texture manager's cache of textures by name
// (TextureManager::FindCachedTexture 0x00845600) is a
// WStringMap<SynchSafePointer<Graphics::Texture>>; this body folds with every
// WStringMap of 8-byte values. The iterator is a const_iterator (an iterator
// reads the result through another register: 70 bytes differ).
// FUNCTION: 0x004F7140 WStringMap<Multithreading::SynchSafePointer<Graphics::Texture> >::GetOrDefault
template Multithreading::SynchSafePointer<Graphics::Texture> &WStringMap<
    Multithreading::SynchSafePointer<Graphics::Texture> >::GetOrDefault(const ECBase::ECString &key);
