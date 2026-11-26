#include "MessageRegistry.h"
#include <GUI/GUIPaperdoll.h>
#include "ECBase/ECString.h"
#include "AnimBaseWield.h"
#include "Stub.h"
#include "CCCreature.h"
#include <windows.h>
#include "ECBase/ECString.h" // verified class header (tools/adopt.py)
#include "Gff4/BlockRef.h"
#include "CClientExoApp.h"

namespace SmartData
{
class TokenData
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual unsigned int GetTokenHash(const ECBase::ECString& name);
};

class TokenManager
{
public:
    int pad0;
    TokenData data; // +0x4
    static TokenManager* Get();
    void ClearObject(unsigned int hash);
};
}

namespace GUI
{
}
namespace GUI
{
}

// The token object of that name is cleared: the name is the caller's temporary.
static __forceinline void ClearToken(const ECBase::ECString& name)
{
    SmartData::TokenManager* tm = SmartData::TokenManager::Get();
    tm->ClearObject(tm->data.GetTokenHash(name));
}

class Weapon
{
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void SetEnabledA(int v); // slot 39 (+0x9c)
    virtual void SetEnabledB(int v); // slot 40 (+0xa0)
};

class AnimHolder
{
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual AnimBaseWield* GetAnim();
};

class SmartHolder
{
public:
    char pad0[0x70];
    AnimHolder holder;
};

namespace GUI
{
}
namespace GUI
{
}

namespace GUI
{
}
namespace GUI
{
}

namespace ECBase
{

}

namespace GUI
{
}
namespace GUI
{
}

namespace Gff4
{
}

class SaveGame
{
public:
    void GetPlayerCharCharStruct(void* outHandle);
};

namespace GUI
{
}
namespace GUI
{
}

namespace GUI
{
}
namespace GUI
{
}

// The morph material's part and parameter names are the caller's temporaries (the parameter is built first).
static __forceinline void SetEyebrowWeight(
    GUI::GUIPaperdoll* doll, const ECBase::ECString& part, const ECBase::ECString& parameter, float value)
{
    doll->SetMorphMaterialFloat((void*)&part, (void*)&parameter, (unsigned)doll->field_0x28C, value);
}

// From src/GUI/0x007BD640_GUI_GUIPaperdoll_RegisterMessageHandlers.cpp
// FUNCTION: 0x007BD640
void GUI::GUIPaperdoll::RegisterMessageHandlers()
{
    GUIPaperdoll* self = (GUIPaperdoll*)MessageRegistry::Get();
    self->RegisterHandler_EquipmentChangedMessage();
    self = (GUIPaperdoll*)MessageRegistry::Get();
    self->RegisterHandler_RotatePaperdollLeftMessage();
    self = (GUIPaperdoll*)MessageRegistry::Get();
    self->RegisterHandler_RotatePaperdollRightMessage();
    self = (GUIPaperdoll*)MessageRegistry::Get();
    self->RegisterHandler_RotatePaperdollCameraMessage();
    self = (GUIPaperdoll*)MessageRegistry::Get();
    self->RegisterHandler_SetCameraPresetMessage();
    self = (GUIPaperdoll*)MessageRegistry::Get();
    self->RegisterHandler_UpdatePortraitMessage();
    self = (GUIPaperdoll*)MessageRegistry::Get();
    self->RegisterHandler_CharGenAssignAttributeMessage();
    self = (GUIPaperdoll*)MessageRegistry::Get();
    self->RegisterHandler_CharGenAssignAbilityMessage();
    self = (GUIPaperdoll*)MessageRegistry::Get();
    self->RegisterHandler_LoadSeededCharactersMessage();
    self = (GUIPaperdoll*)MessageRegistry::Get();
    self->RegisterHandler_UpdatePaperDollFromSeededCharacterMessage();
}

// From src/GUI/0x007B21B0_GUI_GUIPaperdoll_UnregisterToken.cpp
// FUNCTION: 0x007B21B0
void GUI::GUIPaperdoll::UnregisterToken()
{
    ClearToken(L"Paperdoll");
}

