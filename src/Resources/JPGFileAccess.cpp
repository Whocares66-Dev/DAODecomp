// The original translation unit of the object 0x004E29C0..0x004E37B0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "ECFileAccess/JPGFileAccess.h"
#include <windows.h>
#include "ECFileAccess/FileAccess.h"
#include "ECFileAccess/ImageTextInfo.h"
#include <string.h>
#include "ECBase/ECDynArray.h"
#include "CClientOptions.h"
#include "EclipseGame.h"
#include "LockerUploadRequest.h"
#include "LocString.h"
#include "OnlineFeatures.h"

template <> std::vector<ECBase::ECString>::~vector();

#pragma intrinsic(memcmp)

struct ImageTextIterator
{
    std::map<ECBase::ECString, ECBase::ECString>::const_iterator it;
    bool valid;
    __forceinline ImageTextIterator() : it()
    {
    }
};

static __forceinline bool BeginInfo(const ECFileAccess::ImageTextInfo *info, ImageTextIterator &iter)
{
    if (info->map.size() != 0)
    {
        iter.it = info->map.begin();
        iter.valid = true;
        return true;
    }
    return false;
}

static __forceinline const ECBase::ECString &GetKey(const ECFileAccess::ImageTextInfo *info,
                                                    const ImageTextIterator &iter)
{
    return iter.valid ? iter.it->first : info->name;
}

static __forceinline const ECBase::ECString &GetValue(const ECFileAccess::ImageTextInfo *info,
                                                      const ImageTextIterator &iter)
{
    return iter.valid ? iter.it->second : info->defaultValue;
}

static __forceinline void NextInfo(const ECFileAccess::ImageTextInfo *info, ImageTextIterator &iter)
{
    if (iter.valid)
    {
        ++iter.it;
        if (iter.it == info->map.end())
            iter.valid = false;
    }
}

extern unsigned char DAT_00bf4a84;

extern unsigned char DAT_00bf4a85;

extern int DAT_00bf4a9a;

extern int DAT_00bf4aaa;

extern int DAT_00bf4ab8;

extern int DAT_00bf4abc;

extern unsigned char DAT_00af0460;

extern unsigned int DAT_00af10c0, DAT_00af10c4, DAT_00af10c8, DAT_00af10cc, DAT_00af10d0;

extern unsigned char DAT_00bf4ab2;

namespace ECResMan
{
class ErfSource;

}

template <> inline ECBase::ECDynArray<unsigned int>::~ECDynArray()
{
}

template <> inline ECBase::ECDynArray<int>::~ECDynArray()
{
}

template <> inline ECBase::ECDynArray<ECResMan::ErfSource *>::~ECDynArray()
{
}

#include "OfferManager.h"
#include "ContentManager.h"
#include "LockerManager.h"
#include "HttpManager.h"
#include "Online/HttpRequest.h"
#include "GUI/GUICommunityFeatures.h"
#include "Gff4/BlockRef.h"
#include "Gff4/RootedFile.h"
#include "Gff4/Template.h"
#include "CClientExoApp.h"
#include "GUI/DragonAgeGUISystem.h"
#include "GUI/GUILogin.h"
#include "GUI/GUIScene.h"
#include "GameModeController.h"
#include "AddInsManager.h"
#include "ModuleResourceManager.h"
#include "C2DASource.h"
#include "CRules.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "SoundManager.h"
#include "Fesl/FeslUnknown_0043AED0.h"
#include "Fesl/Allocator.h"
#include "Fesl/FeslDate.h"
#include "Fesl/FeslUnknown_00431350.h"
#include "Fesl/FeslUnknown_0041E4B0.h"
#include "ServiceHubImpl.h"
#include "ECFileAccess/Aliases.h"
#include "ECResMan/ErfSource.h"
#include "EngineServices.h"
#include "ECLog.h"
#include "PopupData.h"
#include "Stub.h"
#include "ReConnectMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include <algorithm>
#include <intrin.h>
#include <new>
#include <psapi.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <wininet.h>
#include "Game/ScriptConstants.h"
#include "Gff4/FieldIds.h"

extern CClientExoApp *g_clientExoApp;

extern CClientOptions *g_ClientOptions;

extern CRules *g_rules;

extern AddInsManager g_addInsManager;

extern ECBase::ECString g_emptyString;

extern const char *g_localeCodes[24];

extern int DAT_00AF0440;

extern int DAT_00AF0454;

ServiceHubImpl *FUN_0041E250();

