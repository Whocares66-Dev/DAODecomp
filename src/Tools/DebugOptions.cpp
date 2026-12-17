#include "PCH/GamePCH.h"
#include "WStringMap.h"
#include "DebugOptions.h"
#include "CClientExoApp.h"
#include "CClientOptions.h"
#include "IniFile.h"
#include "SmartData/MemberIterator.h"
#include "ECBase/ECString.h"

// Sets an option's default and registers it under its ini name.
#define INIT_OPTION(object, attribute, value, name)                                                                    \
    *(attribute).GetValueAddress() = (value);                                                                          \
    (object).AddNamedMember(name, &(attribute))

extern CClientOptions *g_ClientOptions;

// FUNCTION: 0x006F87A0
float *DebugOptions::GetSliderRange(const ECBase::ECString *name)
{
    return &sliderRanges.GetOrDefault(*name).a;
}

// FUNCTION: 0x006F8960 WStringMap<DebugOptions::Range>::Insert
template bool WStringMap<DebugOptions::Range>::Insert(const ECBase::ECString &, const DebugOptions::Range &);

// FUNCTION: 0x006F89F0 WStringMap<DebugOptions::Range>::WStringMap
template WStringMap<DebugOptions::Range>::WStringMap(DebugOptions::Range);

// FUNCTION: 0x006F8A80
DebugOptions::DebugOptions() : sliderRanges(Range(0.0f, 0.0f))
{
    INIT_OPTION(*this, enableDebugHelpers, false, "EnableDebugHelpers");
    INIT_OPTION(*this, showConversationResponsesImmediately, false, "ShowConversationResponsesImmediately");
    INIT_OPTION(*this, skipCharGen, false, "SkipCharGen");
    INIT_OPTION(*this, suppressWarningPopups, false, "SuppressWarningPopups");
    INIT_OPTION(*this, enableController, false, "EnableController");
    INIT_OPTION(*this, delayCameraLookTime, 0.0f, "DelayCameraLookTime");
    INIT_OPTION(*this, delayCameraLookOffset, 30.0f, "DelayCameraLookOffset");
    INIT_OPTION(*this, disableItemGrouping, false, "DisableItemGrouping");
    INIT_OPTION(*this, screenEdgePanningPixels, 1, "ScreenEdgePanningPixels");
    INIT_OPTION(*this, enableQuickSaveLoadWhileDebugging, false, "EnableQuickSaveLoadWhileDebugging");
    INIT_OPTION(*this, suppressPartyActionDisplay, false, "SuppressPartyActionDisplay");
    INIT_OPTION(*this, useOptimizedPhysics, true, "UseOptimizedPhysics");
    INIT_OPTION(*this, charCreatorCharGen, false, "CharCreatorCharGen");
    INIT_OPTION(*this, showLocStringIDs, false, "ShowLocStringIDs");
    INIT_OPTION(*this, disableGUICaching, false, "DisableGUICaching");

    sliderRanges.Insert(L"DelayCameraLookTime", Range(0.0f, 0.8f));
    sliderRanges.Insert(L"DelayCameraLookOffset", Range(0.0f, 30.0f));
    sliderRanges.Insert(L"ScreenEdgePanningPixels", Range(0.0f, 20.0f));

    INIT_OPTION(obj2A0, disableCutscenes, false, "DisableCutscenes");
    INIT_OPTION(obj2A0, stfu, false, "STFU");
    INIT_OPTION(obj2A0, disableSoundOcclusion, false, "DisableSoundOcclusion");
    INIT_OPTION(obj2A0, disableMovies, false, "DisableMovies");
    INIT_OPTION(obj2A0, enableOcclusionCulling, true, "EnableOcclusionCulling");
    INIT_OPTION(obj2A0, enableCharacterLightRig, false, "EnableCharacterLightRig");
    INIT_OPTION(obj2A0, enableAnimation, true, "EnableAnimation");
    INIT_OPTION(obj2A0, enableFullPixelShaders, true, "EnableFullPixelShaders");
    INIT_OPTION(obj2A0, enableTrees, true, "EnableTrees");
    INIT_OPTION(obj2A0, enableAdaptiveLod, true, "EnableAdaptiveLod");

    defaultSubmissionQueue.GetValueAddress()->Assign(L"DADefaultSub");
    obj2A0.AddNamedMember("DefaultSubmissionQueue", &defaultSubmissionQueue);

    INIT_OPTION(obj2A0, forceTextureMemoryLimit, false, "ForceTextureMemoryLimit");
    INIT_OPTION(obj2A0, enableDefaultPoolTextures, false, "EnableDefaultPoolTextures");
    INIT_OPTION(obj2A0, showRawFormattingTags, false, "ShowRawFormattingTags");
    INIT_OPTION(obj2A0, useTestServer, false, "UseTestServer");
    INIT_OPTION(obj2A0, enablePlasmaLogging, false, "EnablePlasmaLogging");
    INIT_OPTION(obj2A0, forceTrainingTutorials, false, "ForceTrainingTutorials");
}

void DebugOptions::SaveToDragonAgeIni()
{
}

// FUNCTION: 0x006F9CE0
DebugOptions::~DebugOptions()
{
}

// FUNCTION: 0x006F9F60
void DebugOptions::LoadFromDragonAgeIni()
{
    IniFile ini;
    ECBase::ECString value;
    for (SmartData::MemberIterator it(static_cast<SmartData::IAttribute *>(this)); it.IsValid(); it.MoveNext())
    {
        if (ini.ReadIniString(value, g_ClientOptions->settingsDirectory + L"DragonAge.ini", s_iniSectionName,
                              *it.GetName()))
        {
            it.GetValue()->SetFromText(&value);
        }
    }
    for (SmartData::MemberIterator it2(static_cast<SmartData::IAttribute *>(&obj2A0)); it2.IsValid(); it2.MoveNext())
    {
        if (ini.ReadIniString(value, g_ClientOptions->settingsDirectory + L"DragonAge.ini", s_iniSectionName,
                              *it2.GetName()))
        {
            it2.GetValue()->SetFromText(&value);
        }
    }
}

ECBase::ECString DebugOptions::s_iniSectionName("DebugOptions");
