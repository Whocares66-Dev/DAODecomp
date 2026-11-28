#include <windows.h>
#include <shlobj.h>
#ifdef CreateDirectory
#undef CreateDirectory
#endif
#include "CClientOptions.h"

#include "ECLog.h"
#include "EngineServices.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"

namespace ECFileAccess
{
bool __cdecl CreateDirectory(const ECBase::ECString &path, bool recursive);
}

template <> ECBase::ECDynArray<SmartData::SmartObject *>::ECDynArray(unsigned int count);
template <> ECBase::ECDynArray<ECBase::ECDynArray<ECBase::ECString> >::ECDynArray(unsigned int count);
template <> ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString> >::ECDynArray(unsigned int count);
template <> ECBase::ECDynArray<std::pair<int, int> >::ECDynArray(unsigned int count);
template <> ECBase::ECDynArray<int>::ECDynArray(unsigned int count);
template <> ECBase::ECDynArray<SmartData::Attribute<int> >::ECDynArray(unsigned int count);
template <> void std::vector<ECBase::ECString>::push_back(const ECBase::ECString &val);
template <> void std::vector<SmartData::SmartObject *>::resize(size_type n);
template <> void std::vector<ECBase::ECDynArray<ECBase::ECString> >::resize(size_type n);

template <class T, class V>
static __forceinline void RegisterOption(CClientOptions *options, unsigned int group, SmartData::Attribute<T> &option,
                                         V value, const char *name)
{
    *option.GetValueAddress() = value;
    options->tabs[group]->AddNamedMember(name, &option);
    options->v874[group].push_back(name);
}

static __forceinline void RegisterStringOption(CClientOptions *options, unsigned int group,
                                               SmartData::Attribute<ECBase::ECString> &option, const wchar_t *value,
                                               const char *name)
{
    option.GetValueAddress()->Assign(value);
    options->tabs[group]->AddNamedMember(name, &option);
    options->v874[group].push_back(name);
}

static __forceinline const wchar_t &PathCharacter(const ECBase::ECString &path, unsigned index)
{
    return index <= path.size() ? path[index] : path[path.size()];
}

static __forceinline void RegisterGroupTab(CClientOptions &options, int group)
{
    options.tabs[group] = new SmartData::SmartObject();
    options.AddNamedMember(CClientOptions::s_groupNames[group], options.tabs[group]);
}

template <>
inline __declspec(noinline) SmartData::Attribute<int>::Attribute(const int &value) throw() : InternalStorage<int>(value)
{
}

template <>
inline __declspec(noinline) SmartData::Attribute<bool>::Attribute(const bool &value) throw()
    : InternalStorage<bool>(value)
{
}

template <> inline __declspec(noinline) bool *SmartData::Attribute<bool>::GetValueAddress()
{
    return &value;
}

template <> inline __declspec(noinline) int *SmartData::Attribute<int>::GetValueAddress()
{
    return &value;
}

template <>
inline __declspec(noinline) SmartData::Attribute<float>::Attribute(const float &value) throw()
    : InternalStorage<float>(value)
{
}

