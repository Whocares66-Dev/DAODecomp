#include <windows.h>

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace GUI {
// keeps its own GUIPaperdoll: C3861 'GetMorphTargetWeight': identifier not found
class GUIPaperdoll {
public:
    float GetMorphTargetWeight(void* name);
    void SetMorphTargetWeight(void* name, float weight, bool add);
    void SetSliderTargetWeight(void* name, float value, bool positive_side, int mesh, bool keep);
};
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
        std::wstring local44(s);
        SetMorphTargetWeight(&local44, GetMorphTargetWeight(name), true);
    }

    {
        std::wstring local28(s);
        SetMorphTargetWeight(&local28, -value, true);
    }
    SetMorphTargetWeight(name, value, false);
}
