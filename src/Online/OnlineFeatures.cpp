// The original translation unit of the object 0x00474050..0x0048F720 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/OnlinePCH.h"
#include "DateTimeLocalization.h"
#include "DirtySDK/LockerApi.h"
#include "FeslCore.h"
#include "Diagnostics.h"
#include "ATL/statreg.h"
#include "OnlineFeatures.h"
#include "OfferManager.h"
#include "ContentManager.h"
#include "LockerManager.h"
#include "HttpManager.h"
#include "GUI/GUICommunityFeatures.h"
#include "Gff4/BlockRef.h"
#include "Gff4/FlatFile.h"
#include "Gff4/RootedFile.h"
#include "Gff4/BlockRefScalarSetters.h"
#include "Gff4/Template.h"
#include "CClientExoApp.h"
#include "CClientOptions.h"
#include "GUI/DragonAgeGUISystem.h"
#include "GUI/GUILogin.h"
#include "GUI/GUIScene.h"
#include "GameModeController.h"
#include "EclipseGame.h"
#include "AddInsManager.h"
#include "ModuleResourceManager.h"
#include "C2DASource.h"
#include "CRules.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "SoundManager.h"
#include "Fesl/FeslUnknown_0043AED0.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/TermsOfServiceReply.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/FeslDate.h"
#include "Fesl/AccountInfo.h"
#include "Fesl/NameRequest.h"
#include "Fesl/SessionNames.h"
#include "Fesl/FieldError.h"
#include "Fesl/IntrusiveList.h"
#include "Fesl/GameRecord.h"
#include "Fesl/StatsReader.h"
#include "Fesl/TelemetryManagerImpl.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"
#include "BuildVersion.h"
#include "ECFileAccess/FileAccess.h"
#include "ECFileAccess/Aliases.h"
#include "ECResMan/ErfSource.h"
#include "EngineServices.h"
#include "ECLog.h"
#include "LocString.h"
#include "PopupData.h"
#include "ReConnectMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include <new>
#include <psapi.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <wininet.h>
#include "Game/ScriptConstants.h"
#include "Gff4/FieldIds.h"
#include "Gff4/FieldTypeCode.h"
#include "IniFile.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/TextList.h"
#include "Fesl/CountryTable.h"
#include "Fesl/FeslStatService.h"
#include "Fesl/RankingService.h"
#include "Fesl/AccountService.h"
#include "Fesl/FeslUnknown_00440040.h"
#include "ATL/CAtlException.h"
#include "ATL/CW2AEX.h"
#include "Fesl/ServiceRegistrar.h"
#include "Fesl/SessionSettings.h"
#include "Fesl/UserManager.h"
#include "Fesl/FeslUnknown_0041E270.h"
#include "Fesl/AchievementService.h"
#include "Fesl/FrameworkParameters.h"
#include "Fesl/AchievementManager.h"
#include "Fesl/TxnService.h"
#include "Fesl/LegacyCommand.h"
#include "PRCGUIShared.h"
#include "SmartData/TokenManager.h"
#include "Messages/MessageFactoryRegistry.h"
#include "Fesl/DebugImpl.h"
#include "Fesl/TitleParametersImpl.h"
#include "MessageRegistryRows.h"
#include "Online/EntitlementInfo.h"
#include "StringTable.h"
#include "Gff4/Block.h"
#include "Gff4/File.h"
#include "Gff4/Field.h"
#include "Gff4/StructReader.h"
#include "Gff4/TypeWord.h"
#include "Gff4/TemplateView.h"
#include "ECFileAccess/ImageTextInfo.h"
#include <sstream>
#include "ListWithDefault.h"

// File-scope math constants in .rdata (0x00AE8810..0x00AE881B) preceding ATL statreg pointers.
// External linkage keeps the non-COMDAT .rdata block intact as in DAOrigins.exe.
extern const float kOnlineFeaturesZero = 0.0f; // 0x00AE8818

float DAT_00c2398c = std::numeric_limits<float>::infinity();

double DAT_00c23990 = std::numeric_limits<double>::infinity();

extern CClientOptions *g_ClientOptions;
extern CRules *g_rules;
extern AddInsManager g_addInsManager;
extern const char *g_localeCodes[];
extern const unsigned int DAT_00AF0440;
extern const unsigned int DAT_00AF0444;
extern const int DAT_00AF0454;
extern const unsigned int DAT_00AF0458;
extern MessageRegistry *g_messageRegistry;

#ifdef DeleteFile
#undef DeleteFile
#endif

namespace ECFileAccess
{
bool __cdecl DeleteFile(const ECBase::ECString &path);

} // namespace ECFileAccess

void FUN_00427E20();
void FUN_0042EBD0();
extern unsigned char g_enablePlasmaLogging;
void __cdecl FUN_0042C040(Fesl::Allocator::AllocFn, Fesl::Allocator::FreeFn);
extern Fesl::LegacyCommand DAT_00BF19E4;

OnlineFeatures g_onlineFeatures;

Messages::ClassInfo ReConnectMessage::s_classInfo = {-1, 0};

namespace
{
enum FieldFlags
{
    kFieldStruct = 0x40000000,
    kFieldList = 0x80000000
};
} // namespace

static inline Fesl::AchievementManager *GetProfileAchievementManager()
{
    return FUN_0041E250()->GetManager0();
}

// Inline destructors emitted out of line for the constructors' unwinding.
// FUNCTION: 0x00474050 Fesl::ConnectionListener::~ConnectionListener
// FUNCTION: 0x00474060 Fesl::ConnectionListener::`scalar deleting destructor'
// FUNCTION: 0x00474080 Fesl::AchievementManagerListener::~AchievementManagerListener
// FUNCTION: 0x00474090 Fesl::AchievementManagerListener::`scalar deleting destructor'

// FUNCTION: 0x004740B0
MessageRegistry *MessageRegistry::Get()
{
    if (g_messageRegistry == 0)
    {
        g_messageRegistry = new MessageRegistry();
    }
    return g_messageRegistry;
}

// FUNCTION: 0x00474130 Online::HttpRecord::HttpRecord

// FUNCTION: 0x00474190
Online::EntitlementInfo::EntitlementInfo()
{
}

// FUNCTION: 0x004741E0 Online::EntitlementInfo::~EntitlementInfo

// FUNCTION: 0x00474240
ECBase::ECString __cdecl StringTable::GetStringAtOffset(const Gff4::Block *block, int offset)
{
    const wchar_t *s;
    if (offset != -1)
        s = Gff4::StructReader::ListPointer::EntriesAt<wchar_t>(block->data, offset);
    else
        s = L"";
    return ECBase::ECString(s);
}

namespace
{
enum OnlineSceneId
{
    OnlineSceneAchievementUnlocked = 0x37,
};

enum OnlineHttpRequestType
{
    HttpRequestNewsletter = 0x19,
    HttpRequestServerStatus = 0x1a,
};

enum WalletBalanceStatus
{
    WalletBalanceUnavailable = -2,
};

enum TelemetryCategory
{
    TelemetryCategoryGame = 'GAME',
    TelemetryCategoryCharacter = 'CHAR',
    TelemetryCategoryEuts = 'EUTS',
    TelemetryCategoryHardware = 'HDWR',
    TelemetryCategoryOngm = 'ONGM',
    TelemetryCategoryGameContinuation = 'GMOR',
    TelemetryCategoryCharacterContinuation = 'CMOR',
    TelemetryCategoryEutsContinuation = 'EMOR',
    TelemetryCategoryHardwareContinuation = 'HMOR',
    TelemetryCategoryOngmContinuation = 'OMOR',
    TelemetryCategoryUnknownContinuation = 'UMOR',
};

enum TelemetryEvent
{
    TelemetryEventAchievement = 'ACHI',
    TelemetryEventGameVersion = 'GVER',
    TelemetryEventCpuSpeed = 'HCPU',
    TelemetryEventDirectXVersion = 'HDXV',
    TelemetryEventGpu = 'HGPU',
    TelemetryEventResolution = 'HRES',
    TelemetryEventProcessMemory = 'HCPR',
    TelemetryEventSpeakerMode = 'HAUD',
    TelemetryEventLogout = 'LOGO',
    TelemetryEventLogin = 'LOGI',
};

} // namespace
// FUNCTION: 0x00474290
OnlineFeatures::Achievement::Achievement()
{
    id = -1;
    sortOrder = 0;
    reserved11C = 0;
    currentCount = 0;
    points = 0;
    rowIndex = 0;
    requiredCount = 1;
    tableFlag = 0;
    isNew = 0;
    isOnline = 0;
    isSecret = 0;
    isUnlocked = 0;
    isDefaultGroup = 0;
}

// FUNCTION: 0x004743A0
OnlineFeatures::Achievement::~Achievement()
{
    sortOrder = 0;
    reserved11C = 0;
    currentCount = 0;
    points = 0;
    rowIndex = 0;
    id = 0;
    requiredCount = 1;
    tableFlag = 0;
    isNew = 0;
    isOnline = 0;
    isSecret = 0;
    isUnlocked = 0;
    isDefaultGroup = 0;
}

// FUNCTION: 0x004744B0
Messages::ClassInfo *ReConnectMessage::GetType() const
{
    return StaticClassInfo();
}

// FUNCTION: 0x004744E0
void ReConnectMessage::InitType()
{
    StaticClassInfo();
}

// FUNCTION: 0x00474500
// Inline linkage keeps VC8 from propagating the callee's register usage into
// RegisterClass 0x0048D4B0.
inline Messages::ClassInfo *OnlineFeatures::StaticClassInfo()
{
    DAO_CLASS_INFO_BODY(SmartData::SmartObject::StaticClassInfo())
}

namespace ATL
{
// FUNCTION: 0x00474560
__declspec(noreturn) void __cdecl AtlThrowImpl(int hr)
{
    throw CAtlException(hr);
}

// FUNCTION: 0x00474580
void __cdecl AtlThrowLastWin32(void)
{
    int hr;

    hr = GetLastError();
    if (hr > 0)
    {
        hr = (hr & 0xffff) | 0x80070000;
    }
    AtlThrowImpl(hr);
}

} // namespace ATL
// FUNCTION: 0x004745A0
PopupData::PopupData()
{
}

// FUNCTION: 0x00474630
PopupData::~PopupData()
{
}

namespace Online
{
// GOG folds these callbacks with FaceFX at 0x00A084C0 and 0x00A084D0.
// EA keeps this unit's copies at 0x0084F5A0 and 0x0084F5B0, just before
// BeginConnect. Fesl passes flags as the third allocator argument and the
// second deallocator argument.
void *__cdecl AllocateFeslMemory(unsigned int size, const char *, int)
{
    return ::operator new(size);
}

void __cdecl FreeFeslMemory(void *memory, int)
{
    ::operator delete(memory);
}
} // namespace Online

// FUNCTION: 0x004746C0
void OnlineFeatures::BeginConnect()
{
    if (isConnected == 0 && connectPending == 1)
    {
        Fesl::ConnectionManagerImpl *target = FUN_0041E260();
        if (target != 0)
        {
            connectAttempts = connectAttempts + 1;
            connectPending = 0;
            target->vf06(sessionSettings);
        }
    }
}

// FUNCTION: 0x00474700
void OnlineFeatures::BeginAccountCreationFlow()
{
    Fesl::ConnectionManagerImpl *target = FUN_0041E260();
    target->vf14();
}

// FUNCTION: 0x00474710
unsigned int OnlineFeatures::MapTelemetryCategory(unsigned int code) const
{
    switch (code)
    {
    case TelemetryCategoryGame:
        return TelemetryCategoryGameContinuation;
    case TelemetryCategoryCharacter:
        return TelemetryCategoryCharacterContinuation;
    case TelemetryCategoryEuts:
        return TelemetryCategoryEutsContinuation;
    case TelemetryCategoryHardware:
        return TelemetryCategoryHardwareContinuation;
    case TelemetryCategoryOngm:
        return TelemetryCategoryOngmContinuation;
    default:
        return TelemetryCategoryUnknownContinuation;
    }
}

