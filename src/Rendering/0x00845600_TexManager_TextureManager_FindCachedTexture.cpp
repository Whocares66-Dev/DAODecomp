#include <windows.h>
#include "WStringMap.h"
#include "Multithreading/SynchSafePointer.h"

namespace Graphics { class Texture; }

namespace TexManager {
class TextureManager {
public:
    virtual ~TextureManager();
    WStringMap<Multithreading::SynchSafePointer<Graphics::Texture> > textures;  // +0x04
    WStringMap<Multithreading::SynchSafePointer<Graphics::Texture> > names;     // +0x34 (GetOrDefault 0x004F7140)
    Multithreading::SynchSafePointer<Graphics::Texture> FindCachedTexture(const ECBase::ECString& name);
};
}

// FUNCTION: 0x00845600
Multithreading::SynchSafePointer<Graphics::Texture> TexManager::TextureManager::FindCachedTexture(const ECBase::ECString& name)
{
    Multithreading::SynchSafePointer<Graphics::Texture> out(0);
    WStringMap<Multithreading::SynchSafePointer<Graphics::Texture> >::FindResult r = textures.Find(name);
    if (r.found) {
        const Multithreading::SynchSafePointer<Graphics::Texture>& v = r.it->second;
        out = v;
    } else {
        out = names.GetOrDefault(name);
    }
    if (out.target != 0) {
        out.CommitReference();
    }
    return out;
}