#include "Fesl/FeslUnknown_00431810.h"

void FUN_00427E20();

void FUN_0042EBD0();

namespace DirtySDK
{
void LockerApiAbort(int p);

}

namespace DateTimeLocalization
{
void __cdecl FormatDate(unsigned __int64 time, void *outString);

}

// Explicit out-of-line specializations proven in the exe.
template <> void *ECBase::ECDynArray<OnlineFeatures::Achievement>::At(unsigned int n);

template <> void *ECBase::ECDynArray<int>::At(unsigned int n);

template <> void *ECBase::ECDynArray<AddInRecord>::At(unsigned int n);

template <> void std::vector<OnlineFeatures::Achievement>::resize(unsigned int);

namespace std
{
template <> void vector<unsigned int>::push_back(const unsigned int &value);

template <> void vector<int>::push_back(const int &value);

template <> void vector<OnlineRec84>::push_back(const OnlineRec84 &value);

template <> void vector<OnlineFeatures::Achievement *>::push_back(OnlineFeatures::Achievement *const &value);

template <> void vector<unsigned int>::_Tidy();

template <> void vector<int>::_Tidy() throw();

template <> void vector<ECResMan::ErfSource *>::_Tidy() throw();

template <> void vector<OnlineRec84>::_Tidy() throw();

template <> void vector<DADM::ContentEntry *>::_Tidy();

template <> void vector<DADM::MessageEntry *>::_Tidy();

template <> void vector<DADM::OfferEntry *>::_Tidy();

template <> vector<Online::DatedRecord>::~vector();

template <> vector<OnlineFeatures::Achievement>::~vector();

template <> deque<unsigned int>::~deque();

} // namespace std

template <> inline ECBase::ECDynArray<OnlineRec84>::~ECDynArray()
{
}

template <> inline ECBase::ECDynArray<Online::DatedRecord>::~ECDynArray()
{
}

template <> inline ECBase::ECDynArray<OnlineFeatures::Achievement>::~ECDynArray()
{
}

template <> inline ECBase::ECDynArray<DADM::ContentEntry *>::~ECDynArray()
{
}

template <> inline ECBase::ECDynArray<DADM::MessageEntry *>::~ECDynArray()
{
}

template <> inline ECBase::ECDynArray<DADM::OfferEntry *>::~ECDynArray()
{
}

template <> ECBase::ECDynArray<unsigned int>::ECDynArray(const ECBase::ECDynArray<unsigned int> &);

template <> ECBase::ECDynArray<int>::ECDynArray(const ECBase::ECDynArray<int> &);

template <> ECBase::ECDynArray<ECResMan::ErfSource *>::ECDynArray(const ECBase::ECDynArray<ECResMan::ErfSource *> &);

template <> ECBase::ECDynArray<OnlineRec84>::ECDynArray(const ECBase::ECDynArray<OnlineRec84> &);

template <> ECBase::ECDynArray<Online::DatedRecord>::ECDynArray(const ECBase::ECDynArray<Online::DatedRecord> &);

template <>
ECBase::ECDynArray<OnlineFeatures::Achievement>::ECDynArray(const ECBase::ECDynArray<OnlineFeatures::Achievement> &);

namespace
{
enum OnlineSceneId
{
    OnlineSceneTermsOfService = 0x35,
    OnlineSceneAchievementUnlocked = 0x37,
    OnlineSceneCommunityFeatures = 0x38,
};

enum LoginState
{
    LoginStateSuccess = 1,
    LoginStateConnectionUnavailable = 7,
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

// Fesl service interfaces used through virtual slots in OnlineFeatures.
class FeslConnectTarget
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18(void *arg);
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void BeginAccountCreation();
    virtual void vf3C();
    virtual void vf40();
    virtual void AcceptTermsOfService(bool accepted);
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54(void *out);
    virtual void vf58();
    virtual void vf5C();
    virtual void Log(int level, const char *msg);
    virtual void vf64();
    virtual const char *GetToken();
};

class FeslRecordTarget
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual __int64 vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18(void *bytes, unsigned int count);
    virtual unsigned int vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual FeslRecordTarget *vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual FeslRecordTarget *vf3C();
    virtual FeslRecordTarget *vf40();
    virtual void vf44();
    virtual FeslRecordTarget *vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54(void *flags, void *data, int count);
};

struct FeslRecordLocal
{
    FeslRecordLocal();
    __int64 value;
    int flag;
};

