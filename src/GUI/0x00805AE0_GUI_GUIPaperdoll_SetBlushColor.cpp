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

// Own a real ECString in naturally aligned storage. Integer storage preserves
// the original EH-only cookie instead of adding a second /GS buffer cookie.
class LocalECString {
    int storage[sizeof(ECBase::ECString) / sizeof(int)];
    LocalECString(const LocalECString&);
    LocalECString& operator=(const LocalECString&);
public:
    __forceinline LocalECString(const wchar_t* text) {
        reinterpret_cast<ECBase::ECString*>(storage)->ECBase::ECString::ECString(text);
    }
    __forceinline ECBase::ECString* get() {
        return reinterpret_cast<ECBase::ECString*>(storage);
    }
    __forceinline ~LocalECString() {
        reinterpret_cast<ECBase::ECString*>(storage)->~ECString();
    }
};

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

// Inline the string length accessor while retaining the original array checks.
#pragma inline_depth(1)
// FUNCTION: 0x00805AE0
void GUI::GUIPaperdoll::SetBlushColor(float value) {
    unk2B0 = value;
    CharGenMorphConfig* cfg = CharGenMorphConfig::Get();
    unsigned idx = (unsigned)unk2B0;
    field_0x1E4->colors[5] = cfg->colors[idx];
    if (field_0x1E4->colors[5].size()) {
        LocalECString mml(L"mml_vTintMaskColours");
        LocalECString face(L"FaceM1");
        SetMorphMaterialFloat(face.get(), mml.get(), 2, unk2B4);
    } else {
        LocalECString mml(L"mml_vTintMaskColours");
        LocalECString face(L"FaceM1");
        SetMorphMaterialFloat(face.get(), mml.get(), 2, 0.0f);
    }
    QueueMorphUpdate();
}


