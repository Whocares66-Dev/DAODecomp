// Candidate for 0x00518190 GUI::ScaleformManager::LoadIconAtlases.

#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <vector>
// The atlas header owns legacy STL stand-ins; isolate those from ECString's VC8 STL.
#define std ScaleformAtlasStd
#include "GUI/ScaleformAtlas.h"  // verified class header (tools/adopt.py)
#include "Multithreading/SynchSafePointer.h"
#undef std
namespace Multithreading {
class ResourceHandleBase {
public:
    __int64 unk0;
};
}

class Texture;

namespace std {
template<> class vector<ECBase::ECString, allocator<ECBase::ECString> > {
public:
    int unk0;
    ECBase::ECString* _Myfirst;
    ECBase::ECString* _Mylast;
    ECBase::ECString* _Myend;
    unsigned size() const;
};
template<> class vector<Multithreading::SynchSafePointer<Texture>, allocator<Multithreading::SynchSafePointer<Texture> > > {
public:
    int unk0;
    Multithreading::SynchSafePointer<Texture>* _Myfirst;
    Multithreading::SynchSafePointer<Texture>* _Mylast;
    Multithreading::SynchSafePointer<Texture>* _Myend;
    void push_back(const Multithreading::SynchSafePointer<Texture>& value);
};
}
namespace ECBase {
template<> class ECDynArray<Multithreading::SynchSafePointer<Texture> > : public std::vector<Multithreading::SynchSafePointer<Texture> > {
public:
    void Clear(bool release);  // 0x004F7F00
};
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
    int pad1[(0x1f4 - 0xd0 - 0x68) / 4];
    ECBase::ECDynArray<Multithreading::SynchSafePointer<Texture> > iconAtlasTextures;
    void LoadIconAtlases();
};
}

// FUNCTION: 0x00518190
void GUI::ScaleformManager::LoadIconAtlases() {
    iconAtlasTextures.Clear(false);
    ECBase::ECDynArray<ECBase::ECString>* names = (ECBase::ECDynArray<ECBase::ECString>*)atlas.GetTextureNames();
    for (unsigned i = 0; i < names->size(); ++i) {
        if ((*names)[i].Find(L"atl_ico_", 0) == 0) {
            iconAtlasTextures.push_back(TexManager::TextureManager::Get()->Load((*names)[i], 1, 0));
        }
    }
}
