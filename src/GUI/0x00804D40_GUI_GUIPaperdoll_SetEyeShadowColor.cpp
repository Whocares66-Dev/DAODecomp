#include <windows.h>

namespace std {
class wstring {
public:
    wstring(const wchar_t*);
    ~wstring();
    wstring& operator=(const wstring&);
    int pad0[5];
    unsigned _Mysize;
    unsigned _Myres;
};
}

void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
class ECString : public std::wstring {
public:
    ECString(const wchar_t* s) : std::wstring(s) {}
};

template<class T> class ECDynArray {
public:
    int unk0;
    T* begin;
    T* end;
    int cap;
    static T s_default;

    __forceinline unsigned size() const {
        return begin == 0 ? 0 : (unsigned)(end - begin);
    }

    __forceinline T& operator[](unsigned i) {
        if (begin == 0 || i >= size())
            return s_default;
        // The underlying checked vector access retains its validation here.
        if (!(i < size()))
            _invalid_parameter_noinfo();
        return begin[i];
    }
};
}

namespace GUI {
class CharGenMorphConfig {
public:
    char pad0[0x1c0];
    ECBase::ECDynArray<ECBase::ECString> colors;
    static CharGenMorphConfig* Get();
};

struct PaperdollData {
    char pad0[0x10];
    ECBase::ECDynArray<ECBase::ECString> colors;
};

class GUIPaperdoll {
public:
    char pad0[0x1e4];
    PaperdollData* field_0x1E4;
    char pad1[0x218 - 0x1e8];
    float unk218;
    float unk21C;

    void SetMorphMaterialFloat(void*, void*, int, float);
    void QueueMorphUpdate();
    void SetEyeShadowColor(float);
};
}

// FUNCTION: 0x00804D40
void GUI::GUIPaperdoll::SetEyeShadowColor(float value) {
    unk218 = value;
    CharGenMorphConfig* cfg = CharGenMorphConfig::Get();
    unsigned idx = (unsigned)unk218;
    field_0x1E4->colors[4] = cfg->colors[idx];
    if (field_0x1E4->colors[4]._Mysize) {
        ECBase::ECString mml(L"mml_vTintMaskColours");
        ECBase::ECString face(L"FaceM1");
        SetMorphMaterialFloat(&face, &mml, 1, unk21C);
    } else {
        ECBase::ECString mml(L"mml_vTintMaskColours");
        ECBase::ECString face(L"FaceM1");
        SetMorphMaterialFloat(&face, &mml, 1, 0.0f);
    }
    QueueMorphUpdate();
}
