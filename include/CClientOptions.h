#pragma once
#include "NoWinClassMacros.h"
// CClientOptions: the client's option store (g_clientOptions); every option is
// a SmartData::Attribute registered with the smart-data tree. The one
// definition of the class. From the exe: SmartData::SmartObject at +0 (slots
// 0-4 overridden: GetClassInfo 0x005E52A0, Clone 0x005E7C70, RegisterClass
// 0x005E7DB0, RegisterMessageHandlers 0x005E7CE0, destructor 0x005E6040); 0x940
// bytes (CreateGlobals 0x005EC7A0 pushes 0x940 before operator new, then the
// constructor 0x005E7DD0). Member kinds and offsets are the constructor's:
// Attribute<int> 0x403510, Attribute<bool> 0x478190, Attribute<float>,
// Attribute<ECString> (0x28 bytes); names are the ones the constructor
// registers (AddNamedMember 0x004564F0) where it does so with the member's
// address in view. The constructor initializes attr108 without registering it.
#include "SmartData/SmartObject.h"
#include "Messages/ClassInfo.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include <utility>
#include <vector>

#include "DebugOptions.h"
class CommitOptionsMessage;
class IniFile;
class RestoreDefaultsMessage;
class SetClientOptionMessage;

class CClientOptions : public SmartData::SmartObject
{
  public:
    CClientOptions();                            // 0x005E7DD0
    CClientOptions(const CClientOptions &other); // 0x005E7440
    virtual Messages::ClassInfo *GetClassInfo(); // 0x005E52A0
    virtual SmartData::SmartObject *Clone();     // 0x005E7C70
    virtual void RegisterClass();                // 0x005E7DB0
    virtual void RegisterMessageHandlers();      // 0x005E7CE0
    virtual void OnNotify(void *observable);     // 0x005E3B80
    virtual ~CClientOptions();                   // 0x005E4CA0 (the slot 4 entry is 0x005E6040)

    DAO_DECLARE_CLASS_INFO_OUT_OF_LINE()  // StaticClassInfo 0x005DD750
    static void __cdecl CreateGlobals();  // 0x005EC7A0
    static void __cdecl DestroyGlobals(); // 0x005DD600
    static bool __cdecl CompareResolutions(const std::pair<int, int> &a, const std::pair<int, int> &b); // 0x005DD660
    static int GetCorpseLimit();                                                                        // 0x007C4BD0
    static const wchar_t *s_groupNames[6];                                                              // 0x00BFA340
    void ApplyAudioOptions();                                                                           // 0x005DDA30
    void ApplyChangedOptions();                                                                         // 0x005E1370
    bool ApplyIniVersionDefaults();                                                                     // 0x005E6360
    void ApplyVideoSelections();                                                                        // 0x005DEE10
    void BuildRefreshRateChoices();                                                                     // 0x005E3980
    void BuildResolutionChoices();                            // 0x005E40F0 (CopyToSaved 0x005E4880 calls it
                                                              // on this, no arguments)
    void CopyTabFrom(CClientOptions *source, unsigned group); // 0x005E49C0
    void CopyToSaved(bool rebuildVideoModes);                 // 0x005E4880
    float GetGamma();                                         // 0x005DDB00
    ECBase::ECString &GetStartupMovie(unsigned int index);    // 0x006DBFE0
    bool LoadGroupFromIni(unsigned int group, IniFile *ini);  // 0x005DE2B0
    void LoadFromDragonAgeIni();                              // 0x005E6600
    void RestoreTabDefaults(unsigned int tab);                // 0x005E5F40
    void RevertAll();                                         // 0x005E5F60
    void SaveGroupToIni(unsigned int group, IniFile *ini);    // 0x005DE5B0
    void SaveToDragonAgeIni();                                // 0x005E6280
    void SendOptionTelemetry(unsigned int tab, const ECBase::ECString &name,
                             unsigned int id); // 0x005DEC10