class FeslTextInit
{
  public:
    char buf[0x40];
    FeslTextInit(char *s);
};

class FeslPersonaOut
{
  public:
    int pad0[3];
    ~FeslPersonaOut();
};

class FeslPersonaSource
{
  public:
    virtual void vf00();
    virtual char *vf04(int a, int b, int c, int d);
};

class FeslTosResponse
{
  public:
    char pad0[0xC];
    char *body;
    unsigned char FUN_0041FDE0(const char *name, char *out, int size);
};

class FeslAwardObject
{
  public:
    virtual void vf00();
    virtual const char *GetName();
};

class FeslOptionTarget
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08(unsigned char v);
};

static __forceinline void ReportLoginError(int *codeBits, OnlineFeatures *self)
{
    int error = reinterpret_cast<int>(codeBits);
    if (g_clientExoApp != 0)
    {
        IGUISystem *gs = g_clientExoApp->guiSystem;
        if (gs != 0)
        {
            GUI::GUILogin *login = static_cast<GUI::GUILogin *>(gs->Scene(ScriptConst::GUI_LOGIN));
            if (login != 0)
            {
                login->ShowErrorResult(error, 0, 0);
            }
        }
    }
    ECBase::ECString text = self->GetFeslErrorText(error, 0, 0);
}

static __forceinline OnlineFeatures::Achievement *AchievementAtInline(
    ECBase::ECDynArray<OnlineFeatures::Achievement> &arr, unsigned int i)
{
    if (!arr.RawFirst() || !(i < arr.InlineSize()))
        return &ECBase::ECDynArray<OnlineFeatures::Achievement>::s_default;
    OnlineFeatures::Achievement *volatile *p = &arr.RawFirstRef();
    return &(*p)[i];
}

static __forceinline OnlineFeatures::Achievement &AchievementAtBarrier(
    ECBase::ECDynArray<OnlineFeatures::Achievement> &arr, const unsigned int &i)
{
    if (!arr.RawFirst() || i >= arr.InlineSize())
        return ECBase::ECDynArray<OnlineFeatures::Achievement>::s_default;
    _ReadWriteBarrier();
    return arr.RawFirst()[i];
}

static __forceinline AddInRecord &UncheckedRecord(ECBase::ECDynArray<AddInRecord> &arr, unsigned int i)
{
    if (!arr.RawFirst() || i >= arr.InlineSize())
        return ECBase::ECDynArray<AddInRecord>::s_default;
    AddInRecord *volatile *p = &arr.RawFirstRef();
    return (*p)[i];
}

class ProfileFieldText
{
  public:
    __forceinline ProfileFieldText(const wchar_t *value)
    {
        get().ECString::ECString(value);
    }
    __forceinline ~ProfileFieldText() throw()
    {
        get().~ECString();
    }
    __forceinline ECBase::ECString &get()
    {
        return *reinterpret_cast<ECBase::ECString *>(storage);
    }

  private:
    unsigned storage[sizeof(ECBase::ECString) / sizeof(unsigned)];
};

class WriteStringField
{
  public:
    ProfileFieldText text;
    __forceinline WriteStringField(Gff4::BlockRef &block, unsigned int id) : text(L"")
    {
        block.SetStringById(id, &text.get());
    }
};

class WriteEmptyFields
{
  public:
    __forceinline WriteEmptyFields(Gff4::BlockRef &rec) : field(WriteFirst(rec), Gff4::FieldId::SaveprofileContentUser)
    {
    }

  private:
    WriteStringField field;
    __forceinline Gff4::BlockRef &WriteFirst(Gff4::BlockRef &rec)
    {
        field.WriteStringField::WriteStringField(rec, Gff4::FieldId::SaveprofileContentToken);
        field.~WriteStringField();
        return rec;
    }
};

} // namespace

inline Messages::Private::MessageHandler::MessageHandler()
{
}

typedef Messages::Private::MemberFunctionMessageHandler<OnlineFeatures, ReConnectMessage,
                                                        &OnlineFeatures::HandleMessage>
    ReConnectHandler;

static __forceinline ReConnectHandler *ConstructReConnectHandler(void *storage,
                                                                 bool (OnlineFeatures::*fn)(const ReConnectMessage &))
{
    ReConnectHandler *h = new (storage) ReConnectHandler();
    typedef bool (OnlineFeatures::*Callback)(const ReConnectMessage &);
    *reinterpret_cast<Callback *>(&h->handlerFn) = fn;
    return h;
}

