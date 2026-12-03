#include "WStringMap.h"
#include "DebugOptions.h"
#include "CClientOptions.h"
#include "IniFile.h"
#include "SmartData/MemberIterator.h"
#include "ECBase/ECString.h"

template <class T>
static __forceinline void InitOption(SmartData::SmartObject &obj, SmartData::Attribute<T> &attr, T value,
                                     const char *name)
{
    *attr.GetValueAddress() = value;
    obj.AddNamedMember(name, &attr);
}

__forceinline IniFile::~IniFile()
{
    Clear();
}

extern CClientOptions *g_ClientOptions;

// FUNCTION: 0x005E5C20
DebugOptions::DebugOptions(const DebugOptions &other)
    : SmartData::SmartObject(other), enableDebugHelpers(other.enableDebugHelpers),
      showConversationResponsesImmediately(other.showConversationResponsesImmediately), skipCharGen(other.skipCharGen),
      suppressWarningPopups(other.suppressWarningPopups), enableController(other.enableController),
      delayCameraLookTime(other.delayCameraLookTime), delayCameraLookOffset(other.delayCameraLookOffset),
      disableItemGrouping(other.disableItemGrouping), screenEdgePanningPixels(other.screenEdgePanningPixels),
      charCreatorCharGen(other.charCreatorCharGen), showLocStringIDs(other.showLocStringIDs),
      disableGUICaching(other.disableGUICaching), disableCutscenes(other.disableCutscenes), stfu(other.stfu),
      disableSoundOcclusion(other.disableSoundOcclusion), disableMovies(other.disableMovies),
      enableOcclusionCulling(other.enableOcclusionCulling), enableCharacterLightRig(other.enableCharacterLightRig),
      enableAnimation(other.enableAnimation), enableFullPixelShaders(other.enableFullPixelShaders),
      enableTrees(other.enableTrees), enableAdaptiveLod(other.enableAdaptiveLod),
      defaultSubmissionQueue(other.defaultSubmissionQueue), forceTextureMemoryLimit(other.forceTextureMemoryLimit),
      enableDefaultPoolTextures(other.enableDefaultPoolTextures), showRawFormattingTags(other.showRawFormattingTags),
      useTestServer(other.useTestServer), enableQuickSaveLoadWhileDebugging(other.enableQuickSaveLoadWhileDebugging),
      suppressPartyActionDisplay(other.suppressPartyActionDisplay), useOptimizedPhysics(other.useOptimizedPhysics),
      enablePlasmaLogging(other.enablePlasmaLogging), forceTrainingTutorials(other.forceTrainingTutorials),
      sliderRanges(other.sliderRanges), obj2A0(other.obj2A0)
{
}

