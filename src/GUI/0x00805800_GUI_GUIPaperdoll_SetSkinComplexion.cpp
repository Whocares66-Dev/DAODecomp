#include <windows.h>
#define __forceinline __declspec(noinline)
#define throw(...)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef throw
#undef __forceinline
extern "C" void _ReadBarrier();
#pragma intrinsic(_ReadBarrier)

namespace ECBase {
template<class T> class ECDynArray {
public:
    static std::wstring s_default;
};
}

namespace GUI {
class CharGenMorphConfig {
public:
    static void* __cdecl Get();
    char pad0[0x234];
    std::wstring* first;
    std::wstring* last;
};

class GUIPaperdoll {
public:
    char pad0[0x2a8];
    float unk2A8;
    void SetMorphTexture(const std::wstring& part, const std::wstring& parameter, const std::wstring& texture);
    void QueueMorphUpdate();
    void SetSkinComplexion(float value);
};
}

__forceinline wchar_t& SkinCharacter(std::wstring& s, unsigned i) {
    if (i <= s._Mysize) return (s._Myres >= 8 ? s.heap : s.buffer)[i];
    return (s._Myres >= 8 ? s.heap : s.buffer)[s._Mysize];
}

class SkinString : public std::wstring {
public:
    __forceinline SkinString(const wchar_t* s) : std::wstring(s) {}
};

#pragma inline_depth(0)
#pragma strict_gs_check(on)
// FUNCTION: 0x00805800
void GUI::GUIPaperdoll::SetSkinComplexion(float value)
{
    std::wstring* src;
    unk2A8 = value;
    CharGenMorphConfig* cfg = (CharGenMorphConfig*)CharGenMorphConfig::Get();
    unsigned int idx = (unsigned int)unk2A8;
    if (cfg->first) {
        if (idx < static_cast<unsigned>(cfg->last - cfg->first)) {
            _ReadBarrier();
            unsigned words = idx * (sizeof(*src) / sizeof(unsigned));
            src = reinterpret_cast<std::wstring*>(reinterpret_cast<unsigned*>(cfg->first) + words);
        } else src = &ECBase::ECDynArray<ECBase::ECString>::s_default;
    } else src = &ECBase::ECDynArray<ECBase::ECString>::s_default;
    std::wstring copy(*src);
    {
        SetMorphTexture(SkinString(L"FaceM1"), SkinString(L"mml_tDiffuse"), copy);
    }
    if (copy._Mysize > 0) {
        SkinCharacter(copy, copy._Mysize - 1) = L'n';
        SetMorphTexture(SkinString(L"FaceM1"), SkinString(L"mml_tNormalMap"), copy);
    }
    QueueMorphUpdate();
}
