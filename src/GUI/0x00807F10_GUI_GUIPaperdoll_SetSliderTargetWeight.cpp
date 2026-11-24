#include "ECBase/ECString.h"
#include <windows.h>


namespace GUI {
// keeps its own GUIPaperdoll: C3861 'GetMorphTargetWeight': identifier not found
class GUIPaperdoll {
public:
    float GetMorphTargetWeight(void* name);
    void SetMorphTargetWeight(void* name, float weight, bool add);
    void SetSliderTargetWeight(void* name, float value, bool positive_side, int mesh, bool keep);
};
}

// The morph target's name is the caller's temporary.
static __forceinline void SetTargetWeight(GUI::GUIPaperdoll* doll, const ECBase::ECString& target, float weight, bool add)
{
    doll->SetMorphTargetWeight((void*)&target, weight, add);
}
// The base target takes the named slider's current weight.
static __forceinline void CopyTargetWeight(GUI::GUIPaperdoll* doll, const ECBase::ECString& target, void* name)
{
    doll->SetMorphTargetWeight((void*)&target, doll->GetMorphTargetWeight(name), true);
}

// FUNCTION: 0x00807F10
void GUI::GUIPaperdoll::SetSliderTargetWeight(void* name, float value, bool positive_side, int mesh, bool keep)
{
    if (positive_side) {
        if (value < 0.0f) {
            value = 0.0f;
        }
    }
    else if (value > 0.0f) {
        value = 0.0f;
    }
    else {
        value = -value;
    }

    const wchar_t* s;
    switch (mesh) {
    case 1:
        s = L"UH_UEM_BASa_0";
        break;
    case 2:
        s = L"UH_ULM_BASa_0";
        break;
    default:
        s = L"UH_UHM_BASa_0";
        break;
    }

    if (!keep) {
        CopyTargetWeight(this, s, name);
    }

    SetTargetWeight(this, s, -value, true);
    SetMorphTargetWeight(name, value, false);
}
