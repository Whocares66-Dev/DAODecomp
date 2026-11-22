#include <windows.h>
#define __forceinline __declspec(noinline) inline
#define throw(...)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef throw
#undef __forceinline

void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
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
    char pad0[0x1d0];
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
    char pad1[0x2b0 - 0x1e8];
    float unk2B0;
    float unk2B4;

    void SetMorphMaterialFloat(void*, void*, int, float);
    void QueueMorphUpdate();
    void SetBlushColor(float);
};
}

#pragma inline_depth(0)
// FUNCTION: 0x00805AE0
void GUI::GUIPaperdoll::SetBlushColor(float value) {
    unk2B0 = value;
    CharGenMorphConfig* cfg = CharGenMorphConfig::Get();
    unsigned idx = (unsigned)unk2B0;
    typedef std::wstring& (std::wstring::*CopyString)(const std::wstring&);
    CopyString copy = &std::wstring::operator=;
    (static_cast<std::wstring&>(field_0x1E4->colors[5]).*copy)(cfg->colors[idx]);
    if (field_0x1E4->colors[5]._Mysize) {
        std::wstring mml(L"mml_vTintMaskColours");
        std::wstring face(L"FaceM1");
        SetMorphMaterialFloat(&face, &mml, 2, unk2B4);
    } else {
        std::wstring mml(L"mml_vTintMaskColours");
        std::wstring face(L"FaceM1");
        SetMorphMaterialFloat(&face, &mml, 2, 0.0f);
    }
    QueueMorphUpdate();
}


