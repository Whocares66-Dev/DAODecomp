// The original translation unit of the object 0x007FDB40..0x0080CFB0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "GUI/GUIPaperdoll.h"
#include "ECResMan/ReadRequest.h"
#include "AnimBase/ModelObject.h"
#include "AnimModelLods.h"
#include "CCParty.h"
#include "CClientExoApp.h"
#include "CRules.h"
#include "GameModeController.h"
#include "Gff4/BlockRef.h"
#include "Gff4/ReadList.h"
#include "Gff4/ReadFloatVector4.h"
#include "Gff4/FieldIds.h"
#include "Game/ScriptConstants.h"
#include "GraphicsStructures/Morph.h"
#include "GraphicsStructures/SceneCamera.h"
#include "GUI/CharGenMorphConfig.h"
#include "GUI/ComposeMorphTask.h"
#include "GUI/GUICharGen.h"
#include "LodManager.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "Renderer/Renderer.h"
#include "SaveGame.h"
#include "WideStringStream.h"
#include "Gff4/FlatListRef.h"
#include "GraphicsStructures/ObjectBlueprint.h"
#include "Renderer/SubmissionQueueProgram.h"
#include "XMLParser2/ExpatApi.h"
#include "XMLParser2/IXMLParser.h"
#include "String/String.h"

Messages::ClassInfo GUI::GUIPaperdoll::s_classInfo = {-1, 0};
const float GUI::GUIPaperdoll::s_morphWeightThreshold = 0.001f;

extern const unsigned int DAT_00AF046C;

template __declspec(noinline) void std::vector<GUI::GUIPaperdoll::TattooEntry>::resize(size_type);
extern template void std::vector<ECBase::ECString>::resize(size_type);

namespace
{
struct CharGenMorphUserData
{
    XML_Parser parser;
    GUI::CharGenMorphConfig *config;
};

} // namespace

static inline int CompareElementName(const ECBase::PoolString &a, const ECBase::PoolString &b)
{
    return String::EqualsNoCase(&a, &b);
}

static inline void PushStr(ECBase::ECDynArray<ECBase::ECString> &arr, const ECBase::ECString &val)
{
    arr.push_back(val);
}

static inline void PushUint(ECBase::ECDynArray<unsigned int> &arr, const unsigned int &val)
{
    arr.push_back(val);
}

// FUNCTION: 0x007FDB40
float GUI::GUIPaperdoll::GetEyeColor()
{
    return sliderValues.eyeColor;
}

// FUNCTION: 0x007FDB50
float GUI::GUIPaperdoll::GetEyeShadowColor()
{
    return sliderValues.eyeShadowColor;
}

// FUNCTION: 0x007FDB60
float GUI::GUIPaperdoll::GetEyeShadowIntensity()
{
    return sliderValues.eyeShadowIntensity;
}

// FUNCTION: 0x007FDB70
float GUI::GUIPaperdoll::GetEyeShape()
{
    return sliderValues.eyeShape;
}

// FUNCTION: 0x007FDB80
float GUI::GUIPaperdoll::GetNoseShape()
{
    return sliderValues.noseShape;
}

// FUNCTION: 0x007FDB90
float GUI::GUIPaperdoll::GetTattoo()
{
    return sliderValues.tattoo;
}

// FUNCTION: 0x007FDBA0
float GUI::GUIPaperdoll::GetTattooColor()
{
    return sliderValues.tattooColor;
}

// FUNCTION: 0x007FDBB0
float GUI::GUIPaperdoll::GetTattooIntensity()
{
    return sliderValues.tattooIntensity;
}

// FUNCTION: 0x007FDBC0
float GUI::GUIPaperdoll::GetEyebrows()
{
    return sliderValues.eyebrows;
}

// FUNCTION: 0x007FDBD0
float GUI::GUIPaperdoll::GetStubble()
{
    return sliderValues.stubble;
}

// FUNCTION: 0x007FDBE0
float GUI::GUIPaperdoll::GetEyebrowColor()
{
    return sliderValues.eyebrowColor;
}

// FUNCTION: 0x007FDBF0
float GUI::GUIPaperdoll::GetHeadPreset()
{
    return sliderValues.headPreset;
}

// FUNCTION: 0x007FDC00
float GUI::GUIPaperdoll::GetHair()
{
    return sliderValues.hair;
}

// FUNCTION: 0x007FDC10
float GUI::GUIPaperdoll::GetBeard()
{
    return sliderValues.beard;
}

// FUNCTION: 0x007FDC20
float GUI::GUIPaperdoll::GetHairColor()
{
    return sliderValues.hairColor;
}

// FUNCTION: 0x007FDC30
float GUI::GUIPaperdoll::GetSkinComplexion()
{
    return sliderValues.skinComplexion;
}

// FUNCTION: 0x007FDC40
float GUI::GUIPaperdoll::GetSkinTone()
{
    return sliderValues.skinTone;
}

// FUNCTION: 0x007FDC50
float GUI::GUIPaperdoll::GetBlushColor()
{
    return sliderValues.blushColor;
}

// FUNCTION: 0x007FDC60
float GUI::GUIPaperdoll::GetBlushIntensity()
{
    return sliderValues.blushIntensity;
}

// FUNCTION: 0x007FDC70
float GUI::GUIPaperdoll::GetLipColor()
{
    return sliderValues.lipColor;
}

// FUNCTION: 0x007FDC80
float GUI::GUIPaperdoll::GetLipIntensity()
{
    return sliderValues.lipIntensity;
}

// FUNCTION: 0x007FDC90
float GUI::GUIPaperdoll::GetPortraitExpressionMax()
{
    return 0.13333334f;
}

// FUNCTION: 0x007FDCA0
int GUI::GUIPaperdoll::GetRaceGenderIndex(CCCreature *creature)
{
    switch (creature->GetRacialType())
    {
    case 1:
        return (creature->GetGender() != ScriptConst::GENDER_MALE) + 2;
    case 2:
        return (creature->GetGender() != ScriptConst::GENDER_MALE) + 4;
    default:
        return creature->GetGender() != ScriptConst::GENDER_MALE;
    }
}

// FUNCTION: 0x007FDCF0
int GUI::GUIPaperdoll::GetHeroRaceGenderIndex()
{
    return GetRaceGenderIndex(sourceCreature);
}

// FUNCTION: 0x007FDD00
void GUI::GUIPaperdoll::GetMorphSliderScales(int id, float *lo, float *hi)
{
    *lo = 1.0f;
    *hi = 1.0f;
    switch (GetHeroRaceGenderIndex())
    {
    case 0:
        switch (id)
        {
        case 33:
            *lo = 1.0f;
            *hi = 0.4f;
            break;
        case 0:
            *lo = 0.8f;
            *hi = 0.8f;
            break;
        case 2:
            *lo = 0.8f;
            *hi = 1.0f;
            break;
        case 4:
            *lo = 0.8f;
            *hi = 1.0f;
            break;
        case 6:
            *lo = 0.5f;
            *hi = 0.3f;
            break;
        case 11:
            *lo = 0.4f;
            *hi = 1.0f;
            break;
        case 12:
            *lo = 0.5f;
            *hi = 0.4f;
            break;
        case 14:
            *lo = 1.0f;
            *hi = 0.5f;
            break;
        case 15:
            *lo = 1.0f;
            *hi = 0.4f;
            break;
        case 17:
            *lo = 1.0f;
            *hi = 0.8f;
            break;
        case 18:
            *lo = 0.8f;
            *hi = 0.8f;
            break;
        case 19:
            *lo = 1.0f;
            *hi = 0.6f;
            break;
        case 20:
            *lo = 0.8f;
            *hi = 1.0f;
            break;
        case 21:
            *lo = 0.6f;
            *hi = 0.4f;
            break;
        case 22:
            *lo = 1.0f;
            *hi = 0.6f;
            break;
        case 23:
            *lo = 0.8f;
            *hi = 1.0f;
            break;
        case 24:
            *lo = 0.5f;
            *hi = 0.6f;
            break;
        case 25:
            *lo = 1.0f;
            *hi = 0.8f;
            break;
        case 26:
            *lo = 0.8f;
            *hi = 1.0f;
            break;
        case 27:
            *lo = 0.4f;
            *hi = 1.0f;
            break;
        case 28:
            *lo = 0.8f;
            *hi = 0.8f;
            break;
        case 29:
            *lo = 0.6f;
            *hi = 0.6f;
            break;
        case 31:
            *lo = 1.0f;
            *hi = 0.6f;
            break;
        case 32:
            *lo = 0.2f;
            *hi = 1.0f;
            break;
        }
        break;
    case 1:
        switch (id)
        {
        case 33:
            *lo = 0.6f;
            *hi = 0.4f;
            break;
        case 0:
            *lo = 0.6f;
            *hi = 0.6f;
            break;
        case 2:
            *lo = 0.6f;
            *hi = 0.6f;
            break;
        case 4:
            *lo = 0.6f;
            *hi = 1.0f;
            break;
        case 6:
            *lo = 0.5f;
            *hi = 0.3f;
            break;
        case 12:
            *lo = 0.5f;
            *hi = 0.4f;
            break;
        case 13:
            *lo = 1.0f;
            *hi = 0.7f;
            break;
        case 14:
            *lo = 1.0f;
            *hi = 0.5f;
            break;
        case 16:
            *lo = 0.8f;
            *hi = 0.8f;
            break;
        case 17:
            *lo = 0.8f;
            *hi = 0.6f;
            break;
        case 18:
            *lo = 0.8f;
            *hi = 0.6f;
            break;
        case 19:
            *lo = 0.6f;
            *hi = 0.6f;
            break;
        case 20:
            *lo = 0.6f;
            *hi = 0.8f;
            break;
        case 21:
            *lo = 0.6f;
            *hi = 0.6f;
            break;
        case 22:
            *lo = 0.6f;
            *hi = 0.6f;
            break;
        case 23:
            *lo = 0.2f;
            *hi = 0.8f;
            break;
        case 24:
            *lo = 0.5f;
            *hi = 0.6f;
            break;
        case 25:
            *lo = 0.6f;
            *hi = 0.6f;
            break;
        case 26:
            *lo = 0.2f;
            *hi = 0.8f;
            break;
        case 27:
            *lo = 0.3f;
            *hi = 0.8f;
            break;
        case 28:
            *lo = 0.6f;
            *hi = 0.8f;
            break;
        case 29:
            *lo = 0.3f;
            *hi = 1.0f;
            break;
        case 31:
            *lo = 0.6f;
            *hi = 1.0f;
            break;
        case 32:
            *lo = 0.2f;
            *hi = 1.0f;
            break;
        }
        break;
    case 2:
        switch (id)
        {
        case 33:
            *lo = 1.0f;
            *hi = 0.4f;
            break;
        case 0:
            *lo = 0.8f;
            *hi = 0.6f;
            break;
        case 6:
            *lo = 0.3f;
            *hi = 0.3f;
            break;
        case 12:
            *lo = 1.0f;
            *hi = 0.4f;
            break;
        case 14:
            *lo = 0.1f;
            *hi = 0.5f;
            break;
        case 21:
            *lo = 1.0f;
            *hi = 0.5f;
            break;
        case 24:
            *lo = 0.6f;
            *hi = 0.8f;
            break;
        }
        break;
    case 3:
        switch (id)
        {
        case 33:
            *lo = 0.6f;
            *hi = 1.0f;
            break;
        case 0:
            *lo = 0.8f;
            *hi = 0.6f;
            break;
        case 2:
            *lo = 0.8f;
            *hi = 1.0f;
            break;
        case 6:
            *lo = 0.6f;
            *hi = 0.3f;
            break;
        case 12:
            *lo = 1.0f;
            *hi = 0.5f;
            break;
        case 14:
            *lo = 1.0f;
            *hi = 0.5f;
            break;
        case 17:
            *lo = 1.0f;
            *hi = 0.6f;
            break;
        case 18:
            *lo = 0.6f;
            *hi = 0.8f;
            break;
        case 21:
            *lo = 0.8f;
            *hi = 0.6f;
            break;
        case 22:
            *lo = 0.6f;
            *hi = 1.0f;
            break;
        case 23:
            *lo = 0.3f;
            *hi = 0.6f;
            break;
        case 24:
            *lo = 0.5f;
            *hi = 0.6f;
            break;
        case 25:
            *lo = 0.6f;
            *hi = 1.0f;
            break;
        case 26:
            *lo = 0.3f;
            *hi = 1.0f;
            break;
        case 27:
            *lo = 0.3f;
            *hi = 1.0f;
            break;
        case 28:
            *lo = 0.6f;
            *hi = 1.0f;
            break;
        case 29:
            *lo = 0.3f;
            *hi = 1.0f;
            break;
        }
        break;
    case 4:
        switch (id)
        {
        case 33:
            *lo = 0.8f;
            *hi = 0.2f;
            break;
        case 0:
            *lo = 0.8f;
            *hi = 0.8f;
            break;
        case 2:
            *lo = 0.7f;
            *hi = 0.6f;
            break;
        case 4:
            *lo = 0.8f;
            *hi = 0.8f;
            break;
        case 6:
            *lo = 0.5f;
            *hi = 0.3f;
            break;
        case 11:
            *lo = 0.4f;
            *hi = 1.0f;
            break;
        case 12:
            *lo = 0.5f;
            *hi = 0.4f;
            break;
        case 14:
            *lo = 1.0f;
            *hi = 0.5f;
            break;
        case 16:
            *lo = 1.0f;
            *hi = 0.8f;
            break;
        case 17:
            *lo = 1.0f;
            *hi = 0.6f;
            break;
        case 18:
            *lo = 0.8f;
            *hi = 0.8f;
            break;
        case 19:
            *lo = 1.0f;
            *hi = 0.6f;
            break;
        case 20:
            *lo = 0.6f;
            *hi = 1.0f;
            break;
        case 21:
            *lo = 0.6f;
            *hi = 0.8f;
            break;
        case 22:
            *lo = 0.6f;
            *hi = 1.0f;
            break;
        case 24:
            *lo = 0.5f;
            *hi = 0.6f;
            break;
        case 25:
            *lo = 0.6f;
            *hi = 0.6f;
            break;
        case 26:
            *lo = 0.5f;
            *hi = 0.8f;
            break;
        case 27:
            *lo = 0.5f;
            *hi = 0.8f;
            break;
        case 28:
            *lo = 0.6f;
            *hi = 0.6f;
            break;
        case 29:
            *lo = 0.4f;
            *hi = 0.6f;
            break;
        case 31:
            *lo = 1.0f;
            *hi = 0.6f;
            break;
        case 32:
            *lo = 0.4f;
            *hi = 1.0f;
            break;
        }
        break;
    case 5:
        switch (id)
        {
        case 33:
            *lo = 0.4f;
            *hi = 0.3f;
            break;
        case 0:
            *lo = 0.6f;
            *hi = 0.6f;
            break;
        case 2:
            *lo = 0.5f;
            *hi = 1.0f;
            break;
        case 4:
            *lo = 0.6f;
            *hi = 0.6f;
            break;
        case 6:
            *lo = 0.5f;
            *hi = 0.3f;
            break;
        case 11:
            *lo = 0.4f;
            *hi = 1.0f;
            break;
        case 12:
            *lo = 0.5f;
            *hi = 0.4f;
            break;
        case 14:
            *lo = 1.0f;
            *hi = 0.5f;
            break;
        case 16:
            *lo = 0.6f;
            *hi = 1.0f;
            break;
        case 17:
            *lo = 1.0f;
            *hi = 0.6f;
            break;
        case 18:
            *lo = 0.6f;
            *hi = 0.6f;
            break;
        case 19:
            *lo = 0.8f;
            *hi = 0.5f;
            break;
        case 20:
            *lo = 0.6f;
            *hi = 0.8f;
            break;
        case 21:
            *lo = 0.6f;
            *hi = 0.6f;
            break;
        case 22:
            *lo = 0.6f;
            *hi = 0.3f;
            break;
        case 23:
            *lo = 0.2f;
            *hi = 0.5f;
            break;
        case 24:
            *lo = 0.5f;
            *hi = 0.4f;
            break;
        case 25:
            *lo = 0.6f;
            *hi = 0.4f;
            break;
        case 26:
            *lo = 0.2f;
            *hi = 1.0f;
            break;
        case 27:
            *lo = 0.3f;
            *hi = 0.6f;
            break;
        case 28:
            *lo = 0.4f;
            *hi = 0.8f;
            break;
        case 29:
            *lo = 0.3f;
            *hi = 0.5f;
            break;
        case 32:
            *lo = 0.4f;
            *hi = 1.0f;
            break;
        }
        break;
    }
}