// FUNCTION: 0x004E29C0
void ECFileAccess::JPGFileAccess::PatchExifTemplate(int arg)
{
    unsigned int v = (unsigned int)(arg + 0x60);
    DAT_00bf4a84 = (unsigned char)(v >> 8);
    DAT_00bf4a85 = (unsigned char)v;
    DAT_00bf4a9a = 0x14;
    DAT_00bf4aaa = 0x3a;
    DAT_00bf4ab8 = arg + 8;
    DAT_00bf4abc = 0x4c;
}

// FUNCTION: 0x004E2A10
bool ECFileAccess::JPGFileAccess::ReadExifSoftwareTag(void *p, unsigned int a, unsigned int b)
{
    isDragonAgeImage = 0;
    if (memcmp(reinterpret_cast<char *>(p) + a, "Dragon Age: Origins", b) == 0)
        isDragonAgeImage = 1;
    return isDragonAgeImage;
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

struct FeslErrorEntry
{
    const char *name;
    int reason;
    const char *GetName() const
    {
        return name;
    }
    int GetReason() const
    {
        return reason;
    }
};

} // namespace

static __forceinline void ReplaceAllStr(ECBase::ECString &s, const ECBase::ECString &from, const ECBase::ECString &to)
{
    s.ReplaceAll(const_cast<ECBase::ECString *>(&from), const_cast<ECBase::ECString *>(&to));
}

namespace
{
class FeslAsyncRequest
{
  public:
    void FUN_00433700(void *a, OnlineFeatures *self, void (OnlineFeatures::*cb)(void *, int), int b, int timeout);
    void FUN_00433700(void *a, OnlineFeatures *self, void (OnlineFeatures::*cb)(void *, void *), int b, int timeout);
};

class FeslServiceRoot
{
  public:
    virtual FeslAsyncRequest *vf00();
    virtual FeslServiceRoot *vf04();
    virtual __int64 vf08();
    virtual FeslServiceRoot *vf0C();
    virtual void vf10(void *p, void *a, void *b, int c, int d, int e);
    virtual void vf14(char *buf, unsigned int n);
    virtual void vf18();
    virtual FeslServiceRoot *vf1C();
    virtual Fesl::FeslDateTime *vf20();
    virtual FeslServiceRoot *vf24();
    virtual FeslServiceRoot *vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual FeslServiceRoot *vf3C();
    virtual FeslServiceRoot *vf40();
    virtual void vf44();
    virtual FeslServiceRoot *vf48();
};

class FeslTosService
{
  public:
    virtual FeslAsyncRequest *vf00();
    virtual FeslTosService *vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c(void *a, const char *b);
};

class FeslAchItem
{
  public:
    virtual void v0();
    virtual void v4();
    virtual void v8();
    virtual void vC();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual unsigned char v1C();
    virtual Fesl::FeslDateTime *v20();
};

class FeslAchList
{
  public:
    virtual void v0();
    virtual void v4();
    virtual FeslAchItem *v8(const char *);
};

class FeslAchCategory
{
  public:
    virtual void v0();
    virtual void v4();
    virtual void v8();
    virtual FeslAchList *vC();
};

class FeslAchManager
{
  public:
    virtual void v0();
    virtual void v4(void *listener);
    virtual void v8(void *listener);
    virtual void vC();
    virtual void v10();
    virtual void v14(char *buf, unsigned int len);
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void *v24();
    virtual FeslAchCategory *v28(const char *);
};

class FeslAwardCategoryList
{
  public:
    virtual void vf00();
    virtual int vf04();
    virtual void vf08();
    virtual void *vf0C(int index);
};

class FeslAwardCategoryHolder
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void *vf0C();
};

struct FeslPersonaBuffer
{
    char data[0x3f];
    char unk3F;
    int unk40, unk44;
    char unk48;
    void *FUN_00432360(const char *, char, int, int);
    void FUN_004323B0();
    __forceinline FeslPersonaBuffer(const char *text)
    {
        FUN_00432360(text, 1, 0, 0);
    }
    __forceinline ~FeslPersonaBuffer()
    {
        FUN_004323B0();
    }
};

class FeslPersonaManager
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40(const char *);
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C(const char *);
    virtual void vf50(const char *, const char *, bool);
    virtual void vf54(FeslPersonaBuffer *);
    virtual void vf58(void *);
    virtual void vf5C();
    virtual void vf60(int, const char *);
};

class FeslCountryList
{
  public:
    virtual int GetCount();
    virtual void *GetEntry(int index);
};