// From src/GUI/0x007B2D80_GUI_GUIPaperdoll_SetModelParts3And4Flag.cpp
// FUNCTION: 0x007B2D80
void GUI::GUIPaperdoll::SetModelParts3And4Flag(bool flag)
{
    Stub* s = (Stub*)((char*)this + 0x5C);
    int* piVar1 = (int*)s->GetAddress_0xC();
    SmartHolder* o = (SmartHolder*)*piVar1;
    AnimBaseWield* w = o->holder.GetAnim();
    if (w != 0 && (w->flags & 2) != 0) {
        for (int i = 3; i < 5; ++i) {
            Weapon* x = (Weapon*)(w->GetWeapon(i));
            if (x != 0) {
                if (flag)
                    x->SetEnabledA(1);
                else
                    x->SetEnabledB(1);
            }
        }
    }
}

// From src/GUI/0x007B8870_GUI_GUIPaperdoll_RefreshSourceCreature.cpp
// FUNCTION: 0x007B8870
void GUI::GUIPaperdoll::RefreshSourceCreature()
{
    Refresh(unk58, false, false);
}

// From src/GUI/0x007BBFF0_GUI_GUIPaperdoll_SetMode.cpp
// FUNCTION: 0x007BBFF0
void GUI::GUIPaperdoll::SetMode(int mode)
{
    unk140 = mode;
    Setup();
}

// From src/GUI/0x007FDCA0_GUI_GUIPaperdoll_GetRaceGenderIndex.cpp
// FUNCTION: 0x007FDCA0
int GUI::GUIPaperdoll::GetRaceGenderIndex(CCCreature* creature)
{
    switch (creature->GetRacialType()) {
    case 1:
        return (creature->GetGender() != 1) + 2;
    case 2:
        return (creature->GetGender() != 1) + 4;
    default:
        return creature->GetGender() != 1;
    }
}

// From src/GUI/0x007FDCF0_GUI_GUIPaperdoll_GetHeroRaceGenderIndex.cpp
// FUNCTION: 0x007FDCF0
int GUI::GUIPaperdoll::GetHeroRaceGenderIndex()
{
    return GetRaceGenderIndex(unk58);
}