// FUNCTION: 0x00474770
unsigned char OnlineFeatures::SendOnlineRecords(const char **names, int count)
{
    if (count > 0)
    {
        if (FUN_0041E250() != 0)
        {
            if (storeAvailable == 0)
            {
                ServiceHubImpl *t = FUN_0041E250();
                Fesl::AchievementManager *r = t->GetManager0();
                if (r != 0)
                {
                    r->PrimarySlot54(0, names, count);
                    return 1;
                }
            }
            else
            {
                ServiceHubImpl *t = FUN_0041E250();
                Fesl::UserManager *r = t->GetManager5();
                if (r != 0)
                {
                    Fesl::UserInfo *s = r->GetCurrentUser();
                    if (s != 0)
                    {
                        Fesl::AchievementService::Owner local[1];
                        ServiceHubImpl *t2 = FUN_0041E250();
                        Fesl::UserManager *r2 = t2->GetManager5();
                        Fesl::UserInfo *s2 = r2->GetCurrentUser();
                        local[0].id = s2->GetUnk88();
                        local[0].type = 1;
                        ServiceHubImpl *t3 = FUN_0041E250();
                        Fesl::AchievementManager *r3 = t3->GetManager0();
                        r3->PrimarySlot54(local, names, count);
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

// FUNCTION: 0x00474870
void OnlineFeatures::SetPrcRebootFlag(unsigned char connecting)
{
    if (connecting == 0 && g_clientExoApp != 0)
    {
        IGUISystem *gui = g_clientExoApp->guiSystem;
        if (gui != 0)
        {
            gui->CloseScene(ScriptConst::GUI_LOGIN_CONNECTING);
        }
    }
    prcRebootFlag = connecting;
}

// FUNCTION: 0x004748B0
void OnlineFeatures::OnAuthNotReady()
{
    isConnected = 0;
    accountCreationAvailable = 0;
    canCreateAccount.Set(false);
    connectAttempts = 0;
    loggedIn.Set(false);
    loggingIn.Set(false);
    connected.Set(false);
    if (!IsLogSuppressed())
    {
        if (EngineServices::Get() != 0)
        {
            ECLog::Log(EngineServices::GetLog(), L".\\OnlineFeatures.cpp", 0x8fc, 0x2e, L"No auth ready.");
        }
    }
}

// FUNCTION: 0x00474940
void OnlineFeatures::AcceptTermsOfService(bool termsAccepted)
{
    if (isConnected == 0)
    {
        if (g_clientExoApp != 0)
        {
            IGUISystem *gui = g_clientExoApp->guiSystem;
            if (gui != 0)
            {
                GUI::GUILogin *login = GUI::GUILogin::FromSystem(*gui);
                if (login != 0)
                {
                    login->HandleLoginState(GUI::GUILogin::LoginStateConnectionUnavailable);
                    return;
                }
            }
        }
    }
    else
    {
        if (FUN_0041E260() != 0)
        {
            Fesl::ConnectionManagerImpl *target = FUN_0041E260();
            return target->vf17(termsAccepted);
        }
    }
}

// FUNCTION: 0x004749A0
void OnlineFeatures::OnStoreAvailable()
{
    storeAvailable = 1;
}

// FUNCTION: 0x004749B0
void OnlineFeatures::OnAccountCreated(Fesl::AccountInfo *account)
{
    if (g_clientExoApp != 0)
    {
        IGUISystem *gui = g_clientExoApp->guiSystem;
        if (gui != 0)
        {
            gui->CloseScene(ScriptConst::GUI_LOGIN_CONNECTING);
            GUI::GUILogin *login = GUI::GUILogin::FromSystem(*g_clientExoApp->guiSystem);
            if (login != 0)
            {
                login->StoreAccountCreationDetails();
            }
        }
    }
}

// FUNCTION: 0x004749F0
void OnlineFeatures::OnPersonaNameSuggested(Fesl::TextList *suggestions, Fesl::NameRequest *source)
{
    Fesl::NameRequest request(suggestions->GetAt(0), true, 0, 0);
    FUN_0041E260()->vf21(&request);
}

// FUNCTION: 0x00474A90
OnlineFeatures::Achievement::Achievement(const OnlineFeatures::Achievement &src)
    : name(src.name), group(src.group), isDefaultGroup(src.isDefaultGroup), id(src.id), rowIndex(src.rowIndex),
      points(src.points), title(src.title), description(src.description), requirements(src.requirements),
      howToUnlock(src.howToUnlock), strB8(src.strB8), unlockDate(src.unlockDate), icon(src.icon),
      isUnlocked(src.isUnlocked), isSecret(src.isSecret), isOnline(src.isOnline), isNew(src.isNew),
      requiredCount(src.requiredCount), currentCount(src.currentCount), tableFlag(src.tableFlag),
      reserved11C(src.reserved11C), sortOrder(src.sortOrder)
{
}

// FUNCTION: 0x00474C10
ECBase::ECDynArray<OnlineFeatures::Achievement *> *OnlineFeatures::GetAchievementList()
{
    return &achievementList;
}

// FUNCTION: 0x00474C20
bool OnlineFeatures::CanShowOnlineScreen(int scene)
{
    if (g_clientExoApp != 0)
    {
        GameModeController *gmc = g_clientExoApp->gameModeController;
        if (gmc != 0)
        {
            int mode = gmc->currentMode;
            switch (scene)
            {
            case ScriptConst::GUI_LOGIN:
            case ScriptConst::GUI_LOGIN_CONNECTED:
            case ScriptConst::GUI_LOGIN_NEW_ACCOUNT:
            case GUI::GUILogin::LoginViewTOS:
                if (mode == ScriptConst::GM_COMBAT || mode == ScriptConst::GM_DEAD || mode == ScriptConst::GM_DIALOG ||
                    mode == ScriptConst::GM_CUTSCENE || mode == ScriptConst::GM_LOADING ||
                    mode == ScriptConst::GM_MOVIE)
                {
                    return false;
                }
                break;
            case OnlineSceneAchievementUnlocked:
                if (mode == ScriptConst::GM_DIALOG)
                    return false;
                if (mode == ScriptConst::GM_CUTSCENE)
                    return false;
                if (mode == ScriptConst::GM_LOADING)
                    return false;
                if (mode == ScriptConst::GM_MOVIE)
                    return false;
                if (mode == ScriptConst::GM_GUI)
                    return false;
                {
                    IGUISystem *gs = g_clientExoApp->guiSystem;
                    if (gs != 0)
                    {
                        GUI::GUIScene *o = gs->Scene(OnlineSceneAchievementUnlocked);
                        if (o != 0 && o->shown)
                        {
                            return false;
                        }
                    }
                }
                break;
            }
        }
    }
    return true;
}

// FUNCTION: 0x00474CE0
ECBase::ECString OnlineFeatures::GetOnlineToken()
{
    ECBase::ECString tok(L"");
    if (isLoggedIn == 0)
    {
        return g_emptyString;
    }
    Fesl::ConnectionManagerImpl *p = FUN_0041E260();
    tok = ECBase::ECString(p->vf26());
    return tok;
}

// FUNCTION: 0x00474DD0
void OnlineFeatures::ApplyAddInChanges(Gff4::BlockRef *)
{
    EclipseGame *game = GetEclipseGame();
    AddInsManager *mgr = game->GetAddInManager();
    mgr->ApplyChanges();
}

// FUNCTION: 0x00474E10 Gff4::Block::WriteUint32

// FUNCTION: 0x00474E30 ATL::AtlConvAllocMemory<char>

// FUNCTION: 0x00474F30 std::vector<OnlineRec84>::size

// FUNCTION: 0x00474F50 std::vector<Online::DatedRecord>::size

// FUNCTION: 0x00474F80 ECBase::ECDynArray<Achievement>::GetCount

// FUNCTION: 0x00474FB0 ECBase::ECDynArray<AddInRecord>::GetCount

// FUNCTION: 0x00474FD0 Messages::MessageFactoryEntry::~MessageFactoryEntry

// FUNCTION: 0x00475040
Messages::Message *__cdecl ReConnectMessage::Create()
{
    return new ReConnectMessage();
}

// FUNCTION: 0x004750A0 Online::HttpRecord::~HttpRecord

// FUNCTION: 0x00475100 Online::HttpRecord::HttpRecord

// FUNCTION: 0x00475170 Online::EntitlementInfo::EntitlementInfo

// FUNCTION: 0x004751E0 std::_Allocate<OnlineRec24>

// FUNCTION: 0x004752A0 std::_Allocate<OnlineRec84>

// FUNCTION: 0x00475300 std::_Allocate<Online::DatedRecord>

// FUNCTION: 0x00475360 std::_Allocate<OnlineFeatures::Achievement>

namespace Gff4
{
// FUNCTION: 0x004753C0
ECBase::ECString __cdecl ReadChildString(Gff4::Block *block, unsigned int offset)
{
    const Gff4::Block *local = 0;
    if (block->FindChild(offset, &local))
    {
        return StringTable::GetStringAtOffset(local, 0);
    }
    return ECBase::ECString();
}
} // namespace Gff4

// FUNCTION: 0x00475410
OnlineFeatures::Achievement &OnlineFeatures::Achievement::operator=(const OnlineFeatures::Achievement &src)
{
    name = src.name;
    group = src.group;
    isDefaultGroup = src.isDefaultGroup;
    id = src.id;
    rowIndex = src.rowIndex;
    points = src.points;
    title = src.title;
    description = src.description;
    requirements = src.requirements;
    howToUnlock = src.howToUnlock;
    strB8 = src.strB8;
    unlockDate = src.unlockDate;
    icon = src.icon;
    isUnlocked = src.isUnlocked;
    isSecret = src.isSecret;
    isOnline = src.isOnline;
    isNew = src.isNew;
    requiredCount = src.requiredCount;
    currentCount = src.currentCount;
    tableFlag = src.tableFlag;
    reserved11C = src.reserved11C;
    sortOrder = src.sortOrder;
    return *this;
}

// FUNCTION: 0x00475530 std::_Copy_opt<OnlineRec24*,OnlineRec24*,std::forward_iterator_tag>

// FUNCTION: 0x00475570 std::_Copy_opt<OnlineRec84*,OnlineRec84*,std::forward_iterator_tag>

// FUNCTION: 0x004755C0 std::_Copy_opt<OnlineFeatures::Achievement*,OnlineFeatures::Achievement*,std::forward_iterator_tag>

// FUNCTION: 0x00475600 std::_Copy_opt<Online::HttpRecord*,Online::HttpRecord*,std::forward_iterator_tag>

// FUNCTION: 0x004756E0 std::_Copy_backward_opt<Online::HttpRecord*,Online::HttpRecord*>

// FUNCTION: 0x00475730 std::_Copy_backward_opt<OnlineRec24*,OnlineRec24*,std::forward_iterator_tag>

// FUNCTION: 0x00475780 std::_Copy_backward_opt<PrereqItem*,PrereqItem*>

// FUNCTION: 0x004757D0 std::_Copy_backward_opt<OnlineRec84*,OnlineRec84*>

// FUNCTION: 0x00475820 std::_Copy_backward_opt<OnlineFeatures::Achievement*,OnlineFeatures::Achievement*>

// FUNCTION: 0x00475930
void Gff4::Block::SetStringPtr(unsigned int offset, const wchar_t **str)
{
    const wchar_t *data = *str;
    File *f = this->file;
    int len = wcslen(data) + 1;
    Block *blk = f->NewBlockFwd(TypeWord(Gff4::kFieldTypeString), len, data);
    this->SetChild(offset, blk);
}

namespace
{
// Result names follow the diagnostics in GetFeslErrorText.
enum FeslResult
{
    FeslSuccess = 0,
    FeslNotAuthenticated = 20,
    FeslInvalidFields = 21,
    FeslAuthenticationFailed = 100,
    FeslInvalidCredentials = 101,
    FeslAccountDisabled = 102,
    FeslAccountBanned = 103,
    FeslAccountPending = 105,
    FeslParentalVerificationRequired = 108,
    FeslGameEntitlementRequired = 120,
    FeslTooManyInvalidPasswordAttempts = 121,
    FeslInvalidPassword = 122,
    FeslGameNotRegistered = 123,
    FeslAccountNameConflict = 160,
    FeslEmailBlocked = 161,
    FeslPersonaLimitReached = 163,
    FeslAccountNameDisabled = 164,
    FeslBelowMinimumAccountAge = -165,
    FeslXboxLiveBillingUnavailable = 192,
    FeslServerCannotReachPs3Np = 193,
    FeslThirdPartyProfileActionNotPermitted = 197,
    FeslAccountDeactivated = 250,
    FeslAccountMerged = 251,

    FeslTransactionBufferTooSmall = -100,
    FeslTransactionTimedOut = -102,
    FeslTransactionRequestError = -103,
    FeslTransactionCancelled = -104,
    FeslInvalidTransactionServiceState = -105,
    FeslBlockingTransactionInCallback = -109,
    FeslWrongHttpFileServiceTransaction = -110,
    FeslSharedSenderFailed = -111,
    FeslUnsupportedPlatformMethod = -112,
    FeslInvalidDateTime = -113,
    FeslInvalidTitleParameters = -114,
    FeslNetworkInitializationOrInternalError = -115,

    FeslBackendConnectionFailed = -201,
    FeslBackendSocketCreationFailed = -202,
    FeslBackendHostResolutionFailed = -203,
    FeslGameBrowserInitializationFailed = -211,
    FeslClubManagerInitializationFailed = -212,
    FeslCorruptAchievementManagerParametersData = -213,
    FeslSilentConnectionFailed = -220,
    FeslOnlineAccessRestricted = -221,
    FeslTooFewReachablePingSites = -230,
    FeslXboxLiveConnectionFailed = -250,
    FeslInviteGamertagAccountNotFound = -251,
    FeslInvalidXboxLiveGamertag = -252,
    FeslXboxLiveBusy = -253,
    FeslXboxLiveUpdateRequired = -254,
    FeslPs3NpUnavailable = -260,
    FeslNoNetworkConnection = -262,
    FeslNoValidPs3NpProfile = -263,

    FeslAchievementServerError = -701,
    FeslAchievementClientError = -702,
    FeslCorruptLocalOfflineAwardData = -703,
    FeslAchievementManagerUninitialized = -706,
    FeslAchievementConnectionRequired = -707,
    FeslAchievementUndefinedOnServer = -709,
    FeslServerAwardRequiresConnection = -710,
    FeslServerOnlyAwardRemoval = -711,
    FeslHighestSequenceLevel = -712,
    FeslLowestSequenceLevel = -713,
    FeslHighestLevelInAllSequences = -714,
    FeslLowestLevelInAllSequences = -715,
    FeslIncompatibleOfflineAchievementData = -716,
    FeslAchievementNotAwarded = -717,
    FeslAchievementManagerRequiresXboxLiveSignIn = -719,
    FeslInvalidOfflineAwardTuple = -720,
    FeslAchievementAwardLimitReached = -721,
    FeslSequenceOrAwardGroupNotFound = -722,

    FeslInvalidReportingSessionId = 4001,
    FeslReportingSessionAlreadyStarted = 4002,
    FeslReportingSessionEnded = 4003,
    FeslReporterLimitReached = 4004,
    FeslInvalidRankingStatKey = 4005,
    FeslInvalidTopNMinimumRank = 4006,

    FeslRecordNotFound = 5000,
    FeslRecordAlreadyExists = 5001,
    FeslRecordError = 5002,
    FeslRecordOwnerMustBePlayer = -5003,

    FeslBlobInputFieldsMissing = 7001,
    FeslBlobIdNotFound = 7002,
    FeslBlobOwnerNotFound = 7003,
    FeslInvalidBlobOwnerType = 7004,
    FeslInvalidBlobType = 7005,
    FeslInvalidBlobFormatType = 7006,
    FeslBlobNameAlreadyExists = 7007,
    FeslThumbnailBlobNotFound = 7008,
    FeslInvalidBlobLocale = 7009,
    FeslBlobActionNotPermitted = 7010,
    FeslInvalidCreationStartDate = 7011,
    FeslInvalidCreationEndDate = 7012,
    FeslCreationEndBeforeStart = 7013,
    FeslInvalidUpdateStartDate = 7014,
    FeslInvalidUpdateEndDate = 7015,
    FeslUpdateEndBeforeStart = 7016,
    FeslInvalidBlobContent = 7017,
    FeslBlobContentTooLarge = 7018,
    FeslBlobLimitReached = 7019,

    FeslNoMorePendingResults = 10003,
};

enum FeslFieldReason
{
    FeslFieldInvalidCharacters = 0,
    FeslFieldTooShort = 2,
    FeslFieldTooLong = 3,
    FeslFieldMustStartWithLetter = 4,
    FeslFieldMissing = 5,
    FeslFieldDisallowedText = 7,
    FeslFieldSpecialCharacterRequired = 8,
    FeslFieldAlreadyExists = 12,
    FeslFieldParentalConsentRequired = 15,
    FeslFieldTooYoungEvenWithConsent = 16,
};

} // namespace
// FUNCTION: 0x00475980
Messages::Message *ReConnectMessage::Clone()
{
    return new ReConnectMessage(*this);
}

// FUNCTION: 0x004759F0
ECBase::ECString *ReConnectMessage::GetName()
{
    static ECBase::ECString s_name(L"ReConnectMessage");
    return &s_name;
}

// FUNCTION: 0x00475A60
void OnlineFeatures::SaveTermsOfService(char *text)
{
    ECBase::ECString full = ECFileAccess::Aliases::Get()->Find(L"OPTIONS") + L"TOS.txt";
    ECFileAccess::FileAccess *file =
        new ECFileAccess::FileAccess(ECFileAccess::Aliases::Get()->Path(full), DAT_00AF0440, DAT_00AF0454, 2);
    if (file != 0)
    {
        if (file->handle != INVALID_HANDLE_VALUE)
        {
            ECBase::ECString data(text);
            file->Write(text, data.size(), 1);
        }
        delete file;
    }
}

// FUNCTION: 0x00475BF0
ECBase::ECString OnlineFeatures::GetFeslErrorText(int code, int count, const Fesl::FieldError *errors)
{
    ECBase::ECString result;
    switch (code)
    {
    case FeslAuthenticationFailed:
        result = "Authentication failure.";
        break;
    case FeslThirdPartyProfileActionNotPermitted:
        result = "Account action for a 3rd-party service profile is not permitted "
                 "on the EA backend.";
        break;
    case FeslInvalidCredentials:
        result = "Unable to log in to the Dragon Age servers. The username or "
                 "password is incorrect. Please try again.";
        break;
    case FeslAccountDisabled:
        result = "The account has been disabled.";
        break;
    case FeslParentalVerificationRequired:
        result = "Account needs parental verification to proceed.";
        break;
    case FeslAccountBanned:
        result = "The account  has been banned.";
        break;
    case FeslAccountPending:
        result = "The account is in the pending state.";
        break;
    case FeslGameEntitlementRequired:
        result = "The user isn't entitled to play this specific game online.";
        break;
    case FeslTooManyInvalidPasswordAttempts:
        result = "The user has made too many login attempts with an invalid password.";
        break;
    case FeslInvalidPassword:
        result = "The user supplied an invalid password.";
        break;
    case FeslGameNotRegistered:
        result = "The user hasn't registered this game.";
        break;
    case FeslAccountDeactivated:
        result = "The specified account has been deactivated by user request.";
        break;
    case FeslAccountMerged:
        result = "The specified account was merged into a second account.";
        break;
    case FeslBelowMinimumAccountAge:
        result = "The user's age is less than the minimum age required to create "
                 "an account.";
        break;
    case FeslAccountNameConflict:
        result = "An EA account record with a conflicting name already exists.";
        break;
    case FeslEmailBlocked:
        result = "The specified e-mail address has been blocked";
        break;
    case FeslAccountNameDisabled:
        result = "The account name has been disabled by customer service.";
        break;
    case FeslPersonaLimitReached:
        result = "This master account already has the maximum number of Personas.";
        break;
    case FeslNotAuthenticated:
        result = "The user hasn't been authenticated yet.";
        break;
    case FeslAchievementConnectionRequired:
        result = "You must be connected to the FESL servers to perform this function.";
        break;
    case FeslAchievementUndefinedOnServer:
        result = "At least one of the specified achievements is not defined on the "
                 "server.";
        break;
    case FeslAchievementClientError:
        result = "An error occurred within the local Achievement Manager. An "
                 "internal client-side Achievement Manager error occurred.";
        break;
    case FeslAchievementServerError:
        result = "An error occurred communicating with the FESL server. An "
                 "internal server-side Achievement Manager error occurred.";
        break;
    case FeslServerAwardRequiresConnection:
        result = "You must be connected to the FESL servers to perform this "
                 "function. This award can only be granted by the server.";
        break;
    case FeslAchievementAwardLimitReached:
        result = "The user has been awarded this achievement that maximum number "
                 "of times.";
        break;
    case FeslSequenceOrAwardGroupNotFound:
        result = "The sequence or award group definition cannot be found.";
        break;
    case FeslInvalidOfflineAwardTuple:
        result = "The OfflineAwardTuple object passed is invalid";
        break;
    case FeslAchievementNotAwarded:
        result = "The specified achievement is not currently awarded to the "
                 "specified user.";
        break;
    case FeslIncompatibleOfflineAchievementData:
        result = "The imported offline achievement data is incompatible with the "
                 "current version of the SDK.";
        break;
    case FeslLowestLevelInAllSequences:
        result = "The user is already at the lowest level in all of the specified "
                 "sequences and therefore cannot be demoted in any.";
        break;
    case FeslHighestLevelInAllSequences:
        result = "The user is already at the highest level in all of the specified "
                 "sequences and therefore cannot be promoted in any.";
        break;
    case FeslLowestSequenceLevel:
        result = "The user is already at the lowest level in the sequence and "
                 "therefore cannot be demoted.";
        break;
    case FeslHighestSequenceLevel:
        result = "The user is already at the highest level in the sequence and "
                 "therefore cannot be promoted.";
        break;
    case FeslServerOnlyAwardRemoval:
        result = "This award can only be removed by the server.";
        break;
    case FeslAchievementManagerUninitialized:
        result = "Achievement Manager has not been initialized.";
        break;
    case FeslCorruptLocalOfflineAwardData:
        result = "The local offline award data passed to Achievement Manager is "
                 "corrupted.";
        break;
    case FeslBlobInputFieldsMissing:
        result = "One or more input fields is missing.";
        break;
    case FeslBlobIdNotFound:
        result = "The specified blob ID could not be found.";
        break;
    case FeslBlobOwnerNotFound:
        result = "The specified blob owner could not be found.";
        break;
    case FeslInvalidBlobOwnerType:
        result = "The specified blob owner type is invalid.";
        break;
    case FeslInvalidBlobType:
        result = "The specified blob type is invalid.";
        break;
    case FeslInvalidBlobFormatType:
        result = "The specified blob format type is invalid.";
        break;
    case FeslBlobNameAlreadyExists:
        result = "A different blob with the same name already exists for the "
                 "specified owner.";
        break;
    case FeslThumbnailBlobNotFound:
        result = "The blob specified for the thumbnail could not be found.";
        break;
    case FeslInvalidBlobLocale:
        result = "The specified locale is invalid.";
        break;
    case FeslBlobActionNotPermitted:
        result = "The current user does not have permission to perform the "
                 "requested action.";
        break;
    case FeslInvalidCreationStartDate:
        result = "The creation start date for a search is invalid.";
        break;
    case FeslInvalidCreationEndDate:
        result = "The creation end date for a search is invalid.";
        break;
    case FeslCreationEndBeforeStart:
        result = "The creation end date is earlier than the creation start date.";
        break;
    case FeslInvalidUpdateStartDate:
        result = "The update start date for a search is invalid.";
        break;
    case FeslInvalidUpdateEndDate:
        result = "The update end date for a search is invalid.";
        break;
    case FeslUpdateEndBeforeStart:
        result = "The update end date is earlier than the update start date.";
        break;
    case FeslInvalidBlobContent:
        result = "The blob content is invalid.";
        break;
    case FeslBlobContentTooLarge:
        result = "The blob content is too large.";
        break;
    case FeslBlobLimitReached:
        result = "The current user already owns the maximum number of blobs.";
        break;
    case FeslNoMorePendingResults:
        result = "There are no more pending results to return.";
        break;
    case FeslBackendConnectionFailed:
        result = "Could not connect to a back-end server.";
        break;
    case FeslBackendSocketCreationFailed:
        result = "Could not create a socket for communicating with the back-end server.";
        break;
    case FeslBackendHostResolutionFailed:
        result = "Could not resolve the host name of a back-end server.";
        break;
    case FeslSilentConnectionFailed:
        result = "Could not complete the connection silently.";
        break;
    case FeslGameBrowserInitializationFailed:
        result = "Could not initialize Game Browser.";
        break;
    case FeslClubManagerInitializationFailed:
        result = "Could not initialize Club Manager.";
        break;
    case FeslCorruptAchievementManagerParametersData:
        result = "The offline award data included in your "
                 "AchievementManagerParameters object is corrupted.";
        break;
    case FeslTooFewReachablePingSites:
        result = "The local  client could not reach the minimum number of ping sites.";
        break;
    case FeslOnlineAccessRestricted:
        result = "Access to online for this user is not allowed (age restriction "
                 "or privileges).";
        break;
    case FeslInvalidTransactionServiceState:
        result = "The transaction cannot be executed while in the current service "
                 "state.";
        break;
    case FeslTransactionBufferTooSmall:
        result = "The buffer in the transaction object isn't large enough to hold "
                 "the request or response data.";
        break;
    case FeslTransactionCancelled:
        result = "The transaction was cancelled by the client.";
        break;
    case FeslNetworkInitializationOrInternalError:
        result = "A network stack initialization or internal subsystem error occurred.";
        break;
    case FeslInvalidDateTime:
        result = "A FeslDateTime object in the transaction contains invalid data.";
        break;
    case FeslInvalidTitleParameters:
        result = "Your TitleParameters object contains invalid data.";
        break;
    case FeslWrongHttpFileServiceTransaction:
        result = "The HTTPFileService transactor was called with a transaction "
                 "object built with some other service.";
        break;
    case FeslInvalidFields: {
        for (int i = 0; i < count; ++i)
        {
            switch (errors[i].error)
            {
            case FeslFieldInvalidCharacters:
                result.append("The following supplied information contained some "
                              "invalid characters:");
                break;
            case FeslFieldTooShort:
                result.append("The following supplied information was too short in length:");
                break;
            case FeslFieldTooLong:
                result.append("The following supplied information was too long in length:");
                break;
            case FeslFieldMustStartWithLetter:
                result.append("The following supplied information must begin with a letter:");
                break;
            case FeslFieldMissing:
                result.append("The following information was missing:");
                break;
            case FeslFieldDisallowedText:
                result.append("The following supplied information contained either "
                              "disallowed or profane text:");
                break;
            case FeslFieldSpecialCharacterRequired:
                result.append("The following supplied information must contain a "
                              "special character:");
                break;
            case FeslFieldAlreadyExists:
                result.append("The following supplied information already exists:");
                break;
            case FeslFieldParentalConsentRequired:
                result.append("The following supplied information indicates that the "
                              "user is underage and needs consent:");
                break;
            case FeslFieldTooYoungEvenWithConsent:
                result.append("The following supplied information indicates that the "
                              "user is too young even with consent:");
                break;
            default:
                result.append("The following supplied information was invalid:");
                break;
            }
            result.append("\n");
            ECBase::ECString fieldName(errors[i].GetName());
            result.append(fieldName);
            result.append("\n");
        }
        result.append("Please try again.");
        break;
    }
    case FeslBlockingTransactionInCallback:
        result = "Calling a blocking transaction from the callback of a "
                 "non-blocking transaction is not permitted.";
        break;
    case FeslTransactionRequestError:
        result = "The request transaction object contains an error (set in the "
                 "response transaction object).";
        break;
    case FeslSharedSenderFailed:
        result = "An attempt to send a packet through the shared sender failed. "
                 "Used internally.";
        break;
    case FeslTransactionTimedOut:
        result = "The transaction timed out before receiving a response.";
        break;
    case FeslUnsupportedPlatformMethod:
        result = "The method is not supported on the current platform.";
        break;
    case FeslInvalidReportingSessionId:
        result = "The specified session ID doesn't exist or is no longer valid.";
        break;
    case FeslReportingSessionAlreadyStarted:
        result = "This user has already started a game reporting session.";
        break;
    case FeslReportingSessionEnded:
        result = "The reporting session for the specified ID has already ended.";
        break;
    case FeslReporterLimitReached:
        result = "The maximum number of reporters specified when the session ID "
                 "was generated has already been reached.";
        break;
    case FeslInvalidRankingStatKey:
        result = "The ranking stat you're attempting to use is not found. The "
                 "specified statistic key name is invalid (, or too long).";
        break;
    case FeslInvalidTopNMinimumRank:
        result = "For a TopN transaction, the requested minimum rank is either "
                 "less than 1 or greater than the requested maximum rank.";
        break;
    case FeslRecordNotFound:
        result = "The specified record could not be found.";
        break;
    case FeslRecordAlreadyExists:
        result = "The named record for the specified owner already exists.";
        break;
    case FeslRecordError:
        result = "There was a non-specific problem with the record, such as record "
                 "corruption.";
        break;
    case FeslRecordOwnerMustBePlayer:
        result = "The owner type for a persistent record must be a player, not a "
                 "club or blob.";
        break;
    case 26:
    case 99:
        result = "A system error occurred. Try again later. If problem persists, "
                 "contact customer support.";
        break;
    case FeslServerCannotReachPs3Np:
        result = "The FESL server could not reach the PS3 NP service to complete "
                 "authentication.";
        break;
    case FeslPs3NpUnavailable:
        result = "The PS3 NP service is unavailable. ";
        break;
    case FeslNoValidPs3NpProfile:
        result = "No valid PS3 NP profile could be found. ";
        break;
    case FeslNoNetworkConnection:
        result = "A network connection could not be found.";
        break;
    case FeslXboxLiveBillingUnavailable:
        result = "The Xbox Live billing system is unavailable.";
        break;
    case FeslAchievementManagerRequiresXboxLiveSignIn:
        result = "Achievement Manager could not be initialized because the local "
                 "user is not signed in to Xbox Live.";
        break;
    case FeslInviteGamertagAccountNotFound:
        result = "The account information for the gamertag used to accept a game "
                 "invite could not be found.";
        break;
    case FeslXboxLiveUpdateRequired:
        result = "You must install an Xbox Live update before playing online.";
        break;
    case FeslXboxLiveBusy:
        result = "The Xbox Live service is busy. Xbox 360 only.";
        break;
    case FeslInvalidXboxLiveGamertag:
        result = "The local user did not sign in to Xbox Live with a valid gamertag";
        break;
    case FeslXboxLiveConnectionFailed:
        result = "Could not connect to the Xbox Live service.";
        break;
    default:
        ECBase::ECString::Format(&result, L"Error code with no string. (%d)", code);
        break;
    }
    return result;
}

// FUNCTION: 0x00477E60
void OnlineFeatures::OnClientError(Fesl::AchievementGrantList *list, int status,
                                   Fesl::AwardResultMapImpl<Fesl::AchievementGrant> *results)
{
    if (status != FeslSuccess)
    {
        ECBase::ECString msg = GetFeslErrorText(status, 0, 0);
    }
}

// FUNCTION: 0x00477EB0
void OnlineFeatures::FormatFeslResultError(Fesl::TxnPacket *response, int)
{
    const Fesl::TxnPacket *result = response;
    if (result->HasError())
    {
        ECBase::ECString error = GetFeslErrorText(result->GetStatus(), 0, 0);
    }
}

// FUNCTION: 0x00477F10
void OnlineFeatures::SetCurrentAccountName(const ECBase::ECString &name)
{
    loginToken = name;
    if (name.size() != 0)
    {
        accountName2 = name;
    }
}

// FUNCTION: 0x00477F40 ATL::CW2AEX<128>::~CW2AEX
// FUNCTION: 0x00477F60 ATL::CW2AEX<128>::Init

// FUNCTION: 0x004780F0 ECBase::ECDynArray<OnlineRec24>::At
template OnlineRec24 *ECBase::ECDynArray<OnlineRec24>::At(unsigned int);

// FUNCTION: 0x00478140 ECBase::ECDynArray<AddInItem>::At

// FUNCTION: 0x00478190 SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x004781C0 [thunk]:SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::`vector deleting destructor'

// FUNCTION: 0x004781D0 SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x00478230 SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetNumber

// FUNCTION: 0x00478240 ECBase::ECDynArray<OnlineFeatures::Achievement>::At

// FUNCTION: 0x004782A0 ECBase::ECDynArray<AddInRecord>::At

// FUNCTION: 0x004782F0
void Gff4::BlockRef::SetListUInt8(unsigned int index, const unsigned char &value)
{
    Gff4::Block *child = 0;
    if (block->FindChild(blockOffset, &child))
    {
        unsigned int size = block->file->GetTypeSizeFwd(TypeWord(offset));
        child->WriteByte(size * index + 4, &value);
    }
}

// FUNCTION: 0x00478340 Gff4::BlockRef::SetUInt8

// FUNCTION: 0x004783B0
inline void Gff4::BlockRef::SetInt32(unsigned int fieldId, const int &value)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = view.FindFieldById(fieldId);
    if (field != 0)
    {
        if (IsScalarField(field->typeWord, Gff4::kFieldTypeSint32))
        {
            block->WriteInt32(GetFieldOffset(field) + blockOffset, &value);
        }
    }
}

// FUNCTION: 0x00478420
inline void Gff4::BlockRef::SetUInt32(unsigned int fieldId, const unsigned int &value)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = view.FindFieldById(fieldId);
    if (field != 0)
    {
        if (IsScalarField(field->typeWord, Gff4::kFieldTypeUint32))
        {
            block->WriteUint32(GetFieldOffset(field) + blockOffset, &value);
        }
    }
}

// FUNCTION: 0x00478490 SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::`scalar deleting destructor'

// FUNCTION: 0x004784F0
ECBase::ECString Gff4::Block::ReadStringChecked(unsigned int offset, TypeWord typeWord)
{
    if (offset + 4 <= this->size)
    {
        return ReadChildString(this, offset);
    }
    return ECBase::ECString();
}

// FUNCTION: 0x004785A0 Messages::Private::MemberFunctionMessageHandler<OnlineFeatures,ReConnectMessage>::Handle

namespace Gff4
{
// FUNCTION: 0x004785E0
unsigned int ReadUint32(const Block *block, unsigned int offset)
{
    unsigned int value;
    memcpy(&value, block->data + offset, sizeof(value));
    return value;
}

} // namespace Gff4
// FUNCTION: 0x004785F0 std::_Copy_opt<OnlineRec84*,OnlineRec84*>

// FUNCTION: 0x00478650 std::_Copy_opt<OnlineFeatures::Achievement*,OnlineFeatures::Achievement*>

// FUNCTION: 0x004786B0 std::_Fill<Online::HttpRecord*,Online::HttpRecord>

// FUNCTION: 0x00478700 std::_Fill<OnlineRec24*,OnlineRec24>

// FUNCTION: 0x004787D0 std::_Uninit_copy<OnlineRec84*,OnlineRec84*>

// FUNCTION: 0x00478810 std::_Copy_backward_opt<OnlineRec24*,OnlineRec24*>

// FUNCTION: 0x00478A40
void Gff4::Block::SetString(unsigned int field, const ECBase::ECString *text)
{
    const wchar_t *data = text->c_str();
    Gff4::File *file = this->file;
    unsigned int count = wcslen(data) + 1;
    Block *block = file->NewBlockFwd(Gff4::TypeWord(Gff4::kFieldTypeString), count, data);
    this->SetChild(field, block);
}

// FUNCTION: 0x00478AA0
void OnlineFeatures::Disconnect()
{
    if (isConnected != 0)
    {
        Fesl::ConnectionManagerImpl *target = FUN_0041E260();
        if (target != 0)
        {
            target->vf24(5, "Disconnect");
        }
        SetCurrentAccountName(g_emptyString);
    }
}

// FUNCTION: 0x00478AE0
void OnlineFeatures::OnTermsOfServiceDownloaded(Fesl::TxnPacket *response, int a)
{
    if (response != 0)
    {
        if (response->GetStatus() == FeslSuccess)
        {
            Fesl::TermsOfServiceReply reply;
            reply.packet = response;
            if (!response->GetString("version", reply.version, sizeof(reply.version)))
                reply.version[0] = 0;
            const int len = strlen(reply.packet->GetData());
            char *text = new char[len + 1];
            reply.packet->GetString("tos", text, len);
            text[len] = 0;
            GUI::GUILogin *login = GUI::GUILogin::FromSystem(*g_clientExoApp->guiSystem);
            if (login != 0)
            {
                login->SetTOSText(text);
                SaveTermsOfService(text);
            }
            if (text != 0)
            {
                delete[] text;
            }
        }
    }
}

inline const char *Fesl::FieldError::GetName() const
{
    return name;
}

// FUNCTION: 0x00478BB0
void OnlineFeatures::SaveLogin()
{
    CClientOptions *opts = g_ClientOptions;
    if (opts != 0)
    {
        if (!opts->enableOnlineAutoLogin.Get() && !opts->enableOneTimeOnlineAutoLogin.Get())
        {
            opts->nucleusOnlineLoginAuthenticationToken.Set(L"");
        }
        else
        {
            opts->nucleusOnlineLoginAuthenticationToken.Set(loginToken);
        }
        opts->SaveToDragonAgeIni();
    }
}

// FUNCTION: 0x00478C70
void OnlineFeatures::LoadSavedLogin()
{
    if (g_ClientOptions != 0)
    {
        ECBase::ECString name(*g_ClientOptions->nucleusOnlineLoginAuthenticationToken.GetValueAddress());
        SetCurrentAccountName(name);
    }
}

// FUNCTION: 0x00478D00
void OnlineFeatures::OnTermsOfServiceError(int code)
{
    ECBase::ECString errorText = GetFeslErrorText(code, 0, 0);
    ECBase::ECString copy(*LocString(0x5b691).GetText());
    if (g_clientExoApp != 0)
    {
        IGUISystem *gui = g_clientExoApp->guiSystem;
        if (gui != 0)
        {
            GUI::GUILogin *login = GUI::GUILogin::FromSystem(*gui);
            if (login != 0)
            {
                login->ShowErrorResult(code, 0, 0);
            }
        }
    }
}

// FUNCTION: 0x00478DF0
void OnlineFeatures::OnLoginError(int code)
{
    if (g_clientExoApp != 0)
    {
        IGUISystem *gs = g_clientExoApp->guiSystem;
        if (gs != 0)
        {
            GUI::GUILogin *login = GUI::GUILogin::FromSystem(*gs);
            if (login != 0)
            {
                login->ShowErrorResult(code, 0, 0);
            }
        }
    }
    ECBase::ECString text = GetFeslErrorText(code, 0, 0);
}

// FUNCTION: 0x00478E60
void OnlineFeatures::OnAwardGranted(Fesl::AchievementGrant *award, int errorCode)
{
    char buf[256];
    if (errorCode == FeslSuccess)
    {
        const char *name = award->GetName();
        sprintf(buf, "Award %s Granted.", name);
        ECBase::ECString msg(buf);
    }
    else
    {
        const char *name = award->GetName();
        sprintf(buf, "Error %d trying to grant award %s", errorCode, name);
        ECBase::ECString msg(buf);
        GetFeslErrorText(errorCode, 0, 0);
    }
}

// FUNCTION: 0x00478F70
void OnlineFeatures::OnAwardRemoved(Fesl::AchievementGrant *award, int errorCode)
{
    char buf[256];
    if (errorCode == FeslSuccess)
    {
        const char *name = award->GetName();
        sprintf(buf, "Award %s Removed.", name);
    }
    else
    {
        const char *name = award->GetName();
        sprintf(buf, "Error %d trying to remove award %s", errorCode, name);
        ECBase::ECString text = GetFeslErrorText(errorCode, 0, 0);
    }
}

// FUNCTION: 0x00479010
void OnlineFeatures::LogError(int code, int count, const Fesl::FieldError *errors)
{
    ECBase::ECString text = GetFeslErrorText(code, count, errors);
    if (!IsLogSuppressed() && EngineServices::Get())
        ECLog::Log(EngineServices::GetLog(), L".\\OnlineFeatures.cpp", 0xeb1, 0x2e, L"Plasma: %s", text.c_str());
}

// FUNCTION: 0x004790D0
void OnlineFeatures::HandleContentInstallerComplete(ECBase::ECString *uid, int error)
{
    if (error == 0)
        return;

    ECBase::ECString msg;
    ECBase::ECString::Format(&msg,
                             L"OnlineFeatures::HandleContentInstallerComplete()"
                             L" Error! UID:[%ls] Error:[%d]",
                             uid->c_str(), error);
    if (!IsLogSuppressed() && EngineServices::Get())
        ECLog::Log(EngineServices::GetLog(), L".\\OnlineFeatures.cpp", 0x1c5f, 0x2e, msg.c_str());
}

// FUNCTION: 0x004791B0
const char *OnlineFeatures::GetLocaleLanguageCode()
{
    ECBase::ECString s(*g_ClientOptions->locale.GetValueAddress());
    s = s.ToUpperAscii();
    if (s == "EN-US")
        return g_localeCodes[0];
    if (s == "FR-FR")
        return g_localeCodes[8];
    if (s == "DE-DE")
        return g_localeCodes[9];
    if (s == "PL-PL")
        return g_localeCodes[16];
    if (s == "RU-RU")
        return g_localeCodes[19];
    if (s == "IT-IT")
        return g_localeCodes[12];
    if (s == "ES-ES")
        return g_localeCodes[20];
    if (s == "HU-HU")
        return g_localeCodes[11];
    if (s == "CS-CZ")
        return g_localeCodes[4];
    return g_localeCodes[0];
}

// FUNCTION: 0x004794B0
void OnlineFeatures::BeginReconnect()
{
    if (g_ClientOptions != 0)
    {
        SmartData::Attribute<bool> *sub = &g_ClientOptions->enableOnlineFeatures;
        if (sub->Get() != true)
        {
            sub->Set(true);
            SaveLogin();
        }
    }
    if (isConnected == 0 && connectAttempts == 0)
    {
        connectAttempts = 1;
        connectPending = 1;
        BeginConnect();
        if (dadm.offerResetRequested == 0)
        {
            dadm.RequestOfferReset();
            dadm.offerResetRequested = 1;
        }
    }
}

// FUNCTION: 0x00479530
void OnlineFeatures::ClearSavedLogin()
{
    if (connectAttempts == 0 && connectPending == 0)
    {
        {
            ECBase::ECString name(L"");
            g_ClientOptions->nucleusOnlineLoginAuthenticationToken.Set(name);
        }
        {
            ECBase::ECString empty(g_emptyString);
            SetCurrentAccountName(empty);
        }
    }
}

// FUNCTION: 0x00479610
bool OnlineFeatures::HandleMessage(const ::ReConnectMessage &message)
{
    BeginReconnect();
    return true;
}

// FUNCTION: 0x00479620
void OnlineFeatures::ApplyOnlineOptions()
{
    CClientOptions *opts = g_ClientOptions;
    if (opts != 0)
    {
        dadm.autoDownloadOffers = opts->autoDownloadOffers.Get();
        dadm.optionsChanged = 1;
        dadm.autoDownloadOldEntitlements = opts->autoDownloadOldEntitlements.Get();
        dadm.optionsChanged = 1;
        dadm.installPromptInGame = opts->installPromptInGame.Get();
        dadm.optionsChanged = 1;
    }
    ServiceHubImpl *o = FUN_0041E250();
    Fesl::TelemetryManagerImpl *in = o->GetManager7();
    in->SetEnabled(opts->enableOnlineTelemetry.Get());
    SaveLogin();
    BeginReconnect();
}

// FUNCTION: 0x004796B0
bool OnlineFeatures::OpenWebPage(ECBase::ECString url)
{
    if (url.Find(L"http", 0) >= 0)
    {
        const wchar_t *file = url.c_str();
        if ((unsigned)ShellExecuteW(0, L"open", file, 0, 0, 5) > 0x20)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    return false;
}

// FUNCTION: 0x00479760 ATL::CW2AEX<128>::CW2AEX

// FUNCTION: 0x00479910 ECBase::ECDynArray<OnlineRec24>::GetCount

// FUNCTION: 0x00479930 ECBase::ECDynArray<AddInItem>::GetCount

// FUNCTION: 0x00479960
ECBase::ECString Gff4::BlockRef::GetStringById(unsigned int id, const ECBase::ECString &defaultValue)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = view.FindFieldById(id);
    if (field != 0)
        return block->ReadStringChecked(blockOffset + GetFieldOffset(field), TypeWord(field->typeWord));
    return defaultValue;
}

// FUNCTION: 0x004799E0
inline void Gff4::BlockRef::SetStringById(unsigned int id, const ECBase::ECString *value)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = view.FindFieldById(id);
    if (field != 0)
    {
        if (IsScalarField(field->typeWord, Gff4::kFieldTypeString))
        {
            block->SetString(GetFieldOffset(field) + blockOffset, value);
        }
    }
}

// FUNCTION: 0x00479A90
unsigned int Gff4::Block::ReadUint32Checked(unsigned int offset, TypeWord typeWord)
{
    if (offset + 4 <= this->size)
    {
        return ReadUint32(this, offset);
    }
    return 0;
}

// FUNCTION: 0x00479AB0
unsigned char Gff4::Block::ReadByteChecked(unsigned int offset, TypeWord typeWord)
{
    if (offset + 1 <= this->size)
    {
        return ReadByte(this, offset);
    }
    return 0;
}

// FUNCTION: 0x00479AD0 MessageRegistry::RegisterHandler<OnlineFeatures,ReConnectMessage,{OnlineFeatures::HandleMessage,0}>

// FUNCTION: 0x00479B30 stdext::unchecked_copy<OnlineRec24*,OnlineRec24*>

// FUNCTION: 0x00479B90 stdext::unchecked_copy<OnlineRec84*,OnlineRec84*>

// FUNCTION: 0x00479BC0 stdext::unchecked_copy<OnlineFeatures::Achievement*,OnlineFeatures::Achievement*>

// FUNCTION: 0x00479BF0 stdext::unchecked_copy<Online::HttpRecord*,Online::HttpRecord*>

// FUNCTION: 0x00479D10 std::fill<OnlineFeatures::Achievement*,OnlineFeatures::Achievement>

// FUNCTION: 0x00479D40 std::_Uninit_fill_n<OnlineRec84*,unsigned int,OnlineRec84>

// FUNCTION: 0x00479D80 std::_Uninit_copy<OnlineFeatures::Achievement*,OnlineFeatures::Achievement*>

// FUNCTION: 0x00479E30 std::_Uninit_copy<Online::HttpRecord*,Online::HttpRecord*,std::allocator<Online::HttpRecord> >

// FUNCTION: 0x00479ED0 std::_Uninit_copy<OnlineRec24*,OnlineRec24*,std::allocator<OnlineRec24> >

// FUNCTION: 0x00479F80 std::list<IniSectionEntry>::_Buynode

// FUNCTION: 0x0047A110 std::_Uninit_copy<PrereqItem*,PrereqItem*>

// FUNCTION: 0x0047A1B0 std::_Uninit_copy<PRCItem*,PRCItem*>

// FUNCTION: 0x0047A260
void OnlineFeatures::ClearAchievementStatus(int index)
{
    if (index >= 0)
    {
        const int count = achievementRecords.InlineSize();
        if (index < count)
            achievementRecords.At(index)->isNew = 0;
    }
}

// FUNCTION: 0x0047A2B0
void OnlineFeatures::ResetAchievements()
{
    if (FUN_0041E250() != 0)
    {
        ServiceHubImpl *s = FUN_0041E250();
        if (s->GetManager0() != 0)
        {
            Fesl::AchievementManager *t = GetProfileAchievementManager();
            t->PrimarySlot10();
        }
    }
    for (unsigned int n = 0; n < achievementRecords.InlineSize(); ++n)
    {
        achievementRecords.GetOrDefault(n)->isNew = 0;
        achievementRecords.GetOrDefault(n)->isOnline = 0;
        achievementRecords.GetOrDefault(n)->isUnlocked = 0;
        achievementRecords.GetOrDefault(n)->currentCount = 0;
        achievementRecords.GetOrDefault(n)->unlockDate.Assign(L"");
    }
}

// FUNCTION: 0x0047A480
void OnlineFeatures::SetSaveLoginOptionAndSave()
{
    if (g_ClientOptions != 0)
    {
        g_ClientOptions->enableOneTimeOnlineAutoLogin.Set(true);
        if (EclipseGame::Get() != 0)
        {
            EclipseGame *game = EclipseGame::Get();
            OnlineFeatures *of = game->GetOnlineFeatures();
            of->SaveLogin();
        }
    }
}

// FUNCTION: 0x0047A4C0
void OnlineFeatures::OnDisconnected(int errorCode)
{
    isConnected = 0;
    accountCreationAvailable = 0;
    canCreateAccount.Set(false);
    loggedIn.Set(false);
    loggingIn.Set(false);
    connected.Set(false);
    if (connectAttempts > 0 && connectAttempts < 0x14)
    {
        connectPending = 1;
        BeginReconnect();
        return;
    }
    if (g_clientExoApp != 0)
    {
        IGUISystem *gui = g_clientExoApp->guiSystem;
        if (gui != 0 && hasLoggedIn.Get() == true)
        {
            GUI::GUILogin *login = GUI::GUILogin::FromSystem(*gui);
            if (login != 0)
            {
                login->ShowErrorResult(errorCode, 0, 0);
            }
        }
    }
    connectAttempts = 0;
    if (!IsLogSuppressed() && EngineServices::Get())
    {
        ECLog::Log(EngineServices::GetLog(), L".\\OnlineFeatures.cpp", 0x920, 0x2e, L"Connection failed.");
    }
}

// FUNCTION: 0x0047A5C0
unsigned char OnlineFeatures::HasAchievementByIndex(unsigned int index)
{
    if (index < achievementRecords.InlineSize())
    {
        return achievementRecords.At(index)->isUnlocked;
    }
    return 0;
}

// FUNCTION: 0x0047A610
bool OnlineFeatures::HasAchievementByName(const ECBase::ECString &name)
{
    for (unsigned i = 0; i < achievementRecords.InlineSize(); ++i)
    {
        if (achievementRecords[i].name == name)
            return achievementRecords[i].isUnlocked;
    }
    return false;
}

// FUNCTION: 0x0047A700
OnlineFeatures::Achievement OnlineFeatures::GetAchievement(int index)
{
    if (index < 0 || index >= static_cast<int>(achievementRecords.InlineSize()))
    {
        Achievement none;
        return none;
    }
    return *achievementRecords.At(index);
}

// FUNCTION: 0x0047A7F0
ECBase::ECString OnlineFeatures::GetErrorMessage(int code, int count, const Fesl::FieldError *errors)
{
    ECBase::ECString result;
    switch (code)
    {
    case FeslInvalidCredentials:
        result = *LocString(0x5b68b).GetText();
        break;
    case FeslAccountDisabled:
        result = *LocString(0x5b6aa).GetText();
        break;
    case FeslAccountBanned:
        result = *LocString(0x5b6ac).GetText();
        break;
    case FeslAccountPending:
        result = *LocString(0x5b6ad).GetText();
        break;
    case FeslGameEntitlementRequired:
        result = *LocString(0x5b6ae).GetText();
        break;
    case FeslTooManyInvalidPasswordAttempts:
        result = *LocString(0x5b6af).GetText();
        break;
    case FeslInvalidPassword:
        result = *LocString(0x5b6b0).GetText();
        break;
    case FeslGameNotRegistered:
        result = *LocString(0x5b6b1).GetText();
        break;
    case FeslAccountDeactivated:
        result = *LocString(0x5b6b3).GetText();
        break;
    case FeslAccountMerged:
        result = *LocString(0x5b6b4).GetText();
        break;
    case FeslBelowMinimumAccountAge:
        result = *LocString(0x5b6b5).GetText();
        break;
    case FeslAccountNameConflict:
        result = *LocString(0x5b6b6).GetText();
        break;
    case FeslAccountNameDisabled:
        result = *LocString(0x5b6b9).GetText();
        break;
    case FeslPersonaLimitReached:
        result = *LocString(0x5c037).GetText();
        break;
    case FeslNotAuthenticated:
        result = *LocString(0x5c038).GetText();
        break;
    case FeslAchievementConnectionRequired:
        result = *LocString(0x5c039).GetText();
        break;
    case FeslAchievementUndefinedOnServer:
        result = *LocString(0x5c03a).GetText();
        break;
    case FeslAchievementClientError:
        result = *LocString(0x5c03b).GetText();
        break;
    case FeslAchievementServerError:
        result = *LocString(0x5c03c).GetText();
        break;
    case FeslServerAwardRequiresConnection:
        result = *LocString(0x5c03d).GetText();
        break;
    case FeslAchievementAwardLimitReached:
        result = *LocString(0x5c03e).GetText();
        break;
    case FeslSequenceOrAwardGroupNotFound:
        result = *LocString(0x5c03f).GetText();
        break;
    case FeslInvalidOfflineAwardTuple:
        result = *LocString(0x5c040).GetText();
        break;
    case FeslAchievementNotAwarded:
        result = *LocString(0x5c042).GetText();
        break;
    case FeslIncompatibleOfflineAchievementData:
        result = *LocString(0x5c043).GetText();
        break;
    case FeslLowestLevelInAllSequences:
        result = *LocString(0x5c044).GetText();
        break;
    case FeslHighestLevelInAllSequences:
        result = *LocString(0x5c045).GetText();
        break;
    case FeslLowestSequenceLevel:
        result = *LocString(0x5c046).GetText();
        break;
    case FeslHighestSequenceLevel:
        result = *LocString(0x5c047).GetText();
        break;
    case FeslServerOnlyAwardRemoval:
        result = *LocString(0x5c048).GetText();
        break;
    case FeslAchievementManagerUninitialized:
        result = *LocString(0x5c049).GetText();
        break;
    case FeslCorruptLocalOfflineAwardData:
        result = *LocString(0x5c04a).GetText();
        break;
    case FeslNoMorePendingResults:
        result = *LocString(0x5c04b).GetText();
        break;
    case FeslBackendConnectionFailed:
        if (serverClosed == 1)
        {
            result = *LocString(0x71df0).GetText();
        }
        else
        {
            result = *LocString(0x5c04c).GetText();
        }
        break;
    case FeslBackendSocketCreationFailed:
        result = *LocString(0x5c04d).GetText();
        break;
    case FeslBackendHostResolutionFailed:
        result = *LocString(0x5b68e).GetText();
        break;
    case FeslSilentConnectionFailed:
        result = *LocString(0x5c4c6).GetText();
        break;
    case FeslCorruptAchievementManagerParametersData:
        result = *LocString(0x5c4ca).GetText();
        break;
    case FeslTooFewReachablePingSites:
        result = *LocString(0x5c4cb).GetText();
        break;
    case FeslOnlineAccessRestricted:
        result = *LocString(0x5c4cc).GetText();
        break;
    case FeslTransactionCancelled:
        result = *LocString(0x5c4d0).GetText();
        break;
    case FeslNetworkInitializationOrInternalError:
        result = *LocString(0x5c4d1).GetText();
        break;
    case FeslInvalidDateTime:
        result = *LocString(0x5c4d2).GetText();
        break;
    case FeslInvalidTitleParameters:
        result = *LocString(0x5c4d3).GetText();
        break;
    case FeslWrongHttpFileServiceTransaction:
        result = *LocString(0x5c4d4).GetText();
        break;
    case FeslInvalidFields: {
        for (int i = 0; i < count; ++i)
        {
            switch (errors[i].error)
            {
            case FeslFieldInvalidCharacters:
                result.append(*LocString(0x60986).GetText());
                break;
            case FeslFieldTooShort:
                result.append(*LocString(0x60987).GetText());
                break;
            case FeslFieldTooLong:
                result.append(*LocString(0x60988).GetText());
                break;
            case FeslFieldMustStartWithLetter:
                result.append(*LocString(0x60989).GetText());
                break;
            case FeslFieldMissing:
                result.append(*LocString(0x6098a).GetText());
                break;
            case FeslFieldDisallowedText:
                result.append(*LocString(0x6098c).GetText());
                break;
            case FeslFieldSpecialCharacterRequired:
                result.append(*LocString(0x6098d).GetText());
                break;
            case FeslFieldAlreadyExists:
                result.append(*LocString(0x6098e).GetText());
                break;
            case FeslFieldParentalConsentRequired:
                result.append(*LocString(0x6098f).GetText());
                break;
            case FeslFieldTooYoungEvenWithConsent:
                result.append(*LocString(0x60990).GetText());
                break;
            default:
                result.append(*LocString(0x6098b).GetText());
                break;
            }
            result.append("\n");
            ECBase::ECString fieldName(errors[i].GetName());
            fieldName.ReplaceAll(L"email", *LocString(0x4f7f5).GetText());
            fieldName.ReplaceAll(L"password", *LocString(0x4f7f6).GetText());
            result.append(fieldName);
            result.append("\n");
        }
        result.append(*LocString(0x60991).GetText());
        break;
    }
    case FeslTransactionTimedOut:
        result = *LocString(0x5c4d8).GetText();
        break;
    case FeslInvalidReportingSessionId:
        result = *LocString(0x5c4da).GetText();
        break;
    case FeslReportingSessionAlreadyStarted:
        result = *LocString(0x5c4db).GetText();
        break;
    case FeslReportingSessionEnded:
        result = *LocString(0x5c4dc).GetText();
        break;
    case FeslReporterLimitReached:
        result = *LocString(0x5c4dd).GetText();
        break;
    case FeslInvalidRankingStatKey:
        result = *LocString(0x5c4de).GetText();
        break;
    case FeslInvalidTopNMinimumRank:
        result = *LocString(0x5c4df).GetText();
        break;
    case FeslRecordNotFound:
        result = *LocString(0x5c4e0).GetText();
        break;
    case FeslRecordAlreadyExists:
        result = *LocString(0x5c4e1).GetText();
        break;
    case FeslRecordError:
        result = *LocString(0x5c4e2).GetText();
        break;
    case FeslRecordOwnerMustBePlayer:
        result = *LocString(0x5c4e3).GetText();
        break;
    case 26:
    case 99:
        result = *LocString(0x5c4e4).GetText();
        break;
    default:
        result = *LocString(0x5b69a).GetText();
        LogError(code, count, errors);
        break;
    }
    return result;
}

// FUNCTION: 0x0047BD60
unsigned char OnlineFeatures::AddProfileAccount(Gff4::BlockRef *root, ECBase::ECString *name)
{
    if (root->block != 0)
    {
        Gff4::BlockRef list;
        Gff4::BlockRef elem;
        root->GetStructListField(&list, Gff4::FieldId::SaveprofileProfileList);
        if (list.block != 0)
        {
            unsigned int n = list.GetListCount();
            list.ResizeList(n + 1);
            list.GetStructListElement(&elem, list.GetListCount() - 1);
            if (elem.block != 0)
            {
                elem.SetStringById(Gff4::FieldId::SaveprofileAccountName, name);
                currentAccountName = *name;
                return 1;
            }
        }
    }
    return 0;
}

// FUNCTION: 0x0047BDF0
bool OnlineFeatures::RemoveCurrentAccountProfile()
{
    if (profileFile != 0)
    {
        Gff4::BlockRef root = profileFile->GetRootRef();
        if (root.block != 0)
        {
            Gff4::BlockRef list;
            root.GetStructListField(&list, Gff4::FieldId::SaveprofileProfileList);
            if (list.block != 0)
            {
                unsigned int index = 0;
                if (index < list.GetListCount())
                {
                    do
                    {
                        Gff4::BlockRef elem;
                        list.GetStructListElement(&elem, index);
                        if (elem.block != 0)
                        {
                            ECBase::ECString value =
                                elem.GetStringById(Gff4::FieldId::SaveprofileAccountName, ECBase::ECString());
                            if (value == currentAccountName)
                            {
                                list.RemoveListElement(index);
                                currentAccountName.Assign(L"");
                                return true;
                            }
                        }
                        index = index + 1;
                    } while (index < list.GetListCount());
                }
            }
        }
    }
    currentAccountName.Assign(L"");
    return false;
}

namespace
{
class WriteStringField
{
  public:
    ECBase::ECString text;
    __forceinline WriteStringField(Gff4::BlockRef &block, unsigned int id) : text(L"")
    {
        block.SetStringById(id, &text);
    }
};

class WriteEmptyFields
{
  private:
    WriteStringField field;
    __forceinline Gff4::BlockRef &WriteFirst(Gff4::BlockRef &rec)
    {
        field.WriteStringField::WriteStringField(rec, Gff4::FieldId::SaveprofileContentToken);
        field.~WriteStringField();
        return rec;
    }

  public:
    __forceinline WriteEmptyFields(Gff4::BlockRef &rec) : field(WriteFirst(rec), Gff4::FieldId::SaveprofileContentUser)
    {
    }
};

} // namespace
// FUNCTION: 0x0047BF60
void OnlineFeatures::SaveProfileAddinList(Gff4::BlockRef *root)
{
    if (GetEclipseGame())
    {
        AddInsManager *mgr = GetEclipseGame()->GetAddInManager();
        Gff4::BlockRef list;
        root->GetStructListField(&list, Gff4::FieldId::SaveprofileAddinList);
        if (list.block)
        {
            int count = mgr->InlineSize();
            list.ResizeList(count);
            for (int i = 0; i < count; ++i)
            {
                Gff4::BlockRef rec;
                list.GetStructListElement(&rec, i);
                if (rec.block)
                {
                    rec.SetStringById(Gff4::FieldId::SaveprofileContentName, &(*mgr)[i].uid);
                    (void)WriteEmptyFields(rec);
                    unsigned char a = (*mgr)[i].enabled;
                    rec.SetUInt8(Gff4::FieldId::SaveprofileContentEnabled, a);
                    a = (*mgr)[i].detailsViewed;
                    rec.SetUInt8(Gff4::FieldId::SaveprofileContentShown, a);
                }
            }
        }
    }
}

// FUNCTION: 0x0047C180
void OnlineFeatures::SaveProfileOfferList(Gff4::BlockRef *root)
{
    if (offerMgr == 0)
        return;
    ECBase::ECDynArray<AddInItem> *offers = offerMgr->GetAddInItems();
    Gff4::BlockRef list;
    root->GetStructListField(&list, Gff4::FieldId::SaveprofileOfferList);
    if (offers == 0 || list.block == 0)
        return;
    int count = offers->InlineSize();
    list.ResizeList(count);
    for (int index = 0; index < count; ++index)
    {
        Gff4::BlockRef entry;
        list.GetStructListElement(&entry, index);
        if (entry.block)
        {
            entry.SetStringById(Gff4::FieldId::SaveprofileContentName, &offers->At(index)->uid);
            unsigned char seen = offers->At(index)->hasBeenSeen;
            entry.SetUInt8(Gff4::FieldId::SaveprofileContentShown, seen);
        }
    }
}

// FUNCTION: 0x0047C260
bool OnlineFeatures::BindDefaultProfileToAccount(ECBase::ECString *name)
{
    if (profileFile != 0)
    {
        Gff4::BlockRef root = profileFile->GetRootRef();
        if (root.block != 0)
        {
            int version = 0;
            if (EngineServices::GetBuildVersion() != 0)
            {
                version = EngineServices::GetBuildVersion()->GetBuildNumber();
            }
            root.SetInt32(Gff4::FieldId::SaveprofileBuildNumber, version);
            root.SetStringById(Gff4::FieldId::SaveprofileLastUsedProfile, name);
            Gff4::BlockRef list;
            root.GetStructListField(&list, Gff4::FieldId::SaveprofileProfileList);
            if (list.block != 0)
            {
                unsigned int index = 0;
                if (index < list.GetListCount())
                {
                    do
                    {
                        Gff4::BlockRef elem;
                        list.GetStructListElement(&elem, index);
                        if (elem.block != 0)
                        {
                            ECBase::ECString str =
                                elem.GetStringById(Gff4::FieldId::SaveprofileAccountName, ECBase::ECString());
                            if (str.EqualsNoCase(L"default"))
                            {
                                EclipseGame *game = GetEclipseGame();
                                AddInsManager *mgr = game->GetAddInManager();
                                mgr->ApplyChanges();
                                elem.SetStringById(Gff4::FieldId::SaveprofileAccountName, name);
                                return true;
                            }
                        }
                        index = index + 1;
                    } while (index < list.GetListCount());
                }
            }
        }
    }
    return false;
}

// FUNCTION: 0x0047C410
bool OnlineFeatures::SaveProfile(Gff4::BlockRef *profile, ECBase::ECString *name)
{
    if (profile->block)
    {
        int value = 0;
        if (EngineServices::GetBuildVersion())
            value = EngineServices::GetBuildVersion()->GetBuildNumber();
        profile->SetInt32(Gff4::FieldId::SaveprofileBuildNumber, value);
        profile->SetStringById(Gff4::FieldId::SaveprofileLastUsedProfile, name);
        Gff4::BlockRef list;
        profile->GetStructListField(&list, Gff4::FieldId::SaveprofileProfileList);
        if (list.block)
        {
            for (unsigned i = 0; i < list.GetListCount(); ++i)
            {
                Gff4::BlockRef item;
                list.GetStructListElement(&item, i);
                if (item.block)
                {
                    ECBase::ECString str =
                        item.GetStringById(Gff4::FieldId::SaveprofileAccountName, ECBase::ECString());
                    if (str == *name)
                    {
                        item.SetStringById(Gff4::FieldId::SaveprofileAccountName, name);
                        Gff4::BlockRef data;
                        if (FUN_0041E250() && GetProfileAchievementManager())
                        {
                            unsigned n = GetProfileAchievementManager()->GetLocalAchievementDataSize();
                            unsigned char *bytes = new unsigned char[n];
                            GetProfileAchievementManager()->WriteLocalAchievementData(bytes, n);
                            if (n > 0)
                            {
                                item.GetStructFieldRef(&data, Gff4::FieldId::SaveprofileLocalAchievementData);
                                if (data.block)
                                {
                                    data.ResizeList(n);
                                    for (unsigned j = 0; j < n; ++j)
                                        data.SetListUInt8(j, bytes[j]);
                                }
                            }
                            if (bytes)
                                delete[] bytes;
                        }
                        Gff4::BlockRef ach;
                        item.GetStructListField(&ach, Gff4::FieldId::SaveprofileAchievementList);
                        if (ach.block)
                        {
                            ach.ResizeList(achievementRecords.InlineSize());
                            for (unsigned j = 0; j < achievementRecords.InlineSize(); ++j)
                            {
                                ach.GetStructListElement(&data, j);
                                if (data.block)
                                {
                                    data.SetUInt32(Gff4::FieldId::SaveprofileAchievementID, j);
                                    value = achievementRecords[j].isNew;
                                    data.SetUInt32(Gff4::FieldId::SaveprofileAchievementNew, value);
                                    value = achievementRecords[j].isOnline;
                                    data.SetUInt32(Gff4::FieldId::SaveprofileAchievementOnline, value);
                                    value = achievementRecords[j].currentCount;
                                    data.SetUInt32(Gff4::FieldId::SaveprofileAchievementCount, value);
                                    data.SetStringById(Gff4::FieldId::SaveprofileAchievementDate,
                                                       &achievementRecords[j].unlockDate);
                                }
                            }
                        }
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

namespace
{

struct AchievementLess
{
    bool operator()(OnlineFeatures::Achievement *a, OnlineFeatures::Achievement *b) const
    {
        const int left = a->sortOrder;
        const int right = b->sortOrder;
        return left < right || (left == right && a->id < b->id);
    }
};

} // namespace

// FUNCTION: 0x0047C8E0 Gff4::BlockRef::GetRawDword<unsigned int>
template unsigned int Gff4::BlockRef::GetRawDword(unsigned int fieldId, const unsigned int &defaultValue);
template unsigned int Gff4::BlockRef::GetRawDword(unsigned int fieldId, const ECBase::ECString &defaultValue);
template unsigned int Gff4::BlockRef::GetRawDword(unsigned int fieldId, const int &defaultValue);

// FUNCTION: 0x0047C940
unsigned char Gff4::BlockRef::GetListElementByte(int index)
{
    Gff4::Block *child = 0;
    if (block->FindChild(blockOffset, &child))
    {
        unsigned int size = block->file->GetTypeSizeFwd(TypeWord(offset));
        return child->ReadByteChecked(size * index + 4, TypeWord(offset));
    }
    return 0;
}

// FUNCTION: 0x0047CA90 stdext::_Unchecked_move_backward<Online::HttpRecord*,Online::HttpRecord*>

// FUNCTION: 0x0047CAE0 stdext::_Unchecked_move_backward<OnlineRec24*,OnlineRec24*>

// FUNCTION: 0x0047CC10 std::_Destroy_range<Online::HttpRecord,std::allocator<Online::HttpRecord> >

// FUNCTION: 0x0047CCF0 std::_Uninit_fill_n<Online::HttpRecord*,unsigned int,Online::HttpRecord,std::allocator<Online::HttpRecord> >

// FUNCTION: 0x0047CD90 std::_Uninit_fill_n<OnlineRec24*,unsigned int,OnlineRec24,std::allocator<OnlineRec24> >

// FUNCTION: 0x0047D3B0
void OnlineFeatures::RequestTermsOfService()
{
    if (FUN_0041E250() != 0)
    {
        if (FUN_0041E250()->GetService0() != 0)
        {
            if (FUN_0041E250()->GetService0()->vf00() != 0)
            {
                FUN_0041E250()->GetService0()->vf1C(termsOfServicePacket, countryCode.ToNarrow().c_str());
                FUN_0041E250()->GetService0()->vf00()->SendRequest(
                    termsOfServicePacket, this, &OnlineFeatures::OnTermsOfServiceDownloaded, 0, 10000);
            }
        }
    }
}

static __forceinline void CopyNarrow(char (&buffer)[32], const ECBase::PoolCharString &value)
{
    strcpy(buffer, value.c_str());
}

// FUNCTION: 0x0047D4D0
void OnlineFeatures::SendOnlineTelemetry(int category, int event, const ECBase::ECString &text, int partNumber)
{
    if (GetEclipseGame() && GetEclipseGame()->IsConsoleEnabled())
        return;
    if (!g_ClientOptions || !g_ClientOptions->enableOnlineTelemetry.Get() || !storeAvailable || !isConnected)
        return;
    if (!FUN_0041E250() || !FUN_0041E250()->GetManager7())
        return;
    ++partNumber;
    if (partNumber > 99)
        return;

    ECBase::ECString remaining;
    ECBase::ECString value(text);
    const unsigned prefixLength = 2 + (partNumber > 9);
    if (value.size() >= 16)
    {
        const unsigned length = 15 - prefixLength;
        remaining = value.CheckedSubstring(length, ECBase::ECString::npos);
        ECBase::ECString::Format(&value, L"%d+%s", partNumber, value.Left(length).c_str());
    }
    else if (partNumber > 1)
    {
        const unsigned length = 15 - prefixLength;
        if (value.size() >= length)
            remaining = value.CheckedSubstring(length, ECBase::ECString::npos);
        ECBase::ECString::Format(&value, L"%d+%s", partNumber, value.Left(length).c_str());
    }

    char payload[17] = {};
    strcpy(payload, value.ToNarrow().c_str());
    FUN_0041E250()->GetManager7()->SubmitEvent(category, event, payload);
    if (!remaining.empty())
    {
        if (partNumber > 1)
            SendOnlineTelemetry(category, event, remaining, partNumber);
        else
            SendOnlineTelemetry(MapTelemetryCategory(category), event, remaining, partNumber);
    }
}

// FUNCTION: 0x0047D7C0
unsigned char OnlineFeatures::UnlockAchievementByName(ECBase::ECString &name)
{
    if (name.empty())
        return 0;
    for (unsigned i = 0;; ++i)
    {
        if (i >= achievementRecords.size())
            return 0;
        if (achievementRecords[i].name == name)
        {
            if (achievementRecords[i].isUnlocked)
                return 1;
            achievementRecords[i].isUnlocked = true;
            achievementRecords[i].isNew = true;
            if (name.GetLength() > 32)
                name = name.Left(32);
            char buffer[32];
            CopyNarrow(buffer, name.ToNarrow());
            const char *records[] = {buffer};
            const unsigned char sent = SendOnlineRecords(records, 1);
            if (sent)
            {
                ECBase::ECString text;
                ECBase::ECString::Format(&text, L"%d", achievementRecords[i].id);
                SendOnlineTelemetry(TelemetryCategoryGame, TelemetryEventAchievement, text, 0);
            }
            return sent;
        }
    }
}

#pragma inline_depth(0)
// FUNCTION: 0x0047DAC0
unsigned char OnlineFeatures::UnlockAchievementByIndex(unsigned int index)
{
    char buffer[32];
    if (index < achievementRecords.Count())
    {
        if (achievementRecords.At(index)->isUnlocked)
            return 1;
        if (achievementRecords.At(index)->name.GetLength() != 0)
        {
            achievementRecords.At(index)->isUnlocked = true;
            achievementRecords.At(index)->isNew = true;
            CopyNarrow(buffer, achievementRecords.At(index)->name.ToNarrow());
            const char *records[] = {buffer};
            const unsigned char sent = SendOnlineRecords(records, 1);
            if (sent)
            {
                ECBase::ECString text;
                ECBase::ECString::Format(&text, L"%d", achievementRecords.At(index)->id);
                SendOnlineTelemetry(TelemetryCategoryGame, TelemetryEventAchievement, text, 0);
            }
            return sent;
        }
    }
    return 0;
}

#pragma inline_depth()
// FUNCTION: 0x0047DC60
void OnlineFeatures::MergeOnlineAchievements()
{
    {
        Fesl::AchievementGrantList *list = 0;
        if (FUN_0041E250())
        {
            Fesl::AchievementManager *manager = GetProfileAchievementManager();
            if (manager)
            {
                Fesl::AchievementGroup *category = manager->PrimarySlot28("default");
                if (category)
                    list = category->vf0C();
            }
        }

        for (unsigned i = 0; i < achievementRecords.InlineSize(); ++i)
        {
            if (achievementRecords[i].isUnlocked)
                achievementRecords[i].isOnline = 1;
            if (list)
            {
                Fesl::AchievementGrant *award = list->Find(achievementRecords[i].name.ToNarrow().c_str());
                if (award)
                {
                    if (award->HasDate())
                    {
                        achievementRecords[i].isUnlocked = 1;
                        achievementRecords[i].isOnline = 1;
                    }
                    Fesl::FeslDateTime *date = award->GetDate();
                    if (date && date->year > 1970)
                        DateTimeLocalization::FormatDate(date->ToTime64(), &achievementRecords.At(i)->unlockDate);
                }
            }
        }
    }

    {
        Fesl::AchievementGrantList *list = 0;
        if (FUN_0041E250())
        {
            Fesl::AchievementManager *manager = GetProfileAchievementManager();
            if (manager)
            {
                Fesl::AchievementGroup *category = manager->PrimarySlot28("specialization");
                if (category)
                    list = category->vf0C();
            }
        }

        for (unsigned i = 0; i < achievementRecords.InlineSize(); ++i)
        {
            if (achievementRecords[i].isUnlocked)
                achievementRecords[i].isOnline = 1;
            if (list)
            {
                Fesl::AchievementGrant *award = list->Find(achievementRecords[i].name.ToNarrow().c_str());
                if (award)
                {
                    if (award->HasDate())
                    {
                        achievementRecords[i].isUnlocked = 1;
                        achievementRecords[i].isOnline = 1;
                    }
                    Fesl::FeslDateTime *date = award->GetDate();
                    if (date && date->year > 1970)
                        DateTimeLocalization::FormatDate(date->ToTime64(), &achievementRecords[i].unlockDate);
                }
            }
        }
    }
}

// FUNCTION: 0x0047E150
void OnlineFeatures::SyncAchievementsFromAwards()
{
    if (FUN_0041E250())
    {
        Fesl::AchievementManager *store = GetProfileAchievementManager();
        if (store)
        {
            for (unsigned i = 0; i < achievementRecords.InlineSize(); ++i)
            {
                Fesl::AchievementGroup *x =
                    store->PrimarySlot28(achievementRecords.GetOrDefault(i)->group.ToNarrow().c_str());
                if (x)
                {
                    Fesl::AchievementGrantList *y = x->vf0C();
                    if (y)
                    {
                        Fesl::AchievementGrant *z = y->Find(achievementRecords.At(i)->name.ToNarrow().c_str());
                        if (z)
                        {
                            bool hasDate = z->HasDate();
                            achievementRecords.At(i)->isUnlocked = hasDate;
                            Fesl::FeslDateTime *r = z->GetDate();
                            if (r && r->year > 0x7b2)
                                DateTimeLocalization::FormatDate(r->ToTime64(), &achievementRecords.At(i)->unlockDate);
                        }
                    }
                }
            }
        }
    }
}

// FUNCTION: 0x0047E370
void OnlineFeatures::OnPersonaListFailed(int errorCode)
{
    ECBase::ECString errorText = GetFeslErrorText(errorCode, 0, 0);
    if (errorCode == FeslInvalidFields)
    {
        ECBase::ECString dragon(L"DragonAge_");
        dragon.append(ECBase::ECString(static_cast<long>(rand()), 0));
        if (dragon.size() > 0x3f)
            dragon = dragon.Left(0x3f);
        Fesl::NameRequest text(dragon.ToNarrow().c_str(), true, 0, 0);
        FUN_0041E260()->vf21(&text);
    }
    else if (g_clientExoApp != 0)
    {
        IGUISystem *system = g_clientExoApp->guiSystem;
        if (system)
        {
            GUI::GUILogin *login = GUI::GUILogin::FromSystem(*system);
            if (login)
                login->ShowErrorResult(errorCode, 0, 0);
        }
    }
}

// FUNCTION: 0x0047E560
void OnlineFeatures::OnCountryListReceived(Fesl::CountryTable *countryList)
{
    GUI::GUILogin *gui = 0;
    IGUISystem *gs = 0;
    if (g_clientExoApp != 0)
    {
        gs = g_clientExoApp->guiSystem;
    }
    if (gs != 0)
    {
        gui = GUI::GUILogin::FromSystem(*gs);
    }
    if (gui != 0)
    {
        gui->ClearCountryList();
        gui->ClearLanguageList();
        int count = countryList->GetCount();
        ECBase::ECString selected(*LocString(0x5c05b).GetText());
        int i = 0;
        if (count > 0)
        {
            do
            {
                Fesl::CountryTable::Entry *entry = countryList->GetAt(i);
                const char *code = entry->code;
                bool isSel = false;
                if (ECBase::ECString(code) == selected)
                    isSel = true;
                gui->AddCountryEntry(code, entry->name, isSel);
                ++i;
            } while (i < count);
        }
        gui->FillLanguageList();
        gui->accountCreationFlow = true;
    }
    Fesl::ConnectionManagerImpl *target = FUN_0041E260();
    target->vf16(countryCode.ToNarrow().c_str());
    accountCreationAvailable = 1;
    canCreateAccount.Set(true);
}

// FUNCTION: 0x0047E780
void OnlineFeatures::OnPersonaListReceived(Fesl::TextList *personaList)
{
    isLoggedIn = 1;
    loggedIn.Set(true);
    loggingIn.Set(false);
    if (static_cast<int>(personaList->GetCount()) > 0)
    {
        FUN_0041E260()->vf22(personaList->GetAt(0));
    }
    else
    {
        ECBase::ECString name(L"DragonAge_");
        name.append(ECBase::ECString(static_cast<long>(rand()), 0));
        if (name.size() > 0x3f)
            name = name.Left(0x3f);
        Fesl::NameRequest buffer(name.ToNarrow().c_str(), true, 0, 0);
        FUN_0041E260()->vf21(&buffer);
    }
}

static inline int AwardCount(Fesl::AchievementGrantList *list)
{
    return list->Count();
}

// FUNCTION: 0x0047E960
void OnlineFeatures::LogAwardList(Fesl::AchievementGrantList *list)
{
    if (!list)
        return;
    for (int i = 0; i < AwardCount(list); ++i)
    {
        Fesl::AchievementGrant *e = list->At(i);
        ECBase::ECString name(e->GetName());
        ECBase::ECString line;
        if (e->vf14())
        {
            ECBase::ECString::Format(&line, L"Offline %s = %d (count %d)", name.c_str(), e->HasDate(), e->vf18());
            line.ToNarrow();
        }
        else
        {
            ECBase::ECString::Format(&line, L"Online %s = %d (count %d)", name.c_str(), e->HasDate(), e->vf18());
            line.ToNarrow();
        }
    }
}

// FUNCTION: 0x0047EB30
bool OnlineFeatures::ForScript_IncrementAchievementCountByID(unsigned int index, int inc)
{
    ECBase::ECDynArray<Achievement> &achievements = achievementRecords;
    if (achievements.RawFirst() != 0)
    {
        const unsigned int count = achievements.Count();
        if (index < count)
        {
            const bool alreadyUnlocked = achievements.At(index)->isUnlocked;
            achievements.At(index)->currentCount += inc;
            if (static_cast<int>(achievements.At(index)->currentCount) >= achievements.At(index)->requiredCount)
            {
                achievements.At(index)->currentCount = achievements.At(index)->requiredCount;
                if (!alreadyUnlocked)
                {
                    UnlockAchievementByIndex(index);
                    return true;
                }
            }
            return false;
        }
    }
    return false;
}

// FUNCTION: 0x0047EC00
void OnlineFeatures::LoadAchievementDefinitions(Fesl::AchievementManagerParameters *sink)
{
    if (sink)
    {
        C2DASource *table = g_rules->gdaStore->FindTable(0x10c);
        if (table)
        {
            int count = table->vf14();
            if (count > 400)
                count = 400;
            int i = 0;
            int rowId = -1;
            int okCount = 0;
            ECBase::ECString name;
            ECBase::ECString description;
            if (count > 0)
            {
                Fesl::AchievementManagerParameters::OfflineAwardId *row = definitions.entries;
                do
                {
                    if (table->GetIntByIndices(i, 0, &rowId) && table->GetStringByRowId(rowId, 0xbb263395, &name) &&
                        table->GetStringByRowId(rowId, 0x781b98a7, &description) && rowId >= 0 && rowId < 400 &&
                        name.size() < 32)
                    {
                        row->SetId(name.ToNarrow().c_str());
                        row->SetGroup(description.ToNarrow().c_str());
                        ++okCount;
                        ++row;
                    }
                    ++i;
                } while (i < count);
            }
            sink->SetOfflineAwardIds(definitions.entries, okCount);
        }
    }
}

// FUNCTION: 0x0047EE30
unsigned int OnlineFeatures::ImportLocalAchievementData(char *buffer, int length)
{
    int version;
    if (buffer == 0 || length == 0 || (sscanf(buffer, "%d", &version), version < 2))
    {
        return 0;
    }

    char *entry = buffer + 0x80;
    buffer[length - 1] = 0;
    unsigned int imported = 0;
    char *end = strstr(entry, "@");
    if (achievementsEnabled != 0 && FUN_0041E250() != 0)
    {
        if (FUN_0041E250()->GetManager0() != 0)
        {
            GetProfileAchievementManager()->RemoveListener(this);
        }
    }

    while (end != 0)
    {
        *end = 0;
        int value = 0;
        char name[32], status[32];
        char *separator = strstr(entry, ";");
        *separator = 0;
        sscanf(entry, "%32s", name);
        entry = strstr(separator + 1, ";");
        *entry = 0;
        sscanf(separator + 1, "%32s", status);
        sscanf(entry + 1, "%d", &value);

        if (value > 0)
        {
            unsigned int index = 0;
            bool found = false;
            for (;;)
            {
                if (index >= achievementRecords.size())
                    break;
                Achievement *achievement = achievementRecords.GetOrDefault(index);
                bool matches = _stricmp(achievement->name.ToNarrow().c_str(), name) == 0;
                if (matches == true)
                {
                    found = true;
                    break;
                }
                ++index;
            }
            if (found)
            {
                Achievement *achievement = achievementRecords.GetOrDefault(index);
                bool matches = _stricmp(achievement->group.ToNarrow().c_str(), status) == 0;
                if (!matches)
                {
                    const char *record = name;
                    if (SendOnlineRecords(&record, 1) == 1)
                        ++imported;
                }
            }
        }
        entry = end + 1;
        end = strstr(entry, "@");
    }

    if (achievementsEnabled != 0 && FUN_0041E250() != 0)
    {
        if (FUN_0041E250()->GetManager0() != 0)
        {
            GetProfileAchievementManager()->AddListener(this);
        }
    }
    return imported;
}

// The profile readers pass a default-constructed ECString even for scalar
// fields. GOG builds it at 0x004806B2, passes its address to GetRawDword
// and destroys it at 0x004806DB. A numeric zero drops these calls.
// FUNCTION: 0x0047F160
void OnlineFeatures::LoadProfileAddinList()
{
    if (!profileFile)
        return;

    AddInsManager *addIns = GetEclipseGame()->GetAddInManager();
    Gff4::BlockRef root = profileFile->GetRootRef();
    Gff4::BlockRef list;
    root.GetStructListField(&list, Gff4::FieldId::SaveprofileAddinList);
    if (!list.block)
        return;

    int i = 0;
    int installedCount = addIns->size();
    int profileCount = list.GetListCount();
    for (i = 0; i < profileCount; ++i)
    {
        for (int j = 0; j < installedCount; ++j)
        {
            Gff4::BlockRef entry;
            list.GetStructListElement(&entry, i);
            ECBase::ECString uid = entry.GetStringById(Gff4::FieldId::SaveprofileContentName, ECBase::ECString());
            if (uid == (*addIns)[j].uid)
            {
                (*addIns)[j].detailsViewed =
                    entry.GetUInt8(Gff4::FieldId::SaveprofileContentShown, ECBase::ECString()) != 0;
            }
        }
    }
}

// FUNCTION: 0x0047F3B0
void OnlineFeatures::LoadProfileOfferList()
{
    if (profileFile == 0)
    {
        return;
    }
    Gff4::BlockRef root = profileFile->GetRootRef();
    if (offerMgr == 0)
    {
        return;
    }
    ECBase::ECDynArray<AddInItem> *arr = offerMgr->GetAddInItems();
    Gff4::BlockRef list;
    root.GetStructListField(&list, Gff4::FieldId::SaveprofileOfferList);
    if (arr == 0 || list.block == 0)
    {
        return;
    }
    int count = arr->GetCount();
    int listCount = list.GetListCount();
    for (int k = 0; k < listCount; ++k)
    {
        for (int j = 0; j < count; ++j)
        {
            Gff4::BlockRef elem;
            list.GetStructListElement(&elem, k);
            ECBase::ECString name = elem.GetStringById(Gff4::FieldId::SaveprofileContentName, ECBase::ECString());
            if (name == (*arr)[j].uid)
            {
                (*arr)[j].hasBeenSeen = elem.GetUInt8(Gff4::FieldId::SaveprofileContentShown, ECBase::ECString()) != 0;
            }
        }
    }
}

// FUNCTION: 0x0047F5F0
bool OnlineFeatures::ForScript_UpdateOnlineStatistic(ECBase::ECString name, int type, int flags, float value,
                                                     ECBase::ECString text)
{
    if (storeAvailable)
    {
        Fesl::StatUpdate update;
        Fesl::StatValue stat;
        if (name.size() > 0x40)
        {
            ECBase::ECString msg;
            ECBase::ECString::Format(&msg, L"Stat name specified is too long. Truncating to %d characters", 0x40);
            msg.ToNarrow();
            name = name.Left(0x40);
        }
        if (text.size() > 0xff)
        {
            ECBase::ECString msg;
            ECBase::ECString::Format(&msg, L"Stat Text specified is too long. Truncating to %d characters", 0xff);
            msg.ToNarrow();
            text = text.Left(0xff);
        }
        update.owner = Fesl::StatOwner(FUN_0041E250()->GetManager5()->GetCurrentUser()->GetUnk88(), 1);
        update.count = 1;
        ATL::CW2AEX<128> narrowName(name.c_str());
        ATL::CW2AEX<128> narrowText(text.c_str());
        stat.name = narrowName;
        stat.type = type;
        stat.flags = flags;
        if (type != 5)
        {
            stat.value = value;
            if (text.size())
                stat.text = narrowText;
            else
                stat.text = 0;
        }
        else
        {
            stat.value = 0.0f;
            stat.text = 0;
        }
        update.stats = &stat;
        FUN_0041E250()->GetService16()->UpdateStats(statsPacket, &update, 1);
        if (statsPacket->HasError() != 1 && statsPacket->GetStatus() == FeslSuccess)
        {
            FUN_0041E250()->GetService16()->vf00()->SendRequest(statsPacket, this,
                                                                &OnlineFeatures::FormatFeslResultError, 0, 10000);
            return true;
        }
        GetFeslErrorText(statsPacket->GetStatus(), 0, 0);
    }
    return false;
}

// FUNCTION: 0x0047FA60
void OnlineFeatures::OnStatisticReceived(Fesl::TxnPacket *result, int)
{
    Fesl::TxnPacket *statResult = result;
    if (!statResult->HasError())
    {
        ECBase::ECString error = GetFeslErrorText(statResult->GetStatus(), 0, 0);
        Fesl::StatsReader iterator;
        iterator.Attach(statResult);

        Fesl::StatsReader::Stat data;
        data.value = 0.0f;
        data.key[0] = 0;
        data.text[0] = 0;
        while (iterator.ReadNext(&data))
        {
            ECBase::ECString name(data.key);
            ECBase::ECString text(data.text);
            ECBase::ECString line;
            ECBase::ECString::Format(&line, L"Stat Name (%s), Stat Value (%f), Stat Text(%s)\n", name.c_str(),
                                     data.value, text.c_str());
            line.ToNarrow();
        }
    }
    else
    {
        ECBase::ECString error = GetFeslErrorText(statResult->GetStatus(), 0, 0);
    }
}

// FUNCTION: 0x0047FC70
void OnlineFeatures::RegisterMessageHandlers()
{
    MessageRegistry::Get()->RegisterHandler<OnlineFeatures, ReConnectMessage, &OnlineFeatures::HandleMessage>();
}

// FUNCTION: 0x0047FDE0 std::vector<OnlineRec84>::_Ufill

// FUNCTION: 0x0047FE20 std::vector<OnlineRec84>::erase

// FUNCTION: 0x0047FF00
void OnlineFeatures::SendHardwareTelemetry()
{
    ECBase::ECString version(static_cast<long>(EngineServices::GetBuildVersion()->GetBuildNumber()), 0);
    {
        SendOnlineTelemetry(TelemetryCategoryGame, TelemetryEventGameVersion, version, 0);
        HKEY key;
        DWORD size = 256;
        DWORD type = REG_SZ;
        {
            wchar_t data[256];
            if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, L"HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0", 0,
                              KEY_QUERY_VALUE, &key) == ERROR_SUCCESS)
            {
                LONG result = RegQueryValueExW(key, L"~MHz", 0, &type, (LPBYTE)data, &size);
                RegCloseKey(key);
                if (result == ERROR_SUCCESS && size - 1 <= 255)
                {
                    DWORD mhz = *(DWORD *)data;
                    ECBase::ECString text;
                    ECBase::ECString::Format(&text, L"%u", mhz);
                    SendOnlineTelemetry(TelemetryCategoryHardware, TelemetryEventCpuSpeed, text, 0);
                }
            }
            size = 256;
            if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\DirectX", 0, KEY_QUERY_VALUE, &key) ==
                ERROR_SUCCESS)
            {
                type = REG_SZ;
                LONG result = RegQueryValueExW(key, L"Version", 0, &type, (LPBYTE)data, &size);
                RegCloseKey(key);
                if (result == ERROR_SUCCESS && size - 1 <= 255)
                {
                    ECBase::ECString text(data);
                    SendOnlineTelemetry(TelemetryCategoryHardware, TelemetryEventDirectXVersion, text, 0);
                }
            }
        }
        unsigned long gpu = D3DDriver::D3DGraphicsDriverManager::Get()->vf24();
        if (gpu > 0)
        {
            ECBase::ECString text(gpu, 0);
            SendOnlineTelemetry(TelemetryCategoryHardware, TelemetryEventGpu, text, 0);
        }
        CClientOptions *options = g_ClientOptions;
        if (options)
        {
            int width = options->resolutionWidth.Get();
            int height = options->resolutionHeight.Get();
            ECBase::ECString text;
            ECBase::ECString::Format(&text, L"%ix%i", width, height);
            SendOnlineTelemetry(TelemetryCategoryHardware, TelemetryEventResolution, text, 0);
        }
        PROCESS_MEMORY_COUNTERS counters;
        GetProcessMemoryInfo(GetCurrentProcess(), &counters, sizeof(counters));
        double total = static_cast<double>(counters.WorkingSetSize) + counters.PagefileUsage;
        ECBase::ECString memory(total, 0);
        memory = memory.Left(memory.find(L'.', 0));
        SendOnlineTelemetry(TelemetryCategoryHardware, TelemetryEventProcessMemory, memory, 0);
        ECBase::ECString sound;
        if (SoundManager::Get()->GetSpeakerModeName(&sound))
            SendOnlineTelemetry(TelemetryCategoryGame, TelemetryEventSpeakerMode, sound, 0);
    }
}

// FUNCTION: 0x00480300
void OnlineFeatures::OnAwardsRetrieved(int errorCode)
{
    if (errorCode != FeslSuccess)
    {
        ECBase::ECString msg = GetFeslErrorText(errorCode, 0, 0);
        msg.ToNarrow();
        awardsReceived = 0;
        return;
    }
    if (!FUN_0041E250())
        return;
    Fesl::AchievementManager *manager = GetProfileAchievementManager();
    if (!manager)
        return;
    Fesl::AchievementGroupList *groups = manager->PrimarySlot24();
    if (!groups)
        return;
    for (int i = 0; i < static_cast<int>(groups->Count()); ++i)
    {
        Fesl::AchievementGroup *group = groups->At(i);
        if (group)
        {
            Fesl::AchievementGrantList *grants = group->vf0C();
            if (grants)
            {
                awardsReceived = 1;
                LogAwardList(grants);
            }
        }
    }
}

// FUNCTION: 0x00480FB0
void OnlineFeatures::OnLoginFailed(int code, int count, const Fesl::FieldError *errors)
{
    if (g_clientExoApp != 0)
    {
        IGUISystem *sys = g_clientExoApp->guiSystem;
        if (sys != 0)
        {
            GUI::GUILogin *login = GUI::GUILogin::FromSystem(*sys);
            if (login != 0)
            {
                login->ShowErrorResult(code, count, errors);
            }
        }
    }
    if (currentAccountName.size() != 0)
    {
        RemoveCurrentAccountProfile();
        Gff4::BlockRef ref = profileFile->GetRootRef();
        if (ref.block != 0)
        {
            LoadProfile(&ref, &currentProfileName, 1);
        }
    }
}

// FUNCTION: 0x00481030
unsigned char OnlineFeatures::LoadProfileFile(ECFileAccess::FileAccess *file, const ECBase::ECString *)
{
    if (file->handle != INVALID_HANDLE_VALUE)
    {
        Gff4::RootedFile *old = profileFile;
        if (old != 0)
        {
            delete old;
            profileFile = 0;
        }
        unsigned int size = file->Size();
        if (!file->Size())
            return 0;
        unsigned char *buf = new unsigned char[size];
        if (file->Read(buf, 1, size) == size)
        {
            Gff4::RootedFile *rf = new Gff4::RootedFile();
            profileFile = rf;
            if (!rf)
                return 0;
            if (!rf->Load(buf, size))
            {
                Gff4::RootedFile *old = profileFile;
                if (old)
                {
                    delete old;
                    profileFile = 0;
                }
                return 0;
            }
            if (!profileFile->IsRootBlockValid())
            {
                Gff4::RootedFile *old = profileFile;
                if (old)
                {
                    delete old;
                    profileFile = 0;
                }
                return 0;
            }
            Gff4::BlockRef ref = profileFile->GetRootRef();
            if (ref.block)
            {
                if (EngineServices::GetBuildVersion())
                    EngineServices::GetBuildVersion()->GetBuildNumber();
                unsigned int value = 0;
                ref.GetRawDword(Gff4::FieldId::SaveprofileBuildNumber, value);
                ECBase::ECString name =
                    ref.GetStringById(Gff4::FieldId::SaveprofileLastUsedProfile, ECBase::ECString());
                LoadProfile(&ref, &name, 1);
            }
        }
        if (buf)
            delete[] buf;
        profileLoaded = 1;
        return 1;
    }
    return 0;
}

// FUNCTION: 0x00481D30
bool OnlineFeatures::LoadProfile()
{
    ECBase::ECString path;
    bool needDelete = false;
    path = ECFileAccess::Aliases::Get()->Find(L"OPTIONS") + L"Profile.dap";
    path = ECFileAccess::Aliases::Get()->Path(path);
    {
        ECFileAccess::FileAccess file(path, DAT_00AF0444, DAT_00AF0458, 2);
        if (!LoadProfileFile(&file, &path))
        {
            if (!IsLogSuppressed() && EngineServices::Get())
            {
                ECLog::Log(EngineServices::GetLog(), L".\\OnlineFeatures.cpp", 0x14d4, 0x2e,
                           L"LoadProfile() : Failed to load profile save file: %ls", path.c_str());
            }
            if (file.handle != INVALID_HANDLE_VALUE)
            {
                if (file.Size() == 0)
                {
                    needDelete = true;
                }
            }
        }
    }
    if (needDelete)
    {
        ECFileAccess::DeleteFile(path);
    }
    SyncAchievementsFromAwards();
    LoadProfileOfferList();
    LoadProfileAddinList();
    return false;
}

// FUNCTION: 0x00480440
unsigned char OnlineFeatures::LoadProfile(Gff4::BlockRef *root, ECBase::ECString *name, unsigned char useDefault)
{
    if (offerMgr)
        offerMgr->ClearSecondOffers();
    Gff4::BlockRef list;
    if (root->block && (root->GetStructListField(&list, Gff4::FieldId::SaveprofileProfileList), list.block))
    {
        unsigned char found = 0;
        ECBase::ECString first;
        for (unsigned i = 0; i < list.GetListCount(); ++i)
        {
            Gff4::BlockRef entry;
            list.GetStructListElement(&entry, i);
            if (entry.block)
            {
                ECBase::ECString profile =
                    entry.GetStringById(Gff4::FieldId::SaveprofileAccountName, ECBase::ECString());
                if (!i)
                    first = profile;
                if (profile == *name)
                {
                    if (entry.HasField(Gff4::FieldId::SaveprofileLocalAchievementData) && FUN_0041E250() &&
                        FUN_0041E250()->GetManager0())
                    {
                        Gff4::BlockRef data;
                        entry.GetStructFieldRef(&data, Gff4::FieldId::SaveprofileLocalAchievementData);
                        if (data.block)
                        {
                            unsigned n = data.GetListCount();
                            if (n > 0)
                            {
                                char *buf = new char[n];
                                for (unsigned j = 0; j < n; ++j)
                                    buf[j] = data.GetListElementByte(j);
                                GetProfileAchievementManager()->ReadLocalAchievementData(buf, n);
                                for (unsigned j = 0; j < n; ++j)
                                    buf[j] = data.GetListElementByte(j);
                                ImportLocalAchievementData(buf, n);
                                if (buf)
                                    delete[] buf;
                            }
                        }
                    }
                    Gff4::BlockRef items;
                    entry.GetStructListField(&items, Gff4::FieldId::SaveprofileAchievementList);
                    if (items.block)
                    {
                        for (unsigned j = 0; j < items.GetListCount(); ++j)
                        {
                            Gff4::BlockRef item;
                            items.GetStructListElement(&item, j);
                            if (item.block)
                            {
                                unsigned id =
                                    item.GetRawDword(Gff4::FieldId::SaveprofileAchievementID, ECBase::ECString());
                                if (id < 400 && id < achievementRecords.InlineSize())
                                {
                                    if (item.GetRawDword(Gff4::FieldId::SaveprofileAchievementNew, ECBase::ECString()))
                                        achievementRecords.At(id)->isNew = 1;
                                    if (item.GetRawDword(Gff4::FieldId::SaveprofileAchievementOnline,
                                                         ECBase::ECString()))
                                        achievementRecords.At(id)->isOnline = 1;
                                    achievementRecords.At(id)->currentCount = item.GetRawDword(
                                        Gff4::FieldId::SaveprofileAchievementCount, ECBase::ECString());
                                    achievementRecords.At(id)->unlockDate = item.GetStringById(
                                        Gff4::FieldId::SaveprofileAchievementDate, ECBase::ECString());
                                }
                            }
                        }
                    }
                    currentProfileName = *name;
                    found = 1;
                }
                ApplyAddInChanges(&entry);
            }
        }
        if (found == 1)
            return 1;
        if (useDefault && first.size())
            return LoadProfile(root, &first, 0);
    }
    return 0;
}

// FUNCTION: 0x00480980
bool OnlineFeatures::ForScript_GetOnlineStatistic(ECBase::ECString name, int flags)
{
    if (storeAvailable)
    {
        char buf[128];
        buf[0] = 0;
        memset(buf + 1, 0, 127);
        const char *keys = buf;
        Fesl::StatOwner owner;
        owner.persona = FUN_0041E250()->GetManager5()->GetCurrentUser()->GetUnk88();
        owner.type = 1;
        strcpy(buf, name.ToNarrow().c_str());
        FUN_0041E250()->GetService16()->GetStats(statsPacket, &owner, &keys, 1, flags, 0);
        if (statsPacket->HasError() != 1 && statsPacket->GetStatus() == FeslSuccess)
        {
            FUN_0041E250()->GetService16()->vf00()->SendRequest(statsPacket, this, &OnlineFeatures::OnStatisticReceived,
                                                                0, 10000);
            return true;
        }
        GetFeslErrorText(statsPacket->GetStatus(), 0, 0);
    }
    return false;
}

// FUNCTION: 0x00480C60 std::vector<OnlineRec24>::_Destroy

// FUNCTION: 0x00480C90 std::vector<OnlineFeatures::Achievement>::_Destroy

// FUNCTION: 0x00480CC0 std::vector<OnlineFeatures::Achievement>::_Tidy

// FUNCTION: 0x00480D10 std::vector<Online::HttpRecord>::_Destroy

// FUNCTION: 0x00480D50 std::vector<OnlineFeatures::Achievement>::erase

// FUNCTION: 0x00480DD0 std::vector<Online::HttpRecord>::_Ufill

// FUNCTION: 0x00480E10 std::vector<OnlineRec24>::_Ufill

// FUNCTION: 0x00480E50 std::vector<PrereqItem>::_Ufill

// FUNCTION: 0x00480E90 std::vector<PRCItem>::_Ufill

// FUNCTION: 0x00480ED0 std::vector<OnlineFeatures::Achievement>::_Ufill

// FUNCTION: 0x00480F10 std::vector<Online::HttpRecord>::_Umove

// FUNCTION: 0x00480F40 std::vector<OnlineRec24>::_Umove

// FUNCTION: 0x004818D0 std::vector<OnlineRec24>::erase

// FUNCTION: 0x00481950 std::vector<Online::HttpRecord>::erase

// FUNCTION: 0x00481B20 std::vector<PrereqItem>::_Umove

// FUNCTION: 0x00481C40 std::list<IniSectionEntry>::_Incsize

// DADM's destructor, inline in ~OnlineFeatures after this file's out-of-line container members;
// its out-of-line copy is for the constructors' unwinding.
// FUNCTION: 0x00481CF0 DADM::~DADM
inline DADM::~DADM() throw()
{
}

// FUNCTION: 0x00482290 ECBase::ECDynArray<OnlineRec24>::RemoveAt

// FUNCTION: 0x00482350
template <> ECBase::ECList<IniSectionEntry>::ECList(IniSectionEntry fallback) : defaultValue(fallback)
{
}

// FUNCTION: 0x004823D0
template <> ECBase::ECList<IniSectionEntry>::~ECList()
{
}

// FUNCTION: 0x004824E0 std::vector<OnlineRec84>::_Buy

// FUNCTION: 0x00482530 std::vector<Online::DatedRecord>::_Buy

// FUNCTION: 0x00482580 std::vector<OnlineFeatures::Achievement>::_Buy

// FUNCTION: 0x004825D0 std::vector<Online::HttpRecord>::_Insert_n

// FUNCTION: 0x00482870 std::vector<OnlineRec24>::_Insert_n

// FUNCTION: 0x00483920 std::pair<ECBase::ECString,ECBase::ECList<IniSectionEntry> >::pair()
// The section owns a list whose fallback is passed to its constructor by value.
template <> inline ListDefault::pair() : first(), second(IniSectionEntry())
{
}

// FUNCTION: 0x00483980 std::pair<ECBase::ECString,ECBase::ECList<IniSectionEntry> >::~pair

// FUNCTION: 0x00483C40 std::vector<Online::HttpRecord>::resize

// FUNCTION: 0x00483D30 std::vector<OnlineRec24>::resize

// FUNCTION: 0x004841D0 std::vector<OnlineRec84>::insert

// FUNCTION: 0x00484280 std::vector<OnlineFeatures::Achievement>::resize

// FUNCTION: 0x004843B0 std::list<IniSectionEntry>::_Insert

// FUNCTION: 0x004844D0
AddInItem::~AddInItem()
{
}

// FUNCTION: 0x00484600 AddInRecord::~AddInRecord

// FUNCTION: 0x004847A0 ECBase::ECHashMap<ECBase::ECString,ECBase::ECString>::~ECHashMap
// (emitted as COMDAT via Online::HttpRequest::~HttpRequest)

// FUNCTION: 0x00484970 std::vector<OnlineRec84>::resize

// FUNCTION: 0x004849C0 std::vector<OnlineRec84>::push_back

// FUNCTION: 0x00484A70
template <>
WStringMap<ECBase::ECString>::WStringMap(const WStringMap &other)
    : map(other.map), name(other.name), defaultValue(other.defaultValue)
{
}

// FUNCTION: 0x00484AE0 Online::HttpRequest::~HttpRequest

// FUNCTION: 0x00484B40 WStringMap<ECBase::ECString>::WStringMap(ECBase::ECString)

// FUNCTION: 0x00484BF0 WStringMap<ECBase::ECString>::~WStringMap

// FUNCTION: 0x00484C80 stdext::_Hash<stdext::_Hmap_traits<ECBase::ECString,ECBase::ECString,ECBase::ECHashParams<ECBase::ECString>,std::allocator<std::pair<ECBase::ECString const ,ECBase::ECString> >,0> >::_Hash

// FUNCTION: 0x00485340 ECBase::ECDynArray<Online::HttpRecord>::Clear

// FUNCTION: 0x00485450 ECBase::ECDynArray<OnlineRec24>::Clear

// FUNCTION: 0x00485550 ECBase::ECDynArray<PrereqItem>::ECDynArray(unsigned int)

// FUNCTION: 0x004855C0 ECBase::ECDynArray<PRCItem>::ECDynArray(unsigned int)

// FUNCTION: 0x00485630 ECBase::ECDynArray<unsigned char>::ECDynArray(unsigned int)

// FUNCTION: 0x00485690 ECBase::ECDynArray<OnlineRec84>::ECDynArray
template <> ECBase::ECDynArray<OnlineRec84>::ECDynArray(unsigned int count)
{
    if (count > 0)
        this->resize(count);
}

// FUNCTION: 0x004856F0 ECBase::ECDynArray<OnlineFeatures::Achievement>::ECDynArray(unsigned int)

// FUNCTION: 0x00485770 std::vector<OnlineFeatures::Achievement>::resize
template __declspec(noinline) void std::vector<OnlineFeatures::Achievement>::resize(unsigned int);

// FUNCTION: 0x00485C80
Online::DatedRecord::DatedRecord(const DatedRecord &other)
    : date(other.date), first(other.first), second(other.second), flag44(other.flag44), flag45(other.flag45),
      value48(other.value48), value4C(other.value4C), imageTextInfo(other.imageTextInfo)
{
}

// FUNCTION: 0x00485D50 std::list<IniSectionEntry>::list

namespace Online
{
// FUNCTION: 0x00485DE0
DatedRecord &DatedRecord::operator=(const DatedRecord &other)
{
    date = other.date;
    this->first = other.first;
    this->second = other.second;
    this->flag44 = other.flag44;
    this->flag45 = other.flag45;
    this->value48 = other.value48;
    this->value4C = other.value4C;
    this->imageTextInfo = other.imageTextInfo;
    return *this;
}

} // namespace Online

// FUNCTION: 0x00485EF0
AddInItem::AddInItem()
    : title(""), description(""), uid(""), extendedModuleUid(""), version(""), gameVersion(""), releaseDate(""),
      rating(""), ratingDescription(""), url(""), image(""), presentationFlags(-1), offerType(-1), priority(-1),
      flag140(0), isBioWare(0), price(-1), value148(-1), w14c(""), publisher(""), fileSize(""), itemFlags(0),
      hasBeenSeen(0), coreMounted(0), moduleMounted(0), offerSourceMounted(0), isGameVersionCompatible(0),
      textureQuality(0), prerequisites(0), prcItems(0)
{
}

// FUNCTION: 0x004860C0 Gff4::Template::Template

// FUNCTION: 0x004860F0 Gff4::Template::AddField

// FUNCTION: 0x00486170
AddInRecord::AddInRecord()
    : extendedModuleUid(), uid(), title(), description(), image(), rating(), ratingDescription(), url(), releaseDate(),
      version(), gameVersion(), publisher(), requiresAuthorization(0), authorized(1), hadAuthenticationFailures(0),
      i164(0), changed(1), detailsViewed(0), coreMounted(0), moduleMounted(0), isGameVersionCompatible(1), i178(0),
      titleEnUs(), titleFrFr(), titleItIt(), titleDeDe(), titleEsEs(), titlePlPl(), titleRuRu(), titlePseudo(),
      titleCsCz(), titleHuHu(), prerequisites(0)
{
}

// FUNCTION: 0x00486350
void OnlineFeatures::Shutdown()
{
    if (isShutDown == 0)
    {
        dadm.Shutdown();
        ECBase::ECDynArray<int> *la = &queuedSceneIds;
        while (la->InlineSize() != 0)
        {
            la->RemoveAt(0);
        }
        la = &unlockedAchievementQueue;
        while (la->InlineSize() != 0)
        {
            la->RemoveAt(0);
        }
        if (Fesl::Allocator::GetInstance() != 0)
        {
            if (httpManager != 0)
            {
                httpManager->queue.Clear(false);
                httpManager->Abort();
                httpManager->Shutdown();
            }
            if (gameRecordsEnabled != 0)
            {
                Fesl::TxnPacket *b = p6CE0;
                if (b != 0)
                {
                    delete b;
                    p6CE0 = 0;
                }
                b = p6CE4;
                if (b != 0)
                {
                    delete b;
                    p6CE4 = 0;
                }
                gameRecordsEnabled = 0;
            }
            if (achievementsEnabled != 0 && FUN_0041E250() != 0)
            {
                if (FUN_0041E250()->GetManager0() != 0)
                {
                    GetProfileAchievementManager()->RemoveListener(this);
                    achievementsEnabled = 0;
                }
            }
            if (statsEnabled != 0)
            {
                Fesl::TxnPacket *b = statsPacket;
                if (b != 0)
                {
                    delete b;
                    statsPacket = 0;
                }
                b = p6D10;
                if (b != 0)
                {
                    delete b;
                    p6D10 = 0;
                }
                statsEnabled = 0;
            }
            Fesl::TxnPacket *b14 = termsOfServicePacket;
            if (b14 != 0)
            {
                delete b14;
                termsOfServicePacket = 0;
            }
            if (lockerManager != 0)
            {
                if (lockerManager->transfer.api != 0)
                {
                    DirtySDK::LockerApiAbort(lockerManager->transfer.api);
                }
                lockerManager->Disconnect();
            }
            if (offerMgr != 0)
            {
                offerMgr->ReleaseAllOfferSources();
            }
            Fesl::ConnectionManagerImpl *eng = FUN_0041E260();
            if (eng != 0)
            {
                eng->vf24(5, "Shutdown");
                while (isConnected != 0)
                {
                    FUN_0042EBD0();
                    Sleep(100);
                }
                eng->RemoveConnectionListener(this);
            }
            LockerManager *lm = lockerManager;
            if (lm != 0)
            {
                delete lm;
                lockerManager = 0;
            }
            OfferManager *om = offerMgr;
            if (om != 0)
            {
                delete om;
                offerMgr = 0;
            }
            if (contentManager != 0)
            {
                delete contentManager;
                contentManager = 0;
            }
            if (prcGuiShared != 0)
            {
                delete prcGuiShared;
                prcGuiShared = 0;
            }
            HttpManager *hm = httpManager;
            if (hm != 0)
            {
                delete hm;
                httpManager = 0;
            }
            FUN_00427E20();
            Fesl::Allocator::Shutdown();
            if (sessionSettings != 0)
            {
                delete sessionSettings;
                sessionSettings = 0;
            }
        }
        Gff4::RootedFile *rf = profileFile;
        if (rf != 0)
        {
            delete rf;
            profileFile = 0;
        }
        isShutDown = 1;
    }
}

// FUNCTION: 0x00486640
void OnlineFeatures::QueueGameRecord(const char *sessionId, const char *gameId, const int &state)
{
    OnlineRec84 rec;
    rec.sessionId.Set(sessionId);
    rec.gameId.Set(gameId);
    rec.state = state;
    vec6CE8.push_back(rec);
}

// FUNCTION: 0x004866D0
void OnlineFeatures::OnConnectionLost(int code)
{
    bool reconnecting = false;
    if (isLoggedIn == 1)
    {
        reconnecting = true;
    }
    isConnected = 0;
    accountCreationAvailable = 0;
    canCreateAccount.Set(false);
    isLoggedIn = 0;
    storeAvailable = 0;
    loggedIn.Set(false);
    loggingIn.Set(false);
    connected.Set(false);
    if (g_clientExoApp != 0 && g_clientExoApp->guiSystem != 0 && contentManager != 0)
    {
        contentManager->SetWalletBalance(WalletBalanceUnavailable);
    }
    if (httpManager != 0)
    {
        httpManager->queue.Clear(false);
        httpManager->Abort();
    }
    if (lockerManager != 0)
    {
        if (lockerManager->transfer.api != 0)
        {
            DirtySDK::LockerApiAbort(lockerManager->transfer.api);
        }
        lockerManager->Disconnect();
    }
    connectAttempts = 1;
    connectPending = 1;
    BeginConnect();
    if (reconnecting)
    {
        if (g_clientExoApp != 0)
        {
            IGUISystem *gs = g_clientExoApp->guiSystem;
            if (gs != 0)
            {
                GUI::GUILogin *login = GUI::GUILogin::FromSystem(*gs);
                if (login != 0)
                {
                    login->ShowErrorResult(code, 0, 0);
                }
            }
        }
    }
    if (!IsLogSuppressed() && EngineServices::Get() != 0)
    {
        ECLog::Log(EngineServices::GetLog(), L".\\OnlineFeatures.cpp", 0x96c, 0x2e, L"Online connection lost.");
    }
}

// FUNCTION: 0x00486830
void OnlineFeatures::OnConnectionClosed()
{
    isConnected = 0;
    accountCreationAvailable = 0;
    canCreateAccount.Set(false);
    connectAttempts = 0;
    isLoggedIn = 0;
    loggedIn.Set(false);
    loggingIn.Set(false);
    connected.Set(false);
    storeAvailable = 0;
    if (g_clientExoApp != 0 && g_clientExoApp->guiSystem != 0 && contentManager != 0)
    {
        contentManager->SetWalletBalance(WalletBalanceUnavailable);
    }
    if (httpManager != 0)
    {
        httpManager->queue.Clear(false);
        httpManager->Abort();
    }
    if (lockerManager != 0)
    {
        DirtySDK::LockerApiRef *v = lockerManager->transfer.api;
        if (v != 0)
        {
            DirtySDK::LockerApiAbort(v);
        }
        lockerManager->Disconnect();
    }
    if (!IsLogSuppressed())
    {
        if (EngineServices::Get() != 0)
        {
            ECLog::Log(EngineServices::GetLog(), L".\\OnlineFeatures.cpp", 0x99e, 0x2e, L"Online connection closed.");
        }
    }
}

static inline void DiscardNarrow(const ECBase::ECString &msg)
{
    msg.ToNarrow();
}

// FUNCTION: 0x00486930
void OnlineFeatures::OnTermsOfServiceReceived(char *text)
{
    if (g_clientExoApp != 0)
    {
        GUI::DragonAgeGUISystem *gui = GUI::DragonAgeGUISystem::FromClient(*g_clientExoApp);
        if (gui != 0)
        {
            gui->HideAndUnstack(ScriptConst::GUI_LOGIN);
            GUI::GUILogin *login = GUI::GUILogin::FromSystem(*g_clientExoApp->guiSystem);
            if (login != 0)
            {
                login->SetTOSText(text);
                if (login->accountCreationFlow)
                {
                    queuedSceneIds.push_back(ScriptConst::GUI_LOGIN_NEW_ACCOUNT);
                    return;
                }
                gui->CloseScene(ScriptConst::GUI_LOGIN_CONNECTING);
                queuedSceneIds.push_back(GUI::GUILogin::LoginViewTOS);
            }
        }
    }
}

// FUNCTION: 0x004869D0
void OnlineFeatures::OnAuthFailed(int code, int count, const Fesl::FieldError *errors)
{
    loggingIn.Set(false);
    if (g_clientExoApp != 0)
    {
        IGUISystem *gs = g_clientExoApp->guiSystem;
        if (gs != 0)
        {
            GUI::GUILogin *login = GUI::GUILogin::FromSystem(*gs);
            if (login != 0)
            {
                login->ShowErrorResult(code, count, errors);
            }
        }
    }
    if (loginOnConnect != 0)
    {
        loginOnConnect = 0;
        int sceneId = ScriptConst::GUI_LOGIN;
        queuedSceneIds.push_back(sceneId);
    }
    if (currentAccountName.size() != 0)
    {
        RemoveCurrentAccountProfile();
        Gff4::BlockRef ref = profileFile->GetRootRef();
        if (ref.block != 0)
        {
            LoadProfile(&ref, &currentProfileName, 1);
        }
    }
}

namespace Online
{
// FUNCTION: 0x00486A90
DatedRecord::DatedRecord() : imageTextInfo(ECBase::ECString())
{
}

// FUNCTION: 0x00486B10 Online::DatedRecord::~DatedRecord

} // namespace Online
// FUNCTION: 0x00486B80
void OnlineFeatures::InitializeOfflineAchievements()
{
    C2DASource *table = g_rules->gdaStore->FindTable(0x10c);
    if (table)
    {
        int count = table->vf14();
        if (count > 400)
        {
            ECBase::ECString msg;
            ECBase::ECString::Format(&msg,
                                     L"InitializeOfflineAchievements(): Error. Too many achievements! (%d "
                                     L"> %d). Skipping additional achievements.",
                                     count, 400);
            msg.ToNarrow();
            if (!IsLogSuppressed() && EngineServices::Get())
                ECLog::Log(EngineServices::GetLog(), L".\\OnlineFeatures.cpp", 0x13de, 0, msg.c_str());
            count = 400;
        }
        int id = -1, maxid = 0;
        int scanRow = 0;
        if (count > 0)
        {
            do
            {
                if (table->GetIntByIndices(scanRow, 0, &id) && id > maxid)
                    maxid = id;
                ++scanRow;
            } while (scanRow < count);
            if (maxid >= 400)
            {
                ECBase::ECString msg;
                ECBase::ECString::Format(&msg,
                                         L"InitializeOfflineAchievements(): Error. Achievement ID is too "
                                         L"large! (%d > %d). Skipping additional achievements.",
                                         id, 400);
                msg.ToNarrow();
                if (!IsLogSuppressed() && EngineServices::Get())
                    ECLog::Log(EngineServices::GetLog(), L".\\OnlineFeatures.cpp", 0x13f4, 0x2e, msg.c_str());
            }
        }
        ECBase::ECDynArray<Achievement *> &list = achievementList;
        list.Clear(false);
        ECBase::ECDynArray<Achievement> &items = achievementRecords;
        unsigned achievementCount = items.InlineSize();
        const unsigned requiredCount = maxid + 1;
        if (achievementCount < requiredCount)
            items.resize(requiredCount);
        ECBase::ECString name, group, extra;
        int a = -1, b = -1, c = -1, d = -1, e = -1, f = 0, g = 0, h = 1, j = 0, k = -1;
        for (int i = 0; i < count; i++)
        {
            if (!table->GetIntByIndices(i, 0, &id) || !table->GetStringByRowId(id, 0xbb263395, &name) ||
                !table->GetStringByRowId(id, 0x781b98a7, &group))
                continue;
            table->GetIntByRowId(id, 0xa77dbfd8, &a);
            table->GetIntByRowId(id, 0x50a903b6, &b);
            table->GetIntByRowId(id, 0x364dee94, &c);
            table->GetIntByRowId(id, 0xc2ce7b64, &d);
            table->GetIntByRowId(id, 0x04dda99a, &e);
            table->GetIntByRowId(id, 0x6266d022, &f);
            table->GetStringByRowId(id, 0xbcddb871, &extra);
            table->GetIntByRowId(id, 0x40eaea0e, &g);
            table->GetIntByRowId(id, 0xe43d219b, &h);
            table->GetIntByRowId(id, 0x1b551776, &j);
            table->GetIntByRowId(id, 0x931e39a0, &k);
            items[id].id = id;
            items[id].name = name;
            items[id].group = group;
            if (h >= 0)
            {
                if (id < 0 || id >= 400)
                {
                    ECBase::ECString msg;
                    ECBase::ECString::Format(&msg,
                                             L"InitializeOfflineAchievements(): There was an Achievement.2da "
                                             L"error. The 2da contains an Invalid ID (%d)! Skipping "
                                             L"achievement",
                                             id);
                    msg.ToNarrow();
                }
                else if (name.size() >= 32)
                {
                    ECBase::ECString msg;
                    ECBase::ECString::Format(&msg,
                                             L"InitializeOfflineAchievements(): There was an Achievement.2da "
                                             L"error. AchievementID=%d (%s) in the Achievement.2da is too "
                                             L"long (>= 32 characters)! Skipping achievement",
                                             id, name.c_str());
                    DiscardNarrow(msg);
                }
                else
                {
                    items.At(id)->rowIndex = i;
                    items.At(id)->sortOrder = k;
                    if (group == "default")
                        items.At(id)->isDefaultGroup = 1;
                    items.At(id)->title = *LocString(a).GetText();
                    items.At(id)->description = *LocString(b).GetText();
                    items.At(id)->requirements = *LocString(c).GetText();
                    items.At(id)->howToUnlock = *LocString(d).GetText();
                    if (e > 0)
                        items.At(id)->strB8 = *LocString(e).GetText();
                    items.At(id)->icon = extra;
                    items.At(id)->points = f;
                    if (g)
                        items.At(id)->isSecret = 1;
                    else
                        items.At(id)->isSecret = 0;
                    if (j)
                        items.At(id)->tableFlag = 1;
                    else
                        items.At(id)->tableFlag = 0;
                    if (!offlineAchievementsInitialized || items.At(id)->requiredCount == -1)
                    {
                        items.At(id)->isUnlocked = 0;
                        items.At(id)->requiredCount = h;
                        items.At(id)->currentCount = 0;
                    }
                    Achievement *p = items.At(id);
                    list.push_back(p);
                }
            }
            else
            {
                items[id].requiredCount = -1;
            }
        }
    }
    ECBase::ECDynArray<Achievement *> &list = achievementList;
    std::sort(list.begin(), list.end(), AchievementLess());
    offlineAchievementsInitialized = 1;
}

// FUNCTION: 0x00489200 ECBase::ECHashMap<ECBase::ECString,ECBase::ECString>::ECHashMap

// FUNCTION: 0x00489290 MessageFactoryRegistry::RegisterText<ReConnectMessage>

// FUNCTION: 0x00489350 std::pair<ECBase::ECString,ECBase::ECList<IniSectionEntry> >::pair(const std::pair<ECBase::ECString,ECBase::ECList<IniSectionEntry> > &)

// FUNCTION: 0x004893B0
void __cdecl ParseBoolFromWString(const ECBase::ECString *text, bool *out)
{
    std::wstringstream stream(std::ios_base::in | std::ios_base::out);
    text->WriteTo(stream);
    stream >> *out;
}

// FUNCTION: 0x00489460
void __cdecl FormatBoolToWString(bool *value, ECBase::ECString *out)
{
    std::wstringstream stream;
    stream << *value;
    out->Assign(stream.str().c_str());
}

// FUNCTION: 0x004895E0 stdext::unchecked_copy<Online::DatedRecord*,Online::DatedRecord*>

// FUNCTION: 0x00489640
Online::HttpRequest::HttpRequest(unsigned type, bool withDefaults)
    : enabled(1), type(type), parameters(ECBase::ECString()), headers(ECBase::ECString())
{
    if (withDefaults)
        AddDefaultParameters();
}

// FUNCTION: 0x004896D0
void OnlineFeatures::Update()
{
    FUN_0042EBD0();
    if (contentManager)
        contentManager->ClearDirtyFlags();
    if (storeAvailable && lockerManager)
        lockerManager->Update();
    if (offerMgr)
        offerMgr->Update();
    if (contentManager)
        contentManager->ShowPendingPopup();
    DADM *d = &dadm;
    if (d->state != 0 && d->state != 1)
        d->Update();
    if (httpManager)
    {
        httpManager->Update();
        const int responseCount = httpManager->records.size();
        if (responseCount > 0)
            ProcessHttpResponses();
    }
    const ECBase::ECDynArray<int> &screens = queuedSceneIds;
    if (queuedSceneIds.size() && CanShowOnlineScreen(screens[0]) && g_clientExoApp)
    {
        GUI::DragonAgeGUISystem *gui = GUI::DragonAgeGUISystem::FromClient(*g_clientExoApp);
        if (gui)
        {
            gui->ShowAndPushScene(*queuedSceneIds.At(0));
            queuedSceneIds.RemoveAt(0);
        }
    }
    if (unlockedAchievementQueue.size() && CanShowOnlineScreen(OnlineSceneAchievementUnlocked) && g_clientExoApp &&
        g_clientExoApp->guiSystem && *unlockedAchievementQueue.At(0) >= 0 &&
        *unlockedAchievementQueue.At(0) < static_cast<int>(achievementRecords.GetCount()))
    {
        ECBase::ECString title(*LocString(0x5b89b).GetText());
        ECBase::ECString name((achievementRecords.At(*unlockedAchievementQueue.At(0)))->title);
        ECBase::ECString desc((achievementRecords.At(*unlockedAchievementQueue.At(0)))->icon);
        if (g_clientExoApp->guiSystem->ShowAchievementUnlocked(&title, &name, &desc,
                                                               g_ClientOptions->achievementDisplayTime.Get()))
            unlockedAchievementQueue.RemoveAt(0);
    }
    if (!isConnected && connectPending == 1)
        BeginConnect();
    if (g_clientExoApp)
    {
        GameModeController *mode = g_clientExoApp->gameModeController;
        if (mode && addInChangesPending && mode->currentMode == ScriptConst::GM_PREGAME && GetEclipseGame())
        {
            AddInsManager *mgr = GetEclipseGame()->GetAddInManager();
            for (unsigned int i = 0; i < mgr->GetCount(); ++i)
                if ((mgr->At(i))->requiresAuthorization)
                    (mgr->At(i))->changed = true;
            pendingErfSources.Clear(false);
            ModuleResourceManager *resources = g_clientExoApp->moduleResourceManager;
            if (resources)
                resources->UnloadModuleResources();
            GetEclipseGame()->GetAddInManager()->ApplyChanges();
            addInChangesPending = false;
            if (prcRebootFlag)
            {
                SetPrcRebootFlag(0);
                g_clientExoApp->SendResumeGame();
            }
        }
    }
}

Messages::ClassInfo OnlineFeatures::s_classInfo = {-1, 0};

using ECBase::ECString;

static inline Fesl::TxnService *SummaryService()
{
    return FUN_0041E250()->GetService10();
}

static inline TransactorImpl *SummaryTransactor()
{
    return SummaryService()->vf00();
}

static void IgnoreFlush()
{
}

// FUNCTION: 0x0048A880
ListWithDefault::ListWithDefault(ListDefault fallback) : Core::ListQueue<ListDefault>(fallback)
{
}

// FUNCTION: 0x0048A900
ListWithDefault::~ListWithDefault()
{
}

// FUNCTION: 0x0048A970
inline IniFile::IniFile() : sections(ListDefault())
{
}

// FUNCTION: 0x0048A9D0 IniFile::~IniFile

// FUNCTION: 0x0048AA40
bool OnlineFeatures::Initialize(const char *locale)
{
    SmartData::TokenManager::Get()->RegisterToken(L"OnlineFeatures", this);
    RegisterClass();
    MessageFactoryRegistry::Get()->RegisterText<ReConnectMessage>(L"ReConnectMessage");
    AddNamedMember(L"LoggedIn", &loggedIn);
    AddNamedMember(L"LoggingIn", &loggingIn);
    AddNamedMember(L"Connected", &connected);
    AddNamedMember(L"CanCreateAccount", &canCreateAccount);
    AddNamedMember(L"AccountName", &accountName);
    AddNamedMember(L"HasLoggedIn", &hasLoggedIn);

    FUN_0042C040(Online::AllocateFeslMemory, Online::FreeFeslMemory);
    FUN_0042C2D0();
    Fesl::Debug::GetInstance()->SetFlushCallback(IgnoreFlush);
    Fesl::Debug::GetInstance()->SetOutputCallback(0, OnlineDebugOutput);
    g_enablePlasmaLogging = false;
    CClientOptions *options = g_ClientOptions;
    if (options && options->debugOptions.enablePlasmaLogging.Get())
        g_enablePlasmaLogging = true;

    LoadSavedLogin();
    if (httpManager)
    {
        delete httpManager;
        httpManager = 0;
    }
    httpManager = new HttpManager;
    httpManager->CreateSession();
    if (httpManager)
    {
        if (!IsLogSuppressed() && EngineServices::Get())
            ECLog::Log(EngineServices::GetLog(), L".\\OnlineFeatures.cpp", 0x14f, 0x2e,
                       L"Server Closed Status requested.");
        Online::HttpRequest request(0x1a, true);
        request.parameters[ECString(L"game")] = ECString(L"dao");
        request.parameters[ECString(L"platform")] = ECString(L"pc");
        httpManager->QueueRequest(&request);
    }
    offerMgr = new OfferManager;
    contentManager = new ContentManager;
    if (contentManager)
        contentManager->Refresh(1, 1);
    prcGuiShared = new PRCGUIShared;

    ECString value;
    IniFile ini;
    for (unsigned i = 0; i < 9; ++i)
    {
        if (ini.ReadIniString(value, L".\\URLs.ini", L"URLs", ECString(static_cast<unsigned long>(i), 0).c_str()) ==
            true)
        {
            const unsigned key = i;
            textTable.entries[key] = value;
            if (!IsLogSuppressed() && EngineServices::Get())
                ECLog::Log(EngineServices::GetLog(), L".\\OnlineFeatures.cpp", 0x176, 0x2e,
                           L"Read URL (%d) from ini: %s", i, value.c_str());
        }
    }

    gameSku.Assign(L"Unknown");
    {
        IniFile skuIni;
        ECString sku;
        if (skuIni.ReadIniString(sku, L"data\\sku.ini", L"SKU", L"SKU"))
            gameSku = sku;
    }

    Fesl::TitleParameters *title =
        FUN_0042ECA0("134835", "1.0", "dragonage-pc", 0x46a1, textTable.entries[1].WideToLongSigned());
    title->GetSubobject1D8()->RegisterTelemetryManager();
    if (achievementsEnabled)
    {
        title->GetSubobject1D8()->RegisterAchievementManager();
        InitializeOfflineAchievements();
        LoadAchievementDefinitions(title->GetAchievementManagerParameters());
    }
    if (gameRecordsEnabled)
    {
        title->GetSubobject1D8()->RegisterGameSummaryService();
        p6CE0 = new Fesl::TxnPacket;
        p6CE4 = new Fesl::TxnPacket;
    }
    if (statsEnabled)
    {
        title->GetSubobject1D8()->RegisterRankingService();
        statsPacket = new Fesl::TxnPacket;
        p6D10 = new Fesl::TxnPacket;
    }
    termsOfServicePacket = new Fesl::TxnPacket;
    unsigned settings = title->GetFrameworkParameters()->GetOptions();
    title->GetFrameworkParameters()->SetOptions(settings);
    if (!sessionSettings)
    {
        Fesl::SessionSettings *config = new Fesl::SessionSettings(locale, 2, 0, 0);
        sessionSettings = config;
        if (config)
            config->enabled = true;
        else
            return false;
    }

    bool result = false;
    if (!FUN_004310B0(title))
    {
        FUN_0041E250()->GetManager7()->SetEnabled(1);
        if (achievementsEnabled)
        {
            GetProfileAchievementManager()->AddListener(this);
            LoadProfile();
        }
        if (currentProfileName.EqualsNoCase(L"default") != true)
            loginEmail = currentProfileName;
        else
            loginEmail.Assign(L"");
        accountName.Set(loginEmail);
        Fesl::ConnectionManagerImpl *connection = FUN_0041E260();
        if (connection)
        {
            connection->AddConnectionListener(this);
            if (options->enableOnlineFeatures.Get())
            {
                connectPending = 1;
                BeginConnect();
                loginOnConnect =
                    (options->enableOnlineAutoLogin.Get() || options->enableOneTimeOnlineAutoLogin.Get()) &&
                            loginEmail.size() && loginToken.size()
                        ? 1
                        : 0;
                if (options->enableOneTimeOnlineAutoLogin.Get())
                    options->enableOneTimeOnlineAutoLogin.Set(false);
                else if (!options->enableOnlineAutoLogin.Get())
                    SetPrcRebootFlag(0);
                if (!loginOnConnect)
                    SetCurrentAccountName(g_emptyString);
            }
            else
                LoadOrCreateProfile();
            if (gameRecordsEnabled && FUN_0041E250() && SummaryService() && SummaryTransactor())
                SummaryTransactor()->RegisterCommandHandler(&DAT_00BF19E4, OnGameRecordCallback, this);
            result = true;
        }
    }
    bool autoDownload = true;
    bool downloadOld = false;
    bool installPrompt = true;
    if (options)
    {
        autoDownload = options->autoDownloadOffers.Get();
        installPrompt = options->installPromptInGame.Get();
        downloadOld = options->autoDownloadOldEntitlements.Get();
    }
    dadm.Initialize(autoDownload, true, downloadOld, true, installPrompt);
    return result;
}

static inline bool HasLoginCharacter(const ECBase::ECString &name, const wchar_t *character)
{
    const int position = name.find_first_of(character);
    return position >= 0;
}

// FUNCTION: 0x0048B940
void OnlineFeatures::Login()
{
    if (isConnected == 1)
    {
        if (isLoggedIn != 0)
            return;
        if (loginToken.size() == 0)
        {
            if (loginEmail.size() < 6 || loginEmail.size() > 0x40 || loginPassword.size() == 0 ||
                !HasLoginCharacter(loginEmail, L"@") || !HasLoginCharacter(loginEmail, L"."))
            {
                loggingIn.Set(false);
                if (g_clientExoApp != 0)
                {
                    IGUISystem *gs = g_clientExoApp->guiSystem;
                    if (gs != 0)
                    {
                        GUI::GUILogin *login = GUI::GUILogin::FromSystem(*gs);
                        if (login != 0)
                        {
                            login->ShowErrorResult(FeslInvalidPassword, 0, 0);
                            return;
                        }
                    }
                }
            }
            SelectProfileForAccount();
            Fesl::ConnectionManagerImpl *p = FUN_0041E260();
            p->vf20(loginEmail.ToNarrow().c_str(), loginPassword.ToNarrow().c_str(), true);
        }
        else
        {
            Fesl::ConnectionManagerImpl *p = FUN_0041E260();
            p->vf19(loginToken.ToNarrow().c_str());
        }
    }
    else
    {
        loginOnConnect = 1;
        connectPending = 1;
        BeginConnect();
    }
}

// FUNCTION: 0x0048BB70
void OnlineFeatures::Logout()
{
    if (isLoggedIn != 0)
    {
        LoadOrCreateProfile();
        ECBase::ECString name("");
        SendOnlineTelemetry(TelemetryCategoryGame, TelemetryEventLogout, name, 0);
        FUN_0042EBD0();
        if (httpManager != 0)
        {
            httpManager->queue.Clear(false);
            httpManager->Abort();
        }
        if (lockerManager != 0)
        {
            DirtySDK::LockerApiRef *v = lockerManager->transfer.api;
            if (v != 0)
            {
                DirtySDK::LockerApiAbort(v);
            }
            lockerManager->Disconnect();
        }
        GUI::GUILogin *login = GUI::GUILogin::FromSystem(*g_clientExoApp->guiSystem);
        if (login != 0)
        {
            login->ResetAccountCreationChoices();
        }
        Fesl::ConnectionManagerImpl *p = FUN_0041E260();
        if (p != 0)
        {
            p->vf24(5, "Logout");
        }
        SetCurrentAccountName(g_emptyString);
        if (g_ClientOptions != 0)
        {
            g_ClientOptions->enableOnlineAutoLogin.Set(false);
        }
        SaveLogin();
        LockerManager *lm = lockerManager;
        if (lm != 0)
        {
            delete lm;
            lockerManager = 0;
        }
        loginOnConnect = 0;
    }
    else
    {
        Fesl::ConnectionManagerImpl *p = FUN_0041E260();
        p->vf11();
    }
}

// FUNCTION: 0x0048BD00
bool OnlineFeatures::CreateAccount(ECBase::ECString a, ECBase::ECString b, int day, char month, int year,
                                   ECBase::ECString c, ECBase::ECString d, bool flag1, bool flag2)
{
    if (!isConnected)
    {
        IGUISystem *gui;
        if (g_clientExoApp && (gui = g_clientExoApp->guiSystem))
        {
            GUI::GUILogin *login = GUI::GUILogin::FromSystem(*gui);
            if (login)
                login->HandleLoginState(GUI::GUILogin::LoginStateConnectionUnavailable);
        }
        return false;
    }

    Fesl::FeslDate date;
    int m = month;
    int dday = day;
    int y = year;
    date.SetDate(m, dday, y);
    loginEmail = a;
    accountName.Set(loginEmail);

    Fesl::AccountInfo fields(a.ToNarrow().c_str(), b.ToNarrow().c_str(), &date, "", c.ToNarrow().c_str(), "", flag1,
                             flag2);
    fields.SetLanguage(d.ToNarrow().c_str());

    IGUISystem *gui;
    if (g_clientExoApp && (gui = g_clientExoApp->guiSystem))
        gui->ShowScene(ScriptConst::GUI_LOGIN_CONNECTING);
    SelectProfileForAccount();
    if (FUN_0041E260())
    {
        FUN_0041E260()->vf13(&fields, true);
    }
    return false;
}

// FUNCTION: 0x0048C040
void OnlineFeatures::OnLoginSuccess(Fesl::SessionNames *names)
{
    if (names)
    {
        ECBase::ECString accountName(names->text);
        SetCurrentAccountName(accountName);
    }
    SaveLogin();
    ECBase::ECString empty("");
    SendOnlineTelemetry(TelemetryCategoryGame, TelemetryEventLogin, empty, 0);
    isConnected = 1;
    serverClosed = 0;
    accountCreationAvailable = 0;
    canCreateAccount.Set(false);
    connectAttempts = 0;
    connected.Set(true);
    hasLoggedIn.Set(true);
    storeAvailable = 1;
    if (offerMgr != 0)
    {
        offerMgr->RequestWalletBalance();
    }
    if (g_clientExoApp != 0)
    {
        IGUISystem *gs = g_clientExoApp->guiSystem;
        if (gs != 0)
        {
            GUI::GUILogin *login = GUI::GUILogin::FromSystem(*gs);
            if (login != 0)
            {
                login->SetEmail(loginEmail);
                login->HandleLoginState(GUI::GUILogin::LoginStateSuccess);
            }
        }
    }
    if (lockerManager == 0)
    {
        lockerManager = new LockerManager();
    }
    lockerManager->AcquireLockerUrl();
    lockerManager->Connect();
    LockerManager *lm = lockerManager;
    lm->transferDelay = 50;
    dadm.RequestEntitlementRefresh();
    MergeOnlineAchievements();

    bool profileChanged = true;
    if (profileLoaded)
    {
        ECBase::ECString &profileName = currentProfileName;
        if (profileName.EqualsNoCase(L"default") || profileName == loginEmail)
        {
            profileChanged = false;
        }
        else if (!currentAccountName.empty())
        {
            GUI::DragonAgeGUISystem *gui = GUI::DragonAgeGUISystem::FromClient(*g_clientExoApp);
            if (gui != 0)
            {
                ECBase::ECString text(*LocString(0x6071d).GetText());
                PopupData pop;
                pop.first.AssignText(text);
                pop.showInputBox = false;
                pop.locs28[0].SetStringId(0x4f76b);
                pop.slots[0].Assign(L"GUI.DialogBoxClosed");
                gui->ShowPopup(&pop);
            }
        }
        if (profileName.EqualsNoCase(L"default"))
        {
            BindDefaultProfileToAccount(&loginEmail);
            GUI::DragonAgeGUISystem *gui = GUI::DragonAgeGUISystem::FromClient(*g_clientExoApp);
            if (gui != 0)
            {
                ECBase::ECString text(*LocString(0x6071c).GetText());
                PopupData pop;
                pop.first.AssignText(text);
                pop.showInputBox = false;
                pop.locs28[0].SetStringId(0x4f76b);
                pop.slots[0].Assign(L"GUI.DialogBoxClosed");
                gui->ShowPopup(&pop);
            }
        }
        else if (profileName != &loginEmail && offerMgr != 0)
        {
            offerMgr->ClearSecondOffers();
            offerMgr->ClearOffers();
        }
        profileName = loginEmail;
        {
            ECBase::ECString cleared("");
            currentAccountName = cleared;
        }
        LoadOrCreateProfile();
    }
    SendHardwareTelemetry();
    GUI::GUICommunityFeatures *community = GUI::GUICommunityFeatures::FromSystem(*g_clientExoApp->guiSystem);
    if (community != 0 && community->shown)
    {
        if (profileChanged)
        {
            community->attr108.Set(2);
        }
        else
        {
            community->attr108.Set(1);
        }
    }
    if (subscribeToNewsletter)
    {
        Online::HttpRequest request(HttpRequestNewsletter, true);
        if (httpManager != 0)
        {
            httpManager->QueueRequest(&request);
        }
    }
    subscribeToNewsletter = 0;
    if (!IsLogSuppressed())
    {
        if (EngineServices::Get() != 0)
        {
            ECLog::Log(EngineServices::GetLog(), L".\\OnlineFeatures.cpp", 0x8ec, 0x2e, L"Login successful.");
        }
    }
}

// FUNCTION: 0x0048C590
void OnlineFeatures::LogoutByPlayer()
{
    connectPending = 1;
    Logout();
}

// FUNCTION: 0x0048C5A0
void OnlineFeatures::OnConnected()
{
    isConnected = 1;
    serverClosed = 0;
    connectAttempts = 0;
    connected.Set(true);
    loggingIn.Set(false);
    if (loginOnConnect == 1)
    {
        Login();
    }
    if (createAccountOnConnect != 0)
    {
        createAccountOnConnect = 0;
        BeginAccountCreationFlow();
    }
}

// FUNCTION: 0x0048C610
void OnlineFeatures::OnAchievementListReceived(Fesl::AchievementGrantList *list, int result,
                                               Fesl::AwardResultMapImpl<Fesl::AchievementGrant> *)
{
    if (result == FeslSuccess && list != 0)
    {
        int i = 0;
        int count = AwardCount(list);
        if (count > 0)
        {
            do
            {
                const Fesl::AchievementGrant *entry = list->At(i);
                if (entry != 0)
                {
                    ECBase::ECString nameW(entry->GetName());
                    ECBase::ECString valueW(entry->vf08());
                    if (valueW == L"default" && g_clientExoApp != 0 && g_clientExoApp->guiSystem != 0)
                    {
                        unsigned int j = 0;
                        ECBase::ECDynArray<Achievement> *arr = &achievementRecords;
                        while (j < arr->InlineSize())
                        {
                            if (arr->At(j)->name == nameW)
                            {
                                __int64 t;
                                _time64(&t);
                                DateTimeLocalization::FormatDate(t, &arr->At(j)->unlockDate);
                                if (storeAvailable != 0)
                                {
                                    arr->At(j)->isOnline = 1;
                                }
                                int idx = j;
                                unlockedAchievementQueue.push_back(idx);
                            }
                            ++j;
                        }
                    }
                }
                ++i;
            } while (i < AwardCount(list));
        }
        if (AwardCount(list) > 0)
        {
            LoadOrCreateProfile();
        }
    }
    else
    {
        ECBase::ECString err = GetFeslErrorText(result, 0, 0);
    }
}

// FUNCTION: 0x0048C870 std::vector<Online::DatedRecord>::_Tidy

// FUNCTION: 0x0048C9B0
void OnlineFeatures::CancelLogin()
{
    connectPending = 1;
    createAccountOnConnect = 1;
    Logout();
}

// FUNCTION: 0x0048A030
bool OnlineFeatures::LoadOrCreateProfile()
{
    ECBase::ECString path = ECFileAccess::Aliases::Get()->Find(L"OPTIONS") + L"Profile.dap";
    ECFileAccess::FileAccess file(path, DAT_00AF0440, DAT_00AF0458, 2);
    if (file.handle == INVALID_HANDLE_VALUE)
    {
        // Create the default profile and its achievement records.
        if (!profileFile)
        {
            profileFile = new Gff4::RootedFile;
            if (!profileFile)
                return false;
        }
        profileFile->SetFileTypeAndVersion(0x56415350, 0x302e3156);
        profileFile->SetPlatform(0x20204350);
        if (DefineProfileFields(profileFile))
        {
            ECBase::ECString name(L"default");
            Gff4::BlockRef root = profileFile->GetRootRef();
            if (root.block)
            {
                {
                    int buildNumber = 0;
                    if (EngineServices::GetBuildVersion())
                        buildNumber = EngineServices::GetBuildVersion()->GetBuildNumber();
                    currentProfileName = name;
                    root.SetStringById(Gff4::FieldId::SaveprofileLastUsedProfile, &name);
                    root.SetInt32(Gff4::FieldId::SaveprofileBuildNumber, buildNumber);
                    root.SetInt32(Gff4::FieldId::SaveprofileInitialBuildNumber, buildNumber);
                }
                SaveProfileAddinList(&root);
                SaveProfileOfferList(&root);
                Gff4::BlockRef list;
                root.GetStructListField(&list, Gff4::FieldId::SaveprofileProfileList);
                if (list.block)
                {
                    list.ResizeList(1);
                    Gff4::BlockRef item;
                    list.GetStructListElement(&item, 0);
                    if (item.block)
                    {
                        item.SetStringById(Gff4::FieldId::SaveprofileAccountName, &name);
                        if (FUN_0041E250() && GetProfileAchievementManager())
                        {
                            unsigned size = GetProfileAchievementManager()->GetLocalAchievementDataSize();
                            unsigned char *data = new unsigned char[size];
                            GetProfileAchievementManager()->WriteLocalAchievementData(data, size);
                            if (size > 0)
                            {
                                Gff4::BlockRef bytes;
                                item.GetStructFieldRef(&bytes, Gff4::FieldId::SaveprofileLocalAchievementData);
                                if (bytes.block)
                                {
                                    bytes.ResizeList(size);
                                    for (unsigned j = 0; j < size; ++j)
                                        bytes.SetListUInt8(j, data[j]);
                                }
                            }
                            if (data)
                                delete[] data;
                        }
                        Gff4::BlockRef achievements;
                        item.GetStructListField(&achievements, Gff4::FieldId::SaveprofileAchievementList);
                        if (achievements.block)
                        {
                            achievements.ResizeList(achievementRecords.GetCount());
                            unsigned value = 0;
                            for (unsigned i = 0; i < achievementRecords.GetCount(); value = ++i)
                            {
                                Gff4::BlockRef entry;
                                achievements.GetStructListElement(&entry, i);
                                if (entry.block)
                                {
                                    entry.SetUInt32(Gff4::FieldId::SaveprofileAchievementID, value);
                                    value = achievementRecords.At(i)->isNew;
                                    entry.SetUInt32(Gff4::FieldId::SaveprofileAchievementNew, value);
                                    value = achievementRecords.At(i)->isOnline;
                                    entry.SetUInt32(Gff4::FieldId::SaveprofileAchievementOnline, value);
                                    value = achievementRecords.At(i)->currentCount;
                                    entry.SetUInt32(Gff4::FieldId::SaveprofileAchievementCount, value);
                                    entry.SetStringById(Gff4::FieldId::SaveprofileAchievementDate,
                                                        &achievementRecords.At(i)->unlockDate);
                                }
                            }
                        }
                    }
                }
            }
        }
        ECBase::ECDynArray<unsigned char> bytes(0);
        if (!profileFile->Write(bytes))
            return false;
        ECFileAccess::FileAccess output(path, DAT_00AF0440, DAT_00AF0454, 2);
        if (output.handle == INVALID_HANDLE_VALUE)
            return false;
        output.Write(bytes.DataOrNull(), bytes.size(), 1);
    }
    else
    {
        if (!profileFile)
            return false;
        Gff4::BlockRef root = profileFile->GetRootRef();
        // Older profiles can lack the list fields from the current profile schema.
        if (!root.HasField(Gff4::FieldId::SaveprofileAddinList) || !root.HasField(Gff4::FieldId::SaveprofileOfferList))
        {
            DefineProfileFields(profileFile);
            root = profileFile->GetRootRef();
        }
        if (root.block)
        {
            Gff4::BlockRef list;
            root.GetStructListField(&list, Gff4::FieldId::SaveprofileProfileList);
            if (list.block)
            {
                for (unsigned i = 0; i < list.GetListCount(); ++i)
                {
                    Gff4::BlockRef item;
                    list.GetStructListElement(&item, i);
                    if (item.block)
                    {
                        Gff4::BlockRef sub;
                        item.GetStructListField(&sub, Gff4::FieldId::SaveprofileAddinTokenList);
                        if (!sub.block)
                        {
                            DefineProfileFields(profileFile);
                            root = profileFile->GetRootRef();
                        }
                        break;
                    }
                }
            }
        }
        SaveProfile(&root, &currentProfileName);
        SaveProfileAddinList(&root);
        SaveProfileOfferList(&root);
        ECBase::ECDynArray<unsigned char> bytes(0);
        if (!profileFile->Write(bytes))
            return false;
        file.Write(bytes.Begin(), bytes.size(), 1);
    }
    profileLoaded = true;
    return true;
}

// FUNCTION: 0x0048A770
bool OnlineFeatures::SelectProfileForAccount()
{
    if (currentProfileName.EqualsNoCase(L"default") != 1)
    {
        if (!(currentProfileName == loginEmail))
        {
            LoadOrCreateProfile();
            ResetAchievements();
            if (profileFile != 0)
            {
                Gff4::BlockRef root = profileFile->GetRootRef();
                if (root.block != 0)
                {
                    ECBase::ECString copy(currentProfileName);
                    if (LoadProfile(&root, &loginEmail, 0))
                    {
                        currentProfileName = copy;
                        return true;
                    }
                    AddProfileAccount(&root, &loginEmail);
                    return true;
                }
            }
            return false;
        }
    }
    return true;
}

// FUNCTION: 0x00489E20
bool OnlineFeatures::DefineProfileFields(Gff4::RootedFile *file)
{
    unsigned int profile = DefineSaveprofileProfileStruct(file);
    unsigned int addin = DefineSaveprofileAddinStruct(file);
    unsigned int offer = DefineSaveprofileOfferStruct(file);
    Gff4::Template t(0);
    AddField(t, Gff4::FieldId::SaveprofileLastUsedProfile, Gff4::kFieldTypeString);
    AddField(t, Gff4::FieldId::SaveprofileBuildNumber, Gff4::kFieldTypeSint32);
    AddField(t, Gff4::FieldId::SaveprofileInitialBuildNumber, Gff4::kFieldTypeSint32);
    AddField(t, Gff4::FieldId::SaveprofileProfileList, profile | kFieldStruct | kFieldList);
    AddField(t, Gff4::FieldId::SaveprofileAddinList, addin | kFieldStruct | kFieldList);
    AddField(t, Gff4::FieldId::SaveprofileOfferList, offer | kFieldStruct | kFieldList);
    file->DefineRootTemplate(&t);
    return file->CommitRootBlock();
}

// FUNCTION: 0x00489AE0
int OnlineFeatures::DefineSaveprofileProfileStruct(Gff4::RootedFile *file)
{
    unsigned int token = DefineSaveprofileAddinTokenStruct(file);
    unsigned int achievement = DefineSaveprofileAchievementStruct(file);
    Gff4::Template t(0x464f5250);
    DefineSaveprofileProfileStructFields(&t, file);
    AddField(t, Gff4::FieldId::SaveprofileAchievementList, achievement | kFieldStruct | kFieldList);
    AddField(t, Gff4::FieldId::SaveprofileAddinTokenList, token | kFieldStruct | kFieldList);
    return file->AddTemplate(&t);
}

// FUNCTION: 0x00489BC0
MessageFactoryRegistry *MessageFactoryRegistry::Get()
{
    static MessageFactoryRegistry s_instance;
    return &s_instance;
}

// FUNCTION: 0x00489C40 SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::SetFromText

// FUNCTION: 0x00489C80 SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetTextInto

// FUNCTION: 0x00489CB0 SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetText

// FUNCTION: 0x00488CF0
void OnlineFeatures::ProcessHttpResponses()
{
    HttpManager *manager = httpManager;
    if (manager != 0)
    {
        ECBase::ECDynArray<OnlineRec24> *responses = &manager->records;
        if (responses == 0)
            return;
        int n = responses->InlineSize();
        int idx = n - 1;
        if (idx >= 0)
        {
            do
            {
                OnlineRec24 *response = responses->GetOrDefault(idx);
                if (response->id == HttpRequestServerStatus)
                {
                    if (response->status == HTTP_STATUS_OK)
                    {
                        ECBase::ECString *sb = &response->payload;
                        long result = sb->WideToLongSigned();
                        if (result == 0)
                        {
                            unsigned char connected = isConnected;
                            serverClosed = connected ? 0 : (result == 0);
                            SmartData::Attribute<bool> *opt = &g_ClientOptions->shownServerClosed;
                            bool shownBefore = opt->Get();
                            if (!shownBefore)
                            {
                                opt->Set(true);
                                g_ClientOptions->SaveToDragonAgeIni();
                                GUI::DragonAgeGUISystem *gui = GUI::DragonAgeGUISystem::FromClient(*g_clientExoApp);
                                if (gui != 0)
                                {
                                    PopupData pop;
                                    pop.first.SetStringId(0x71df0);
                                    pop.showInputBox = false;
                                    pop.locs28[0].SetStringId(0x4f76b);
                                    pop.slots[0].Assign(L"GUI.DialogBoxClosed");
                                    gui->ShowPopup(&pop);
                                }
                            }
                        }
                    }
                    else
                    {
                        serverClosed = isConnected ? false : response->status != HTTP_STATUS_OK;
                    }
                    responses->RemoveAt(idx);
                }
                idx = idx - 1;
            } while (idx >= 0);
        }
        dadm.HandleOfferResponses(responses);
        int countBefore = responses->InlineSize();
        offerMgr->ProcessResponses(responses);
        int countAfter = responses->InlineSize();
        if (countBefore != countAfter && g_clientExoApp->GetModule() == 0)
        {
            UnlockPendingErfSources();
        }
        unsigned int responseIndex = 0;
        unsigned int responseCount = responses->GetCount();
        if (responseCount > 0)
        {
            do
            {
                responseIndex = responseIndex + 1;
                responseCount = responses->GetCount();
            } while (responseIndex < responseCount);
        }
        responses->Clear(false);
    }
}

// FUNCTION: 0x00488F80
int OnlineFeatures::DefineSaveprofileAddinStruct(Gff4::RootedFile *file)
{
    Gff4::Template t(0x4e494441);
    DefineSaveprofileAddinStructFields(&t, file);
    return file->AddTemplate(&t);
}

// FUNCTION: 0x00489020
int OnlineFeatures::DefineSaveprofileAddinTokenStruct(Gff4::RootedFile *file)
{
    Gff4::Template t(0x54444441);
    DefineSaveprofileAddinTokenStructFields(&t, file);
    return file->AddTemplate(&t);
}

// FUNCTION: 0x004890C0
int OnlineFeatures::DefineSaveprofileOfferStruct(Gff4::RootedFile *file)
{
    Gff4::Template t(0x5246464f);
    DefineSaveprofileOfferStructFields(&t, file);
    return file->AddTemplate(&t);
}

// FUNCTION: 0x00489160
int OnlineFeatures::DefineSaveprofileAchievementStruct(Gff4::RootedFile *file)
{
    Gff4::Template t(0x56484341);
    DefineSaveprofileAchievementStructFields(&t, file);
    return file->AddTemplate(&t);
}

// FUNCTION: 0x00487570
void OnlineFeatures::DefineSaveprofileAddinStructFields(Gff4::Template *builder, Gff4::RootedFile *file)
{
    builder->AddField(Gff4::FieldId::SaveprofileContentName, Gff4::FieldType(Gff4::kFieldTypeString));
    builder->AddField(Gff4::FieldId::SaveprofileContentToken, Gff4::FieldType(Gff4::kFieldTypeString));
    builder->AddField(Gff4::FieldId::SaveprofileContentUser, Gff4::FieldType(Gff4::kFieldTypeString));
    builder->AddField(Gff4::FieldId::SaveprofileContentEnabled, Gff4::FieldType(Gff4::kFieldTypeUint8));
    builder->AddField(Gff4::FieldId::SaveprofileContentShown, Gff4::FieldType(Gff4::kFieldTypeUint8));
}

// FUNCTION: 0x004875F0
void OnlineFeatures::DefineSaveprofileAddinTokenStructFields(Gff4::Template *builder, Gff4::RootedFile *file)
{
    builder->AddField(Gff4::FieldId::SaveprofileContentName, Gff4::FieldType(Gff4::kFieldTypeString));
    builder->AddField(Gff4::FieldId::SaveprofileContentToken, Gff4::FieldType(Gff4::kFieldTypeString));
}

// FUNCTION: 0x00487630
void OnlineFeatures::DefineSaveprofileOfferStructFields(Gff4::Template *builder, Gff4::RootedFile *file)
{
    builder->AddField(Gff4::FieldId::SaveprofileContentName, Gff4::FieldType(Gff4::kFieldTypeString));
    builder->AddField(Gff4::FieldId::SaveprofileContentShown, Gff4::FieldType(Gff4::kFieldTypeUint8));
}

// FUNCTION: 0x00487670
int OnlineFeatures::DefineSaveprofileProfileStructFields(Gff4::Template *builder, Gff4::RootedFile *file)
{
    builder->AddField(Gff4::FieldId::SaveprofileAccountName, Gff4::FieldType(Gff4::kFieldTypeString));
    builder->AddField(Gff4::FieldId::SaveprofileLocalAchievementData,
                      Gff4::FieldType(Gff4::kFieldTypeUint8 | kFieldList));
    return file->AddTemplate(builder);
}

// FUNCTION: 0x004876B0
void OnlineFeatures::DefineSaveprofileAchievementStructFields(Gff4::Template *builder, Gff4::RootedFile *file)
{
    builder->AddField(Gff4::FieldId::SaveprofileAchievementID, Gff4::FieldType(Gff4::kFieldTypeUint32));
    builder->AddField(Gff4::FieldId::SaveprofileAchievementNew, Gff4::FieldType(Gff4::kFieldTypeUint32));
    builder->AddField(Gff4::FieldId::SaveprofileAchievementOnline, Gff4::FieldType(Gff4::kFieldTypeUint32));
    builder->AddField(Gff4::FieldId::SaveprofileAchievementCount, Gff4::FieldType(Gff4::kFieldTypeUint32));
    builder->AddField(Gff4::FieldId::SaveprofileAchievementDate, Gff4::FieldType(Gff4::kFieldTypeString));
}

// FUNCTION: 0x00487730
void __cdecl OnlineFeatures::OnGameRecordCallback(Fesl::TxnPacket *response, void *owner)
{
    OnlineFeatures *self = static_cast<OnlineFeatures *>(owner);
    if (response != 0)
    {
        if (!response->HasError())
        {
            Fesl::GameRecord obj;
            obj.Read(response);
            struct
            {
                char gameId[sizeof(obj.gameId)];
                char sessionId[sizeof(obj.sessionId)];
            } ids;
            memcpy(ids.sessionId, obj.sessionId, sizeof(ids.sessionId));
            memcpy(ids.gameId, obj.gameId, sizeof(ids.gameId));
            int state = obj.state;
            self->QueueGameRecord(ids.sessionId, ids.gameId, state);
        }
    }
}

static inline ECBase::ECString &ResultEntry(Online::TextTable &table, int key)
{
    return table.entries[key];
}

// FUNCTION: 0x004877D0
ECBase::ECString OnlineFeatures::GetResultText(int key)
{
    if (ResultEntry(textTable, key) != static_cast<const wchar_t *>(0))
        return ResultEntry(textTable, key);
    return ResultEntry(textTable, 0);
}

// The obfuscated built-in passwords of the DLC archives, one per content id (100..150). Their bytes are not in the
// repository: tools/extract_keys.py defines every `// KEYDATA` array from the user's own exe at build time
// (build/generated/keys.cpp).
extern const char DAT_00AEB320[9]; // KEYDATA

extern const char DAT_00AEB314[9]; // KEYDATA

extern const char DAT_00AEB308[9]; // KEYDATA

extern const char DAT_00AEB2FC[9]; // KEYDATA

extern const char DAT_00AEB2F0[9]; // KEYDATA

extern const char DAT_00AEB2E4[9]; // KEYDATA

extern const char DAT_00AEB2D8[9]; // KEYDATA

extern const char DAT_00AEB2CC[9]; // KEYDATA

extern const char DAT_00AEB2C0[9]; // KEYDATA

extern const char DAT_00AEB2B4[9]; // KEYDATA

extern const char DAT_00AEB2A8[9]; // KEYDATA

extern const char DAT_00AEB29C[9]; // KEYDATA

extern const char DAT_00AEB290[9]; // KEYDATA

extern const char DAT_00AEB284[9]; // KEYDATA

extern const char DAT_00AEB278[9]; // KEYDATA

extern const char DAT_00AEB26C[9]; // KEYDATA

extern const char DAT_00AEB260[9]; // KEYDATA

extern const char DAT_00AEB254[9]; // KEYDATA

extern const char DAT_00AEB248[9]; // KEYDATA

extern const char DAT_00AEB23C[9]; // KEYDATA

extern const char DAT_00AEB230[9]; // KEYDATA

extern const char DAT_00AEB224[9]; // KEYDATA

extern const char DAT_00AEB218[9]; // KEYDATA

extern const char DAT_00AEB20C[9]; // KEYDATA

extern const char DAT_00AEB200[9]; // KEYDATA

extern const char DAT_00AEB1F4[9]; // KEYDATA

extern const char DAT_00AEB1E8[9]; // KEYDATA

extern const char DAT_00AEB1DC[9]; // KEYDATA

extern const char DAT_00AEB1D0[9]; // KEYDATA

extern const char DAT_00AEB1C4[9]; // KEYDATA

extern const char DAT_00AEB1B8[9]; // KEYDATA

extern const char DAT_00AEB1AC[9]; // KEYDATA

extern const char DAT_00AEB1A0[9]; // KEYDATA

extern const char DAT_00AEB194[9]; // KEYDATA

extern const char DAT_00AEB188[9]; // KEYDATA

extern const char DAT_00AEB17C[9]; // KEYDATA

extern const char DAT_00AEB170[9]; // KEYDATA

extern const char DAT_00AEB164[9]; // KEYDATA

extern const char DAT_00AEB158[9]; // KEYDATA

extern const char DAT_00AEB14C[9]; // KEYDATA

extern const char DAT_00AEB140[9]; // KEYDATA

extern const char DAT_00AEB134[9]; // KEYDATA

extern const char DAT_00AEB128[9]; // KEYDATA

extern const char DAT_00AEB11C[9]; // KEYDATA

extern const char DAT_00AEB110[9]; // KEYDATA

extern const char DAT_00AEB104[9]; // KEYDATA

extern const char DAT_00AEB0F8[9]; // KEYDATA

extern const char DAT_00AEB0EC[9]; // KEYDATA

extern const char DAT_00AEB0E0[9]; // KEYDATA

// the character at i, clamped to the terminator past the end (the string's checked element access)
static inline wchar_t &PasswordCharAt(ECBase::ECString &s, unsigned int i)
{
    if (i <= s.size())
        return s[i];
    return s[s.size()];
}

// FUNCTION: 0x00487840
bool OnlineFeatures::UnlockErfSource(ECResMan::ErfSource *erfSource)
{
    ECResMan::ErfSource *source = erfSource;
    bool result = false;
    ECBase::ECString password;
    int id = erfSource->id;
    switch (id)
    {
    case 100:
        password = DAT_00AEB320;
        break;
    case 101:
        password = DAT_00AEB314;
        break;
    case 102:
        password = DAT_00AEB308;
        break;
    case 103:
        password = DAT_00AEB2FC;
        break;
    case 104:
        password = DAT_00AEB2F0;
        break;
    case 105:
        password = DAT_00AEB2E4;
        break;
    case 106:
        password = DAT_00AEB2D8;
        break;
    case 107:
        password = DAT_00AEB2CC;
        break;
    case 108:
        password = DAT_00AEB2C0;
        break;
    case 109:
        password = DAT_00AEB2B4;
        break;
    case 110:
        password = DAT_00AEB2A8;
        break;
    case 111:
        password = DAT_00AEB29C;
        break;
    case 112:
        password = DAT_00AEB290;
        break;
    case 113:
        password = DAT_00AEB284;
        break;
    case 114:
        password = DAT_00AEB278;
        break;
    case 115:
        password = DAT_00AEB26C;
        break;
    case 116:
        password = DAT_00AEB260;
        break;
    case 117:
        password = DAT_00AEB254;
        break;
    case 118:
        password = DAT_00AEB248;
        break;
    case 119:
        password = DAT_00AEB23C;
        break;
    case 120:
        password = DAT_00AEB230;
        break;
    case 121:
        password = DAT_00AEB224;
        break;
    case 122:
        password = DAT_00AEB218;
        break;
    case 123:
        password = DAT_00AEB20C;
        break;
    case 124:
        password = DAT_00AEB200;
        break;
    case 125:
        password = DAT_00AEB1F4;
        break;
    case 126:
        password = DAT_00AEB1E8;
        break;
    case 127:
        password = DAT_00AEB1DC;
        break;
    case 128:
        password = DAT_00AEB1D0;
        break;
    case 129:
        password = DAT_00AEB1C4;
        break;
    case 130:
        password = DAT_00AEB1B8;
        break;
    case 131:
        password = DAT_00AEB1AC;
        break;
    case 132:
        password = DAT_00AEB1A0;
        break;
    case 133:
        password = DAT_00AEB194;
        break;
    case 134:
        password = DAT_00AEB188;
        break;
    case 135:
        password = DAT_00AEB17C;
        break;
    case 136:
        password = DAT_00AEB170;
        break;
    case 138:
        password = DAT_00AEB164;
        break;
    case 139:
        password = DAT_00AEB158;
        break;
    case 140:
        password = DAT_00AEB14C;
        break;
    case 142:
        password = DAT_00AEB140;
        break;
    case 143:
        password = DAT_00AEB134;
        break;
    case 144:
        password = DAT_00AEB128;
        break;
    case 145:
        password = DAT_00AEB11C;
        break;
    case 146:
        password = DAT_00AEB110;
        break;
    case 147:
        password = DAT_00AEB104;
        break;
    case 148:
        password = DAT_00AEB0F8;
        break;
    case 149:
        password = DAT_00AEB0EC;
        break;
    case 150:
        password = DAT_00AEB0E0;
        break;
    }
    if (password.length() == 0)
    {
        if (offerMgr != 0 && offerMgr->GetDecodedOfferTextById(id, &password))
        {
            result = erfSource->SetKeyFromPassword(&password);
            offerMgr->SetOfferSeen(id, result);
        }
    }
    else
    {
        // the built-in password decodes to digits: two letters per digit
        for (unsigned int i = 0; i < password.length(); ++i)
            PasswordCharAt(password, i) = (PasswordCharAt(password, i) - L'A') / 2 + L'0';
        result = erfSource->SetKeyFromPassword(&password);
        if (offerMgr != 0)
            offerMgr->SetOfferSeen(id, result);
    }
    if (!result && pendingErfSources.IndexOf(source) == -1)
        pendingErfSources.push_back(source);
    return result;
}

// FUNCTION: 0x004885D0
void OnlineFeatures::UnlockPendingErfSources()
{
    if (pendingErfSources.size() != 0)
    {
        g_addInsManager.ClearAddInSeenFlags();
        for (unsigned int index = 0; index < pendingErfSources.size(); index = index + 1)
        {
            ECResMan::ErfSource *src = pendingErfSources[index];
            if (UnlockErfSource(src))
            {
                pendingErfSources.RemoveAt(index);
                index = index - 1;
                src->LoadDirectory();
            }
        }
    }
}

// FUNCTION: 0x00488930
Online::TextTable::TextTable(ECBase::ECString s)
{
    text = s;
}

// FUNCTION: 0x00488AC0 stdext::hash_map<unsigned int, Messages::MessageFactoryEntry>::operator[]

// FUNCTION: 0x00488BD0 ECBase::ECList<IniSectionEntry>::ECList(const ECBase::ECList<IniSectionEntry> &)

// FUNCTION: 0x0048CE60
OnlineFeatures::~OnlineFeatures()
{
    Shutdown();
}

// FUNCTION: 0x0048D090 OnlineFeatures::GetClassInfo

// FUNCTION: 0x0048D110 [thunk]:OnlineFeatures::`vector deleting destructor'

// FUNCTION: 0x0048D120 [thunk]:OnlineFeatures::`vector deleting destructor'

// FUNCTION: 0x0048D130 [thunk]:OnlineFeatures::`vector deleting destructor'

// FUNCTION: 0x0048D140 [thunk]:OnlineFeatures::`vector deleting destructor'

// FUNCTION: 0x0048D150 [thunk]:OnlineFeatures::`vector deleting destructor'

// FUNCTION: 0x0048D160 SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x0048D190 SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x0048D4B0 OnlineFeatures::RegisterClass

// FUNCTION: 0x0048D590 std::vector<OnlineRec84>::clear

// FUNCTION: 0x0048DCA0 std::deque<DADM::PacketBuffer*>::push_front

// FUNCTION: 0x0048DE90 ECBase::ECDynArray<OnlineRec84>::ECDynArray

// FUNCTION: 0x0048DEF0 ECBase::ECDynArray<OnlineFeatures::Achievement>::ECDynArray

// FUNCTION: 0x0048DF50 std::deque<DADM::PacketBuffer*>::_Insert<std::_Deque_const_iterator<DADM::PacketBuffer*> >

// FUNCTION: 0x0048E670 std::deque<DADM::PacketBuffer*>::insert<std::_Deque_const_iterator<DADM::PacketBuffer*> >

// FUNCTION: 0x0048E6D0 std::deque<DADM::PacketBuffer*>::deque

// FUNCTION: 0x0048E7D0
Online::TextTable::TextTable(const TextTable &other)
    : entries(other.entries), reserved0C(other.reserved0C), text(other.text)
{
}

// FUNCTION: 0x0048E840
DADM::DADM(const DADM &other)
    : documentsPath(other.documentsPath), state(other.state), offerResetRequested(other.offerResetRequested),
      isBusy(other.isBusy), heartBeatSocket(other.heartBeatSocket), address(other.address),
      addressLen(other.addressLen),
      controlSocket((memcpy(heartbeat, other.heartbeat, sizeof(heartbeat)), other.controlSocket)),
      pendingPacketSize((memcpy(recvBuffer, other.recvBuffer, sizeof(recvBuffer)), other.pendingPacketSize)),
      hasPendingPacketSize(other.hasPendingPacketSize), packet(other.packet),
      offerXmlRequestPending(other.offerXmlRequestPending), entitlementRefreshPending(other.entitlementRefreshPending),
      autoDownloadOffers(other.autoDownloadOffers), autoDownloadNewEntitlements(other.autoDownloadNewEntitlements),
      autoDownloadOldEntitlements(other.autoDownloadOldEntitlements), autoInstall(other.autoInstall),
      installPromptInGame(other.installPromptInGame), offersXmlLoaded(other.offersXmlLoaded),
      optionsChanged(other.optionsChanged), isConfigured(other.isConfigured),
      contentOperationFailed(other.contentOperationFailed), addInWarningShown(other.addInWarningShown),
      failureLimitReached(other.failureLimitReached), queue(other.queue), tcpPort(other.tcpPort),
      udpPort(other.udpPort), disconnectCount(other.disconnectCount), connectFailureCount(other.connectFailureCount),
      contentEntries(other.contentEntries), messages(other.messages), offers(other.offers)
{
}

// FUNCTION: 0x0048EA50 std::vector<Online::DatedRecord>::clear

// FUNCTION: 0x0048EC20 ECBase::ECDynArray<Online::DatedRecord>::ECDynArray

unsigned char g_enablePlasmaLogging;

// FUNCTION: 0x0048EC80 OnlineFeatures::OnlineFeatures

// FUNCTION: 0x0048F0F0 OnlineFeatures::`scalar deleting destructor'

// FUNCTION: 0x0048F190
inline OnlineFeatures *OnlineFeatures::Clone()
{
    return new OnlineFeatures(*this);
}

// the exe folds these trivial Fesl listener callbacks with Stub::NoOp / NoOp_4 / NoOp_8 / NoOp_12 / 0x0041D430
void OnlineFeatures::vf00(int, int)
{
}

void OnlineFeatures::vf08()
{
}

void OnlineFeatures::vf18(int)
{
}

void OnlineFeatures::vf34(int)
{
}

void OnlineFeatures::vf4C(Fesl::AccountInfo *)
{
}

void OnlineFeatures::vf50()
{
}

void OnlineFeatures::vf54(int)
{
}

void OnlineFeatures::OnOfferBanned(Offer *)
{
}

// folded in the exe with Stub::NoOp (0x005BDCF0)
void OnlineFeatures::RefreshEntitlements()
{
}

void OnlineFeatures::vf60(int, int, int)
{
}

void OnlineFeatures::vf64(int, int, int, int)
{
}

void OnlineFeatures::vf04(Fesl::AchievementAward *, int)
{
}

void OnlineFeatures::vf08(Fesl::AchievementAward *, int)
{
}

void OnlineFeatures::vf0C(Fesl::AchievementAward *, int)
{
}

void OnlineFeatures::vf10(Fesl::AchievementGrant *, int)
{
}

void OnlineFeatures::vf1C(Fesl::AchievementGroup *, int)
{
}

void OnlineFeatures::vf24(int)
{
}

void OnlineFeatures::vf30(Fesl::AchievementAwardList *, int, Fesl::AwardResultMapImpl<Fesl::AchievementAward> *)
{
}

void OnlineFeatures::vf34(Fesl::AchievementAwardList *, int, Fesl::AwardResultMapImpl<Fesl::AchievementAward> *)
{
}

// FUNCTION: 0x00ACE7C0 `dynamic initializer for 'DAT_00c2398c''
// FUNCTION: 0x00ACE7D0 `dynamic initializer for 'DAT_00c23990''
// FUNCTION: 0x00ACE7E0 `dynamic initializer for 'g_onlineFeatures''
// FUNCTION: 0x00ACE800 `dynamic initializer for 'ECBase::ECDynArray<OnlineRec24>::s_default''
// FUNCTION: 0x00ACE820 `dynamic initializer for 'ECBase::ECDynArray<AddInItem>::s_default''
// FUNCTION: 0x00ACE840 `dynamic initializer for 'ECBase::ECDynArray<OnlineRec84>::s_default''
OnlineRec84 ECBase::ECDynArray<OnlineRec84>::s_default;

// FUNCTION: 0x00ACE860 `dynamic initializer for 'ECBase::ECDynArray<OnlineFeatures::Achievement>::s_default''

// FUNCTION: 0x00ACE880 `dynamic initializer for 'ECBase::ECDynArray<AddInRecord>::s_default''

// FUNCTION: 0x00AD5520 `ReConnectMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''

// FUNCTION: 0x00AD5530 `dynamic atexit destructor for 'ECBase::ECDynArray<OnlineFeatures::Achievement>::s_default''

// FUNCTION: 0x00AD5540 `dynamic atexit destructor for 'ECBase::ECDynArray<OnlineRec24>::s_default''

// FUNCTION: 0x00AD5550 `dynamic atexit destructor for 'ECBase::ECDynArray<AddInRecord>::s_default''

// FUNCTION: 0x00AD5560 `dynamic atexit destructor for 'ECBase::ECDynArray<AddInItem>::s_default''

// FUNCTION: 0x00AD5570 `dynamic atexit destructor for 's_instance''

// FUNCTION: 0x00AD55C0 `dynamic atexit destructor for 'g_onlineFeatures''

// FUNCTION: 0x0048F200
OnlineFeatures::OnlineFeatures()
    : subscribeToNewsletter(0), addInChangesPending(0), isShutDown(0), loggedIn(false), loggingIn(false),
      connected(false), canCreateAccount(false), accountName(ECBase::ECString()), hasLoggedIn(false), isConnected(0),
      isLoggedIn(0), storeAvailable(0), loginOnConnect(0), accountCreationAvailable(0), connectAttempts(0),
      serverClosed(0), prcRebootFlag(0), textTable(ECBase::ECString()), queuedSceneIds(0), vec12C(0), awardsReceived(0),
      unlockedAchievementQueue(0), profileLoaded(0), pendingErfSources(0), vec6CE8(0), vec6CF8(0), httpManager(0),
      sessionSettings(0), offlineAchievementsInitialized(0), achievementRecords(0), achievementList(0)
{
    achievementsEnabled = 1;
    gameRecordsEnabled = 1;
    telemetryEnabled = 1;
    statsEnabled = 1;
    statsPacket = 0;
    p6D10 = 0;
    termsOfServicePacket = 0;
    lockerManager = new LockerManager();
    offerMgr = 0;
    contentManager = 0;
    prcGuiShared = 0;
    loggedIn.Set(false);
    loggingIn.Set(false);
    connected.Set(false);
    canCreateAccount.Set(false);
    hasLoggedIn.Set(false);
    connectPending = 0;
    createAccountOnConnect = 0;
    g_enablePlasmaLogging = 0;
    profileFile = 0;
    textTable.entries[0].Assign(L"https://biostore.bioware.com/dao_prc/1.0");
    textTable.entries[1] = ECBase::ECString(1L, 0);
    textTable.entries[2].Assign(L"https://biostore.bioware.com/dao_prc/1.0/balance.php");
    textTable.entries[3].Assign(L"https://biostore.bioware.com/dao_prc/1.0/purchase.php");
    textTable.entries[4].Assign(L"https://biostore.bioware.com/dao_prc/1.0/getEntitlements.php");
    textTable.entries[5].Assign(L"https://biostore.bioware.com/dao_prc/1.0/cms_activation.php");
    textTable.entries[6].Assign(L"https://biostore.bioware.com/dao_prc/1.0/offers.php");
    textTable.entries[7].Assign(L"https://biostore.bioware.com/dao_prc/1.0/newsletter.php");
    textTable.entries[8].Assign(L"http://biostore.bioware.com/serverStatus.php");
    gameSku.Assign(L"");
}

// VC8 emits the covariant return thunk for the MessageReceiver vftable.
// FUNCTION: 0x0048F710 OnlineFeatures::Clone