// FUNCTION: 0x007FE330
void GUI::GUIPaperdoll::GetEyeShapeTargets(int shape, ECBase::ECString *outFace, ECBase::ECString *outLashes,
                                           float *outWeight)
{
    // Four eye shapes per race and gender. Each name pair holds the face and eyelash targets.
    const float weights[6][4] = {
        {1.0f, 1.0f, 1.0f, 0.8f}, {0.7f, 1.0f, 0.7f, 0.8f}, {0.6f, 0.8f, 0.8f, 0.6f},
        {0.6f, 0.7f, 0.6f, 0.7f}, {0.7f, 0.7f, 0.8f, 0.7f}, {0.7f, 0.8f, 0.8f, 0.6f},
    };
    const wchar_t *const names[6][4][2] = {
        {{L"UHM_CHM_09a_0", L"ULM_CHM_09a_0"},
         {L"UHM_CHM_10a_0", L"ULM_CHM_10a_0"},
         {L"UHM_CHM_11a_0", L"ULM_CHM_11a_0"},
         {L"UHM_CHM_12a_0", L"ULM_CHM_12a_0"}},
        {{L"UHM_CHF_07a_0", L"ULM_CHF_07a_0"},
         {L"UHM_CHF_08a_0", L"ULM_CHF_08a_0"},
         {L"UHM_CHF_09a_0", L"ULM_CHF_09a_0"},
         {L"UHM_CHF_10a_0", L"ULM_CHF_10a_0"}},
        {{L"UHM_CDM_02a_0", L"ULM_CDM_02a_0"},
         {L"UHM_CDM_03a_0", L"ULM_CDM_03a_0"},
         {L"UHM_CDM_04a_0", L"ULM_CDM_04a_0"},
         {L"UHM_CDM_05a_0", L"ULM_CDM_05a_0"}},
        {{L"UHM_CDF_02a_0", L"ULM_CDF_02a_0"},
         {L"UHM_CDF_03a_0", L"ULM_CDF_03a_0"},
         {L"UHM_CDF_04a_0", L"ULM_CDF_04a_0"},
         {L"UHM_CDF_05a_0", L"ULM_CDF_05a_0"}},
        {{L"UHM_CEM_03a_0", L"ULM_CEM_03a_0"},
         {L"UHM_CEM_04a_0", L"ULM_CEM_04a_0"},
         {L"UHM_CEM_05a_0", L"ULM_CEM_05a_0"},
         {L"UHM_CEM_06a_0", L"ULM_CEM_06a_0"}},
        {{L"UHM_CEF_02a_0", L"ULM_CEF_02a_0"},
         {L"UHM_CEF_03a_0", L"ULM_CEF_03a_0"},
         {L"UHM_CEF_04a_0", L"ULM_CEF_04a_0"},
         {L"UHM_CEF_05a_0", L"ULM_CEF_05a_0"}},
    };
    outFace->Assign(names[GetHeroRaceGenderIndex()][shape][0]);
    outLashes->Assign(names[GetHeroRaceGenderIndex()][shape][1]);
    *outWeight = weights[GetHeroRaceGenderIndex()][shape];
}