// From src/GUI/0x007FE330_GUI_GUIPaperdoll_GetEyeShapeTargets.cpp
// FUNCTION: 0x007FE330
void GUI::GUIPaperdoll::GetEyeShapeTargets(
    int shape, ECBase::ECString* outFace, ECBase::ECString* outLashes, float* outWeight)
{
    float local_120[24];
    const wchar_t* local_c0[48];

    local_120[0] = 1.0f;
    local_120[1] = 1.0f;
    local_120[2] = 1.0f;
    local_c0[0] = L"UHM_CHM_09a_0";
    local_c0[1] = L"ULM_CHM_09a_0";
    local_120[3] = 0.8f;
    local_c0[2] = L"UHM_CHM_10a_0";
    local_c0[3] = L"ULM_CHM_10a_0";
    local_120[4] = 0.7f;
    local_c0[4] = L"UHM_CHM_11a_0";
    local_120[6] = 0.7f;
    local_c0[5] = L"ULM_CHM_11a_0";
    local_c0[6] = L"UHM_CHM_12a_0";
    local_120[5] = 1.0f;
    local_c0[7] = L"ULM_CHM_12a_0";
    local_c0[8] = L"UHM_CHF_07a_0";
    local_c0[9] = L"ULM_CHF_07a_0";
    local_120[7] = 0.8f;
    local_c0[10] = L"UHM_CHF_08a_0";
    local_c0[11] = L"ULM_CHF_08a_0";
    local_120[8] = 0.6f;
    local_c0[12] = L"UHM_CHF_09a_0";
    local_120[11] = 0.6f;
    local_c0[13] = L"ULM_CHF_09a_0";
    local_120[12] = 0.6f;
    local_c0[14] = L"UHM_CHF_10a_0";
    local_120[14] = 0.6f;
    local_c0[15] = L"ULM_CHF_10a_0";
    local_120[23] = 0.6f;
    local_c0[16] = L"UHM_CDM_02a_0";
    local_c0[17] = L"ULM_CDM_02a_0";
    local_120[9] = 0.8f;
    local_c0[18] = L"UHM_CDM_03a_0";
    local_120[10] = 0.8f;
    local_c0[19] = L"ULM_CDM_03a_0";
    local_120[18] = 0.8f;
    local_c0[20] = L"UHM_CDM_04a_0";
    local_120[21] = 0.8f;
    local_c0[21] = L"ULM_CDM_04a_0";
    local_120[22] = 0.8f;
    local_c0[22] = L"UHM_CDM_05a_0";
    local_c0[23] = L"ULM_CDM_05a_0";
    local_120[13] = 0.7f;
    local_c0[24] = L"UHM_CDF_02a_0";
    local_120[15] = 0.7f;
    local_c0[25] = L"ULM_CDF_02a_0";
    local_120[16] = 0.7f;
    local_c0[26] = L"UHM_CDF_03a_0";
    local_120[17] = 0.7f;
    local_c0[27] = L"ULM_CDF_03a_0";
    local_120[19] = 0.7f;
    local_c0[28] = L"UHM_CDF_04a_0";
    local_120[20] = 0.7f;
    local_c0[29] = L"ULM_CDF_04a_0";
    local_c0[30] = L"UHM_CDF_05a_0";
    local_c0[31] = L"ULM_CDF_05a_0";
    local_c0[32] = L"UHM_CEM_03a_0";
    local_c0[33] = L"ULM_CEM_03a_0";
    local_c0[34] = L"UHM_CEM_04a_0";
    local_c0[35] = L"ULM_CEM_04a_0";
    local_c0[36] = L"UHM_CEM_05a_0";
    local_c0[37] = L"ULM_CEM_05a_0";
    local_c0[38] = L"UHM_CEM_06a_0";
    local_c0[39] = L"ULM_CEM_06a_0";
    local_c0[40] = L"UHM_CEF_02a_0";
    local_c0[41] = L"ULM_CEF_02a_0";
    local_c0[42] = L"UHM_CEF_03a_0";
    local_c0[43] = L"ULM_CEF_03a_0";
    local_c0[44] = L"UHM_CEF_04a_0";
    local_c0[45] = L"ULM_CEF_04a_0";
    local_c0[46] = L"UHM_CEF_05a_0";
    local_c0[47] = L"ULM_CEF_05a_0";

    int iVar1 = GetHeroRaceGenderIndex();
    outFace->Assign(local_c0[(shape + iVar1 * 4) * 2]);

    iVar1 = GetHeroRaceGenderIndex();
    outLashes->Assign(local_c0[(shape + iVar1 * 4) * 2 + 1]);

    iVar1 = GetHeroRaceGenderIndex();
    *outWeight = local_120[shape + iVar1 * 4];
}

// From src/GUI/0x007FE610_GUI_GUIPaperdoll_GetNoseShapeCount.cpp
// FUNCTION: 0x007FE610
int GUI::GUIPaperdoll::GetNoseShapeCount()
{
    int iVar1 = GetHeroRaceGenderIndex();
    switch (iVar1) {
    case 0:
    case 2:
    case 3:
    case 5:
        return 6;
    case 1:
        return 4;
    case 4:
        return 5;
    default:
        return 0;
    }
}

// From src/GUI/0x007FEED0_GUI_GUIPaperdoll_ClearPlayerCharMorph.cpp
// FUNCTION: 0x007FEED0
void GUI::GUIPaperdoll::ClearPlayerCharMorph()
{
    Gff4::BlockRef local_18;
    Gff4::BlockRef local_c;
    g_clientExoApp->saveGame->GetPlayerCharCharStruct(&local_18);
    if (local_18.block != 0) {
        local_18.GetStructFieldRef(&local_c, 0x4236);
        if (local_c.block != 0) {
            local_c.ResizeList(0);
        }
    }
}

