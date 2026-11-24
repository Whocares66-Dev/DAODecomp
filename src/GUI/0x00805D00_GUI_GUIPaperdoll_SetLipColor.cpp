#include "ECBase/ECString.h"
#include <windows.h>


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
    char pad0[0x1e0];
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
    char pad1[0x2b8 - 0x1e8];
    float unk2B8;
    float unk2BC;

    void SetMorphMaterialFloat(void*, void*, int, float);
    void QueueMorphUpdate();
    void SetLipColor(float);
};
}

// The part and parameter names are the caller's temporaries (AGENTS.md's helper-with-literal rule).
static __forceinline void SetMaterialFloat(GUI::GUIPaperdoll* doll, const ECBase::ECString& part,
                                           const ECBase::ECString& parameter, int component, float value)
{
    doll->SetMorphMaterialFloat((void*)&part, (void*)&parameter, component, value);
}
static __forceinline void SetLipTint(GUI::GUIPaperdoll* doll, const ECBase::ECString& part, const ECBase::ECString& parameter)
{
    doll->SetMorphMaterialFloat((void*)&part, (void*)&parameter, 0, doll->unk2BC);
}

// FUNCTION: 0x00805D00
void GUI::GUIPaperdoll::SetLipColor(float value) {
    unk2B8 = value;
    CharGenMorphConfig* cfg = CharGenMorphConfig::Get();
    unsigned idx = (unsigned)unk2B8;
    field_0x1E4->colors[1] = cfg->colors[idx];
    if (field_0x1E4->colors[1].size()) {
        SetLipTint(this, L"FaceM1", L"mml_vTintMaskColours");
    } else {
        SetMaterialFloat(this, L"FaceM1", L"mml_vTintMaskColours", 0, 0.0f);
    }
    QueueMorphUpdate();
}