    SmartData::Attribute<int> iniVersion;                                         // +0x58
    SmartData::Attribute<int> difficultyLevel;                                    // +0x68
    SmartData::Attribute<int> subtitlesLevel;                                     // +0x78
    SmartData::Attribute<bool> showGore;                                          // +0x88
    SmartData::Attribute<bool> showTutorials;                                     // +0x98
    SmartData::Attribute<int> plotAssist;                                         // +0xA8
    SmartData::Attribute<bool> autoPauseCombat;                                   // +0xB8
    SmartData::Attribute<bool> autoSave;                                          // +0xC8
    SmartData::Attribute<bool> showPartyDamageNumbers;                            // +0xD8
    SmartData::Attribute<bool> showHostileDamageNumbers;                          // +0xE8
    SmartData::Attribute<bool> showSpecialMoveFloaties;                           // +0xF8
    SmartData::Attribute<bool> attr108;                                           // +0x108
    SmartData::Attribute<ECBase::ECString> locale;                                // +0x118
    SmartData::Attribute<ECBase::ECString> voLanguage;                            // +0x140
    SmartData::Attribute<ECBase::ECString> lastCampaign;                          // +0x168
    SmartData::Attribute<float> achievementDisplayTime;                           // +0x190
    SmartData::Attribute<ECBase::ECString> lastPlayedGame;                        // +0x1A0
    SmartData::Attribute<int> completedTraining;                                  // +0x1C8
    SmartData::Attribute<bool> lootShimmer;                                       // +0x1D8
    SmartData::Attribute<bool> skipWelcomeMessage;                                // +0x1E8
    SmartData::Attribute<bool> screenEdgePanning;                                 // +0x1F8
    SmartData::Attribute<ECBase::ECString> nucleusOnlineLoginAuthenticationToken; // +0x208
    SmartData::Attribute<bool> enableOnlineAutoLogin;                             // +0x230
    SmartData::Attribute<bool> enableOneTimeOnlineAutoLogin;                      // +0x240
    SmartData::Attribute<bool> enableOnlineFeatures;                              // +0x250
    SmartData::Attribute<bool> enableOnlineTelemetry;                             // +0x260
    SmartData::Attribute<bool> enableOnlineStats;                                 // +0x270
    SmartData::Attribute<bool> autoDownloadOffers;                                // +0x280
    SmartData::Attribute<bool> installPromptInGame;                               // +0x290
    SmartData::Attribute<bool> autoDownloadOldEntitlements;                       // +0x2A0
    SmartData::Attribute<bool> autoScreenshots;                                   // +0x2B0
    SmartData::Attribute<bool> autoUploadScreenshot;                              // +0x2C0
    SmartData::Attribute<bool> autoUploadAchievements;                            // +0x2D0
    SmartData::Attribute<bool> autoUploadProfile;                                 // +0x2E0
    SmartData::Attribute<bool> autoUploadStats;                                   // +0x2F0
    SmartData::Attribute<bool> autoScreenshotsNotification;                       // +0x300
    SmartData::Attribute<int> screenshotFilterOption;                             // +0x310
    SmartData::Attribute<bool> shownServerClosed;                                 // +0x320
    SmartData::Attribute<bool> invertXAxis;                                       // +0x330
    SmartData::Attribute<bool> invertYAxis;                                       // +0x340
    SmartData::Attribute<bool> swapMouseButtons;                                  // +0x350
    SmartData::Attribute<float> mouseSensitivity;                                 // +0x360
    SmartData::Attribute<float> mouseZoomSensitivity;                             // +0x370
    SmartData::Attribute<bool> soundDisabled;                                     // +0x380
    SmartData::Attribute<float> soundFXVolume;                                    // +0x390
    SmartData::Attribute<bool> sFXDisabled;                                       // +0x3A0
    SmartData::Attribute<float> musicVolume;                                      // +0x3B0
    SmartData::Attribute<bool> musicDisabled;                                     // +0x3C0
    SmartData::Attribute<bool> musicSystemDisabled;                               // +0x3D0
    SmartData::Attribute<float> dialogVolume;                                     // +0x3E0
    SmartData::Attribute<bool> dialogDisabled;                                    // +0x3F0
    SmartData::Attribute<bool> useStereoSound;                                    // +0x400
    SmartData::Attribute<bool> fullScreen;                                        // +0x410
    SmartData::Attribute<int> resolutionWidth;                                    // +0x420
    SmartData::Attribute<int> resolutionHeight;                                   // +0x430
    SmartData::Attribute<int> refreshRate;                                        // +0x440
    SmartData::Attribute<bool> useVSync;                                          // +0x450
    SmartData::Attribute<bool> useTrilinearFiltering;                             // +0x460
    SmartData::Attribute<bool> useTripleBuffering;                                // +0x470
    SmartData::Attribute<bool> useDesktopGamma;                                   // +0x480
    SmartData::Attribute<float> gamma;                                            // +0x490
    SmartData::Attribute<int> texturePack;                                        // +0x4A0
    SmartData::Attribute<bool> enableShadows;                                     // +0x4B0
    SmartData::Attribute<bool> enableFrameBufferEffects;                          // +0x4C0
    SmartData::Attribute<int> antialiasingLevel;                                  // +0x4D0
    SmartData::Attribute<int> anisotropicFilteringLevel;                          // +0x4E0
    SmartData::Attribute<int> graphicsDetailLevel;                                // +0x4F0
    SmartData::Attribute<bool> forceLowSettings;                                  // +0x500
    SmartData::Attribute<bool> disableMRT;                                        // +0x510
    SmartData::Attribute<bool> disableAspectRatioCorrection;                      // +0x520
    SmartData::Attribute<bool> disableIntroMovies;                                // +0x530
    SmartData::Attribute<bool> firstRun;                                          // +0x540

