// Candidate for 0x00518060 GUI::ScaleformManager::PreloadSharedAtlases.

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
