// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR
#include <windows.h>
#include "ECBase/ECString.h"
#include <vector>

// Own a real ECString in aligned word storage. VC8 otherwise treats its inline
// character buffer as a local /GS buffer and changes the original EH-only frame.
class MorphTargetName {
    __declspec(align(4)) int storage[sizeof(ECBase::ECString) / sizeof(int)];
    MorphTargetName(const MorphTargetName&);
    MorphTargetName& operator=(const MorphTargetName&);
public:
    __forceinline MorphTargetName(const wchar_t* text) {
        ((ECBase::ECString*)storage)->ECBase::ECString::ECString(text);
    }
    __forceinline ~MorphTargetName() {
        ((ECBase::ECString*)storage)->ECBase::ECString::~ECString();
    }
    __forceinline operator const ECBase::ECString&() const {
        return *(const ECBase::ECString*)storage;
    }
};

namespace GUI {
namespace HeadPreset {
struct ModelWeight;
}
}

namespace std {
template<> class vector<GUI::HeadPreset::ModelWeight, allocator<GUI::HeadPreset::ModelWeight> > {
public:
    int pad[4];
    vector(unsigned int n);
    void _Tidy();
    ~vector() { _Tidy(); }
    vector& operator=(const vector& other);
};
}

namespace ECBase {
template<class T>
class ECDynArray {
public:
    int pad0; T* first; T* last; T* end;
    static T s_default;
    __forceinline unsigned size() const { return first == 0 ? 0 : last - first; }
    __forceinline T& operator[](unsigned i) {
        if (i < size()) { T* volatile* p = &first; return (*p)[i]; }
        return s_default;
    }
    void* operator=(void* other);
};
}

class CCCreature {
public:
    unsigned char GetGender();
    int GetRacialType();
};

namespace GUI {
class MorphMatParamList {
public:
    MorphMatParamList* operator=(MorphMatParamList* other);
};
class MorphMatVecParamList {
public:
    MorphMatVecParamList* operator=(MorphMatVecParamList* other);
};
class MorphTextureParamList {
public:
    void* operator=(void* other);
};

class GUIPaperdoll {
public:
    char pad0[0x58];
    CCCreature* creature58;
    char pad1[0x1e4 - 0x5c];
    char* field_0x1E4;
    char pad2[0x1f8 - 0x1e8];
    int unk1F8;

    void ApplySliderValues(void* values, bool keep);
    float GetMorphTargetWeight(const ECBase::ECString& name);
    void SetSliderTargetWeight(const ECBase::ECString& name, float value, bool positive_side, int mesh, bool keep);
    void SetMouthHeight(float value);
    void SetLipSize(float value);
    void SetMouthWidth(float value);
    void SetOverbiteUnderbite(float value);
    void SetCheekboneDepth(float value);
    void SetCheekboneWidth(float value);
    void SetCheekShallowFull(float value);
    void SetCheekboneHeight(float value);
    void SetCheekWidth(float value);
    void SetChinHeight(float value);
    void SetChinDepth(float value);
    void SetChinWidth(float value);
    void SetJawWidth(float value);
    void SetBlushColor(float value);
    void SetEyeShadowColor(float value);
    void SetLipColor(float value);
    void SetBeard(float value);
    void SetStubble(float value);
    __forceinline void ClearTarget(const wchar_t* s, int mesh) { ECBase::ECString name(s); SetSliderTargetWeight(name, 0.0f, true, mesh, false); }
    void BuildMorphRecipe(void* recipe);
    static float s_morphWeightThreshold;
};
}

// FUNCTION: 0x00809980
void GUI::GUIPaperdoll::BuildMorphRecipe(void* recipe)
{
    ApplySliderValues(&unk1F8, true);
    const wchar_t* names[18] = {
        L"UH_SHP_01a_0", L"UH_SHP_02a_0", L"UH_CHM_07a_0", L"UH_CHM_08a_0",
        L"UH_CHM_09a_0", L"UHM_CHM_08a_0", L"UEM_CHM_08a_0", L"ULM_CHM_08a_0",
        L"UH_CHM_10a_0", L"UH_CHM_11a_0", L"UHM_CEF_01a_0", L"UEM_CEF_01a_0",
        L"ULM_CEF_01a_0", L"UH_CDM_05a_0", L"UH_CDM_07a_0", L"UH_CHF_05a_0",
        L"UH_JAW_01a_0", L"UH_JAW_11a_0"
    };
    int e4[18] = { 0, 0, 0, 0, 0, 0, 1, 2, 0, 0, 0, 1, 2, 0, 0, 0, 0, 0 };
    std::vector<GUI::HeadPreset::ModelWeight> tmp(0);

    char* pcVar1 = field_0x1E4;
    ECBase::ECDynArray<ECBase::ECString>* strings = (ECBase::ECDynArray<ECBase::ECString>*)pcVar1;
    ECBase::ECString* morphName;
    if (3 < (strings->first == 0 ? 0u : unsigned(strings->last - strings->first))) {
        ECBase::ECString* volatile* p = &strings->first;
        morphName = &(*p)[3];
    } else {
        morphName = &ECBase::ECDynArray<ECBase::ECString>::s_default;
    }

    if (morphName->size() != 0) {
        SetMouthHeight(0.0f);
        SetLipSize(0.0f);
        SetMouthWidth(0.0f);
        SetOverbiteUnderbite(0.0f);
        SetCheekboneDepth(0.0f);
        SetCheekboneWidth(0.0f);
        SetCheekShallowFull(0.0f);
        SetCheekboneHeight(0.0f);
        SetCheekWidth(0.0f);
        SetChinHeight(0.0f);
        SetChinDepth(0.0f);
        SetChinWidth(0.0f);
        SetJawWidth(0.0f);
        unsigned i = 0;
        do {
            const wchar_t* s = names[i];
            float fVar6;
            { MorphTargetName first(s); fVar6 = GetMorphTargetWeight(first); }
            if (s_morphWeightThreshold < fVar6 || fVar6 < -0.001f) {
                MorphTargetName second(s);
                SetSliderTargetWeight(second, 0.0f, true, e4[i], false);
            }
            ++i;
        } while (i < 18);
    }

    unsigned char g = creature58->GetGender();
    if (g == 1) {
        SetBlushColor(0.0f);
        SetEyeShadowColor(0.0f);
        SetLipColor(0.0f);
        if (creature58->GetRacialType() == 2)
            SetStubble(0.0f);
        goto done;
    } else {
        SetBeard(0.0f);
    }
    SetStubble(0.0f);
done:
    pcVar1 = field_0x1E4;
    ((ECBase::ECDynArray<ECBase::ECString>*)recipe)->operator=(pcVar1);
    ((ECBase::ECDynArray<ECBase::ECString>*)((char*)recipe + 0x10))->operator=(pcVar1 + 0x10);
    ((std::vector<GUI::HeadPreset::ModelWeight>*)((char*)recipe + 0x20))->operator=(*(const std::vector<GUI::HeadPreset::ModelWeight>*)(pcVar1 + 0x20));
    ((GUI::MorphMatParamList*)((char*)recipe + 0x30))->operator=((GUI::MorphMatParamList*)(pcVar1 + 0x30));
    ((GUI::MorphMatVecParamList*)((char*)recipe + 0x40))->operator=((GUI::MorphMatVecParamList*)(pcVar1 + 0x40));
    ((GUI::MorphTextureParamList*)((char*)recipe + 0x50))->operator=(pcVar1 + 0x50);
}



