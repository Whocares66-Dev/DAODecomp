// Candidate for 0x00518190 GUI::ScaleformManager::LoadIconAtlases.

namespace ECBase {
class ECString {
public:
    int pad0[7];
    int Find(const wchar_t* s, int pos);
};
}

namespace std {
template<class T> class vector {
public:
    int unk0;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    unsigned size() const;
    void Clear(bool release);
    void push_back(const T& value);
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline unsigned Count() const { return this->_Myfirst == 0 ? 0 : (unsigned)(this->_Mylast - this->_Myfirst); }
    __forceinline T& operator[](unsigned i) {
        if (i < Count())
            return ((T* volatile&)this->_Myfirst)[i];
        return s_default;
    }
};
}

namespace Multithreading {
class ResourceHandleBase {
public:
    __int64 unk0;
};
template<class T> class SynchSafePointer : public ResourceHandleBase {
public:
    void Release();
    __forceinline ~SynchSafePointer() { Release(); }
};
}

class Texture;

namespace TexManager {
class TextureManager {
public:
    static TextureManager* Get();
    Multithreading::SynchSafePointer<Texture> Load(const ECBase::ECString& name, int flags, unsigned char allowAsync);
};
}

namespace GUI {
class ScaleformAtlas {
public:
    int pad0[0x68 / 4];
    ECBase::ECDynArray<ECBase::ECString>* GetTextureNames();
};

class ScaleformManager {
public:
    int pad0[0xd0 / 4];
    ScaleformAtlas atlas;
    int pad1[(0x1f4 - 0xd0 - 0x68) / 4];
    std::vector<Multithreading::SynchSafePointer<Texture> > iconAtlasTextures;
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