// From src/GUI/0x007FEF70_GUI_GUIPaperdoll_GetMouthHeight.cpp
// FUNCTION: 0x007FEF70
float GUI::GUIPaperdoll::GetMouthHeight()
{
    return SliderValueFromWeight(0, unk1F8, false, true);
}

// From src/GUI/0x007FEF90_GUI_GUIPaperdoll_GetLipSize.cpp
// FUNCTION: 0x007FEF90
float GUI::GUIPaperdoll::GetLipSize()
{
    return SliderValueFromWeight(1, unk1FC, false, true);
}

// From src/GUI/0x007FEFB0_GUI_GUIPaperdoll_GetMouthWidth.cpp
// FUNCTION: 0x007FEFB0
float GUI::GUIPaperdoll::GetMouthWidth()
{
    return SliderValueFromWeight(2, mouthWeight, false, true);
}

// From src/GUI/0x007FEFD0_GUI_GUIPaperdoll_GetOverbiteUnderbite.cpp
// FUNCTION: 0x007FEFD0
float GUI::GUIPaperdoll::GetOverbiteUnderbite()
{
    return SliderValueFromWeight(3, unk204, false, true);
}

// From src/GUI/0x007FEFF0_GUI_GUIPaperdoll_GetEyeSpacing.cpp
// FUNCTION: 0x007FEFF0
float GUI::GUIPaperdoll::GetEyeSpacing()
{
    return SliderValueFromWeight(4, unk208, false, true);
}

// From src/GUI/0x007FF010_GUI_GUIPaperdoll_GetEyeHeight.cpp
// FUNCTION: 0x007FF010
float GUI::GUIPaperdoll::GetEyeHeight()
{
    return SliderValueFromWeight(5, unk20C, false, true);
}

// From src/GUI/0x007FF030_GUI_GUIPaperdoll_GetEyeSize.cpp
// FUNCTION: 0x007FF030
float GUI::GUIPaperdoll::GetEyeSize()
{
    return SliderValueFromWeight(6, eyeWeight, false, true);
}

// From src/GUI/0x007FF050_GUI_GUIPaperdoll_GetCheekboneDepth.cpp
// FUNCTION: 0x007FF050
float GUI::GUIPaperdoll::GetCheekboneDepth()
{
    return SliderValueFromWeight(0xb, cheekboneWeight, false, true);
}

// From src/GUI/0x007FF070_GUI_GUIPaperdoll_GetCheekboneWidth.cpp
// FUNCTION: 0x007FF070
float GUI::GUIPaperdoll::GetCheekboneWidth()
{
    return SliderValueFromWeight(0xc, unk228, false, true);
}

// From src/GUI/0x007FF090_GUI_GUIPaperdoll_GetCheekShallowFull.cpp
// FUNCTION: 0x007FF090
float GUI::GUIPaperdoll::GetCheekShallowFull()
{
    return SliderValueFromWeight(0xd, unk22C, true, true);
}

// From src/GUI/0x007FF0B0_GUI_GUIPaperdoll_GetCheekboneHeight.cpp
// FUNCTION: 0x007FF0B0
float GUI::GUIPaperdoll::GetCheekboneHeight()
{
    return SliderValueFromWeight(0xe, unk230, false, true);
}

// From src/GUI/0x007FF0D0_GUI_GUIPaperdoll_GetCheekWidth.cpp
// FUNCTION: 0x007FF0D0
float GUI::GUIPaperdoll::GetCheekWidth()
{
    return SliderValueFromWeight(0xf, unk234, false, true);
}

// From src/GUI/0x007FF0F0_GUI_GUIPaperdoll_GetBrowDepth.cpp
// FUNCTION: 0x007FF0F0
float GUI::GUIPaperdoll::GetBrowDepth()
{
    return SliderValueFromWeight(0x10, browWeight, false, true);
}