class FeslPersonaList
{
  public:
    virtual int vf00();
    virtual void *vf04(int);
};

class FeslAwardEntry
{
  public:
    virtual void vf00();
    virtual const char *GetName();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual bool IsOffline();
    virtual int GetValue();
    virtual unsigned char GetCountOf();
};

class FeslAwardList
{
  public:
    virtual void vf00();
    virtual int GetCount();
    virtual void vf08();
    virtual FeslAwardEntry *GetAt(int);
};

class FeslDefEntry
{
  public:
    void FUN_00437540(const char *source);
    char value[0x44];
};

class FeslTextOwner
{
  public:
    void SetText(const char *s);
};

class FeslAchievementSink
{
  public:
    virtual void vf00(void *list, int count);
};

class FeslCleanupBlob
{
  public:
    void FUN_004244C0();
};

class FeslShutdownEngine
{
  public:
    virtual void v00();
    virtual void Release(void *who);
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void Log(int level, const char *text);
};

struct GameRecordHalf
{
    int w[16];
};

struct GameRecordBlob
{
    char pad[4];
    GameRecordHalf lo;
    GameRecordHalf hi;
    int tail;
    void FUN_004230A0(void *response);
};

static __forceinline void CopyNarrowText(char *dst, const char *src)
{
    char c;
    do
    {
        c = *src++;
        *dst++ = c;
    } while (c);
}

struct InlineNarrowReturn
{
    char storage[sizeof(ECBase::PoolCharString)];
    __forceinline ~InlineNarrowReturn()
    {
        ECBase::PoolCharString &text = *reinterpret_cast<ECBase::PoolCharString *>(storage);
        if (text.capacity() >= 16)
        {
            ::operator delete(const_cast<char *>(text.c_str()));
        }
    }
};

struct NoThrowPlace
{
    char c;
};

} // namespace

__forceinline void *operator new(size_t, NoThrowPlace *storage) throw()
{
    return storage;
}

namespace
{
#pragma warning(push)
#pragma warning(disable : 4291)

struct TelemetryString
{
    char storage[sizeof(ECBase::ECString)];
    __forceinline ECBase::ECString *get() const
    {
        return reinterpret_cast<ECBase::ECString *>(const_cast<char *>(storage));
    }
    __forceinline TelemetryString()
    {
        new (reinterpret_cast<NoThrowPlace *>(storage)) ECBase::ECString();
    }
    __forceinline TelemetryString(const wchar_t *s)
    {
        new (reinterpret_cast<NoThrowPlace *>(storage)) ECBase::ECString(s);
    }
    __forceinline TelemetryString(int (*f)())
    {
        new (reinterpret_cast<NoThrowPlace *>(storage)) ECBase::ECString((long)((Stub *)f())->GetDword_0x0(), 0);
    }
    __forceinline TelemetryString(long n, const wchar_t *fmt)
    {
        new (reinterpret_cast<NoThrowPlace *>(storage)) ECBase::ECString(n, fmt);
    }
    __forceinline TelemetryString(unsigned long n, const wchar_t *fmt)
    {
        new (reinterpret_cast<NoThrowPlace *>(storage)) ECBase::ECString(n, fmt);
    }
    __forceinline TelemetryString(double n, const wchar_t *fmt)
    {
        new (reinterpret_cast<NoThrowPlace *>(storage)) ECBase::ECString(n, fmt);
    }
    __forceinline ~TelemetryString()
    {
        get()->~ECString();
    }
};

#pragma warning(pop)

struct AchievementLess
{
    bool operator()(OnlineFeatures::Achievement *a, OnlineFeatures::Achievement *b) const
    {
        const int left = static_cast<int>(a->unk120);
        const int right = static_cast<int>(b->unk120);
        return left < right || (left == right && a->unk3C < b->unk3C);
    }
};

} // namespace

#pragma auto_inline(off)
#pragma auto_inline(on)
#pragma inline_depth(0)
#pragma inline_depth(8)
#ifdef DeleteFile
#undef DeleteFile
#endif

extern unsigned int DAT_00AF0444;

extern unsigned int DAT_00AF0458;

namespace ECFileAccess
{
bool __cdecl DeleteFile(ECBase::ECString *path);

}

