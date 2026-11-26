// Candidate for 0x00518060 GUI::ScaleformManager::PreloadSharedAtlases.

#include "GUI/ScaleformAtlas.h"
#include "Multithreading/SynchSafePointer.h"

class Texture;

template<> std::vector<ECBase::ECString>::size_type std::vector<ECBase::ECString>::size() const;
template<> void std::vector<Multithreading::SynchSafePointer<Texture> >::push_back(const Multithreading::SynchSafePointer<Texture>&);

namespace TexManager {
class TextureManager {
public:
    static TextureManager* Get();
    Multithreading::SynchSafePointer<Texture> Load(const ECBase::ECString& name, int flags, unsigned char allowAsync);
};
}

namespace GUI {
class ScaleformManager {
public:
    int pad0[0xd0 / 4];
    ScaleformAtlas atlas;
    int pad1[(0x1e4 - 0xd0 - 0x68) / 4];
    std::vector<Multithreading::SynchSafePointer<Texture> > sharedAtlasTextures;
    void PreloadSharedAtlases();
};
}

// FUNCTION: 0x00518060
void GUI::ScaleformManager::PreloadSharedAtlases() {
    ECBase::ECDynArray<ECBase::ECString>* names = atlas.GetTextureNames();
    for (unsigned i = 0; i < names->size(); ++i) {
        if ((*names)[i].Find(L"_shared_", 0) != -1) {
            sharedAtlasTextures.push_back(TexManager::TextureManager::Get()->Load((*names)[i], 1, 0));
        }
    }
}