// From src/GUI/0x007FF110_GUI_GUIPaperdoll_GetBrowHeight.cpp
// FUNCTION: 0x007FF110
float GUI::GUIPaperdoll::GetBrowHeight()
{
    return SliderValueFromWeight(0x11, unk23C, false, true);
}

// From src/GUI/0x007FF130_GUI_GUIPaperdoll_GetChinHeight.cpp
// FUNCTION: 0x007FF130
float GUI::GUIPaperdoll::GetChinHeight()
{
    return SliderValueFromWeight(0x12, unk240, false, true);
}

// From src/GUI/0x007FF150_GUI_GUIPaperdoll_GetChinDepth.cpp
// FUNCTION: 0x007FF150
float GUI::GUIPaperdoll::GetChinDepth()
{
    return SliderValueFromWeight(0x13, unk244, false, true);
}

// From src/GUI/0x007FF170_GUI_GUIPaperdoll_GetChinWidth.cpp
// FUNCTION: 0x007FF170
float GUI::GUIPaperdoll::GetChinWidth()
{
    return SliderValueFromWeight(0x14, unk248, false, true);
}

// From src/GUI/0x007FF190_GUI_GUIPaperdoll_GetJawWidth.cpp
// FUNCTION: 0x007FF190
float GUI::GUIPaperdoll::GetJawWidth()
{
    return SliderValueFromWeight(0x15, unk24C, false, true);
}

// From src/GUI/0x007FF1B0_GUI_GUIPaperdoll_GetBridgeDepth.cpp
// FUNCTION: 0x007FF1B0
float GUI::GUIPaperdoll::GetBridgeDepth()
{
    return SliderValueFromWeight(0x16, bridgeWeight, false, true);
}

// From src/GUI/0x007FF1D0_GUI_GUIPaperdoll_GetBridgeWidth.cpp
// FUNCTION: 0x007FF1D0
float GUI::GUIPaperdoll::GetBridgeWidth()
{
    return SliderValueFromWeight(0x17, unk254, false, true);
}

// From src/GUI/0x007FF1F0_GUI_GUIPaperdoll_GetNoseHeight.cpp
// FUNCTION: 0x007FF1F0
float GUI::GUIPaperdoll::GetNoseHeight()
{
    return SliderValueFromWeight(0x18, unk258, false, true);
}

// From src/GUI/0x007FF210_GUI_GUIPaperdoll_GetNoseDepth.cpp
// FUNCTION: 0x007FF210
float GUI::GUIPaperdoll::GetNoseDepth()
{
    return SliderValueFromWeight(0x19, unk25C, false, true);
}

// From src/GUI/0x007FF230_GUI_GUIPaperdoll_GetTipWidth.cpp
// FUNCTION: 0x007FF230
float GUI::GUIPaperdoll::GetTipWidth()
{
    return SliderValueFromWeight(0x1a, field260, false, true);
}

// From src/GUI/0x007FF250_GUI_GUIPaperdoll_GetNoseSize.cpp
// FUNCTION: 0x007FF250
float GUI::GUIPaperdoll::GetNoseSize()
{
    return SliderValueFromWeight(0x1b, unk264, false, true);
}

// From src/GUI/0x007FF270_GUI_GUIPaperdoll_GetTipDepth.cpp
// FUNCTION: 0x007FF270
float GUI::GUIPaperdoll::GetTipDepth()
{
    return SliderValueFromWeight(0x1c, tipWeight, false, true);
}

// From src/GUI/0x007FF290_GUI_GUIPaperdoll_GetNostrilWidth.cpp
// FUNCTION: 0x007FF290
float GUI::GUIPaperdoll::GetNostrilWidth()
{
    return SliderValueFromWeight(0x1d, unk26C, false, true);
}

// From src/GUI/0x007FF2B0_GUI_GUIPaperdoll_GetEarHeight.cpp
// FUNCTION: 0x007FF2B0
float GUI::GUIPaperdoll::GetEarHeight()
{
    return SliderValueFromWeight(0x1f, unk274, false, true);
}