// FUNCTION: 0x006F8A80
DebugOptions::DebugOptions() : sliderRanges(Range(0.0f, 0.0f))
{
    InitOption(*this, enableDebugHelpers, false, "EnableDebugHelpers");
    InitOption(*this, showConversationResponsesImmediately, false, "ShowConversationResponsesImmediately");
    InitOption(*this, skipCharGen, false, "SkipCharGen");
    InitOption(*this, suppressWarningPopups, false, "SuppressWarningPopups");
    InitOption(*this, enableController, false, "EnableController");
    InitOption(*this, delayCameraLookTime, 0.0f, "DelayCameraLookTime");
    InitOption(*this, delayCameraLookOffset, 30.0f, "DelayCameraLookOffset");
    InitOption(*this, disableItemGrouping, false, "DisableItemGrouping");
    InitOption(*this, screenEdgePanningPixels, 1, "ScreenEdgePanningPixels");
    InitOption(*this, enableQuickSaveLoadWhileDebugging, false, "EnableQuickSaveLoadWhileDebugging");
    InitOption(*this, suppressPartyActionDisplay, false, "SuppressPartyActionDisplay");
    InitOption(*this, useOptimizedPhysics, true, "UseOptimizedPhysics");
    InitOption(*this, charCreatorCharGen, false, "CharCreatorCharGen");
    InitOption(*this, showLocStringIDs, false, "ShowLocStringIDs");
    InitOption(*this, disableGUICaching, false, "DisableGUICaching");

    sliderRanges.Insert(L"DelayCameraLookTime", Range(0.0f, 0.8f));
    sliderRanges.Insert(L"DelayCameraLookOffset", Range(0.0f, 30.0f));
    sliderRanges.Insert(L"ScreenEdgePanningPixels", Range(0.0f, 20.0f));

    InitOption(obj2A0, disableCutscenes, false, "DisableCutscenes");
    InitOption(obj2A0, stfu, false, "STFU");
    InitOption(obj2A0, disableSoundOcclusion, false, "DisableSoundOcclusion");
    InitOption(obj2A0, disableMovies, false, "DisableMovies");
    InitOption(obj2A0, enableOcclusionCulling, true, "EnableOcclusionCulling");
    InitOption(obj2A0, enableCharacterLightRig, false, "EnableCharacterLightRig");
    InitOption(obj2A0, enableAnimation, true, "EnableAnimation");
    InitOption(obj2A0, enableFullPixelShaders, true, "EnableFullPixelShaders");
    InitOption(obj2A0, enableTrees, true, "EnableTrees");
    InitOption(obj2A0, enableAdaptiveLod, true, "EnableAdaptiveLod");

    defaultSubmissionQueue.GetValueAddress()->Assign(L"DADefaultSub");
    obj2A0.AddNamedMember("DefaultSubmissionQueue", &defaultSubmissionQueue);

    InitOption(obj2A0, forceTextureMemoryLimit, false, "ForceTextureMemoryLimit");
    InitOption(obj2A0, enableDefaultPoolTextures, false, "EnableDefaultPoolTextures");
    InitOption(obj2A0, showRawFormattingTags, false, "ShowRawFormattingTags");
    InitOption(obj2A0, useTestServer, false, "UseTestServer");
    InitOption(obj2A0, enablePlasmaLogging, false, "EnablePlasmaLogging");
    InitOption(obj2A0, forceTrainingTutorials, false, "ForceTrainingTutorials");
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
        if (ini.ReadIniString(value, g_ClientOptions->str550 + L"DragonAge.ini", s_iniSectionName,
                              *static_cast<const ECBase::ECString *>(it.GetName())))
        {
            static_cast<SmartData::IAttribute *>(it.GetValue())->SetFromText(&value);
        }
    }
    for (SmartData::MemberIterator it2(static_cast<SmartData::IAttribute *>(&obj2A0)); it2.IsValid(); it2.MoveNext())
    {
        if (ini.ReadIniString(value, g_ClientOptions->str550 + L"DragonAge.ini", s_iniSectionName,
                              *static_cast<const ECBase::ECString *>(it2.GetName())))
        {
            static_cast<SmartData::IAttribute *>(it2.GetValue())->SetFromText(&value);
        }
    }
}

// From src/Tools/0x006F87A0_DebugOptions_GetSliderRange.cpp
// FUNCTION: 0x006F87A0
float *DebugOptions::GetSliderRange(void *name)
{
    // the slider ranges have WStringMap's shape (map, name, default at +0x28)
    return reinterpret_cast<float *>(&reinterpret_cast<WStringMap<Range> &>(sliderRanges)
                                          .GetOrDefault(*static_cast<const ECBase::ECString *>(name)));
}

ECBase::ECString DebugOptions::s_iniSectionName("DebugOptions");

__declspec(noinline) void DebugOptions::SaveToDragonAgeIni()
{
}

// folded in the exe with WStringMap<Multithreading::SynchSafePointer<Graphics::Texture> >::GetOrDefault (0x004F7140)
template <>
__declspec(noinline) DebugOptions::Range &WStringMap<DebugOptions::Range>::GetOrDefault(const ECBase::ECString &key)
{
    Map::const_iterator found = map.find(key);
    return found != map.end() ? const_cast<DebugOptions::Range &>(found->second) : defaultValue;
}