    ECBase::ECString settingsDirectory;                // +0x550: 0x005E8487
    ECBase::ECDynArray<SmartData::SmartObject *> tabs; // +0x56C: 0x005E849D
    DebugOptions debugOptions;                         // +0x57C: DebugOptions::DebugOptions 0x006F8A80
                                                       // (0x2F8 bytes)
    ECBase::ECDynArray<ECBase::ECDynArray<ECBase::ECString> > groupOptionNames; // +0x874: 0x005E84C6
    ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString> > startupMovies;  // +0x884
    ECBase::ECDynArray<std::pair<int, int> > resolutions;                       // +0x894
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString> >,
                         SmartData::IndexedMemberLookup>
        screenResList;                          // +0x8A4: "ScreenResList"
    SmartData::Attribute<int> screenResIndex;   // +0x8C0: "ScreenResIndex"
    ECBase::ECDynArray<int> refreshRates;       // +0x8D0
    SmartData::Attribute<int> refreshRateIndex; // +0x8E0: "RefreshRateIndex"
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int> >,
                         SmartData::IndexedMemberLookup>
        antialiasList;                          // +0x8F0: "AntialiasList"
    SmartData::Attribute<int> antialiasIndex;   // +0x90C: "AntialiasIndex"
    ECBase::ECDynArray<int> anisotropicLevels;  // +0x91C
    SmartData::Attribute<int> anisotropicIndex; // +0x92C: "AnisotropicIndex"
    bool videoSettingsLoaded;                   // +0x93C

    // Overloads the handler templates are named by
    // (Messages/Private/MemberFunctionMessageHandler.h); the registrations in the
    // sources use the library-named HandleMessage_<Message> members.
  public:
    bool HandleMessage(const ::CommitOptionsMessage &message);
    bool HandleMessage(const ::RestoreDefaultsMessage &message);
    bool HandleMessage(const ::SetClientOptionMessage &message);
};