// From src/GUI/0x007FF2D0_GUI_GUIPaperdoll_GetEarSize.cpp
// FUNCTION: 0x007FF2D0
float GUI::GUIPaperdoll::GetEarSize()
{
    return SliderValueFromWeight(0x20, unk278, false, false);
}

// From src/GUI/0x007FF2F0_GUI_GUIPaperdoll_GetNeckThickness.cpp
// FUNCTION: 0x007FF2F0
float GUI::GUIPaperdoll::GetNeckThickness()
{
    return SliderValueFromWeight(0x21, unk27C, false, true);
}

// From src/GUI/0x007FF970_GUI_GUIPaperdoll_GetTattooCount.cpp
// FUNCTION: 0x007FF970
int GUI::GUIPaperdoll::GetTattooCount()
{
    int begin = tattooBegin;
    if (begin == 0) {
        return 0;
    }
    return (tattooEnd - begin) >> 5;
}

// From src/GUI/0x00803300_GUI_GUIPaperdoll_SetMouthHeight.cpp
// FUNCTION: 0x00803300
void GUI::GUIPaperdoll::SetMouthHeight(float value)
{
    SliderWeightFromValue(0, &value, false, true);
    mouthHeight = value;
    QueueMorphUpdate();
}

// From src/GUI/0x00803330_GUI_GUIPaperdoll_SetLipSize.cpp
// FUNCTION: 0x00803330
void GUI::GUIPaperdoll::SetLipSize(float value)
{
    SliderWeightFromValue(1, &value, false, true);
    lipSize = value;
    QueueMorphUpdate();
}

// From src/GUI/0x00803360_GUI_GUIPaperdoll_SetMouthWidth.cpp
// FUNCTION: 0x00803360
void GUI::GUIPaperdoll::SetMouthWidth(float value)
{
    SliderWeightFromValue(2, &value, false, true);
    mouthWidth = value;
    QueueMorphUpdate();
}

// From src/GUI/0x00803390_GUI_GUIPaperdoll_SetOverbiteUnderbite.cpp
// FUNCTION: 0x00803390
void GUI::GUIPaperdoll::SetOverbiteUnderbite(float value)
{
    SliderWeightFromValue(3, &value, false, true);
    field_0x204 = value;
    QueueMorphUpdate();
}

// From src/GUI/0x008033C0_GUI_GUIPaperdoll_SetEyeSpacing.cpp
// FUNCTION: 0x008033C0
void GUI::GUIPaperdoll::SetEyeSpacing(float value)
{
    SliderWeightFromValue(4, &value, false, true);
    eyeSpacing = value;
    QueueMorphUpdate();
}

// From src/GUI/0x008033F0_GUI_GUIPaperdoll_SetEyeHeight.cpp
// FUNCTION: 0x008033F0
void GUI::GUIPaperdoll::SetEyeHeight(float value)
{
    SliderWeightFromValue(5, &value, false, true);
    eyeHeight = value;
    QueueMorphUpdate();
}

// From src/GUI/0x00803420_GUI_GUIPaperdoll_SetEyeSize.cpp
// FUNCTION: 0x00803420
void GUI::GUIPaperdoll::SetEyeSize(float value)
{
    SliderWeightFromValue(6, &value, false, true);
    eyeSize = value;
    QueueMorphUpdate();
}

// From src/GUI/0x00803550_GUI_GUIPaperdoll_SetEyeShape.cpp
// FUNCTION: 0x00803550
void GUI::GUIPaperdoll::SetEyeShape(float value)
{
    unk220 = value;
    QueueMorphUpdate();
}

// From src/GUI/0x00803570_GUI_GUIPaperdoll_SetCheekboneDepth.cpp
// FUNCTION: 0x00803570
void GUI::GUIPaperdoll::SetCheekboneDepth(float value)
{
    SliderWeightFromValue(0xb, &value, false, true);
    unk224 = value;
    QueueMorphUpdate();
}