// FUNCTION: 0x005E7DD0
CClientOptions::CClientOptions()
    : screenResList(ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString> >(0)),
      antialiasList(ECBase::ECDynArray<SmartData::Attribute<int> >(0)), unk93C(false)
{
    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        RegisterMessageHandlers();
    }

    tabs.resize(6);
    v874.resize(6);
    for (int i = 0; i < 6; ++i)
    {
        RegisterGroupTab(*this, i);
    }

    // Group 0: GameOptions
    RegisterOption(this, 0, attr58, 0x410, "IniVersion");
    RegisterOption(this, 0, attr68, 1, "DifficultyLevel");
    RegisterOption(this, 0, attr78, 0, "SubtitlesLevel");
    RegisterOption(this, 0, attr88, true, "ShowGore");
    RegisterOption(this, 0, attr98, true, "ShowTutorials");
    RegisterOption(this, 0, attrA8, 1, "PlotAssist");
    RegisterOption(this, 0, attrB8, false, "AutoPauseCombat");
    RegisterOption(this, 0, attrC8, true, "AutoSave");
    RegisterOption(this, 0, attrD8, true, "ShowPartyDamageNumbers");
    RegisterOption(this, 0, attrE8, true, "ShowHostileDamageNumbers");
    RegisterOption(this, 0, attrF8, true, "ShowSpecialMoveFloaties");
    RegisterStringOption(this, 0, attr118, L"", "Locale");
    RegisterStringOption(this, 0, attr140, L"", "VOLanguage");
    RegisterStringOption(this, 0, attr168, L"single player", "LastCampaign");
    RegisterOption(this, 0, attr190, 5.0f, "AchievementDisplayTime");
    RegisterStringOption(this, 0, attr1A0, L"", "LastPlayedGame");
    RegisterOption(this, 0, attr1C8, 0, "CompletedTraining");
    RegisterOption(this, 0, attr1D8, true, "LootShimmer");
    RegisterOption(this, 0, attr1E8, false, "SkipWelcomeMessage");
    RegisterOption(this, 0, attr1F8, true, "ScreenEdgePanning");

    // Group 1: OnlineOptions
    RegisterStringOption(this, 1, attr208, L"", "NucleusOnlineLoginAuthenticationToken");
    RegisterOption(this, 1, attr230, true, "EnableOnlineAutoLogin");
    RegisterOption(this, 1, attr240, false, "EnableOneTimeOnlineAutoLogin");
    RegisterOption(this, 1, attr250, true, "EnableOnlineFeatures");
    RegisterOption(this, 1, attr260, true, "EnableOnlineTelemetry");
    RegisterOption(this, 1, attr270, true, "EnableOnlineStats");
    RegisterOption(this, 1, autoDownloadOffers, true, "AutoDownloadOffers");
    RegisterOption(this, 1, installPromptInGame, true, "InstallPromptInGame");
    RegisterOption(this, 1, autoDownloadOldEntitlements, false, "AutoDownloadOldEntitlements");
    RegisterOption(this, 1, autoScreenshots, true, "AutoScreenshots");
    RegisterOption(this, 1, autoUploadScreenshot, false, "AutoUploadScreenshot");
    RegisterOption(this, 1, autoUploadAchievements, false, "AutoUploadAchievements");
    RegisterOption(this, 1, autoUploadProfile, true, "AutoUploadProfile");
    RegisterOption(this, 1, autoUploadStats, false, "AutoUploadStats");
    RegisterOption(this, 1, autoScreenshotsNotification, true, "AutoScreenshotsNotification");
    RegisterOption(this, 1, screenshotFilterOption, 0, "ScreenshotFilterOption");
    RegisterOption(this, 1, shownServerClosed, false, "ShownServerClosed");

    // Group 2: ControlOptions
    RegisterOption(this, 2, invertXAxis, false, "InvertXAxis");
    RegisterOption(this, 2, invertYAxis, false, "InvertYAxis");
    RegisterOption(this, 2, swapMouseButtons, false, "SwapMouseButtons");
    RegisterOption(this, 2, mouseSensitivity, 1.0f, "MouseSensitivity");
    RegisterOption(this, 2, mouseZoomSensitivity, 2.0f, "MouseZoomSensitivity");

    // Group 3: AudioOptions
    RegisterOption(this, 3, soundDisabled, false, "SoundDisabled");
    RegisterOption(this, 3, sFXDisabled, false, "SFXDisabled");
    RegisterOption(this, 3, dialogDisabled, false, "DialogDisabled");
    RegisterOption(this, 3, musicDisabled, false, "MusicDisabled");
    RegisterOption(this, 3, musicSystemDisabled, false, "MusicSystemDisabled");
    RegisterOption(this, 3, useStereoSound, false, "UseStereoSound");
    RegisterOption(this, 3, soundFXVolume, 10.0f, "SoundFXVolume");
    RegisterOption(this, 3, dialogVolume, 10.0f, "DialogVolume");
    RegisterOption(this, 3, musicVolume, 10.0f, "MusicVolume");

    // Group 4: VideoOptions
    RegisterOption(this, 4, fullScreen, true, "FullScreen");
    RegisterOption(this, 4, resolutionWidth, 0x400, "ResolutionWidth");
    RegisterOption(this, 4, resolutionHeight, 0x300, "ResolutionHeight");
    RegisterOption(this, 4, refreshRate, 0x3c, "RefreshRate");
    RegisterOption(this, 4, useVSync, false, "UseVSync");
    RegisterOption(this, 4, useTrilinearFiltering, false, "UseTrilinearFiltering");
    RegisterOption(this, 4, useTripleBuffering, false, "UseTripleBuffering");
    RegisterOption(this, 4, useDesktopGamma, false, "UseDesktopGamma");
    RegisterOption(this, 4, gamma, 0.5f, "Gamma");
    RegisterOption(this, 4, texturePack, 1, "TexturePack");
    RegisterOption(this, 4, enableShadows, true, "EnableShadows");
    RegisterOption(this, 4, enableFrameBufferEffects, true, "EnableFrameBufferEffects");
    RegisterOption(this, 4, antialiasingLevel, 0, "AntialiasingLevel");
    RegisterOption(this, 4, anisotropicFilteringLevel, 0, "AnisotropicFilteringLevel");
    RegisterOption(this, 4, graphicsDetailLevel, 3, "GraphicsDetailLevel");
    RegisterOption(this, 4, forceLowSettings, false, "ForceLowSettings");
    RegisterOption(this, 4, disableMRT, false, "DisableMRT");
    RegisterOption(this, 4, disableAspectRatioCorrection, false, "DisableAspectRatioCorrection");

    // Group 5: Movies
    RegisterOption(this, 5, disableIntroMovies, false, "DisableIntroMovies");
    RegisterOption(this, 5, firstRun, true, "FirstRun");

    typedef SmartData::Attribute<ECBase::ECString> MovieAttribute;
    startupMovies.Resize(10);
    static_cast<MovieAttribute *>(startupMovies.GetAt(0))->GetValueAddress()->Assign(L"dragon_age_ea_logo.bik");
    static_cast<MovieAttribute *>(startupMovies.GetAt(1))->GetValueAddress()->Assign(L"dragon_age_main.bik");
    static_cast<MovieAttribute *>(startupMovies.GetAt(2))->GetValueAddress()->Assign(L"");
    static_cast<MovieAttribute *>(startupMovies.GetAt(3))->GetValueAddress()->Assign(L"");
    static_cast<MovieAttribute *>(startupMovies.GetAt(4))->GetValueAddress()->Assign(L"");
    static_cast<MovieAttribute *>(startupMovies.GetAt(5))->GetValueAddress()->Assign(L"");
    static_cast<MovieAttribute *>(startupMovies.GetAt(6))->GetValueAddress()->Assign(L"");
    static_cast<MovieAttribute *>(startupMovies.GetAt(7))->GetValueAddress()->Assign(L"");
    static_cast<MovieAttribute *>(startupMovies.GetAt(8))->GetValueAddress()->Assign(L"");
    static_cast<MovieAttribute *>(startupMovies.GetAt(9))->GetValueAddress()->Assign(L"");

    for (unsigned int i = 0; i < startupMovies.size(); ++i)
    {
        tabs[5]->AddNamedMember(ECBase::ECString((unsigned long)i, (const wchar_t *)0),
                                static_cast<MovieAttribute *>(startupMovies.GetAt(i)));
        v874[5].push_back(ECBase::ECString((unsigned long)i, (const wchar_t *)0));
    }

    AddNamedMember(L"ScreenResList", &screenResList);
    AddNamedMember(L"ScreenResIndex", &screenResIndex);
    AddNamedMember(L"RefreshRateIndex", &refreshRateIndex);
    AddNamedMember(L"AntialiasList", &antialiasList);
    AddNamedMember(L"AntialiasIndex", &antialiasIndex);
    AddNamedMember(L"AnisotropicIndex", &anisotropicIndex);

    Observe(static_cast<Messages::IObservable *>(&gamma));
    Observe(static_cast<Messages::IObservable *>(&screenResIndex));
    Observe(static_cast<Messages::IObservable *>(&swapMouseButtons));

    str550.Assign(L".\\");
    wchar_t pathBuf[MAX_PATH];
    HRESULT result = SHGetFolderPathW(0, CSIDL_PERSONAL, 0, 0, pathBuf);
    if (result == S_OK)
    {
        str550.Assign(pathBuf);
        if (PathCharacter(str550, str550.size() - 1) != L'\\')
        {
            str550.append(L"\\");
        }
    }
    str550 = str550 + L"BioWare\\Dragon Age\\Settings\\";
    ECFileAccess::CreateDirectory(str550, true);
    static_cast<ECLog *>(EngineServices::GetLog())->SetIniPath(str550 + L"DragonAge.ini");
}