namespace Gff4
{
struct FileArgument
{
    Gff4::RootedFile *file;
};

int __fastcall DefineSaveprofileProfileStruct(OnlineFeatures *context, FileArgument file);

int __fastcall DefineSaveprofileAddinStruct(OnlineFeatures *context, FileArgument file);

int __fastcall DefineSaveprofileOfferStruct(OnlineFeatures *context, FileArgument file);

static __forceinline void AddProfileTemplateField(Template &t, unsigned int id, unsigned int type)
{
    typedef void (Template::*DeclaredMethod)(unsigned int, FieldType);
    typedef void (Template::*TypeWordMethod)(unsigned int, TypeWord);
    DeclaredMethod method = &Template::AddField;
    (t.*reinterpret_cast<TypeWordMethod>(method))(id, TypeWord(type));
}

} // namespace Gff4

namespace
{
typedef void(__thiscall *CreateAccountCallback)(void *, Fesl::FeslUnknown_00431350 *, bool);

class FeslLogoutTarget
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C(const char *);
    virtual void vf50(const char *, const char *, bool);
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60(int level, const char *msg);
};

} // namespace

extern unsigned char DAT_00C23980;

// FUNCTION: 0x004E2AC0
int OnlineFeatures::QueueLockerUpload(LockerUploadRequest req)
{
    if (storeAvailable != 0 && lockerManager != 0)
    {
        return lockerManager->QueueUpload(req);
    }
    return -1;
}

#include "Fesl/FeslStatService.h"
#include "ATL/CW2AEX.h"

// From src/Online/0x0047FA60_OnlineFeatures_OnStatisticReceived.cpp
struct FeslStatData
{
    char name[64];
    float value;
    char text[256];
};

class FeslStatIter
{
  public:
    FeslStatIter *FUN_004233C0(void *result);
    unsigned char FUN_004288E0(FeslStatData &data);

    void *field;
    int value;
    int unk8;
};

#include "Fesl/FeslUnknown_0041F450.h"
#include "Fesl/FeslUnknown_0041F960.h"
#include "Fesl/FeslUnknown_00432220.h"
#include "Fesl/FrameworkParameters.h"
#include "Fesl/FeslUnknown_00437600.h"
#include "Fesl/FeslUnknown_00431180.h"
#include "Fesl/LegacyCommand.h"
#include "TransactorImpl.h"
#include "PRCGUIShared.h"
#include "SmartData/TokenManager.h"
#include "Messages/MessageFactoryRegistry.h"
#include "IniFile.h"
#include "Fesl/Debug.h"
#include "Fesl/TitleParameters.h"

using ECBase::ECString;

void *__cdecl FUN_00A084C0(unsigned, const char *, int);

void __cdecl FUN_00A084D0(void *, int);

void __cdecl FUN_0042C040(Fesl::Allocator::AllocFn, Fesl::Allocator::FreeFn);

void FUN_0042C2D0();

Fesl::TitleParameters *FUN_0042ECA0(const char *, const char *, const char *, int, long);

extern ECString g_emptyString;

extern Fesl::LegacyCommand DAT_00BF19E4;

int FUN_004310B0(Fesl::TitleParameters *);

static __forceinline Fesl::FeslUnknown_0041F450 *Registrar(Fesl::TitleParameters *title)
{
    return static_cast<Fesl::FeslUnknown_0041F450 *>(title->GetSubobject1D8());
}

static __forceinline Fesl::FrameworkParameters *Framework(Fesl::TitleParameters *title)
{
    return static_cast<Fesl::FrameworkParameters *>(title->GetFrameworkParameters());
}

static __forceinline Fesl::FeslUnknown_00431180 *SummaryService()
{
    return static_cast<Fesl::FeslUnknown_00431180 *>(FUN_0041E250()->GetService10());
}

static __forceinline TransactorImpl *SummaryTransactor()
{
    return reinterpret_cast<TransactorImpl *>(SummaryService()->vf00());
}

static void IgnoreFlush()
{
}

template <> void MessageFactoryRegistry::RegisterText<ReConnectMessage>(const ECString &);

// The section owns a list whose fallback is passed to its constructor by value.
template <> inline ListDefault::pair() : first(), second(ECString())
{
}

inline IniFile::IniFile() : sections(ListDefault())
{
}

inline IniFile::~IniFile()
{
    Clear();
}

// FUNCTION: 0x004E2B70
void ECFileAccess::JPGFileAccess::SerializeScreenshotInfo(const ImageTextInfo *info, ECBase::ECString *out)
{
    ImageTextIterator iter;
    *out = "";
    if (BeginInfo(info, iter))
    {
        while (iter.valid)
        {
            const ECBase::ECString &value = GetValue(info, iter);
            if (value.length() != 0)
            {
                out->append(((GetKey(info, iter) + L"^") + value) + L"~");
            }
            NextInfo(info, iter);
        }
    }
}