// From src/GUI/0x008035A0_GUI_GUIPaperdoll_SetCheekboneWidth.cpp
// FUNCTION: 0x008035A0
void GUI::GUIPaperdoll::SetCheekboneWidth(float value)
{
    SliderWeightFromValue(0xc, &value, false, true);
    cheekboneWidth = value;
    QueueMorphUpdate();
}

// From src/GUI/0x008035D0_GUI_GUIPaperdoll_SetCheekShallowFull.cpp
// FUNCTION: 0x008035D0
void GUI::GUIPaperdoll::SetCheekShallowFull(float value)
{
    SliderWeightFromValue(0xd, &value, true, true);
    field_0x22C = value;
    QueueMorphUpdate();
}

// From src/GUI/0x00803600_GUI_GUIPaperdoll_SetCheekboneHeight.cpp
// FUNCTION: 0x00803600
void GUI::GUIPaperdoll::SetCheekboneHeight(float value)
{
    SliderWeightFromValue(0xe, &value, false, true);
    cheekboneHeight = value;
    QueueMorphUpdate();
}

// From src/GUI/0x00803630_GUI_GUIPaperdoll_SetCheekWidth.cpp
// FUNCTION: 0x00803630
void GUI::GUIPaperdoll::SetCheekWidth(float value)
{
    SliderWeightFromValue(0xf, &value, false, true);
    unk234 = value;
    QueueMorphUpdate();
}

// From src/GUI/0x00803660_GUI_GUIPaperdoll_SetBrowDepth.cpp
// FUNCTION: 0x00803660
void GUI::GUIPaperdoll::SetBrowDepth(float value)
{
    SliderWeightFromValue(0x10, &value, false, true);
    unk238 = value;
    QueueMorphUpdate();
}

// From src/GUI/0x00803690_GUI_GUIPaperdoll_SetBrowHeight.cpp
// FUNCTION: 0x00803690
void GUI::GUIPaperdoll::SetBrowHeight(float value)
{
    SliderWeightFromValue(0x11, &value, false, true);
    browHeight = value;
    QueueMorphUpdate();
}

// From src/GUI/0x008036C0_GUI_GUIPaperdoll_SetChinHeight.cpp
// FUNCTION: 0x008036C0
void GUI::GUIPaperdoll::SetChinHeight(float value)
{
    SliderWeightFromValue(0x12, &value, false, true);
    chinHeight = value;
    QueueMorphUpdate();
}

// From src/GUI/0x008036F0_GUI_GUIPaperdoll_SetChinDepth.cpp
// FUNCTION: 0x008036F0
void GUI::GUIPaperdoll::SetChinDepth(float value)
{
    SliderWeightFromValue(0x13, &value, false, true);
    chinDepth = value;
    QueueMorphUpdate();
}

// From src/GUI/0x00803720_GUI_GUIPaperdoll_SetChinWidth.cpp
// FUNCTION: 0x00803720
void GUI::GUIPaperdoll::SetChinWidth(float value)
{
    SliderWeightFromValue(0x14, &value, false, true);
    chinWidth = value;
    QueueMorphUpdate();
}

// From src/GUI/0x00803750_GUI_GUIPaperdoll_SetJawWidth.cpp
// FUNCTION: 0x00803750
void GUI::GUIPaperdoll::SetJawWidth(float value)
{
    SliderWeightFromValue(0x15, &value, false, true);
    jawWidth = value;
    QueueMorphUpdate();
}

// From src/GUI/0x00803780_GUI_GUIPaperdoll_SetBridgeDepth.cpp
// FUNCTION: 0x00803780
void GUI::GUIPaperdoll::SetBridgeDepth(float value)
{
    SliderWeightFromValue(0x16, &value, false, true);
    bridgeDepth = value;
    QueueMorphUpdate();
}

// From src/GUI/0x008037B0_GUI_GUIPaperdoll_SetBridgeWidth.cpp
// FUNCTION: 0x008037B0
void GUI::GUIPaperdoll::SetBridgeWidth(float value)
{
    SliderWeightFromValue(0x17, &value, false, true);
    bridgeWidth = value;
    QueueMorphUpdate();
}

