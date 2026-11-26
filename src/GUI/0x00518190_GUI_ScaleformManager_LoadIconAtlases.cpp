// Candidate for 0x00518190 GUI::ScaleformManager::LoadIconAtlases.

#include "GUI/ScaleformAtlas.h"
#include "Multithreading/SynchSafePointer.h"

class Texture;

template<> std::vector<ECBase::ECString>::size_type std::vector<ECBase::ECString>::size() const;
template<> void std::vector<Multithreading::SynchSafePointer<Texture> >::push_back(const Multithreading::SynchSafePointer<Texture>&);
template<> void ECBase::ECDynArray<Multithreading::SynchSafePointer<Texture> >::Clear(bool release);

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
    int pad1[(0x1f4 - 0xd0 - 0x68) / 4];
    ECBase::ECDynArray<Multithreading::SynchSafePointer<Texture> > iconAtlasTextures;
    void LoadIconAtlases();
};
}

// FUNCTION: 0x00518190
void GUI::ScaleformManager::LoadIconAtlases() {
    iconAtlasTextures.Clear(false);
    ECBase::ECDynArray<ECBase::ECString>* names = atlas.GetTextureNames();
    for (unsigned i = 0; i < names->size(); ++i) {
        if ((*names)[i].Find(L"atl_ico_", 0) == 0) {
            iconAtlasTextures.push_back(TexManager::TextureManager::Get()->Load((*names)[i], 1, 0));
        }
    }
}