// FUNCTION: 0x007FE610
unsigned int GUI::GUIPaperdoll::GetNoseShapeCount()
{
    switch (GetHeroRaceGenderIndex())
    {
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

// FUNCTION: 0x007FE650
void GUI::GUIPaperdoll::GetNoseShapeTarget(int shape, ECBase::ECString *outName, float *outWeight)
{
    // one row per race/gender (GetHeroRaceGenderIndex), GetNoseShapeCount entries each
    const wchar_t *names[6][6] = {
        {L"UH_CHM_04a_0", L"UH_CHM_02a_0", L"UH_CHM_01a_0", L"UH_CHM_03a_0", L"UH_CHM_05a_0", L"UH_CHM_06a_0"},
        {L"UH_CHF_02a_0", L"UH_CHF_04a_0", L"UH_CHF_01a_0", L"UH_CHF_03a_0"},
        {L"UH_CDM_04a_0", L"UH_CDM_03a_0", L"UH_CDM_08a_0", L"UH_CDM_09a_0", L"UH_CDM_01a_0", L"UH_CDM_02a_0"},
        {L"UH_CDF_06a_0", L"UH_CDF_03a_0", L"UH_CDF_05a_0", L"UH_CDF_01a_0", L"UH_CDF_01a_0", L"UH_CDF_04a_0"},
        {L"UH_CEM_04a_0", L"UH_CEM_03a_0", L"UH_CEM_05a_0", L"UH_CEM_02a_0", L"UH_CEM_01a_0"},
        {L"UH_CEF_03a_0", L"UH_CEF_02a_0", L"UH_CEF_06a_0", L"UH_CEF_01a_0", L"UH_CEF_04a_0", L"UH_CEF_05a_0"},
    };
    float weights[6][6] = {
        {0.8f, 0.8f, 0.8f, 0.8f, 1.0f, 1.0f}, {0.9f, 0.7f, 0.8f, 0.7f},       {0.6f, 0.8f, 0.6f, 0.7f, 1.0f, 0.7f},
        {0.1f, 0.6f, 0.5f, 0.7f, 0.5f, 0.6f}, {0.7f, 0.8f, 0.8f, 0.8f, 0.6f}, {0.6f, 0.7f, 0.7f, 0.8f, 0.8f, 0.8f},
    };
    outName->Assign(names[GetHeroRaceGenderIndex()][shape]);
    *outWeight = weights[GetHeroRaceGenderIndex()][shape];
}

// FUNCTION: 0x007FE900
float GUI::GUIPaperdoll::GetPortraitLookUpDown()
{
    return paperCreature.Get()->portraitProperties.Get()->pitch;
}

// FUNCTION: 0x007FE920
float GUI::GUIPaperdoll::GetPortraitTurnLeftRight()
{
    return paperCreature.Get()->portraitProperties.Get()->yaw;
}

// FUNCTION: 0x007FE940
float GUI::GUIPaperdoll::GetPortraitCameraDistance()
{
    return paperCreature.Get()->portraitProperties.Get()->distance;
}

// FUNCTION: 0x007FE960
float GUI::GUIPaperdoll::GetPortraitMoveLeftRight()
{
    return paperCreature.Get()->portraitProperties.Get()->horizontalOffset;
}

// FUNCTION: 0x007FE980
float GUI::GUIPaperdoll::GetPortraitMoveUpDown()
{
    return paperCreature.Get()->portraitProperties.Get()->verticalOffset;
}

// FUNCTION: 0x007FE9A0
float GUI::GUIPaperdoll::GetPortraitBackground()
{
    return paperCreature.Get()->portraitProperties.Get()->portraitTint.Get();
}

// FUNCTION: 0x007FE9C0
float GUI::GUIPaperdoll::GetPortraitExpression()
{
    return paperCreature.Get()->portraitProperties.Get()->expressionTime;
}

// FUNCTION: 0x007FE9E0
float GUI::GUIPaperdoll::SliderValueFromWeight(int id, float weight, bool invert, bool isSigned)
{
    float lo, hi;
    GetMorphSliderScales(id, &lo, &hi);
    if (isSigned)
    {
        if (weight < -0.001f)
        {
            if (invert)
                weight = lo - weight;
            return weight / lo < -1.0 ? -1.0 : weight / lo;
        }
        if (weight > s_morphWeightThreshold)
        {
            if (invert)
                weight = hi - weight;
            return weight / hi > 1.0 ? 1.0 : weight / hi;
        }
        return invert ? 1.0f : 0.0f;
    }
    if (lo + hi < s_morphWeightThreshold)
    {
        return invert ? 1.0f : 0.0f;
    }
    double q = (weight + lo) / (lo + hi);
    float v = invert ? 1.0 - (q + q) : (q + q) - 1.0;
    float c = -1.0 > v ? -1.0f : v;
    float r;
    if (1.0 < c)
        r = 1.0f;
    else
        r = -1.0 > v ? -1.0f : v;
    return r;
}

// FUNCTION: 0x007FEBB0
void GUI::GUIPaperdoll::SliderWeightFromValue(int id, float *value, bool invert, bool isSigned)
{
    float lo, hi;
    GetMorphSliderScales(id, &lo, &hi);
    if (isSigned)
    {
        if (*value < 0.0f)
        {
            *value = lo * *value;
            if (invert)
                *value = lo - *value;
        }
        else
        {
            *value = hi * *value;
            if (invert)
                *value = hi - *value;
        }
        return;
    }
    if (invert)
    {
        *value = hi - (*value + 1.0) * 0.5 * (lo + hi);
        return;
    }
    *value = (*value + 1.0) * 0.5 * (lo + hi) - lo;
}

// FUNCTION: 0x007FEC70 std::make_pair<ECBase::ECString,unsigned int>

// FUNCTION: 0x007FECF0
void GUI::GUIPaperdoll::SavePortraitSettingsToPlayerChar()
{
    if (paperCreature.Get() == 0)
        return;
    Gff4::BlockRef local = g_clientExoApp->saveGame->GetPlayerCharCharStruct();
    if (local.block == 0)
        return;
    if (local.HasField(Gff4::FieldId::SavegamePlayerPortraitPitch))
    {
        PortraitProperties *q = paperCreature.Get()->portraitProperties.Get();
        local.SetFloat(Gff4::FieldId::SavegamePlayerPortraitPitch, q->pitch);
    }
    if (local.HasField(Gff4::FieldId::SavegamePlayerPortraitYaw))
    {
        PortraitProperties *q = paperCreature.Get()->portraitProperties.Get();
        local.SetFloat(Gff4::FieldId::SavegamePlayerPortraitYaw, q->yaw);
    }
    if (local.HasField(Gff4::FieldId::SavegamePlayerPortraitDistance))
    {
        PortraitProperties *q = paperCreature.Get()->portraitProperties.Get();
        local.SetFloat(Gff4::FieldId::SavegamePlayerPortraitDistance, q->distance);
    }
    if (local.HasField(Gff4::FieldId::SavegamePlayerPortraitPositionH))
    {
        PortraitProperties *q = paperCreature.Get()->portraitProperties.Get();
        local.SetFloat(Gff4::FieldId::SavegamePlayerPortraitPositionH, q->horizontalOffset);
    }
    if (local.HasField(Gff4::FieldId::SavegamePlayerPortraitPositionV))
    {
        PortraitProperties *q = paperCreature.Get()->portraitProperties.Get();
        local.SetFloat(Gff4::FieldId::SavegamePlayerPortraitPositionV, q->verticalOffset);
    }
    if (local.HasField(Gff4::FieldId::SavegamePlayerPortraitTint))
    {
        local.SetFloat(Gff4::FieldId::SavegamePlayerPortraitTint,
                       paperCreature.Get()->portraitProperties.Get()->portraitTint.Get());
    }
    if (local.HasField(Gff4::FieldId::SavegamePlayerPortraitExpression))
    {
        PortraitProperties *q = paperCreature.Get()->portraitProperties.Get();
        local.SetFloat(Gff4::FieldId::SavegamePlayerPortraitExpression, q->expressionTime);
    }
}

// FUNCTION: 0x007FEED0
void GUI::GUIPaperdoll::ClearPlayerCharMorph()
{
    Gff4::BlockRef player = g_clientExoApp->saveGame->GetPlayerCharCharStruct();
    Gff4::BlockRef morph;
    if (player.block != 0)
    {
        player.GetStructFieldRef(&morph, Gff4::FieldId::SavegamePlayerMorph);
        if (morph.block != 0)
        {
            morph.ResizeList(0);
        }
    }
}

namespace GUI
{
// FUNCTION: 0x007FEF20
bool __fastcall HasSavedPlayerMorph(GUIPaperdoll *)
{
    Gff4::BlockRef player = g_clientExoApp->saveGame->GetPlayerCharCharStruct();
    if (!player.block)
        return false;
    Gff4::BlockRef morph;
    player.GetStructFieldRef(&morph, Gff4::FieldId::SavegamePlayerMorph);
    if (!morph.block)
        return false;
    unsigned int count = morph.GetListCount();
    return count ? true : false;
}

} // namespace GUI

// FUNCTION: 0x007FEF70
float GUI::GUIPaperdoll::GetMouthHeight()
{
    return SliderValueFromWeight(0, sliderValues.mouthHeight, false, true);
}

// FUNCTION: 0x007FEF90
float GUI::GUIPaperdoll::GetLipSize()
{
    return SliderValueFromWeight(1, sliderValues.lipSize, false, true);
}

// FUNCTION: 0x007FEFB0
float GUI::GUIPaperdoll::GetMouthWidth()
{
    return SliderValueFromWeight(2, sliderValues.mouthWidth, false, true);
}

// FUNCTION: 0x007FEFD0
float GUI::GUIPaperdoll::GetOverbiteUnderbite()
{
    return SliderValueFromWeight(3, sliderValues.overbiteUnderbite, false, true);
}

// FUNCTION: 0x007FEFF0
float GUI::GUIPaperdoll::GetEyeSpacing()
{
    return SliderValueFromWeight(4, sliderValues.eyeSpacing, false, true);
}

// FUNCTION: 0x007FF010
float GUI::GUIPaperdoll::GetEyeHeight()
{
    return SliderValueFromWeight(5, sliderValues.eyeHeight, false, true);
}

// FUNCTION: 0x007FF030
float GUI::GUIPaperdoll::GetEyeSize()
{
    return SliderValueFromWeight(6, sliderValues.eyeSize, false, true);
}

// FUNCTION: 0x007FF050
float GUI::GUIPaperdoll::GetCheekboneDepth()
{
    return SliderValueFromWeight(0xb, sliderValues.cheekboneDepth, false, true);
}

// FUNCTION: 0x007FF070
float GUI::GUIPaperdoll::GetCheekboneWidth()
{
    return SliderValueFromWeight(0xc, sliderValues.cheekboneWidth, false, true);
}

// FUNCTION: 0x007FF090
float GUI::GUIPaperdoll::GetCheekShallowFull()
{
    return SliderValueFromWeight(0xd, sliderValues.cheekShallowFull, true, true);
}

// FUNCTION: 0x007FF0B0
float GUI::GUIPaperdoll::GetCheekboneHeight()
{
    return SliderValueFromWeight(0xe, sliderValues.cheekboneHeight, false, true);
}

// FUNCTION: 0x007FF0D0
float GUI::GUIPaperdoll::GetCheekWidth()
{
    return SliderValueFromWeight(0xf, sliderValues.cheekWidth, false, true);
}

// FUNCTION: 0x007FF0F0
float GUI::GUIPaperdoll::GetBrowDepth()
{
    return SliderValueFromWeight(0x10, sliderValues.browDepth, false, true);
}

// FUNCTION: 0x007FF110
float GUI::GUIPaperdoll::GetBrowHeight()
{
    return SliderValueFromWeight(0x11, sliderValues.browHeight, false, true);
}

// FUNCTION: 0x007FF130
float GUI::GUIPaperdoll::GetChinHeight()
{
    return SliderValueFromWeight(0x12, sliderValues.chinHeight, false, true);
}

// FUNCTION: 0x007FF150
float GUI::GUIPaperdoll::GetChinDepth()
{
    return SliderValueFromWeight(0x13, sliderValues.chinDepth, false, true);
}

// FUNCTION: 0x007FF170
float GUI::GUIPaperdoll::GetChinWidth()
{
    return SliderValueFromWeight(0x14, sliderValues.chinWidth, false, true);
}

// FUNCTION: 0x007FF190
float GUI::GUIPaperdoll::GetJawWidth()
{
    return SliderValueFromWeight(0x15, sliderValues.jawWidth, false, true);
}

// FUNCTION: 0x007FF1B0
float GUI::GUIPaperdoll::GetBridgeDepth()
{
    return SliderValueFromWeight(0x16, sliderValues.bridgeDepth, false, true);
}

// FUNCTION: 0x007FF1D0
float GUI::GUIPaperdoll::GetBridgeWidth()
{
    return SliderValueFromWeight(0x17, sliderValues.bridgeWidth, false, true);
}

// FUNCTION: 0x007FF1F0
float GUI::GUIPaperdoll::GetNoseHeight()
{
    return SliderValueFromWeight(0x18, sliderValues.noseHeight, false, true);
}

// FUNCTION: 0x007FF210
float GUI::GUIPaperdoll::GetNoseDepth()
{
    return SliderValueFromWeight(0x19, sliderValues.noseDepth, false, true);
}

// FUNCTION: 0x007FF230
float GUI::GUIPaperdoll::GetTipWidth()
{
    return SliderValueFromWeight(0x1a, sliderValues.tipWidth, false, true);
}

// FUNCTION: 0x007FF250
float GUI::GUIPaperdoll::GetNoseSize()
{
    return SliderValueFromWeight(0x1b, sliderValues.noseSize, false, true);
}

// FUNCTION: 0x007FF270
float GUI::GUIPaperdoll::GetTipDepth()
{
    return SliderValueFromWeight(0x1c, sliderValues.tipDepth, false, true);
}

// FUNCTION: 0x007FF290
float GUI::GUIPaperdoll::GetNostrilWidth()
{
    return SliderValueFromWeight(0x1d, sliderValues.nostrilWidth, false, true);
}

// FUNCTION: 0x007FF2B0
float GUI::GUIPaperdoll::GetEarHeight()
{
    return SliderValueFromWeight(0x1f, sliderValues.earHeight, false, true);
}

// FUNCTION: 0x007FF2D0
float GUI::GUIPaperdoll::GetEarSize()
{
    return SliderValueFromWeight(0x20, sliderValues.earSize, false, false);
}

// FUNCTION: 0x007FF2F0
float GUI::GUIPaperdoll::GetNeckThickness()
{
    return SliderValueFromWeight(0x21, sliderValues.neckThickness, false, true);
}

// FUNCTION: 0x007FF310
void GUI::GUIPaperdoll::SetPortraitLookUpDown(float value)
{
    (*paperCreature.Get()->portraitProperties.GetValueAddress())->pitch = value;
    paperCreature.Get()->RenderPortrait();
}

// FUNCTION: 0x007FF350
void GUI::GUIPaperdoll::SetPortraitTurnLeftRight(float value)
{
    (*paperCreature.Get()->portraitProperties.GetValueAddress())->yaw = value;
    paperCreature.Get()->RenderPortrait();
}

// FUNCTION: 0x007FF390
void GUI::GUIPaperdoll::SetPortraitCameraDistance(float value)
{
    (*paperCreature.Get()->portraitProperties.GetValueAddress())->distance = value;
    paperCreature.Get()->RenderPortrait();
}

// FUNCTION: 0x007FF3D0
void GUI::GUIPaperdoll::SetPortraitMoveLeftRight(float value)
{
    (*paperCreature.Get()->portraitProperties.GetValueAddress())->horizontalOffset = value;
    paperCreature.Get()->RenderPortrait();
}

// FUNCTION: 0x007FF410
void GUI::GUIPaperdoll::SetPortraitMoveUpDown(float value)
{
    (*paperCreature.Get()->portraitProperties.GetValueAddress())->verticalOffset = value;
    paperCreature.Get()->RenderPortrait();
}

// FUNCTION: 0x007FF450
void GUI::GUIPaperdoll::SetPortraitBackground(float value)
{
    (*paperCreature.Get()->portraitProperties.GetValueAddress())->portraitTint.Set(value);

    if (g_clientExoApp->GetParty() != 0)
    {
        unsigned int hero = g_clientExoApp->GetParty()->GetHero();
        CCCreature *cr = g_clientExoApp->GetCreatureById(hero);
        if (cr != 0)
        {
            if (cr->portraitProperties.Get() != 0)
            {
                (*cr->portraitProperties.GetValueAddress())->portraitTint.Set(value);
            }
        }
    }
}

// FUNCTION: 0x007FF4E0
void GUI::GUIPaperdoll::SetPortraitExpression(float value)
{
    (*paperCreature.Get()->portraitProperties.GetValueAddress())->expressionTime = value;
    paperCreature.Get()->RenderPortrait();
}

// FUNCTION: 0x007FF570
int GUI::GUIPaperdoll::FindMorphTarget(const ECBase::ECString &name)
{
    for (unsigned i = 0; i < morphRecipe->weights.size(); ++i)
    {
        ECBase::ECString &target = morphRecipe->weights[i].handle.Get()->name;
        if (target.EqualsNoCase(name))
            return i;
    }
    return -1;
}

// FUNCTION: 0x007FF610
float GUI::GUIPaperdoll::GetMorphTargetWeight(const ECBase::ECString &name)
{
    int idx = FindMorphTarget(name);
    if (idx < 0)
        return 0.0f;
    HeadPreset *h = morphRecipe;
    return h->weights[idx].weight;
}

// FUNCTION: 0x007FF680
int GUI::GUIPaperdoll::FindMorphTexture(const ECBase::ECString &part, const ECBase::ECString &parameter)
{
    for (unsigned i = 0; i < morphRecipe->textures.size(); ++i)
    {
        if (morphRecipe->textures[i].part.EqualsNoCase(part) &&
            morphRecipe->textures[i].parameter.EqualsNoCase(parameter))
            return i;
    }
    return -1;
}

// FUNCTION: 0x007FF760
int GUI::GUIPaperdoll::FindMorphMaterialParam(const ECBase::ECString &material, const ECBase::ECString &parameter,
                                              int index)
{
    for (unsigned i = 0; i < morphRecipe->values.size(); ++i)
    {
        if (morphRecipe->values[i].name.EqualsNoCase(material) &&
            morphRecipe->values[i].value.EqualsNoCase(parameter) && morphRecipe->values[i].component == index)
            return i;
    }
    return -1;
}

// FUNCTION: 0x007FF840
int GUI::GUIPaperdoll::FindMorphMaterialVectorParam(const ECBase::ECString &material, const ECBase::ECString &parameter,
                                                    int index)
{
    for (unsigned i = 0; i < morphRecipe->materials.size(); ++i)
    {
        if (morphRecipe->materials[i].material.EqualsNoCase(material) &&
            morphRecipe->materials[i].parameter.EqualsNoCase(parameter) && morphRecipe->materials[i].component == index)
            return i;
    }
    return -1;
}

// FUNCTION: 0x007FF970
unsigned int GUI::GUIPaperdoll::GetTattooCount()
{
    return tattoos.size();
}

// FUNCTION: 0x007FF990
void GUI::CharGenMorphConfig::HandleEndElement(const wchar_t *)
{
    const unsigned int count = ptrs0.size();
    if (count > 0)
    {
        ptrs0.pop_back();
    }
}

// FUNCTION: 0x007FFA60
void __cdecl GUI::CharGenMorphConfig::EndElementCallback(void *userData, const wchar_t *name)
{
    CharGenMorphUserData *data = static_cast<CharGenMorphUserData *>(userData);
    data->config->HandleEndElement(name);
}

// FUNCTION: 0x007FFB70
float GUI::GUIPaperdoll::GetListIndex(const ECBase::ECString &name, ECBase::ECDynArray<ECBase::ECString> list)
{
    unsigned int idx = list.IndexOf(name);
    if (idx == 0xffffffff)
    {
        return 0.0f;
    }
    return idx;
}

// FUNCTION: 0x007FFC10
GUI::CharGenMorphConfig::~CharGenMorphConfig()
{
}

// File-local helper in CharGenMorphConfig.cpp (called directly by
// GUI::CharGenMorphConfig::HandleElement 0x00800B20). Non-address-taken
// internal linkage enables VC8's intra-TU parameter-homing optimization.
// FUNCTION: 0x007FFD70
static const wchar_t *__cdecl LookupKeyword(const wchar_t **atts, int count, const wchar_t *key)
{
    for (int i = 0; i < count; ++i)
    {
        const wchar_t *name = atts[i * 2];
        if (name && CompareElementName(key, name) == 0)
        {
            return atts[i * 2 + 1];
        }
    }

    return 0;
}

namespace GUI
{
// FUNCTION: 0x008005C0 std::vector<GUI::GUIPaperdoll::SliderEntry>::insert

// FUNCTION: 0x00800670
void ComposeMorphTask::ReloadPartModel(GraphicsStructures::Object **model,
                                       ECBase::ECDynArray<ECBase::ECString> *partNames,
                                       ECBase::ECDynArray<ECBase::ECString> *storedPartNames)
{
    bool changed = false;
    if (*model != 0)
    {
        if (storedPartNames->InlineSize() == partNames->InlineSize())
        {
            for (unsigned int index = 0; index < partNames->size(); ++index)
            {
                if (partNames->At(index)->operator!=(storedPartNames->At(index)))
                {
                    changed = true;
                    break;
                }
            }
        }
        else
        {
            changed = true;
        }
    }
    else
    {
        changed = true;
    }
    GraphicsStructures::GraphicsStructuresManager *mgr = GraphicsStructures::GetManager();
    if (changed)
    {
        delete *model;
        *model = Animation::ModelObject(mgr->CreateMergeObject(partNames, L"", -1, -1, 0));
        *storedPartNames = *partNames;
    }
}

} // namespace GUI

// FUNCTION: 0x008007C0 ECBase::ECDynArray<GUI::HeadPreset::MaterialValue>::operator=

// FUNCTION: 0x008007E0 ECBase::ECDynArray<GUI::HeadPreset::MaterialVector>::operator=

// FUNCTION: 0x00800800 ECBase::ECDynArray<GUI::HeadPreset::Texture>::operator=

// FUNCTION: 0x00800A80 std::vector<GUI::GUIPaperdoll::SliderEntry>::push_back

// FUNCTION: 0x00800B20
void GUI::CharGenMorphConfig::HandleElement(const wchar_t *name, const wchar_t **atts, int count)
{
    unsigned int prevSize = ptrs0.size();

    if (CompareElementName(name, L"resource") == 0)
    {
        if (ptrs0.size() > 0 &&
            ((*ptrs0.rbegin() >= 8 && *ptrs0.rbegin() <= 0x15) || (*ptrs0.rbegin() >= 0 && *ptrs0.rbegin() <= 5)))
        {
            ptrs0.push_back(7);
        }
    }
    else if (CompareElementName(name, L"human_male") == 0)
    {
        if (ptrs0.size() > 0 && *ptrs0.rbegin() >= 8 && *ptrs0.rbegin() <= 0x15)
        {
            ptrs0.push_back(0);
        }
    }
    else if (CompareElementName(name, L"human_female") == 0)
    {
        if (ptrs0.size() > 0 && *ptrs0.rbegin() >= 8 && *ptrs0.rbegin() <= 0x15)
        {
            ptrs0.push_back(1);
        }
    }
    else if (CompareElementName(name, L"dwarf_male") == 0)
    {
        if (ptrs0.size() > 0 && *ptrs0.rbegin() >= 8 && *ptrs0.rbegin() <= 0x15)
        {
            ptrs0.push_back(2);
        }
    }
    else if (CompareElementName(name, L"dwarf_female") == 0)
    {
        if (ptrs0.size() > 0 && *ptrs0.rbegin() >= 8 && *ptrs0.rbegin() <= 0x15)
        {
            ptrs0.push_back(3);
        }
    }
    else if (CompareElementName(name, L"elf_male") == 0)
    {
        if (ptrs0.size() > 0 && *ptrs0.rbegin() >= 8 && *ptrs0.rbegin() <= 0x15)
        {
            ptrs0.push_back(4);
        }
    }
    else if (CompareElementName(name, L"elf_female") == 0)
    {
        if (ptrs0.size() > 0 && *ptrs0.rbegin() >= 8 && *ptrs0.rbegin() <= 0x15)
        {
            ptrs0.push_back(5);
        }
    }
    else if (CompareElementName(name, L"skins") == 0)
    {
        if (ptrs0.size() > 0 && *ptrs0.rbegin() == 6)
        {
            ptrs0.push_back(0x15);
        }
    }
    else if (CompareElementName(name, L"tattoos") == 0)
    {
        if (ptrs0.size() > 0 && *ptrs0.rbegin() == 6)
        {
            ptrs0.push_back(0x14);
        }
    }
    else if (CompareElementName(name, L"tattoo_colors") == 0)
    {
        if (ptrs0.size() > 0 && *ptrs0.rbegin() == 6)
        {
            ptrs0.push_back(0x13);
        }
    }
    else if (CompareElementName(name, L"crew_cut_colors") == 0)
    {
        if (ptrs0.size() > 0 && *ptrs0.rbegin() == 6)
        {
            ptrs0.push_back(0x12);
        }
    }
    else if (CompareElementName(name, L"brow_stubble_colors") == 0)
    {
        if (ptrs0.size() > 0 && *ptrs0.rbegin() == 6)
        {
            ptrs0.push_back(0x11);
        }
    }
    else if (CompareElementName(name, L"lip_makeup_colors") == 0)
    {
        if (ptrs0.size() > 0 && *ptrs0.rbegin() == 6)
        {
            ptrs0.push_back(0x10);
        }
    }
    else if (CompareElementName(name, L"blush_makeup_colors") == 0)
    {
        if (ptrs0.size() > 0 && *ptrs0.rbegin() == 6)
        {
            ptrs0.push_back(0x0f);
        }
    }
    else if (CompareElementName(name, L"eyes_makeup_colors") == 0)
    {
        if (ptrs0.size() > 0 && *ptrs0.rbegin() == 6)
        {
            ptrs0.push_back(0x0e);
        }
    }
    else if (CompareElementName(name, L"eyes_colors") == 0)
    {
        if (ptrs0.size() > 0 && *ptrs0.rbegin() == 6)
        {
            ptrs0.push_back(0x0d);
        }
    }
    else if (CompareElementName(name, L"skin_colors") == 0)
    {
        if (ptrs0.size() > 0 && *ptrs0.rbegin() == 6)
        {
            ptrs0.push_back(0x0c);
        }
    }
    else if (CompareElementName(name, L"hair_colors") == 0)
    {
        if (ptrs0.size() > 0 && *ptrs0.rbegin() == 6)
        {
            ptrs0.push_back(0x0b);
        }
    }
    else if (CompareElementName(name, L"beards") == 0)
    {
        if (ptrs0.size() > 0 && *ptrs0.rbegin() == 6)
        {
            ptrs0.push_back(10);
        }
    }
    else if (CompareElementName(name, L"hairs") == 0)
    {
        if (ptrs0.size() > 0 && *ptrs0.rbegin() == 6)
        {
            ptrs0.push_back(9);
        }
    }
    else if (CompareElementName(name, L"heads") == 0)
    {
        if (ptrs0.size() > 0 && *ptrs0.rbegin() == 6)
        {
            ptrs0.push_back(8);
        }
    }

    if (CompareElementName(name, L"morph_config") == 0)
    {
        if (ptrs0.size() == 0)
        {
            ptrs0.push_back(6);
        }
    }

    if (prevSize == ptrs0.size())
    {
        ptrs0.push_back(0x16);
    }

    if (*ptrs0.rbegin() == 7)
    {
        const wchar_t *nameAttr = LookupKeyword(atts, count, L"name");
        if (nameAttr != 0)
        {
            switch (*(ptrs0.rbegin() + 1))
            {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
                switch (*(ptrs0.rbegin() + 2))
                {
                case 10:
                    PushStr(beards[*(ptrs0.rbegin() + 1)], nameAttr);
                    break;
                case 9: {
                    const wchar_t *cutAttr = LookupKeyword(atts, count, L"cut");
                    ECBase::ECString cutStr(cutAttr);
                    if (cutStr.size() == 0)
                    {
                        PushStr(list70[*(ptrs0.rbegin() + 1)], nameAttr);
                    }
                    else
                    {
                        for (unsigned int i = 0; i < cutStr.size(); ++i)
                        {
                            if (cutStr._Ptr_at_clamped(i) >= L'0' && cutStr._Ptr_at_clamped(i) <= L'4')
                            {
                                PushStr(list70[*(ptrs0.rbegin() + 1)], nameAttr);
                                PushUint(listD0[*(ptrs0.rbegin() + 1)], cutStr._Ptr_at_clamped(i) - L'0');
                            }
                        }
                    }
                    break;
                }
                case 8:
                    PushStr(headPresets[*(ptrs0.rbegin() + 1)], nameAttr);
                    break;
                }
                break;
            case 0x0b:
                hairColors.push_back(nameAttr);
                break;
            case 0x0c:
                skinTones.push_back(nameAttr);
                break;
            case 0x0d:
                eyeColors.push_back(nameAttr);
                break;
            case 0x0e:
                eyeShadowColors.push_back(nameAttr);
                break;
            case 0x0f:
                blushColors.push_back(nameAttr);
                break;
            case 0x10:
                lipColors.push_back(nameAttr);
                break;
            case 0x11:
                eyebrowColors.push_back(nameAttr);
                break;
            case 0x12:
                beardColors.push_back(nameAttr);
                break;
            case 0x13:
                tattooColors.push_back(nameAttr);
                break;
            case 0x14:
                tattoos.push_back(nameAttr);
                break;
            case 0x15:
                skinComplexions.push_back(nameAttr);
                break;
            }
        }
    }
}

// FUNCTION: 0x00802220 ECBase::ECDynArray<ECBase::ECString>::`default constructor closure'

// FUNCTION: 0x00802260
void __cdecl GUI::CharGenMorphConfig::StartElementCallback(void *userData, const wchar_t *name, const wchar_t **atts)
{
    CharGenMorphUserData *data = static_cast<CharGenMorphUserData *>(userData);
    int count = XML_GetSpecifiedAttributeCount(data->parser);
    data->config->HandleElement(name, atts, count);
}

// FUNCTION: 0x00802290
bool GUI::CharGenMorphConfig::Load(const ECBase::ECString &resourceName)
{
    bool result = false;
    Resources res = Resources::Find(resourceName, DAT_00AF046C);
    if (res.resource != 0)
    {
        XMLParser2::IXMLParser *parser = XMLParser2::CreateXMLParser(res.Data(), res.Size());
        XML_Parser expat = parser->GetExpatParser();
        CharGenMorphUserData data = {expat, this};
        XML_SetUserData(expat, &data);
        XML_SetElementHandler(expat, StartElementCallback, EndElementCallback);
        parser->Parse();
        XMLParser2::DestroyXMLParser(parser);
        result = ptrs0.size() == 0;
    }
    for (int i = 0; i < 6; ++i)
    {
        if (headPresets[i].empty())
            headPresets[i].push_back(L"");
        if (list70[i].empty())
            list70[i].push_back(L"");
        if (listD0[i].size() != list70[i].size())
        {
            listD0[i].Resize(list70[i].size(), 0);
        }
    }
    if (hairColors.empty())
        hairColors.push_back(L"");
    if (skinTones.empty())
        skinTones.push_back(L"");
    if (eyeColors.empty())
        eyeColors.push_back(L"");
    if (eyeShadowColors.empty())
        eyeShadowColors.push_back(L"");
    if (blushColors.empty())
        blushColors.push_back(L"");
    if (lipColors.empty())
        lipColors.push_back(L"");
    if (eyebrowColors.empty())
        eyebrowColors.push_back(L"");
    if (beardColors.empty())
        beardColors.push_back(L"");
    if (tattoos.empty())
        tattoos.push_back(L"");
    if (tattooColors.empty())
        tattooColors.push_back(L"");
    if (skinComplexions.empty())
        skinComplexions.push_back(L"");
    return result;
}

template <class T> static inline unsigned AppendMorphEntry(ECBase::ECDynArray<T> &entries, const T &value)
{
    const unsigned index = entries.InlineSize();
    entries.push_back(value);
    return index;
}

// FUNCTION: 0x00802870
void GUI::GUIPaperdoll::SetMorphTexture(const ECBase::ECString &part, const ECBase::ECString &parameter,
                                        const ECBase::ECString &texture)
{
    int idx = FindMorphTexture(part, parameter);
    if (idx < 0)
    {
        HeadPreset::Texture t;
        t.part = part;
        t.parameter = parameter;
        idx = AppendMorphEntry(morphRecipe->textures, t);
    }
    morphRecipe->textures[idx].texture = texture;
}

// FUNCTION: 0x008029A0
void GUI::GUIPaperdoll::SetMorphMaterialFloat(const ECBase::ECString &part, const ECBase::ECString &parameter,
                                              int component, float value)
{
    int idx = FindMorphMaterialParam(part, parameter, component);
    if (idx < 0)
    {
        HeadPreset::MaterialValue mv;
        mv.name = part;
        mv.value = parameter;
        mv.component = component;
        HeadPreset *d = morphRecipe;
        idx = d->values.InlineSize();
        d->values.push_back(mv);
    }
    morphRecipe->values[idx].weight = value;
}

// FUNCTION: 0x00802AB0
void GUI::GUIPaperdoll::SetMorphMaterialVector(const ECBase::ECString &part, const ECBase::ECString &parameter,
                                               int component, const Math::VectorUA4f &vector4)
{
    int idx = FindMorphMaterialVectorParam(part, parameter, component);
    if (idx < 0)
    {
        HeadPreset::MaterialVector entry;
        entry.material = part;
        entry.parameter = parameter;
        entry.component = component;
        HeadPreset *data = morphRecipe;
        idx = AppendMorphEntry(data->materials, entry);
    }
    morphRecipe->materials[idx].vector = vector4;
}

// FUNCTION: 0x00802BF0
void GUI::GUIPaperdoll::QueueMorphUpdate()
{
    if (morphUpdatesSuspended != 0)
        return;
    CommandCreateMorph *cur = lastMorph;
    if (cur != 0 && !cur->busy && cur->source == sourceCreature)
        return;
    lastMorph = new CommandCreateMorph(creatureRequestId, sourceCreature, this);
    commands.push_back(lastMorph);
    commands.push_back(new CommandApplyMorph(this));
}

// FUNCTION: 0x00802CD0
GUI::CharGenMorphConfig::CharGenMorphConfig()
{
}

// From src/GUI/0x00802E60_GUI_ComposeMorphTask_Execute.cpp
// FUNCTION: 0x00802E60
int GUI::ComposeMorphTask::Execute(float unused)
{
    static unsigned int s_counter;
    morph = 0;
    ComposeMorphTask::ReloadPartModel(model, &headPreset.names, storedPartNames);
    WideStringStream ss;
    ss.stream.clear();
    ss.stream << L"Head_Morph";
    unsigned int value = s_counter++;
    ss.stream.clear();
    ss.stream << value;
    GraphicsStructures::GraphicsStructuresManager *g = GraphicsStructures::GetManager();
    Graphics::IBaseObject *object = *model;
    g->AddObjectMorphTargets(object, ss.str(), &headPreset);
    morph = *(*model)->GetMorphSafePointer();
    ECResMan::ReadRequest *task = statusTask;
    task->status = 3;
    done.Set();
    return 3;
}

// FUNCTION: 0x00803000
void GUI::GUIPaperdoll::CommitHeadMorph()
{
    if (paperCreature.Get() != 0)
    {
        for (unsigned int i = 0; i < commands.size(); ++i)
        {
            if (!commands[i]->busy)
            {
                commands[i]->Execute();
            }
            commands[i]->Finish();
        }
        commands.DeleteAllVirtual(0);
        lastMorph = 0;
        Multithreading::SynchSafePointer<GraphicsStructures::Morph> headMorph;
        GraphicsStructures::Object *model = Animation::ModelObject(paperCreature.Get()->CCObject::GetCurrentModel());
        headMorph = *model->GetMorphSafePointer();
        if (!headMorph.IsValid())
            return;

        unsigned char *bytes = 0;
        {
            ECBase::ECString name(L"Head_Morph");
            GraphicsStructures::Morph *morph = headMorph.Get();
            morph->name = name;
        }
        unsigned int byteCount;
        headMorph.Get()->Write(0x20204350, &bytes, &byteCount);
        SaveGame *save = g_clientExoApp->saveGame;
        Gff4::BlockRef playerChar = save->GetPlayerCharCharStruct();
        Gff4::BlockRef morphBytes;
        if (playerChar.block != 0)
        {
            playerChar.GetStructFieldRef(&morphBytes, Gff4::FieldId::SavegamePlayerMorph);
            if (morphBytes.block != 0)
            {
                morphBytes.ResizeList(byteCount);
                for (unsigned int k = 0; k < byteCount; ++k)
                    morphBytes.SetListUInt8(k, bytes[k]);
            }
        }
        if (sourceCreature != 0)
        {
            if (g_clientExoApp->gameModeController->GetGameMode() == ScriptConst::GM_CHARGEN)
            {
                CCCreature *creature = sourceCreature;
                creature->modelBuildAllowed = true;
            }
            CAppearance appearance;
            CAppearance *source = sourceCreature->appearance;
            appearance.CopyFrom(source);
            sourceCreature->GetAnimation()->RemoveAllTrees();
            sourceCreature->appearance->SizeFromAprBase(0);
            sourceCreature->SetAppearance(&appearance, false, false, false);
        }
    }
}

// FUNCTION: 0x00803300
void GUI::GUIPaperdoll::SetMouthHeight(float value)
{
    SliderWeightFromValue(0, &value, false, true);
    sliderValues.mouthHeight = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x00803330
void GUI::GUIPaperdoll::SetLipSize(float value)
{
    SliderWeightFromValue(1, &value, false, true);
    sliderValues.lipSize = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x00803360
void GUI::GUIPaperdoll::SetMouthWidth(float value)
{
    SliderWeightFromValue(2, &value, false, true);
    sliderValues.mouthWidth = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x00803390
void GUI::GUIPaperdoll::SetOverbiteUnderbite(float value)
{
    SliderWeightFromValue(3, &value, false, true);
    sliderValues.overbiteUnderbite = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x008033C0
void GUI::GUIPaperdoll::SetEyeSpacing(float value)
{
    SliderWeightFromValue(4, &value, false, true);
    sliderValues.eyeSpacing = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x008033F0
void GUI::GUIPaperdoll::SetEyeHeight(float value)
{
    SliderWeightFromValue(5, &value, false, true);
    sliderValues.eyeHeight = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x00803420
void GUI::GUIPaperdoll::SetEyeSize(float value)
{
    SliderWeightFromValue(6, &value, false, true);
    sliderValues.eyeSize = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x00803450
void GUI::GUIPaperdoll::SetEyeShadowIntensity(float value)
{
    sliderValues.eyeShadowIntensity = value;
    if (!morphRecipe->names2[4].empty())
    {
        SetMorphMaterialFloat(L"FaceM1", L"mml_vTintMaskColours", 1, sliderValues.eyeShadowIntensity);
        QueueMorphUpdate();
    }
}

// FUNCTION: 0x00803550
void GUI::GUIPaperdoll::SetEyeShape(float value)
{
    sliderValues.eyeShape = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x00803570
void GUI::GUIPaperdoll::SetCheekboneDepth(float value)
{
    SliderWeightFromValue(0xb, &value, false, true);
    sliderValues.cheekboneDepth = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x008035A0
void GUI::GUIPaperdoll::SetCheekboneWidth(float value)
{
    SliderWeightFromValue(0xc, &value, false, true);
    sliderValues.cheekboneWidth = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x008035D0
void GUI::GUIPaperdoll::SetCheekShallowFull(float value)
{
    SliderWeightFromValue(0xd, &value, true, true);
    sliderValues.cheekShallowFull = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x00803600
void GUI::GUIPaperdoll::SetCheekboneHeight(float value)
{
    SliderWeightFromValue(0xe, &value, false, true);
    sliderValues.cheekboneHeight = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x00803630
void GUI::GUIPaperdoll::SetCheekWidth(float value)
{
    SliderWeightFromValue(0xf, &value, false, true);
    sliderValues.cheekWidth = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x00803660
void GUI::GUIPaperdoll::SetBrowDepth(float value)
{
    SliderWeightFromValue(0x10, &value, false, true);
    sliderValues.browDepth = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x00803690
void GUI::GUIPaperdoll::SetBrowHeight(float value)
{
    SliderWeightFromValue(0x11, &value, false, true);
    sliderValues.browHeight = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x008036C0
void GUI::GUIPaperdoll::SetChinHeight(float value)
{
    SliderWeightFromValue(0x12, &value, false, true);
    sliderValues.chinHeight = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x008036F0
void GUI::GUIPaperdoll::SetChinDepth(float value)
{
    SliderWeightFromValue(0x13, &value, false, true);
    sliderValues.chinDepth = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x00803720
void GUI::GUIPaperdoll::SetChinWidth(float value)
{
    SliderWeightFromValue(0x14, &value, false, true);
    sliderValues.chinWidth = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x00803750
void GUI::GUIPaperdoll::SetJawWidth(float value)
{
    SliderWeightFromValue(0x15, &value, false, true);
    sliderValues.jawWidth = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x00803780
void GUI::GUIPaperdoll::SetBridgeDepth(float value)
{
    SliderWeightFromValue(0x16, &value, false, true);
    sliderValues.bridgeDepth = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x008037B0
void GUI::GUIPaperdoll::SetBridgeWidth(float value)
{
    SliderWeightFromValue(0x17, &value, false, true);
    sliderValues.bridgeWidth = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x008037E0
void GUI::GUIPaperdoll::SetNoseHeight(float value)
{
    SliderWeightFromValue(0x18, &value, false, true);
    sliderValues.noseHeight = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x00803810
void GUI::GUIPaperdoll::SetNoseDepth(float value)
{
    SliderWeightFromValue(0x19, &value, false, true);
    sliderValues.noseDepth = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x00803840
void GUI::GUIPaperdoll::SetTipWidth(float value)
{
    SliderWeightFromValue(0x1a, &value, false, true);
    sliderValues.tipWidth = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x00803870
void GUI::GUIPaperdoll::SetNoseSize(float value)
{
    SliderWeightFromValue(0x1b, &value, false, true);
    sliderValues.noseSize = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x008038A0
void GUI::GUIPaperdoll::SetTipDepth(float value)
{
    SliderWeightFromValue(0x1c, &value, false, true);
    sliderValues.tipDepth = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x008038D0
void GUI::GUIPaperdoll::SetNostrilWidth(float value)
{
    SliderWeightFromValue(0x1d, &value, false, true);
    sliderValues.nostrilWidth = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x00803900
void GUI::GUIPaperdoll::SetNoseShape(float value)
{
    sliderValues.noseShape = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x00803920
void GUI::GUIPaperdoll::SetEarHeight(float value)
{
    SliderWeightFromValue(0x1f, &value, false, true);
    sliderValues.earHeight = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x00803950
void GUI::GUIPaperdoll::SetEarSize(float value)
{
    SliderWeightFromValue(0x20, &value, false, false);
    sliderValues.earSize = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x00803980
void GUI::GUIPaperdoll::SetNeckThickness(float value)
{
    SliderWeightFromValue(0x21, &value, false, true);
    sliderValues.neckThickness = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x008039B0
void GUI::GUIPaperdoll::SetTattoo(float value)
{
    if (value == 0.0f)
        hasTattoo.Set(false);
    else
        hasTattoo.Set(true);
    if (tattoos.size() == 0)
    {
        sliderValues.tattoo = value;
    }
    else
    {
        unsigned previousComponent = tattoos[sliderValues.tattoo].second;
        SetMorphMaterialFloat(L"FaceM1", L"mml_vTattooParameters", previousComponent, 0.0f);
        sliderValues.tattoo = value;
        TattooEntry &entry = tattoos[sliderValues.tattoo];
        SetMorphTexture(L"FaceM1", L"mml_tTattooMask", entry.first);
        unsigned component = tattoos[sliderValues.tattoo].second;
        if (entry.first.size() > 0)
        {
            SetMorphMaterialFloat(L"FaceM1", L"mml_vTattooParameters", component, sliderValues.tattooIntensity);
        }
        QueueMorphUpdate();
    }
}

// FUNCTION: 0x00803C80
void GUI::GUIPaperdoll::SetTattooIntensity(float value)
{
    sliderValues.tattooIntensity = value;
    if (!(sliderValues.tattoo < Math::EPSILON))
    {
        if (tattoos.size() != 0)
        {
            unsigned component = tattoos[sliderValues.tattoo].second;
            SetMorphMaterialFloat(L"FaceM1", L"mml_vTattooParameters", component, sliderValues.tattooIntensity);
            QueueMorphUpdate();
        }
    }
}

static inline void SetEyebrowWeight(GUI::GUIPaperdoll *doll, float weight, const ECBase::ECString &part = L"FaceM1",
                                    const ECBase::ECString &parameter = L"g_vFacialHairWeights")
{
    doll->SetMorphMaterialFloat(part, parameter, static_cast<unsigned>(doll->sliderValues.eyebrows), weight);
}

// FUNCTION: 0x00803DC0
void GUI::GUIPaperdoll::SetEyebrows(float value)
{
    if (sliderValues.eyebrows >= 0.0f)
    {
        SetEyebrowWeight(this, 0.0f);
    }
    sliderValues.eyebrows = value;
    if (value >= 0.0f)
    {
        SetEyebrowWeight(this, 1.0f);
    }
    QueueMorphUpdate();
}

// FUNCTION: 0x00803F60
void GUI::GUIPaperdoll::SetStubble(float value)
{
    sliderValues.stubble = value;
    unsigned int bits = value;
    for (unsigned int i = 0; i < 4; ++i)
    {
        if (bits & (1 << i))
        {
            SetMorphMaterialFloat(L"FaceM1", L"g_vFacialHairWeights", i + 4, 1.0f);
        }
        else
        {
            SetMorphMaterialFloat(L"FaceM1", L"g_vFacialHairWeights", i + 4, 0.0f);
        }
    }
    QueueMorphUpdate();
}

// FUNCTION: 0x008040D0
void GUI::GUIPaperdoll::SetBlushIntensity(float value)
{
    sliderValues.blushIntensity = value;
    if (!morphRecipe->names2[5].empty())
    {
        SetMorphMaterialFloat(L"FaceM1", L"mml_vTintMaskColours", 2, sliderValues.blushIntensity);
        QueueMorphUpdate();
    }
}

// FUNCTION: 0x008041D0
void GUI::GUIPaperdoll::SetLipIntensity(float value)
{
    sliderValues.lipIntensity = value;
    if (!morphRecipe->names2[1].empty())
    {
        SetMorphMaterialFloat(L"FaceM1", L"mml_vTintMaskColours", 0, sliderValues.lipIntensity);
        QueueMorphUpdate();
    }
}

// FUNCTION: 0x008042D0
GUI::CharGenMorphConfig *__cdecl GUI::CharGenMorphConfig::Get()
{
    static bool s_loaded = false;
    static GUI::CharGenMorphConfig s_instance;
    if (!s_loaded)
    {
        s_instance.Load(L"CharGenMorphCfg.xml");
        s_loaded = true;
    }
    return &s_instance;
}

// The configuration's tattoo names, read through the const vector: size() and
// the checked const operator[] (BuildTattooList 0x00804390).
static inline unsigned ConfigTattooCount(const GUI::CharGenMorphConfig *cfg)
{
    return cfg->tattoos.size();
}

static inline const ECBase::ECString &ConfigTattooAt(const GUI::CharGenMorphConfig *cfg, unsigned i)
{
    return cfg->tattoos[i];
}

// FUNCTION: 0x00804390
void GUI::GUIPaperdoll::BuildTattooList(std::vector<TattooEntry> *list)
{
    list->resize(0);
    list->push_back(std::make_pair(L"", 0));
    if (sourceCreature)
    {
        int background = sourceCreature->stats.Get()->GetBackground();
        int race = sourceCreature->GetRacialType();
        if (race == 3 || (race == 2 && background != 1))
        {
            list->push_back(std::make_pair(L"UH_PCT_H01_0T", 0));
            list->push_back(std::make_pair(L"UH_PCT_H01_0T", 1));
            list->push_back(std::make_pair(L"UH_PCT_H01_0T", 2));
            list->push_back(std::make_pair(L"UH_PCT_H01_0T", 3));
            list->push_back(std::make_pair(L"UH_PCT_H02_0T", 0));
            list->push_back(std::make_pair(L"UH_PCT_H02_0T", 1));
            list->push_back(std::make_pair(L"UH_PCT_H02_0T", 2));
            list->push_back(std::make_pair(L"UH_PCT_H02_0T", 3));
        }
        if (race == 2 && (background == 1 || background == 6))
        {
            list->push_back(std::make_pair(L"UH_TAT_ED1_0T", 2));
            list->push_back(std::make_pair(L"UH_TAT_ED1_0T", 3));
            list->push_back(std::make_pair(L"UH_TAT_ED1_0T", 0));
            list->push_back(std::make_pair(L"UH_TAT_ED1_0T", 1));
            list->push_back(std::make_pair(L"UH_TAT_ED2_0T", 0));
            list->push_back(std::make_pair(L"UH_TAT_ED2_0T", 1));
            list->push_back(std::make_pair(L"UH_TAT_ED2_0T", 2));
            list->push_back(std::make_pair(L"UH_TAT_ED2_0T", 3));
            list->push_back(std::make_pair(L"UH_TAT_ED3_0T", 0));
            list->push_back(std::make_pair(L"UH_TAT_ED3_0T", 1));
            list->push_back(std::make_pair(L"UH_TAT_ED3_0T", 2));
            list->push_back(std::make_pair(L"UH_TAT_ED3_0T", 3));
            list->push_back(std::make_pair(L"UH_TAT_ED4_0T", 0));
            list->push_back(std::make_pair(L"UH_TAT_ED4_0T", 1));
            list->push_back(std::make_pair(L"UH_TAT_ED4_0T", 2));
            list->push_back(std::make_pair(L"UH_TAT_ED4_0T", 3));
        }
        if (race == 1)
        {
            if (background == 5 || background == 6)
            {
                list->push_back(std::make_pair(L"UH_PCT_DN1_0T", 0));
                list->push_back(std::make_pair(L"UH_PCT_DN1_0T", 1));
                list->push_back(std::make_pair(L"UH_PCT_DN1_0T", 2));
                list->push_back(std::make_pair(L"UH_PCT_DN1_0T", 3));
            }
            if (background == 2 || background == 6)
            {
                list->push_back(std::make_pair(L"UH_PMT_001_0T", 3));
                list->push_back(std::make_pair(L"UH_PCT_DC1_0T", 0));
                list->push_back(std::make_pair(L"UH_PCT_DC1_0T", 1));
                list->push_back(std::make_pair(L"UH_PCT_DC1_0T", 2));
                list->push_back(std::make_pair(L"UH_PCT_DC1_0T", 3));
            }
        }
    }
    if (list->size() == 1)
    {
        for (unsigned i = 0; i < ConfigTattooCount(CharGenMorphConfig::Get()); ++i)
        {
            for (unsigned j = 0; j < 4; ++j)
                list->push_back(std::make_pair(ConfigTattooAt(CharGenMorphConfig::Get(), i), j));
        }
    }
}

// FUNCTION: 0x00804C60
void GUI::GUIPaperdoll::SetEyeColor(float value)
{
    sliderValues.eyeColor = value;
    CharGenMorphConfig *cfg = CharGenMorphConfig::Get();
    unsigned idx = sliderValues.eyeColor;
    morphRecipe->names2[2] = cfg->eyeColors[idx];
    QueueMorphUpdate();
}

// FUNCTION: 0x00804D40
void GUI::GUIPaperdoll::SetEyeShadowColor(float value)
{
    sliderValues.eyeShadowColor = value;
    CharGenMorphConfig *cfg = CharGenMorphConfig::Get();
    unsigned idx = sliderValues.eyeShadowColor;
    morphRecipe->names2[4] = cfg->eyeShadowColors[idx];
    if (!morphRecipe->names2[4].empty())
    {
        SetMorphMaterialFloat(L"FaceM1", L"mml_vTintMaskColours", 1, sliderValues.eyeShadowIntensity);
    }
    else
    {
        SetMorphMaterialFloat(L"FaceM1", L"mml_vTintMaskColours", 1, 0.0f);
    }
    QueueMorphUpdate();
}

// FUNCTION: 0x00804F60
void GUI::GUIPaperdoll::SetTattooColor(float value)
{
    sliderValues.tattooColor = value;
    unsigned idx = value;
    morphRecipe->names2[6] = CharGenMorphConfig::Get()->tattooColors[idx];
    morphRecipe->names2[7] = CharGenMorphConfig::Get()->tattooColors[idx];
    morphRecipe->names2[8] = CharGenMorphConfig::Get()->tattooColors[idx];
    morphRecipe->names2[9] = CharGenMorphConfig::Get()->tattooColors[idx];
    QueueMorphUpdate();
}

// FUNCTION: 0x008051E0
void GUI::GUIPaperdoll::SetEyebrowColor(float value)
{
    sliderValues.eyebrowColor = value;
    CharGenMorphConfig *cfg = CharGenMorphConfig::Get();
    unsigned idx = sliderValues.eyebrowColor;
    morphRecipe->names2[10] = cfg->eyebrowColors[idx];
    QueueMorphUpdate();
}

static inline const unsigned int &HairComponent(GUI::GUIPaperdoll *doll, unsigned int index)
{
    int race = doll->GetHeroRaceGenderIndex();
    GUI::CharGenMorphConfig *config = GUI::CharGenMorphConfig::Get();
    return config->listD0[race][index];
}

// FUNCTION: 0x008052C0
void GUI::GUIPaperdoll::SetHair(float value)
{
    unsigned int index = sliderValues.hair;
    if (HairComponent(this, index) > 0)
        SetMorphMaterialFloat(L"HairM1", L"g_vFacialHairWeights", HairComponent(this, index) + 3, 0.0f);

    sliderValues.hair = value;
    index = value;
    int race = GetHeroRaceGenderIndex();
    CharGenMorphConfig *config = CharGenMorphConfig::Get();
    ECBase::ECString &name = config->list70[race][index];
    morphRecipe->names[2] = name;

    if (HairComponent(this, index) > 0)
        SetMorphMaterialFloat(L"HairM1", L"g_vFacialHairWeights", HairComponent(this, index) + 3, 1.0f);
    QueueMorphUpdate();
}

// FUNCTION: 0x008055C0
void GUI::GUIPaperdoll::SetBeard(float value)
{
    sliderValues.beard = value;
    unsigned int idx = sliderValues.beard;
    int hr = GetHeroRaceGenderIndex();
    CharGenMorphConfig *cfg = CharGenMorphConfig::Get();
    if (cfg->beards[hr].Count() != 0)
    {
        hr = GetHeroRaceGenderIndex();
        cfg = CharGenMorphConfig::Get();
        *morphRecipe->names.At(3) = *cfg->beards[hr].At(idx);
        QueueMorphUpdate();
        return;
    }
    morphRecipe->names.At(3)->Assign(L"");
    QueueMorphUpdate();
}

// FUNCTION: 0x008056A0
void GUI::GUIPaperdoll::SetHairColor(float value)
{
    sliderValues.hairColor = value;
    unsigned index = value;
    morphRecipe->names2[3] = CharGenMorphConfig::Get()->hairColors[index];
    morphRecipe->names2[11] = CharGenMorphConfig::Get()->beardColors[index];
    QueueMorphUpdate();
}

static inline wchar_t &SkinCharacter(ECBase::ECString &s, unsigned i)
{
    if (i <= s.size())
        return s[i];
    return s[s.size()];
}

// FUNCTION: 0x00805800
void GUI::GUIPaperdoll::SetSkinComplexion(float value)
{
    sliderValues.skinComplexion = value;
    CharGenMorphConfig *cfg = CharGenMorphConfig::Get();
    unsigned int idx = sliderValues.skinComplexion;
    ECBase::ECString copy(cfg->skinComplexions[idx]);
    SetMorphTexture(L"FaceM1", L"mml_tDiffuse", copy);
    if (copy.size() > 0)
    {
        SkinCharacter(copy, copy.size() - 1) = L'n';
        SetMorphTexture(L"FaceM1", L"mml_tNormalMap", copy);
    }
    QueueMorphUpdate();
}

// FUNCTION: 0x00805A00
void GUI::GUIPaperdoll::SetSkinTone(float value)
{
    sliderValues.skinTone = value;
    CharGenMorphConfig *cfg = CharGenMorphConfig::Get();
    unsigned idx = sliderValues.skinTone;
    morphRecipe->names2[0] = cfg->skinTones[idx];
    QueueMorphUpdate();
}

// FUNCTION: 0x00805AE0
void GUI::GUIPaperdoll::SetBlushColor(float value)
{
    sliderValues.blushColor = value;
    CharGenMorphConfig *cfg = CharGenMorphConfig::Get();
    unsigned idx = sliderValues.blushColor;
    morphRecipe->names2[5] = cfg->blushColors[idx];
    if (morphRecipe->names2[5].size())
    {
        SetMorphMaterialFloat(L"FaceM1", L"mml_vTintMaskColours", 2, sliderValues.blushIntensity);
    }
    else
    {
        SetMorphMaterialFloat(L"FaceM1", L"mml_vTintMaskColours", 2, 0.0f);
    }
    QueueMorphUpdate();
}

// FUNCTION: 0x00805D00
void GUI::GUIPaperdoll::SetLipColor(float value)
{
    sliderValues.lipColor = value;
    CharGenMorphConfig *cfg = CharGenMorphConfig::Get();
    unsigned idx = sliderValues.lipColor;
    morphRecipe->names2[1] = cfg->lipColors[idx];
    if (morphRecipe->names2[1].size())
    {
        SetMorphMaterialFloat(L"FaceM1", L"mml_vTintMaskColours", 0, sliderValues.lipIntensity);
    }
    else
    {
        SetMorphMaterialFloat(L"FaceM1", L"mml_vTintMaskColours", 0, 0.0f);
    }
    QueueMorphUpdate();
}

static inline ECBase::ECDynArray<ECBase::ECString> &GetHairModels(GUI::CharGenMorphConfig *config, int index)
{
    return config->list70[index];
}

static inline ECBase::ECDynArray<unsigned int> &GetHairSubIndices(GUI::CharGenMorphConfig *config, int index)
{
    return config->listD0[index];
}

static inline ECBase::ECDynArray<ECBase::ECString> &GetBeards(GUI::CharGenMorphConfig *config, int index)
{
    return config->beards[index];
}

// FUNCTION: 0x00805F20
void GUI::GUIPaperdoll::ReadSlidersFromRecipe()
{
    if (!morphRecipe)
    {
        return;
    }

    sliderValues.mouthHeight = -GetMorphTargetWeight(L"UH_MTH_05a_0") + GetMorphTargetWeight(L"UH_MTH_14a_0");
    sliderValues.lipSize = GetMorphTargetWeight(L"UH_MTH_07a_0") - GetMorphTargetWeight(L"UH_MTH_08a_0");
    sliderValues.mouthWidth = -GetMorphTargetWeight(L"UH_MTH_11a_0") + GetMorphTargetWeight(L"UH_MTH_17a_0");
    sliderValues.overbiteUnderbite = -GetMorphTargetWeight(L"UH_MTH_12a_0") + GetMorphTargetWeight(L"UH_MTH_13a_0");

    sliderValues.eyeSpacing = -GetMorphTargetWeight(L"UHM_EYE_03a_0") + GetMorphTargetWeight(L"UHM_EYE_08a_0");
    sliderValues.eyeHeight = -GetMorphTargetWeight(L"UHM_EYE_19a_0") + GetMorphTargetWeight(L"UHM_EYE_20a_0");
    sliderValues.eyeSize = -GetMorphTargetWeight(L"UHM_EYE_09a_0") + GetMorphTargetWeight(L"UHM_EYE_06a_0");

    sliderValues.eyeColor = GetListIndex(*morphRecipe->names2.At(2), CharGenMorphConfig::Get()->eyeColors);
    sliderValues.eyeShadowColor = GetListIndex(*morphRecipe->names2.At(4), CharGenMorphConfig::Get()->eyeShadowColors);
    sliderValues.eyeShadowIntensity = 1.0f;
    int index = FindMorphMaterialParam(L"FaceM1", L"mml_vTintMaskColours", 1);
    if (index >= 0)
    {
        sliderValues.eyeShadowIntensity = morphRecipe->values[index].weight;
    }

    sliderValues.eyeShape = 0.0f;
    ECBase::ECString eyeTarget;
    ECBase::ECString eyeLashes;
    unsigned int i = 0;
    unsigned int eyeCount = GetEyeShapeCount();
    for (; i < eyeCount; ++i)
    {
        float shapeWeight;
        GetEyeShapeTargets(i, &eyeTarget, &eyeLashes, &shapeWeight);
        if (GetMorphTargetWeight(eyeTarget) > s_morphWeightThreshold)
        {
            sliderValues.eyeShape = i + 1;
            break;
        }
    }

    sliderValues.cheekboneDepth = -GetMorphTargetWeight(L"UH_CHK_01a_0") + GetMorphTargetWeight(L"UH_CHK_06a_0");
    sliderValues.cheekboneWidth = -GetMorphTargetWeight(L"UH_CHK_02a_0") + GetMorphTargetWeight(L"UH_CHK_03a_0");
    sliderValues.cheekShallowFull = GetMorphTargetWeight(L"UH_CHK_07a_0");
    sliderValues.cheekboneHeight = GetMorphTargetWeight(L"UH_CHK_08a_0") - GetMorphTargetWeight(L"UH_CHK_13a_0");
    sliderValues.cheekWidth = GetMorphTargetWeight(L"UH_CHK_04a_0");

    sliderValues.browDepth = GetMorphTargetWeight(L"UH_BRW_01a_0") - GetMorphTargetWeight(L"UH_BRW_02a_0");
    sliderValues.browHeight = GetMorphTargetWeight(L"UH_BRW_04a_0") - GetMorphTargetWeight(L"UH_BRW_05a_0");

    sliderValues.chinHeight = -GetMorphTargetWeight(L"UH_JAW_02a_0") + GetMorphTargetWeight(L"UH_JAW_06a_0");
    sliderValues.chinDepth = -GetMorphTargetWeight(L"UH_JAW_03a_0") + GetMorphTargetWeight(L"UH_JAW_04a_0");
    sliderValues.chinWidth = -GetMorphTargetWeight(L"UH_JAW_05a_0") + GetMorphTargetWeight(L"UH_JAW_07a_0");
    sliderValues.jawWidth = -GetMorphTargetWeight(L"UH_JAW_09a_0") + GetMorphTargetWeight(L"UH_JAW_10a_0");

    sliderValues.bridgeDepth = -GetMorphTargetWeight(L"UH_NOS_07a_0") + GetMorphTargetWeight(L"UH_NOS_08a_0");
    sliderValues.bridgeWidth = -GetMorphTargetWeight(L"UH_NOS_09a_0") + GetMorphTargetWeight(L"UH_NOS_10a_0");
    sliderValues.noseHeight = -GetMorphTargetWeight(L"UH_NOS_11a_0") + GetMorphTargetWeight(L"UH_NOS_18a_0");
    sliderValues.noseDepth = GetMorphTargetWeight(L"UH_NOS_35a_0") - GetMorphTargetWeight(L"UH_NOS_36a_0");
    sliderValues.tipWidth = -GetMorphTargetWeight(L"UH_NOS_13a_0") + GetMorphTargetWeight(L"UH_NOS_15a_0");
    sliderValues.noseSize = -GetMorphTargetWeight(L"UH_NOS_33a_0") + GetMorphTargetWeight(L"UH_NOS_34a_0");
    sliderValues.tipDepth = GetMorphTargetWeight(L"UH_NOS_37a_0") - GetMorphTargetWeight(L"UH_NOS_38a_0");
    sliderValues.nostrilWidth = GetMorphTargetWeight(L"UH_NOS_01a_0") - GetMorphTargetWeight(L"UH_NOS_02a_0");

    sliderValues.noseShape = 0.0f;
    ECBase::ECString noseName;
    for (i = 0; i < GetNoseShapeCount(); ++i)
    {
        float shapeWeight;
        GetNoseShapeTarget(i, &noseName, &shapeWeight);
        if (GetMorphTargetWeight(noseName) > s_morphWeightThreshold)
        {
            sliderValues.noseShape = i + 1;
            break;
        }
    }

    sliderValues.earHeight = -GetMorphTargetWeight(L"UH_EAR_01a_0") + GetMorphTargetWeight(L"UH_EAR_06a_0");
    sliderValues.earSize = GetMorphTargetWeight(L"UH_EAR_03a_0") - GetMorphTargetWeight(L"UH_EAR_05a_0");
    sliderValues.neckThickness = -GetMorphTargetWeight(L"UH_NEC_02a_0") + GetMorphTargetWeight(L"UH_NEC_03a_0");

    sliderValues.tattoo = 0.0f;
    unsigned int tattooChannel = 0;
    index = FindMorphTexture(L"FaceM1", L"mml_tTattooMask");
    if (index >= 0)
    {
        for (i = 0; i < 4; ++i)
        {
            int materialIndex = FindMorphMaterialParam(L"FaceM1", L"mml_vTattooParameters", i);
            if (materialIndex >= 0 && morphRecipe->values[materialIndex].weight > 1e-6f)
            {
                tattooChannel = i;
                break;
            }
        }
        for (unsigned int j = 0; j < tattoos.InlineSize(); ++j)
        {
            if (morphRecipe->textures[index].texture == tattoos[j].first && tattooChannel == tattoos[j].second)
            {
                sliderValues.tattoo = j;
            }
        }
    }

    sliderValues.tattooColor = GetListIndex(morphRecipe->names2[6], CharGenMorphConfig::Get()->tattooColors);
    sliderValues.tattooIntensity = 1.0f;
    index = FindMorphMaterialParam(L"FaceM1", L"mml_vTattooParameters", tattooChannel);
    if (index >= 0)
    {
        sliderValues.tattooIntensity = morphRecipe->values[index].weight;
    }

    sliderValues.eyebrows = -1.0f;
    for (unsigned int k = 0; k < 4; ++k)
    {
        index = FindMorphMaterialParam(L"FaceM1", L"g_vFacialHairWeights", k);
        if (index >= 0 && morphRecipe->values[index].weight > 1e-6f)
        {
            sliderValues.eyebrows = k;
            break;
        }
    }

    unsigned int stubbleMask = 0;
    for (unsigned int s = 0; s < 4; ++s)
    {
        index = FindMorphMaterialParam(L"FaceM1", L"g_vFacialHairWeights", s + 4);
        if (index >= 0)
        {
            if (morphRecipe->values[index].weight > 1e-6f)
            {
                stubbleMask |= (1u << s);
            }
        }
    }
    sliderValues.stubble = stubbleMask;

    sliderValues.eyebrowColor = GetListIndex(morphRecipe->names2[10], CharGenMorphConfig::Get()->eyebrowColors);

    unsigned int hairComponent = 0;
    for (unsigned int k = 0; k < 4; ++k)
    {
        index = FindMorphMaterialParam(L"HairM1", L"g_vFacialHairWeights", k + 4);
        if (index >= 0 && morphRecipe->values[index].weight > 0.0f)
        {
            hairComponent = k + 1;
            break;
        }
    }

    for (i = 0; i < GetHairModels(CharGenMorphConfig::Get(), GetHeroRaceGenderIndex()).InlineSize(); ++i)
    {
        if (GetHairModels(CharGenMorphConfig::Get(), GetHeroRaceGenderIndex())[i] == morphRecipe->names[2] &&
            GetHairSubIndices(CharGenMorphConfig::Get(), GetHeroRaceGenderIndex())[i] == hairComponent)
        {
            sliderValues.hair = i;
            break;
        }
    }

    sliderValues.beard =
        GetListIndex(morphRecipe->names[3], GetBeards(CharGenMorphConfig::Get(), GetHeroRaceGenderIndex()));
    sliderValues.hairColor = GetListIndex(morphRecipe->names2[3], CharGenMorphConfig::Get()->hairColors);

    sliderValues.skinComplexion = 0.0f;
    index = FindMorphTexture(L"FaceM1", L"mml_tDiffuse");
    if (index >= 0)
    {
        sliderValues.skinComplexion =
            GetListIndex(morphRecipe->textures[index].texture, CharGenMorphConfig::Get()->skinComplexions);
    }

    sliderValues.skinTone = GetListIndex(morphRecipe->names2[0], CharGenMorphConfig::Get()->skinTones);
    sliderValues.blushColor = GetListIndex(morphRecipe->names2[5], CharGenMorphConfig::Get()->skinTones);
    sliderValues.blushIntensity = 1.0f;
    index = FindMorphMaterialParam(L"FaceM1", L"mml_vTintMaskColours", 2);
    if (index >= 0)
    {
        sliderValues.blushIntensity = morphRecipe->values[index].weight;
    }

    sliderValues.lipColor = GetListIndex(morphRecipe->names2[1], CharGenMorphConfig::Get()->lipColors);
    sliderValues.lipIntensity = 1.0f;
    index = FindMorphMaterialParam(L"FaceM1", L"mml_vTintMaskColours", 0);
    if (index >= 0)
    {
        sliderValues.lipIntensity = morphRecipe->values[index].weight;
    }
}

static inline unsigned int StringCount(const Gff4::StructReader::ListPointer &list, bool valid)
{
    return valid ? Gff4::StructReader::ListPointer::ReadCount(list.data, list.offset) : 0;
}

static inline float ReadFloatField(Gff4::StructReader &reader, unsigned int id, float defaultValue)
{
    Gff4::Field *field = reader.GetTemplateView().FindFieldById(id);
    return reader.ReadFloat(field, &defaultValue);
}

static inline float ReadFloatField(Gff4::StructReader &reader, unsigned int id, float *defaultValue)
{
    Gff4::Field *field = reader.GetTemplateView().FindFieldById(id);
    return reader.ReadFloat(field, defaultValue);
}

static inline unsigned int ReadDwordField(Gff4::StructReader &reader, unsigned int id, unsigned int defaultValue)
{
    Gff4::Field *field = reader.GetTemplateView().FindFieldById(id);
    return reader.ReadDword(field, &defaultValue);
}

// FUNCTION: 0x00807AE0 ECBase::ECDynArray<GUI::HeadPreset::ModelWeight>::RemoveAt

// FUNCTION: 0x00807D10
void GUI::GUIPaperdoll::SetMorphTargetWeight(const ECBase::ECString &name, float weight, bool add)
{
    if (!name.empty())
    {
        int index = FindMorphTarget(name);
        if (index < 0)
        {
            HeadPreset::ModelWeight mw;
            mw.weight = 0.0f;
            mw.handle = GetGraphicsStructures()->FindObjectBlueprint(&name);
            if (!mw.handle.target)
            {
                mw.handle = GetGraphicsStructures()->LoadObjectBlueprint(&name);
                if (!mw.handle.target)
                    return;
            }
            HeadPreset *data = morphRecipe;
            index = data->weights.InlineSize();
            data->weights.push_back(mw);
        }
        if (add)
            morphRecipe->weights.At(index)->weight += weight;
        else
            morphRecipe->weights.At(index)->weight = weight;
        if (morphRecipe->weights[index].weight > -0.001f &&
            morphRecipe->weights.At(index)->weight < s_morphWeightThreshold)
            morphRecipe->weights.RemoveAt(index);
    }
}

// FUNCTION: 0x00807F10
void GUI::GUIPaperdoll::SetSliderTargetWeight(const ECBase::ECString &name, float value, bool positive_side, int mesh,
                                              bool keep)
{
    if (positive_side)
    {
        if (value < 0.0f)
        {
            value = 0.0f;
        }
    }
    else if (value > 0.0f)
    {
        value = 0.0f;
    }
    else
    {
        value = -value;
    }

    const wchar_t *s;
    switch (mesh)
    {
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

    if (!keep)
    {
        SetMorphTargetWeight(s, GetMorphTargetWeight(name), true);
    }

    SetMorphTargetWeight(s, -value, true);
    SetMorphTargetWeight(name, value, false);
}

// FUNCTION: 0x00808040
void GUI::GUIPaperdoll::ResetMorphEditor()
{
    if (morphRecipe)
    {
        delete morphRecipe;
    }
    morphRecipe = new HeadPreset();
    morphRecipe->names.resize(6);
    morphRecipe->names2.resize(12);
    memset(&sliderValues, 0, sizeof(sliderValues));
    sliderValues.eyeShadowIntensity = 1.0f;
    sliderValues.blushIntensity = 1.0f;
    sliderValues.lipIntensity = 1.0f;
    sliderValues.tattooIntensity = 1.0f;
    morphUpdatesSuspended = 1;
    sliderValues.eyebrows = -1.0f;
    sliderValues.eyebrowColor = -1.0f;
    SetTattooColor(0.0f);
    morphUpdatesSuspended = 0;
    SetMorphTargetWeight(L"UH_UEM_BASa_0", 0.0f, true);
    SetMorphTargetWeight(L"UH_ULM_BASa_0", 0.0f, true);
    SetMorphTargetWeight(L"UH_UHM_BASa_0", 0.0f, true);
    SetMorphMaterialVector(L"FaceM1", L"mml_vTattooParameters", 1, Math::VectorUA4f(1.0f, 1.0f, 1.0f, 1.0f));
    SetMorphMaterialVector(L"FaceM1", L"mml_vTattooParameters", 2, Math::VectorUA4f(1.0f, 1.0f, 1.0f, 1.0f));
    SetMorphMaterialVector(L"FaceM1", L"mml_vTattooParameters", 3, Math::VectorUA4f(1.0f, 1.0f, 1.0f, 1.0f));
    SetMorphMaterialVector(L"FaceM1", L"mml_vTattooParameters", 4, Math::VectorUA4f(1.0f, 1.0f, 1.0f, 1.0f));
    SetMorphMaterialVector(L"FaceM1", L"g_vFacialHairColour", 0, Math::VectorUA4f(0.08f, 0.04f, 0.05f, 1.0f));
    SetMorphMaterialFloat(L"FaceM1", L"g_vFacialHairWeights", 4, 0.0f);
}

// FUNCTION: 0x00808510
void GUI::GUIPaperdoll::ApplySliderValues(float *values, bool keep)
{
    if (keep)
    {
        morphRecipe->weights = keptMorphWeights;
    }

    const float *sliders = values;

    SetSliderTargetWeight(L"UH_MTH_05a_0", sliders[0], false, 0, keep);
    SetSliderTargetWeight(L"UH_MTH_14a_0", sliders[0], true, 0, keep);

    SetSliderTargetWeight(L"UH_MTH_08a_0", sliders[1], false, 0, keep);
    SetSliderTargetWeight(L"UH_MTH_07a_0", sliders[1], true, 0, keep);

    SetSliderTargetWeight(L"UH_MTH_11a_0", sliders[2], false, 0, keep);
    SetSliderTargetWeight(L"UH_MTH_17a_0", sliders[2], true, 0, keep);

    SetSliderTargetWeight(L"UH_MTH_12a_0", sliders[3], false, 0, keep);
    SetSliderTargetWeight(L"UH_MTH_13a_0", sliders[3], true, 0, keep);

    SetSliderTargetWeight(L"UHM_EYE_03a_0", sliders[4], false, 0, keep);
    SetSliderTargetWeight(L"UEM_EYE_03a_0", sliders[4], false, 1, keep);
    SetSliderTargetWeight(L"ULM_EYE_03a_0", sliders[4], false, 2, keep);
    SetSliderTargetWeight(L"UHM_EYE_08a_0", sliders[4], true, 0, keep);
    SetSliderTargetWeight(L"UEM_EYE_08a_0", sliders[4], true, 1, keep);
    SetSliderTargetWeight(L"ULM_EYE_08a_0", sliders[4], true, 2, keep);

    SetSliderTargetWeight(L"UHM_EYE_19a_0", sliders[5], false, 0, keep);
    SetSliderTargetWeight(L"UEM_EYE_19a_0", sliders[5], false, 1, keep);
    SetSliderTargetWeight(L"ULM_EYE_19a_0", sliders[5], false, 2, keep);
    SetSliderTargetWeight(L"UHM_EYE_20a_0", sliders[5], true, 0, keep);
    SetSliderTargetWeight(L"UEM_EYE_20a_0", sliders[5], true, 1, keep);
    SetSliderTargetWeight(L"ULM_EYE_20a_0", sliders[5], true, 2, keep);

    SetSliderTargetWeight(L"UHM_EYE_09a_0", sliders[6], false, 0, keep);
    SetSliderTargetWeight(L"UEM_EYE_09a_0", sliders[6], false, 1, keep);
    SetSliderTargetWeight(L"ULM_EYE_09a_0", sliders[6], false, 2, keep);
    SetSliderTargetWeight(L"UHM_EYE_06a_0", sliders[6], true, 0, keep);
    SetSliderTargetWeight(L"UEM_EYE_06a_0", sliders[6], true, 1, keep);
    SetSliderTargetWeight(L"ULM_EYE_06a_0", sliders[6], true, 2, keep);

    unsigned int eyeIndex = 0;
    unsigned int eyeCount = GetEyeShapeCount();
    for (; eyeIndex < eyeCount; ++eyeIndex)
    {
        ECBase::ECString face;
        ECBase::ECString lashes;
        float weight;
        GetEyeShapeTargets(eyeIndex, &face, &lashes, &weight);
        SetSliderTargetWeight(face, 0.0f, true, 0, false);
        SetSliderTargetWeight(lashes, 0.0f, true, 2, false);
    }

    unsigned int selectedEye = sliderValues.eyeShape;
    if (selectedEye > 0)
    {
        ECBase::ECString face;
        ECBase::ECString lashes;
        float weight = 0.0f;
        GetEyeShapeTargets(selectedEye - 1, &face, &lashes, &weight);
        SetSliderTargetWeight(face, weight, true, 0, keep);
        SetSliderTargetWeight(lashes, weight, true, 2, keep);
    }

    SetSliderTargetWeight(L"UH_CHK_01a_0", sliders[11], false, 0, keep);
    SetSliderTargetWeight(L"UH_CHK_06a_0", sliders[11], true, 0, keep);

    SetSliderTargetWeight(L"UH_CHK_02a_0", sliders[12], false, 0, keep);
    SetSliderTargetWeight(L"UH_CHK_03a_0", sliders[12], true, 0, keep);

    SetSliderTargetWeight(L"UH_CHK_07a_0", sliders[13], true, 0, keep);

    SetSliderTargetWeight(L"UH_CHK_08a_0", sliders[14], true, 0, keep);
    SetSliderTargetWeight(L"UH_CHK_13a_0", sliders[14], false, 0, keep);

    SetSliderTargetWeight(L"UH_CHK_04a_0", sliders[15], true, 0, keep);

    SetSliderTargetWeight(L"UH_BRW_01a_0", sliders[16], true, 0, keep);
    SetSliderTargetWeight(L"UH_BRW_02a_0", sliders[16], false, 0, keep);

    SetSliderTargetWeight(L"UH_BRW_04a_0", sliders[17], true, 0, keep);
    SetSliderTargetWeight(L"UH_BRW_05a_0", sliders[17], false, 0, keep);

    SetSliderTargetWeight(L"UH_JAW_02a_0", sliders[18], false, 0, keep);
    SetSliderTargetWeight(L"UH_JAW_06a_0", sliders[18], true, 0, keep);

    SetSliderTargetWeight(L"UH_JAW_03a_0", sliders[19], false, 0, keep);
    SetSliderTargetWeight(L"UH_JAW_04a_0", sliders[19], true, 0, keep);

    SetSliderTargetWeight(L"UH_JAW_05a_0", sliders[20], false, 0, keep);
    SetSliderTargetWeight(L"UH_JAW_07a_0", sliders[20], true, 0, keep);

    SetSliderTargetWeight(L"UH_JAW_09a_0", sliders[21], false, 0, keep);
    SetSliderTargetWeight(L"UH_JAW_10a_0", sliders[21], true, 0, keep);

    SetSliderTargetWeight(L"UH_NOS_07a_0", sliders[22], false, 0, keep);
    SetSliderTargetWeight(L"UH_NOS_08a_0", sliders[22], true, 0, keep);

    SetSliderTargetWeight(L"UH_NOS_09a_0", sliders[23], false, 0, keep);
    SetSliderTargetWeight(L"UH_NOS_10a_0", sliders[23], true, 0, keep);

    SetSliderTargetWeight(L"UH_NOS_11a_0", sliders[24], false, 0, keep);
    SetSliderTargetWeight(L"UH_NOS_18a_0", sliders[24], true, 0, keep);

    SetSliderTargetWeight(L"UH_NOS_35a_0", sliders[25], true, 0, keep);
    SetSliderTargetWeight(L"UH_NOS_36a_0", sliders[25], false, 0, keep);

    SetSliderTargetWeight(L"UH_NOS_13a_0", sliders[26], false, 0, keep);
    SetSliderTargetWeight(L"UH_NOS_15a_0", sliders[26], true, 0, keep);

    SetSliderTargetWeight(L"UH_NOS_33a_0", sliders[27], false, 0, keep);
    SetSliderTargetWeight(L"UH_NOS_34a_0", sliders[27], true, 0, keep);

    SetSliderTargetWeight(L"UH_NOS_37a_0", sliders[28], true, 0, keep);
    SetSliderTargetWeight(L"UH_NOS_38a_0", sliders[28], false, 0, keep);

    SetSliderTargetWeight(L"UH_NOS_01a_0", sliders[29], true, 0, keep);
    SetSliderTargetWeight(L"UH_NOS_02a_0", sliders[29], false, 0, keep);

    for (unsigned int i = 0; i < GetNoseShapeCount(); ++i)
    {
        ECBase::ECString name;
        float weight;
        GetNoseShapeTarget(i, &name, &weight);
        SetSliderTargetWeight(name, 0.0f, true, 0, false);
    }

    unsigned int selectedNose = sliderValues.noseShape;
    if (selectedNose > 0)
    {
        ECBase::ECString name;
        float weight = 0.0f;
        GetNoseShapeTarget(selectedNose - 1, &name, &weight);
        SetSliderTargetWeight(name, weight, true, 0, keep);
    }

    SetSliderTargetWeight(L"UH_EAR_01a_0", sliders[31], false, 0, keep);
    SetSliderTargetWeight(L"UH_EAR_06a_0", sliders[31], true, 0, keep);

    SetSliderTargetWeight(L"UH_EAR_03a_0", sliders[32], true, 0, keep);
    SetSliderTargetWeight(L"UH_EAR_05a_0", sliders[32], false, 0, keep);

    SetSliderTargetWeight(L"UH_NEC_02a_0", sliders[33], false, 0, keep);
    SetSliderTargetWeight(L"UH_NEC_03a_0", sliders[33], true, 0, keep);
}

// FUNCTION: 0x00809980
void GUI::GUIPaperdoll::BuildMorphRecipe(HeadPreset *recipe)
{
    ApplySliderValues(&sliderValues.mouthHeight, true);
    const wchar_t *names[18] = {L"UH_SHP_01a_0",  L"UH_SHP_02a_0",  L"UH_CHM_07a_0",  L"UH_CHM_08a_0", L"UH_CHM_09a_0",
                                L"UHM_CHM_08a_0", L"UEM_CHM_08a_0", L"ULM_CHM_08a_0", L"UH_CHM_10a_0", L"UH_CHM_11a_0",
                                L"UHM_CEF_01a_0", L"UEM_CEF_01a_0", L"ULM_CEF_01a_0", L"UH_CDM_05a_0", L"UH_CDM_07a_0",
                                L"UH_CHF_05a_0",  L"UH_JAW_01a_0",  L"UH_JAW_11a_0"};
    int e4[18] = {0, 0, 0, 0, 0, 0, 1, 2, 0, 0, 0, 1, 2, 0, 0, 0, 0, 0};
    ECBase::ECDynArray<HeadPreset::ModelWeight> tmp(0);

    if (!morphRecipe->names[3].empty())
    {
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
        do
        {
            const wchar_t *s = names[i];
            const float weight = GetMorphTargetWeight(s);
            if (weight > s_morphWeightThreshold || weight < -0.001f)
            {
                SetSliderTargetWeight(s, 0.0f, true, e4[i], false);
            }
            ++i;
        } while (i < 18);
    }

    unsigned char g = sourceCreature->GetGender();
    if (g == ScriptConst::GENDER_MALE)
    {
        SetBlushColor(0.0f);
        SetEyeShadowColor(0.0f);
        SetLipColor(0.0f);
        if (sourceCreature->GetRacialType() == 2)
            SetStubble(0.0f);
    }
    else
    {
        SetBeard(0.0f);
        SetStubble(0.0f);
    }
    HeadPreset *src = morphRecipe;
    recipe->names = src->names;
    recipe->names2 = src->names2;
    recipe->weights = src->weights;
    recipe->values = src->values;
    recipe->materials = src->materials;
    recipe->textures = src->textures;
}

// FUNCTION: 0x00809D50
void GUI::GUIPaperdoll::BuildAndApplyHeadMorph(int unused)
{
    if (!paperCreature.Get())
        return;
    if (!paperCreature.Get()->CCObject::GetCurrentModel())
        return;
    if (morphUpdatesSuspended)
        return;
    morphUpdatesSuspended = 1;
    HeadPreset preset;

    BuildMorphRecipe(&preset);
    morphUpdatesSuspended = 0;
    ComposeMorphTask::ReloadPartModel(&headMorphModel, &preset.names, &headMorphPartNames);
    GetGraphicsStructures()->AddObjectMorphTargets(headMorphModel, L"Head_Morph", &preset);
    CAppearance *appearance = paperCreature.Get()->appearance;
    appearance->morphRef = *headMorphModel->GetMorphSafePointer();
    RefreshPaperCreature(paperCreature.Get()->appearance);
    {
        Multithreading::SynchSafePointer<GraphicsStructures::Morph> tmp(0);
        appearance = paperCreature.Get()->appearance;
        appearance->morphRef = tmp;
    }
    headMorphModel->ClearMorph();
    if (paperdollMode == 1)
    {
        GraphicsStructures::Object *currentModel =
            Animation::ModelObject(paperCreature.Get()->CCObject::GetCurrentModel());
        currentModel->SetPlaceXYZ(&creaturePosition.x);
        currentModel->SetOrientation(&creatureOrientation);
    }
}

// FUNCTION: 0x00809F50
void GUI::GUIPaperdoll::LoadHeadPresetFile(Gff4::StructReader *file, bool applyRaceRule)
{
    {
        Gff4::StructReader::ListPointer names;
        file->MakeListReader(&names, file->GetTemplateView().FindFieldById(Gff4::FieldId::MorphParts));
        const bool valid = names.data != 0 && names.offset != ~0u;
        if (valid)
        {
            // The loop condition reads the list words again on every pass. Without the
            // barrier VC8 carries the words of the validity test into the first pass as
            // two register candidates; they are counted in the loop's header and latch
            // blocks and reverse the colouring order of `this`, the reader and the index.
            _ReadWriteBarrier();
            for (unsigned int i = 0; i < StringCount(names, valid); ++i)
                morphRecipe->names[i] = names.GetElement(i);
        }
    }
    {
        Gff4::StructReader::ListPointer names2;
        file->MakeListReader(&names2, file->GetTemplateView().FindFieldById(Gff4::FieldId::MorphTintFileNames));
        const bool valid2 = names2.data != 0 && names2.offset != ~0u;
        if (valid2)
        {
            _ReadWriteBarrier(); // as above
            for (unsigned int i = 0; i < StringCount(names2, valid2); ++i)
            {
                if (names2.GetElement(i).size() > 0)
                    morphRecipe->names2[i] = names2.GetElement(i);
            }
        }
    }

    Gff4::ListReader morphs =
        Gff4::ReadListField(*file, file->GetTemplateView().FindFieldById(Gff4::FieldId::MorphModelParams));
    if (morphs.base != 0)
    {
        for (unsigned int i = 0; i < ListCount(morphs); ++i)
        {
            Gff4::StructReader element = morphs.GetStructElement(i);
            if (element.dataPtr != 0)
            {
                float fallback = 0.0f;
                SetMorphTargetWeight(element.ReadWStringById(Gff4::FieldId::MorphModelName, ECBase::ECString()),
                                     ReadFloatField(element, Gff4::FieldId::MorphModelValue, &fallback), false);
            }
        }
    }

    Gff4::ListReader values =
        Gff4::ReadListField(*file, file->GetTemplateView().FindFieldById(Gff4::FieldId::MorphMatParams));
    if (values.base != 0)
    {
        for (unsigned int i = 0; i < ListCount(values); ++i)
        {
            Gff4::StructReader element = values.GetStructElement(i);
            if (element.dataPtr != 0)
            {
                HeadPreset::MaterialValue value;
                value.name = element.ReadWStringById(Gff4::FieldId::MorphMatNodeName, ECBase::ECString());
                value.value = element.ReadWStringById(Gff4::FieldId::MorphMatParamName, ECBase::ECString());
                value.component = ReadDwordField(element, Gff4::FieldId::MorphMatParamIndex, 0);
                value.weight = ReadFloatField(element, Gff4::FieldId::MorphMatParamValue, 0.0f);
                ECBase::ECDynArray<HeadPreset::MaterialValue> &entries = morphRecipe->values;
                entries.push_back(value);
            }
        }
    }

    Gff4::ListReader vectors =
        Gff4::ReadListField(*file, file->GetTemplateView().FindFieldById(Gff4::FieldId::MorphMatVecParams));
    if (vectors.base != 0)
    {
        for (unsigned int i = 0; i < ListCount(vectors); ++i)
        {
            Gff4::StructReader element = vectors.GetStructElement(i);
            if (element.dataPtr != 0)
            {
                HeadPreset::MaterialVector vector;
                vector.material = element.ReadWStringById(Gff4::FieldId::MorphMatNodeName, ECBase::ECString());
                vector.parameter = element.ReadWStringById(Gff4::FieldId::MorphMatParamName, ECBase::ECString());
                vector.component = ReadDwordField(element, Gff4::FieldId::MorphMatParamIndex, 0);
                Math::Vector4f fallback(0.0f, 0.0f, 0.0f, 1.0f);
                Math::Vector4f read = element.ReadFloatVector4(
                    element.GetTemplateView().FindFieldById(Gff4::FieldId::MorphMatParamVector), fallback);
                vector.vector.Math::VectorUA4f::VectorUA4f(read);
                ECBase::ECDynArray<HeadPreset::MaterialVector> &entries = morphRecipe->materials;
                entries.push_back(vector);
            }
        }
    }

    Gff4::ListReader textures =
        Gff4::ReadListField(*file, file->GetTemplateView().FindFieldById(Gff4::FieldId::MorphTextures));
    if (textures.base != 0)
    {
        for (unsigned int i = 0; i < ListCount(textures); ++i)
        {
            Gff4::StructReader element = textures.GetStructElement(i);
            if (element.dataPtr != 0)
            {
                HeadPreset::Texture texture;
                texture.part = element.ReadWStringById(Gff4::FieldId::MorphTexNodeName, ECBase::ECString());
                texture.parameter = element.ReadWStringById(Gff4::FieldId::MorphTexParamName, ECBase::ECString());
                texture.texture = element.ReadWStringById(Gff4::FieldId::MorphTexName, ECBase::ECString());
                ECBase::ECDynArray<HeadPreset::Texture> &entries = morphRecipe->textures;
                entries.push_back(texture);
            }
        }
    }

    BuildTattooList(&tattoos);
    if (applyRaceRule && ((sourceCreature->stats.Get()->GetBackground() == 1 && sourceCreature->GetRacialType() == 2) ||
                          (sourceCreature->stats.Get()->GetBackground() == 2 && sourceCreature->GetRacialType() == 1)))
    {
        morphUpdatesSuspended = 1;
        SetTattoo(1.0f);
        morphUpdatesSuspended = 0;
    }
}

// FUNCTION: 0x0080AB30
void GUI::GUIPaperdoll::KeepNonSliderTargets()
{
    float values[50] = {0.0f};
    ApplySliderValues(values, false);
    keptMorphWeights = morphRecipe->weights;
}

// FUNCTION: 0x0080AB80
void GUI::GUIPaperdoll::LoadHeadPresetByName(const ECBase::ECString *key)
{
    Resources name = Resources::Find(*key, DAT_00AF046C);
    if (name.resource == 0)
        return;
    {
        unsigned size = name.Size();
        Gff4::ImageView view(name.Data(), size);
        if (view.IsValid())
        {
            Gff4::StructReader reader;
            view.GetRootStructReader(&reader);
            LoadHeadPresetFile(&reader, true);
        }
    }
}

// FUNCTION: 0x0080AC50
void GUI::GUIPaperdoll::LoadHeadPreset(float preset, bool refresh, bool queue)
{
    if (!queue && refresh)
    {
        if (paperCreature.Get() != 0)
        {
            if (paperCreature.Get() != 0)
            {
                CCObject *o = paperCreature.Get();
                Graphics::IBaseObject *m = o->CCObject::GetCurrentModel();
                m->ClearMorph();
            }
        }
    }
    ResetMorphEditor();
    sliderValues.headPreset = preset;
    int race = GetHeroRaceGenderIndex();
    CharGenMorphConfig *cfg = CharGenMorphConfig::Get();
    const ECBase::ECDynArray<ECBase::ECString> &list = cfg->headPresets[race];
    LoadHeadPresetByName(&list[sliderValues.headPreset]);
    ReadSlidersFromRecipe();
    KeepNonSliderTargets();
    if (refresh)
    {
        if (queue)
        {
            QueueMorphUpdate();
        }
        else
        {
            BuildAndApplyHeadMorph(1);
        }
    }
    if (lister2d0 != 0)
    {
        lister2d0->_purecall();
    }
}

// FUNCTION: 0x0080AD80
void GUI::GUIPaperdoll::SetHeadPreset(float value)
{
    LoadHeadPreset(value, true, true);
}

static inline unsigned ColorCount(ECBase::ECDynArray<ECBase::ECString> GUI::CharGenMorphConfig::*colors)
{
    const GUI::CharGenMorphConfig *config = GUI::CharGenMorphConfig::Get();
    return (config->*colors).size();
}

// FUNCTION: 0x0080ADA0
void GUI::GUIPaperdoll::BuildSliderEntries(std::vector<SliderEntry> *sliders)
{
    sliders->push_back(
        SliderEntry(0, 0x5b7cc, &GUIPaperdoll::SetMouthHeight, &GUIPaperdoll::GetMouthHeight, false, -1.0f, 1.0f));
    sliders->push_back(
        SliderEntry(1, 0x5b7cd, &GUIPaperdoll::SetLipSize, &GUIPaperdoll::GetLipSize, false, -1.0f, 1.0f));
    sliders->push_back(
        SliderEntry(2, 0x5b7ce, &GUIPaperdoll::SetMouthWidth, &GUIPaperdoll::GetMouthWidth, false, -1.0f, 1.0f));
    sliders->push_back(SliderEntry(3, 0x5b7cf, &GUIPaperdoll::SetOverbiteUnderbite, &GUIPaperdoll::GetOverbiteUnderbite,
                                   false, -1.0f, 1.0f));
    sliders->push_back(
        SliderEntry(10, 0x5b7b9, &GUIPaperdoll::SetEyeShape, &GUIPaperdoll::GetEyeShape, true, 0.0f, 4.0f));
    sliders->push_back(
        SliderEntry(4, 0x5b7bc, &GUIPaperdoll::SetEyeSpacing, &GUIPaperdoll::GetEyeSpacing, false, -1.0f, 1.0f));
    sliders->push_back(
        SliderEntry(5, 0x5b7bd, &GUIPaperdoll::SetEyeHeight, &GUIPaperdoll::GetEyeHeight, false, -1.0f, 1.0f));
    sliders->push_back(
        SliderEntry(6, 0x5b7ba, &GUIPaperdoll::SetEyeSize, &GUIPaperdoll::GetEyeSize, false, -1.0f, 1.0f));
    sliders->push_back(SliderEntry(7, 0x5b7be, &GUIPaperdoll::SetEyeColor, &GUIPaperdoll::GetEyeColor, true, 0.0f,
                                   ColorCount(&CharGenMorphConfig::eyeColors) - 1.0f));
    sliders->push_back(SliderEntry(11, 0x5b7d1, &GUIPaperdoll::SetCheekboneDepth, &GUIPaperdoll::GetCheekboneDepth,
                                   false, -1.0f, 1.0f));
    sliders->push_back(SliderEntry(12, 0x5b7d3, &GUIPaperdoll::SetCheekboneWidth, &GUIPaperdoll::GetCheekboneWidth,
                                   false, -1.0f, 1.0f));
    sliders->push_back(SliderEntry(13, 0x5b7d4, &GUIPaperdoll::SetCheekShallowFull, &GUIPaperdoll::GetCheekShallowFull,
                                   false, 0.0f, 1.0f));
    sliders->push_back(SliderEntry(14, 0x5b7d5, &GUIPaperdoll::SetCheekboneHeight, &GUIPaperdoll::GetCheekboneHeight,
                                   false, -1.0f, 1.0f));
    sliders->push_back(
        SliderEntry(15, 0x5b7d2, &GUIPaperdoll::SetCheekWidth, &GUIPaperdoll::GetCheekWidth, false, 0.0f, 1.0f));
    sliders->push_back(
        SliderEntry(16, 0x5b7bf, &GUIPaperdoll::SetBrowDepth, &GUIPaperdoll::GetBrowDepth, false, -1.0f, 1.0f));
    sliders->push_back(
        SliderEntry(17, 0x5b7c0, &GUIPaperdoll::SetBrowHeight, &GUIPaperdoll::GetBrowHeight, false, -1.0f, 1.0f));
    sliders->push_back(
        SliderEntry(18, 0x5b7d6, &GUIPaperdoll::SetChinHeight, &GUIPaperdoll::GetChinHeight, false, -1.0f, 1.0f));
    sliders->push_back(
        SliderEntry(19, 0x5b7d7, &GUIPaperdoll::SetChinDepth, &GUIPaperdoll::GetChinDepth, false, -1.0f, 1.0f));
    sliders->push_back(
        SliderEntry(20, 0x5b7d8, &GUIPaperdoll::SetChinWidth, &GUIPaperdoll::GetChinWidth, false, -1.0f, 1.0f));
    sliders->push_back(
        SliderEntry(21, 0x5b7d9, &GUIPaperdoll::SetJawWidth, &GUIPaperdoll::GetJawWidth, false, -1.0f, 1.0f));
    {
        float shapes = GetNoseShapeCount();
        sliders->push_back(
            SliderEntry(30, 0x5b7c2, &GUIPaperdoll::SetNoseShape, &GUIPaperdoll::GetNoseShape, true, 0.0f, shapes));
    }
    sliders->push_back(
        SliderEntry(22, 0x5b7c7, &GUIPaperdoll::SetBridgeDepth, &GUIPaperdoll::GetBridgeDepth, false, -1.0f, 1.0f));
    sliders->push_back(
        SliderEntry(23, 0x5b7c8, &GUIPaperdoll::SetBridgeWidth, &GUIPaperdoll::GetBridgeWidth, false, -1.0f, 1.0f));
    sliders->push_back(
        SliderEntry(24, 0x5b7c5, &GUIPaperdoll::SetNoseHeight, &GUIPaperdoll::GetNoseHeight, false, -1.0f, 1.0f));
    sliders->push_back(
        SliderEntry(25, 0x5b7c4, &GUIPaperdoll::SetNoseDepth, &GUIPaperdoll::GetNoseDepth, false, -1.0f, 1.0f));
    sliders->push_back(
        SliderEntry(26, 0x5b7c9, &GUIPaperdoll::SetTipWidth, &GUIPaperdoll::GetTipWidth, false, -1.0f, 1.0f));
    sliders->push_back(
        SliderEntry(27, 0x5b7c3, &GUIPaperdoll::SetNoseSize, &GUIPaperdoll::GetNoseSize, false, -1.0f, 1.0f));
    sliders->push_back(
        SliderEntry(28, 0x5b7ca, &GUIPaperdoll::SetTipDepth, &GUIPaperdoll::GetTipDepth, false, -1.0f, 1.0f));
    sliders->push_back(
        SliderEntry(29, 0x5b7c6, &GUIPaperdoll::SetNostrilWidth, &GUIPaperdoll::GetNostrilWidth, false, -1.0f, 1.0f));
    sliders->push_back(
        SliderEntry(31, 0x5b7db, &GUIPaperdoll::SetEarHeight, &GUIPaperdoll::GetEarHeight, false, -1.0f, 1.0f));
    sliders->push_back(
        SliderEntry(32, 0x5b7dc, &GUIPaperdoll::SetEarSize, &GUIPaperdoll::GetEarSize, false, -1.0f, 1.0f));
    // Match VC8 SP1 stack-slot partitioning between sliders 0..33 and 34..60.
    switch (0)
    {
    default:
        sliders->push_back(SliderEntry(33, 0x5b7dd, &GUIPaperdoll::SetNeckThickness, &GUIPaperdoll::GetNeckThickness,
                                       false, -1.0f, 1.0f));
        {
            float tattoos = GetTattooCount() - 0.999f;
            sliders->push_back(
                SliderEntry(34, 0x5b7ad, &GUIPaperdoll::SetTattoo, &GUIPaperdoll::GetTattoo, true, 0.0f, tattoos));
        }
    }
    sliders->push_back(SliderEntry(35, 0x5b7ae, &GUIPaperdoll::SetTattooColor, &GUIPaperdoll::GetTattooColor, true,
                                   0.0f, ColorCount(&CharGenMorphConfig::tattooColors) - 1.0f));
    sliders->push_back(SliderEntry(36, 0x5b7af, &GUIPaperdoll::SetTattooIntensity, &GUIPaperdoll::GetTattooIntensity,
                                   false, 0.4f, 1.0f));
    sliders->push_back(
        SliderEntry(37, 0x5b7b4, &GUIPaperdoll::SetEyebrows, &GUIPaperdoll::GetEyebrows, true, -1.0f, 3.0f));
    {
        int race = GetHeroRaceGenderIndex();
        const CharGenMorphConfig *config = CharGenMorphConfig::Get();
        const unsigned count = config->headPresets[race].size();
        sliders->push_back(
            SliderEntry(40, L"", &GUIPaperdoll::SetHeadPreset, &GUIPaperdoll::GetHeadPreset, true, 0.0f, count - 1.0f));
    }
    {
        int race = GetHeroRaceGenderIndex();
        const CharGenMorphConfig *config = CharGenMorphConfig::Get();
        const unsigned count = config->list70[race].size();
        sliders->push_back(
            SliderEntry(41, 0x5b7b0, &GUIPaperdoll::SetHair, &GUIPaperdoll::GetHair, true, 0.0f, count - 1.0f));
    }
    sliders->push_back(SliderEntry(50, 0x5b7df, &GUIPaperdoll::SetPortraitLookUpDown,
                                   &GUIPaperdoll::GetPortraitLookUpDown, false, -30.0f, 30.0f));
    sliders->push_back(SliderEntry(51, 0x5b7e0, &GUIPaperdoll::SetPortraitTurnLeftRight,
                                   &GUIPaperdoll::GetPortraitTurnLeftRight, false, -45.0f, 45.0f));
    sliders->push_back(SliderEntry(52, 0x5b7e1, &GUIPaperdoll::SetPortraitCameraDistance,
                                   &GUIPaperdoll::GetPortraitCameraDistance, false, 0.5f, 0.72f));
    sliders->push_back(SliderEntry(53, 0x5b7e2, &GUIPaperdoll::SetPortraitMoveLeftRight,
                                   &GUIPaperdoll::GetPortraitMoveLeftRight, false, -0.036f, 0.036f));
    sliders->push_back(SliderEntry(54, 0x5b7e3, &GUIPaperdoll::SetPortraitMoveUpDown,
                                   &GUIPaperdoll::GetPortraitMoveUpDown, false, -0.02f, 0.1f));
    sliders->push_back(SliderEntry(56, 0x5b7e4, &GUIPaperdoll::SetPortraitBackground,
                                   &GUIPaperdoll::GetPortraitBackground, true, 1.0f, 20.0f));
    {
        float expressions = GetPortraitExpressionMax();
        sliders->push_back(SliderEntry(57, 0x5b7e5, &GUIPaperdoll::SetPortraitExpression,
                                       &GUIPaperdoll::GetPortraitExpression, false, 0.0f, expressions));
    }
    if (paperCreature.Get()->GetGender() == ScriptConst::GENDER_MALE)
    {
        int race = GetHeroRaceGenderIndex();
        const CharGenMorphConfig *beardConfig = CharGenMorphConfig::Get();
        if (beardConfig->beards[race].size() != 0)
        {
            race = GetHeroRaceGenderIndex();
            const CharGenMorphConfig *config = CharGenMorphConfig::Get();
            const unsigned count = config->beards[race].size();
            sliders->push_back(
                SliderEntry(42, 0x5b7b1, &GUIPaperdoll::SetBeard, &GUIPaperdoll::GetBeard, true, 0.0f, count - 1.0f));
            sliders->push_back(SliderEntry(43, 0x5b7b2, &GUIPaperdoll::SetHairColor, &GUIPaperdoll::GetHairColor, true,
                                           0.0f, ColorCount(&CharGenMorphConfig::hairColors) - 1.0f));
        }
        else
        {
            sliders->push_back(SliderEntry(43, 0x5b7b3, &GUIPaperdoll::SetHairColor, &GUIPaperdoll::GetHairColor, true,
                                           0.0f, ColorCount(&CharGenMorphConfig::hairColors) - 1.0f));
        }
        if (sourceCreature->GetRacialType() != 2)
        {
            sliders->push_back(
                SliderEntry(38, 0x5b7b5, &GUIPaperdoll::SetStubble, &GUIPaperdoll::GetStubble, true, 0.0f, 15.0f));
            sliders->push_back(SliderEntry(39, 0x5b7b6, &GUIPaperdoll::SetEyebrowColor, &GUIPaperdoll::GetEyebrowColor,
                                           true, 0.0f, ColorCount(&CharGenMorphConfig::eyebrowColors) - 1.0f));
        }
        else
        {
            sliders->push_back(SliderEntry(39, 0x5b7b7, &GUIPaperdoll::SetEyebrowColor, &GUIPaperdoll::GetEyebrowColor,
                                           true, 0.0f, ColorCount(&CharGenMorphConfig::eyebrowColors) - 1.0f));
        }
    }
    else
    {
        sliders->push_back(SliderEntry(43, 0x5b7b3, &GUIPaperdoll::SetHairColor, &GUIPaperdoll::GetHairColor, true,
                                       0.0f, ColorCount(&CharGenMorphConfig::hairColors) - 1.0f));
        sliders->push_back(SliderEntry(46, 0x5b7a7, &GUIPaperdoll::SetBlushColor, &GUIPaperdoll::GetBlushColor, true,
                                       0.0f, ColorCount(&CharGenMorphConfig::blushColors) - 1.0f));
        sliders->push_back(SliderEntry(47, 0x5b7a8, &GUIPaperdoll::SetBlushIntensity, &GUIPaperdoll::GetBlushIntensity,
                                       false, 0.0f, 1.0f));
        sliders->push_back(SliderEntry(8, 0x5b7ab, &GUIPaperdoll::SetEyeShadowColor, &GUIPaperdoll::GetEyeShadowColor,
                                       true, 0.0f, ColorCount(&CharGenMorphConfig::eyeShadowColors) - 1.0f));
        sliders->push_back(SliderEntry(9, 0x5b7ac, &GUIPaperdoll::SetEyeShadowIntensity,
                                       &GUIPaperdoll::GetEyeShadowIntensity, false, 0.0f, 1.0f));
        sliders->push_back(SliderEntry(48, 0x5b7a9, &GUIPaperdoll::SetLipColor, &GUIPaperdoll::GetLipColor, true, 0.0f,
                                       ColorCount(&CharGenMorphConfig::lipColors) - 1.0f));
        sliders->push_back(SliderEntry(49, 0x5b7aa, &GUIPaperdoll::SetLipIntensity, &GUIPaperdoll::GetLipIntensity,
                                       false, 0.0f, 1.0f));
        sliders->push_back(SliderEntry(39, 0x5b7b7, &GUIPaperdoll::SetEyebrowColor, &GUIPaperdoll::GetEyebrowColor,
                                       true, 0.0f, ColorCount(&CharGenMorphConfig::eyebrowColors) - 1.0f));
    }
    sliders->push_back(SliderEntry(44, 0x5b7a5, &GUIPaperdoll::SetSkinComplexion, &GUIPaperdoll::GetSkinComplexion,
                                   true, 0.0f, ColorCount(&CharGenMorphConfig::skinComplexions) - 1.0f));
    sliders->push_back(SliderEntry(45, 0x5b7a6, &GUIPaperdoll::SetSkinTone, &GUIPaperdoll::GetSkinTone, true, 0.0f,
                                   ColorCount(&CharGenMorphConfig::skinTones) - 1.0f));
}

// The exe shares this with other identical functions (0x005BDCF0).
void GUI::GUIPaperdoll::Command::Finish()
{
}

unsigned int GUI::GUIPaperdoll::GetEyeShapeCount()
{
    return 4;
}

float GUI::GUIPaperdoll::s_cameraBlendExtraSeconds;

// FUNCTION: 0x00AD35F0 `dynamic initializer for 'ECBase::ECDynArray<std::pair<ECBase::ECString,unsigned int>>::s_default''
// FUNCTION: 0x00AD8920 `dynamic atexit destructor for 'ECBase::ECDynArray<std::pair<ECBase::ECString,unsigned int>>::s_default''
