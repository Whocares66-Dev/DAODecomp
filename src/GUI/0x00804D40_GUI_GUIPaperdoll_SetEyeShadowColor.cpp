#include <windows.h>
#define __forceinline __declspec(noinline) inline
#pragma optimize("", off)
#define throw(...)
#include "ECBase/ECString.h"
#undef throw
#pragma optimize("", on)
#undef __forceinline

// Keep ECString lifetime and EH cleanup without classifying its inline buffer
// as a local /GS buffer. All string operations use the real ECString API.
struct LocalString {
    int storage[sizeof(ECBase::ECString) / sizeof(int)];
    __forceinline LocalString(const wchar_t* s) { ((ECBase::ECString*)storage)->ECBase::ECString::ECString(s); }
    __forceinline ~LocalString() { ((ECBase::ECString*)storage)->~ECString(); }
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* begin;
    T* end;
    int cap;
    static T s_default;
    __forceinline unsigned size() const { return begin == 0 ? 0 : (unsigned)(end - begin); }
    __forceinline T& operator[](unsigned i) {
        if (begin == 0 || i >= size()) return s_default;
        if (!(i < size())) _invalid_parameter_noinfo();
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
#pragma inline_depth(1) // Inline empty() while keeping string construction out of line.
// FUNCTION: 0x00804D40
void GUI::GUIPaperdoll::SetEyeShadowColor(float value) {
    unk218 = value;
    CharGenMorphConfig* cfg = CharGenMorphConfig::Get();
    unsigned idx = (unsigned)unk218;
    field_0x1E4->colors[4] = cfg->colors[idx];
    if (!field_0x1E4->colors[4].empty()) {
        LocalString mml(L"mml_vTintMaskColours");
        LocalString face(L"FaceM1");
        SetMorphMaterialFloat(&face, &mml, 1, unk21C);
    } else {
        LocalString mml(L"mml_vTintMaskColours");
        LocalString face(L"FaceM1");
        SetMorphMaterialFloat(&face, &mml, 1, 0.0f);
    }
    QueueMorphUpdate();
}