// From src/GUI/0x008037E0_GUI_GUIPaperdoll_SetNoseHeight.cpp
// FUNCTION: 0x008037E0
void GUI::GUIPaperdoll::SetNoseHeight(float value)
{
    SliderWeightFromValue(0x18, &value, false, true);
    unk258 = value;
    QueueMorphUpdate();
}

// From src/GUI/0x00803810_GUI_GUIPaperdoll_SetNoseDepth.cpp
// FUNCTION: 0x00803810
void GUI::GUIPaperdoll::SetNoseDepth(float value)
{
    SliderWeightFromValue(0x19, &value, false, true);
    noseDepth = value;
    QueueMorphUpdate();
}

// From src/GUI/0x00803840_GUI_GUIPaperdoll_SetTipWidth.cpp
// FUNCTION: 0x00803840
void GUI::GUIPaperdoll::SetTipWidth(float value)
{
    SliderWeightFromValue(0x1a, &value, false, true);
    tipWidth = value;
    QueueMorphUpdate();
}

// From src/GUI/0x00803870_GUI_GUIPaperdoll_SetNoseSize.cpp
// FUNCTION: 0x00803870
void GUI::GUIPaperdoll::SetNoseSize(float value)
{
    SliderWeightFromValue(0x1b, &value, false, true);
    noseSize = value;
    QueueMorphUpdate();
}

// From src/GUI/0x008038A0_GUI_GUIPaperdoll_SetTipDepth.cpp
// FUNCTION: 0x008038A0
void GUI::GUIPaperdoll::SetTipDepth(float value)
{
    SliderWeightFromValue(0x1c, &value, false, true);
    tipDepth = value;
    QueueMorphUpdate();
}

// From src/GUI/0x008038D0_GUI_GUIPaperdoll_SetNostrilWidth.cpp
// FUNCTION: 0x008038D0
void GUI::GUIPaperdoll::SetNostrilWidth(float value)
{
    SliderWeightFromValue(0x1d, &value, false, true);
    unk26C = value;
    QueueMorphUpdate();
}

// From src/GUI/0x00803900_GUI_GUIPaperdoll_SetNoseShape.cpp
// FUNCTION: 0x00803900
void GUI::GUIPaperdoll::SetNoseShape(float value)
{
    noseShape = value;
    QueueMorphUpdate();
}

// From src/GUI/0x00803920_GUI_GUIPaperdoll_SetEarHeight.cpp
// FUNCTION: 0x00803920
void GUI::GUIPaperdoll::SetEarHeight(float value)
{
    SliderWeightFromValue(0x1f, &value, false, true);
    earHeight = value;
    QueueMorphUpdate();
}

// From src/GUI/0x00803950_GUI_GUIPaperdoll_SetEarSize.cpp
// FUNCTION: 0x00803950
void GUI::GUIPaperdoll::SetEarSize(float value)
{
    SliderWeightFromValue(0x20, &value, false, false);
    unk278 = value;
    QueueMorphUpdate();
}

// From src/GUI/0x00803980_GUI_GUIPaperdoll_SetNeckThickness.cpp
// FUNCTION: 0x00803980
void GUI::GUIPaperdoll::SetNeckThickness(float value)
{
    SliderWeightFromValue(0x21, &value, false, true);
    unk27C = value;
    QueueMorphUpdate();
}

// From src/GUI/0x00803DC0_GUI_GUIPaperdoll_SetEyebrows.cpp
// FUNCTION: 0x00803DC0
void GUI::GUIPaperdoll::SetEyebrows(float value)
{
    if (field_0x28C >= 0.0f) {
        SetEyebrowWeight(this, L"FaceM1", L"g_vFacialHairWeights", 0.0f);
    }
    field_0x28C = value;
    if (value >= 0.0f) {
        SetEyebrowWeight(this, L"FaceM1", L"g_vFacialHairWeights", 1.0f);
    }
    QueueMorphUpdate();
}