// FUNCTION: 0x004E2D30
bool ECFileAccess::JPGFileAccess::WriteExif(const ImageTextInfo *arg)
{
    const ImageTextInfo *a = arg;
    if (handle == (HANDLE)-1)
    {
        return false;
    }
    ECBase::ECString info;
    SerializeScreenshotInfo(a, &info);
    unsigned int sz = info.size() * 2;
    PatchExifTemplate(sz);
    unsigned int fileSize = Size();
    unsigned int writeLen = fileSize;
    unsigned char *buffer;
    Seek(DAT_00af0460, 0, 0);
    unsigned char flag = isDragonAgeImage;
    if (flag == 0)
    {
        buffer = (unsigned char *)::operator new(fileSize + sz + 0x5e);
        Read(buffer + sz + 0x5e, fileSize, 1);
    }
    else
    {
        unsigned char hdr[6];
        Read(hdr, 6, 1);
        unsigned short len = (unsigned short)((unsigned short)(hdr[4] << 8) + hdr[5]);
        fileSize = fileSize - len;
        buffer = (unsigned char *)::operator new(fileSize + sz + 0x60);
        __int64 distance = (int)len;
        Seek(DAT_00af0460, (long)distance, (long)((unsigned __int64)distance >> 32));
        Read(buffer + sz + 0x60, fileSize, 1);
        writeLen = fileSize + 2;
    }
    memcpy(buffer, s_exifTemplate, 0x32);

    *(unsigned int *)(buffer + 0x32) = DAT_00af10c0;
    *(unsigned int *)(buffer + 0x36) = DAT_00af10c4;
    *(unsigned int *)(buffer + 0x3a) = DAT_00af10c8;
    *(unsigned int *)(buffer + 0x3e) = DAT_00af10cc;
    *(unsigned int *)(buffer + 0x42) = DAT_00af10d0;
    memcpy(buffer + 0x46, &DAT_00bf4ab2, 0x1a);

    const void *src = info.c_str();
    memcpy(buffer + 0x60, src, sz);
    Seek(DAT_00af0460, 0, 0);
    Write(buffer, writeLen + 0x5e + sz, 1);
    ::operator delete(buffer);
    return true;
}

// FUNCTION: 0x004E2F30
void ECFileAccess::JPGFileAccess::WriteExifIfAny(ImageTextInfo *arg)
{
    if (arg != 0)
    {
        WriteExif(arg);
    }
}

typedef WStringMap<ECBase::ECString> ImageTextMap;

typedef ImageTextMap::Map::_Mybase ImageTextTree;

template <> ImageTextTree::_Nodeptr ImageTextTree::_Lbound(const key_type &key) const;

// FUNCTION: 0x004E2F50 std::_Tree<ECBase::ECString>::find
template ImageTextTree::iterator ImageTextTree::find(const key_type &key);

template <> inline __declspec(noinline) bool SmartData::Attribute<bool>::Get() throw()
{
    return this->value;
}

// The image-text lookup adds a found flag to the checked tree iterator.
// FUNCTION: 0x004E2FD0 WStringMap<ECBase::ECString>::Find
template ImageTextMap::FindResult ImageTextMap::Find(const ECBase::ECString &key);

static __forceinline ImageTextMap::FindResult CopyImageTextLookup(const ImageTextMap::FindResult &other, bool &found)
{
    const ImageTextMap::FindResult::ImageTextLookupIterator position = other.it;
    found = other.found;
    return ImageTextMap::FindResult(position, found);
}

static __forceinline void UploadScreenshot(const ECBase::ECString &name, int kind)
{
    LockerUploadRequest request;
    request.fileName = name;
    request.description.Assign(L"Screenshot");
    request.resourceType = 0xce9;
    request.category = kind;
    request.directory.Assign(L"");
    request.overwrite = 1;
    request.silent = 1;
    EclipseGame::Get()->GetOnlineFeatures()->QueueLockerUpload(request);
}

