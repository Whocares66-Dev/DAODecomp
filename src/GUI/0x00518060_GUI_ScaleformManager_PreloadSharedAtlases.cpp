// Candidate for 0x00518060 GUI::ScaleformManager::PreloadSharedAtlases.

// Isolate the atlas header's legacy STL declarations from ECString's VC8 STL.
#define std AtlasHeaderStd
#include "GUI/ScaleformAtlas.h"
#undef std
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <vector>
namespace Multithreading {
class ResourceHandleBase {
public:
    void* target;
    char weak;
};
template<class T> class SynchSafePointer : public ResourceHandleBase {
public:
    void Release();
    __forceinline ~SynchSafePointer() { Release(); }
};
}

class Texture;

namespace std {
template<> class vector<ECBase::ECString> {
public:
    int unk0;
    ECBase::ECString* _Myfirst;
    ECBase::ECString* _Mylast;
    ECBase::ECString* _Myend;
    unsigned size() const;
};
template<> class vector<Multithreading::SynchSafePointer<Texture> > {
public:
    int unk0;
    Multithreading::SynchSafePointer<Texture>* _Myfirst;
    Multithreading::SynchSafePointer<Texture>* _Mylast;
    Multithreading::SynchSafePointer<Texture>* _Myend;
    void push_back(const Multithreading::SynchSafePointer<Texture>&);
};
}
namespace ECBase {
template<> class ECDynArray<ECString> : public std::vector<ECString> {
public:
    static ECString s_default;
    __forceinline unsigned Count() const { return this->_Myfirst == 0 ? 0 : (unsigned)(this->_Mylast - this->_Myfirst); }
    __forceinline ECString& operator[](unsigned i) {
        if (i < Count())
            return ((ECString* volatile&)this->_Myfirst)[i];
        return s_default;
    }
};
}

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
    ECBase::ECDynArray<ECBase::ECString>* names = reinterpret_cast<ECBase::ECDynArray<ECBase::ECString>*>(atlas.GetTextureNames());
    for (unsigned i = 0; i < names->size(); ++i) {
        if ((*names)[i].Find(L"_shared_", 0) != -1) {
            sharedAtlasTextures.push_back(TexManager::TextureManager::Get()->Load((*names)[i], 1, 0));
        }
    }
}
