#include <windows.h>
#define __forceinline __declspec(noinline) inline
#pragma optimize("", off)
#define throw(...)
#include "ECBase/ECString.h"
#undef throw
#pragma optimize("", on)
#undef __forceinline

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
#pragma inline_depth(0)
// FUNCTION: 0x00804D40
void GUI::GUIPaperdoll::SetEyeShadowColor(float value) {
    unk218 = value;
    CharGenMorphConfig* cfg = CharGenMorphConfig::Get();
    unsigned idx = (unsigned)unk218;
    (static_cast<std::wstring&>(field_0x1E4->colors[4]).*(&std::wstring::operator=))(static_cast<const std::wstring&>(cfg->colors[idx]));
    if (field_0x1E4->colors[4]._Mysize) {
        std::wstring mml(L"mml_vTintMaskColours");
        std::wstring face(L"FaceM1");
        SetMorphMaterialFloat(&face, &mml, 1, unk21C);
    } else {
        std::wstring mml(L"mml_vTintMaskColours");
        std::wstring face(L"FaceM1");
        SetMorphMaterialFloat(&face, &mml, 1, 0.0f);
    }
    QueueMorphUpdate();
}