// FUNCTION: 0x004E3030
void ECFileAccess::JPGFileAccess::PostScreenshotToOnlineFeatures(ImageTextInfo *info)
{
    if (!g_ClientOptions || !info || !g_ClientOptions->autoUploadScreenshot.Get() || !EclipseGame::Get())
        return;

    bool found;
    ImageTextMap::FindResult result = CopyImageTextLookup(info->Find(L"Type"), found);
    if (!found)
        return;

    ECBase::ECString &type = info->GetFoundValue(result);
    int kind;
    bool firstMatch = (type == *LocString(0x61bbc).GetText());
    if (firstMatch)
    {
        kind = 5;
    }
    else
    {
        bool secondMatch = (type == *LocString(0x61bbb).GetText());
        if (!secondMatch)
            return;
        kind = 6;
    }
    UploadScreenshot(name, kind);
}

// FUNCTION: 0x004E3280
void ECFileAccess::JPGFileAccess::ParseScreenshotInfo(ECBase::ECString *text)
{
    imageText.map.clear();

    ECBase::ECDynArray<ECBase::ECString> records(0);
    text->Split(L"~", &records);
    if (records.size() < 2)
    {
        records.Clear(false);
        text->Split(L"\x00a7", &records);
    }

    ECBase::ECDynArray<ECBase::ECString> fields(0);
    for (unsigned int i = 0; i < records.size(); ++i)
    {
        records[i].Split(L"^", &fields);
        if (fields.size() != 2)
        {
            fields.Clear(false);
            records[i].Split(L"\x00ab", &fields);
        }
        if (fields.size() > 1)
        {
            imageText.map[fields[0]] = fields[1];
        }
        fields.Clear(false);
    }
}

// FUNCTION: 0x004E34C0
bool ECFileAccess::JPGFileAccess::ReadExifMakerNote(void *p, unsigned int a, unsigned int b)
{
    char *src = (char *)p + a;
    if (strcmp(src, "UNICODE") != 0)
        return false;
    unsigned int offset = a + b;
    unsigned short saved = *(unsigned short *)(reinterpret_cast<char *>(p) + offset);
    *(unsigned short *)(reinterpret_cast<char *>(p) + offset) = 0;
    ECBase::ECString s((wchar_t *)(src + 8));
    *(unsigned short *)(reinterpret_cast<char *>(p) + offset) = saved;
    ParseScreenshotInfo(&s);
    return true;
}

// FUNCTION: 0x004E3590
bool ECFileAccess::JPGFileAccess::ReadExifIfd(void *p, int offset)
{
    char *base = (char *)p;
    bool ok = true;
    unsigned short raw = *(unsigned short *)(base + offset);
    unsigned char *entry = (unsigned char *)(base + offset + 2);
    if (raw > 0)
    {
        unsigned int count = raw;
        do
        {
            unsigned int tag = *(unsigned short *)entry;
            bool r;
            switch (tag)
            {
            case 0x131:
                r = ReadExifSoftwareTag(p, *(unsigned int *)(entry + 8), *(unsigned int *)(entry + 4));
                break;
            case 0x8769:
                r = ReadExifIfd(p, *(int *)(entry + 8));
                break;
            case 0x927c:
                r = ReadExifMakerNote(p, *(unsigned int *)(entry + 8), *(unsigned int *)(entry + 4));
                break;
            default:
                entry += 12;
                continue;
            }
            ok = ok & r;
            entry += 12;
        } while (--count != 0);
    }
    return ok;
}

// FUNCTION: 0x004E3620
bool ECFileAccess::JPGFileAccess::ReadExifBlock(unsigned int size)
{
    bool result = false;
    short *p = (short *)::operator new(size);
    if (p != 0)
    {
        Read(p, size, 1);
        result = false;
        if (*p == 0x4949)
        {
            result = ReadExifIfd(p, 8);
        }
        ::operator delete(p);
    }
    return result;
}

// FUNCTION: 0x004E3670
bool ECFileAccess::JPGFileAccess::ReadExif()
{
    unsigned char buf[12];
    Seek(DAT_00af0460, 0, 0);
    Read(buf, 0xc, 1);
    if (*(int *)&buf[0] == (int)0xe1ffd8ff && *(int *)&buf[6] == 0x66697845)
    {
        unsigned int len = (unsigned int)buf[4] * 0x100 + (unsigned int)buf[5] - 8;
        return ReadExifBlock(len);
    }
    return false;
}

// FUNCTION: 0x004E3700
ECFileAccess::JPGFileAccess::JPGFileAccess(void *path, void *b, void *c, void *d)
    : FileAccess(*(ECBase::ECString *)path, (unsigned int)b, (unsigned int)c, (int)d), isDragonAgeImage(0),
      imageText(ECBase::ECString())
{
    name = *(ECBase::ECString *)path;
    ReadExif();
}
