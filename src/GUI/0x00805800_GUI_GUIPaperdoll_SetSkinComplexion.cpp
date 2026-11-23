#include <windows.h>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
extern "C" void _ReadBarrier();
#pragma intrinsic(_ReadBarrier)

namespace ECBase {
template<class T> class ECDynArray {
public:
    static ECBase::ECString s_default;
};
}

namespace GUI {
class CharGenMorphConfig {
public:
    static void* __cdecl Get();
    char pad0[0x234];
    ECBase::ECString* first;
    ECBase::ECString* last;
};

class GUIPaperdoll {
public:
    char pad0[0x2a8];
    float unk2A8;
    void SetMorphTexture(const ECBase::ECString& part, const ECBase::ECString& parameter, const ECBase::ECString& texture);
    void QueueMorphUpdate();
    void SetSkinComplexion(float value);
};
}

// Preserve the original checked access, including its terminator fallback.
__forceinline wchar_t& SkinCharacter(ECBase::ECString& s, unsigned i) {
    if (i <= s.size()) return s[i];
    return s[s.size()];
}

// Inline the wrapper so temporary arguments use their known stack addresses.
class SkinString : public ECBase::ECString {
public:
    __forceinline SkinString(const wchar_t* s) : ECBase::ECString(s) {}
};

#pragma strict_gs_check(on)
// FUNCTION: 0x00805800
void GUI::GUIPaperdoll::SetSkinComplexion(float value)
{
    ECBase::ECString* src;
    unk2A8 = value;
    CharGenMorphConfig* cfg = (CharGenMorphConfig*)CharGenMorphConfig::Get();
    unsigned int idx = (unsigned int)unk2A8;
    if (cfg->first) {
        if (idx < static_cast<unsigned>(cfg->last - cfg->first)) {
            _ReadBarrier();
            unsigned words = idx * (sizeof(*src) / sizeof(unsigned));
            src = reinterpret_cast<ECBase::ECString*>(reinterpret_cast<unsigned*>(cfg->first) + words);
        } else src = &ECBase::ECDynArray<ECBase::ECString>::s_default;
    } else src = &ECBase::ECDynArray<ECBase::ECString>::s_default;
    ECBase::ECString copy(*src);
    {
        SetMorphTexture(SkinString(L"FaceM1"), SkinString(L"mml_tDiffuse"), copy);
    }
    if (copy.size() > 0) {
        SkinCharacter(copy, copy.size() - 1) = L'n';
        SetMorphTexture(SkinString(L"FaceM1"), SkinString(L"mml_tNormalMap"), copy);
    }
    QueueMorphUpdate();
}
