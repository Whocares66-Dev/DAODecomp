#pragma once
#include "NoWinClassMacros.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Fesl/ConnectionListener.h"
#include "Fesl/AchievementManagerParameters.h"
#include "Fesl/AchievementManagerListener.h"
#include "FeslText.h"
#include "SmartData/SmartObject.h"
#include "SmartData/Attribute.h"
#include "Online/TextTable.h"
#include "Online/DatedRecord.h"
#include "DADM.h"
#include "NoWinClassMacros.h"
#include <stddef.h>
namespace Fesl
{
class TxnPacket;
}
namespace Fesl
{
class SessionSettings;
}
namespace Fesl
{
class CountryTable;
class TextList;
} // namespace Fesl
namespace Fesl
{
class TextListInterface;
}

class Offer;
class OfferManager;
class ContentManager;
class LockerManager;
class HttpManager;
class LockerUploadRequest;
class ReConnectMessage;
namespace ECFileAccess
{
class FileAccess;
}
namespace ECResMan
{
class ErfSource;
}
namespace Gff4
{
class BlockRef;
class RootedFile;
class Template;
} // namespace Gff4

// One queued game record in OnlineFeatures::vec6CE8 (0x84 bytes).
struct OnlineRec84
{
    FeslText sessionId; // +0x00
    FeslText gameId;    // +0x40
    int state;          // +0x80
};

// One entry in OnlineFeatures::definitions (0x44 bytes; 400 * 0x44 = 0x6A40).
struct OnlineAchievementDefEntry : public Fesl::AchievementManagerParameters::OfflineAwardId
{
    OnlineAchievementDefEntry()
    {
        id[0] = 0;
        xboxId = -1;
        group[0] = 0;
    }
};

struct OnlineAchievementDefTable
{
    OnlineAchievementDefEntry entries[400];
};

class OnlineFeatures : public Fesl::ConnectionListener,
                       public Fesl::AchievementManagerListener,
                       public SmartData::SmartObject
{
  public:
    // Nested achievement record (0x124 bytes; ctors 0x00474290 / 0x00474A90, dtor
    // 0x004743A0, operator= 0x00475410).
    class Achievement
    {
      public:
        Achievement();                                  // 0x00474290
        ~Achievement();                                 // 0x004743A0
        Achievement(const Achievement &src);            // 0x00474A90
        Achievement &operator=(const Achievement &src); // 0x00475410

        ECBase::ECString name;        // +0x00
        ECBase::ECString group;       // +0x1C
        unsigned char isDefaultGroup; // +0x38
        char pad39[3];
        int id;                      // +0x3C
        unsigned int rowIndex;       // +0x40
        unsigned int points;         // +0x44
        ECBase::ECString str48;      // +0x48
        ECBase::ECString str64;      // +0x64
        ECBase::ECString str80;      // +0x80
        ECBase::ECString str9C;      // +0x9C
        ECBase::ECString strB8;      // +0xB8
        ECBase::ECString unlockDate; // +0xD4
        ECBase::ECString strF0;      // +0xF0
        bool isUnlocked;             // +0x10C
        bool isSecret;               // +0x10D
        bool isOnline;               // +0x10E
        bool isNew;                  // +0x10F
        int requiredCount;           // +0x110
        unsigned int currentCount;   // +0x114
        unsigned char tableFlag;     // +0x118
        char pad119[3];
        unsigned int reserved11C; // +0x11C
        unsigned int sortOrder;   // +0x120
    };

    DAO_DECLARE_CLASS_INFO_OUT_OF_LINE() // StaticClassInfo 0x00474500

    OnlineFeatures(); // 0x0048F200 (implicit copy ctor 0x0048EC80)

    // Fesl::ConnectionListener overrides (primary vftable +0x0)
    virtual void vf00(int a, int b);
    virtual void OnLoginSuccess(Fesl::SessionNames *names); // 0x0048C040
    virtual void vf08();
    virtual void OnAuthNotReady();              // 0x004748B0
    virtual void OnConnectionClosed();          // 0x00486830
    virtual void OnDisconnected(int errorCode); // 0x0047A4C0
    virtual void vf18(int error);
    virtual void OnConnectionLost(int code);                                         // 0x004866D0
    virtual void OnTermsOfServiceError(int code);                                    // 0x00478D00
    virtual void OnLoginFailed(int code, int count, const Fesl::FieldError *errors); // 0x00480FB0
    virtual void OnPersonaListFailed(int errorCode);                                 // 0x0047E370
    virtual void OnAuthFailed(int code, int count, const Fesl::FieldError *errors);  // 0x004869D0
    virtual void OnLoginError(int code);                                             // 0x00478DF0
    virtual void vf34(int code);
    virtual void OnConnected();                                          // 0x0048C5A0
    virtual void OnStoreAvailable();                                     // 0x004749A0
    virtual void OnCountryListReceived(Fesl::CountryTable *countryList); // 0x0047E560
    virtual void OnTermsOfServiceReceived(char *text);                   // 0x00486930
    virtual void OnAccountCreated(Fesl::AccountInfo *account);           // 0x004749B0
    virtual void vf4C(Fesl::AccountInfo *account);
    virtual void vf50();
    virtual void vf54(int value);
    virtual void OnPersonaListReceived(Fesl::TextList *personaList);                             // 0x0047E780
    virtual void OnPersonaNameSuggested(Fesl::TextList *suggestions, Fesl::NameRequest *source); // 0x004749F0
    virtual void vf60(int a, int b, int c);
    virtual void vf64(int a, int b, int c, int d);
    virtual ~OnlineFeatures(); // 0x0048CE60

    // Fesl::AchievementManagerListener overrides (secondary vftable +0x4)
    virtual void vf04(Fesl::AchievementAward *award, int status); // 0x00738C90
    virtual void vf08(Fesl::AchievementAward *award, int status); // 0x00738C90
    virtual void vf0C(Fesl::AchievementAward *award, int status);
    virtual void vf10(Fesl::AchievementGrant *grant, int status);
    virtual void OnAwardGranted(Fesl::AchievementGrant *award, int errorCode); // 0x00478E60
    virtual void OnAwardRemoved(Fesl::AchievementGrant *award, int errorCode); // 0x00478F70
    virtual void vf1C(Fesl::AchievementGroup *group, int status);
    virtual void OnAwardsRetrieved(int errorCode); // 0x00480300
    virtual void vf24(int status);
    virtual void OnAchievementListReceived(Fesl::AchievementGrantList *list, int result,
                                           Fesl::AwardResultMapImpl<Fesl::AchievementGrant> *errors); // 0x0048C610
    virtual void OnClientError(Fesl::AchievementGrantList *list, int status,
                               Fesl::AwardResultMapImpl<Fesl::AchievementGrant> *results); // 0x00477E60
    virtual void vf30(Fesl::AchievementAwardList *awards, int status,
                      Fesl::AwardResultMapImpl<Fesl::AchievementAward> *results);
    virtual void vf34(Fesl::AchievementAwardList *awards, int status,
                      Fesl::AwardResultMapImpl<Fesl::AchievementAward> *results);

    // SmartData::SmartObject overrides (secondary vftable +0x8)
    virtual Messages::ClassInfo *GetClassInfo() // 0x0048D090
    {
        return StaticClassInfo();
    }
    virtual OnlineFeatures *Clone(); // 0x0048F190 (covariant thunk 0x0048F710)
    virtual void RegisterClass()     // 0x0048D4B0
    {
        if (StaticClassInfo()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
            OnlineFeatures::RegisterMessageHandlers();
        }
    }
    virtual void RegisterMessageHandlers(); // 0x0047FC70

    // Message handler overload (used by MemberFunctionMessageHandler) and named
    // implementation
    bool HandleMessage(const ::ReConnectMessage &message); // 0x00479610

    // Non-virtual methods
    void BeginConnect();                                                                    // 0x004746C0
    void BeginAccountCreationFlow();                                                        // 0x00474700
    unsigned char SendOnlineRecords(const char **names, int count);                         // 0x00474770
    void SetPrcRebootFlag(unsigned char connecting);                                        // 0x00474870
    void AcceptTermsOfService(bool termsAccepted);                                          // 0x00474940
    ECBase::ECDynArray<Achievement *> *GetAchievementList();                                // 0x00474C10
    bool CanShowOnlineScreen(int scene);                                                    // 0x00474C20
    ECBase::ECString GetOnlineToken();                                                      // 0x00474CE0
    void ApplyAddInChanges(Gff4::BlockRef *entry);                                          // 0x00474DD0
    void SaveTermsOfService(char *text);                                                    // 0x00475A60
    ECBase::ECString GetFeslErrorText(int code, int count, const Fesl::FieldError *errors); // 0x00475BF0
    void FormatFeslResultError(Fesl::TxnPacket *result, int unused);                        // 0x00477EB0
    void SetCurrentAccountName(const ECBase::ECString &name);                               // 0x00477F10
    void Disconnect();                                                                      // 0x00478AA0
    void OnTermsOfServiceDownloaded(Fesl::TxnPacket *response, int a);                      // 0x00478AE0
    void SaveLogin();                                                                       // 0x00478BB0
    void LoadSavedLogin();                                                                  // 0x00478C70
    void LogError(int code, int count, const Fesl::FieldError *errors);                     // 0x00479010
    void HandleContentInstallerComplete(ECBase::ECString *uid, int error);                  // 0x004790D0
    static const char *GetLocaleLanguageCode();                                             // 0x004791B0
    void BeginReconnect();                                                                  // 0x004794B0
    void ClearSavedLogin();                                                                 // 0x00479530
    void ApplyOnlineOptions();                                                              // 0x00479620
    void ClearAchievementStatus(int index);                                                 // 0x0047A260
    void ResetAchievements();                                                               // 0x0047A2B0
    void SetSaveLoginOptionAndSave();                        // 0x0047A480 (DADM::RestartToInstall passes
                                                             // OnlineFeatures in ECX)
    unsigned char HasAchievementByIndex(unsigned int index); // 0x0047A5C0
    bool HasAchievementByName(const ECBase::ECString &name); // 0x0047A610
    Achievement GetAchievement(int index);                   // 0x0047A700
    ECBase::ECString GetErrorMessage(int code, int count, const Fesl::FieldError *errors); // 0x0047A7F0
    unsigned char AddProfileAccount(Gff4::BlockRef *root,
                                    ECBase::ECString *name);  // 0x0047BD60
    bool RemoveCurrentAccountProfile();                       // 0x0047BDF0
    void SaveProfileAddinList(Gff4::BlockRef *root);          // 0x0047BF60
    void SaveProfileOfferList(Gff4::BlockRef *root);          // 0x0047C180
    bool BindDefaultProfileToAccount(ECBase::ECString *name); // 0x0047C260
    bool SaveProfile(Gff4::BlockRef *profile,
                     ECBase::ECString *name);                   // 0x0047C410
    unsigned int MapTelemetryCategory(unsigned int code) const; // 0x00474710
    void RequestTermsOfService();                               // 0x0047D3B0
    void SendOnlineTelemetry(int a, int b, const ECBase::ECString &s,
                             int d);                               // 0x0047D4D0
    unsigned char UnlockAchievementByName(ECBase::ECString &name); // 0x0047D7C0
    unsigned char UnlockAchievementByIndex(unsigned int index);    // 0x0047DAC0
    void MergeOnlineAchievements();                                // 0x0047DC60
    void SyncAchievementsFromAwards();                             // 0x0047E150
    void LogAwardList(Fesl::AchievementGrantList *awardList);      // 0x0047E960
    bool ForScript_IncrementAchievementCountByID(unsigned int index,
                                                 int inc);                     // 0x0047EB30
    void LoadAchievementDefinitions(Fesl::AchievementManagerParameters *sink); // 0x0047EC00
    unsigned int ImportLocalAchievementData(char *buf, int len);               // 0x0047EE30
    void LoadProfileAddinList();                                               // 0x0047F160
    void LoadProfileOfferList();                                               // 0x0047F3B0
    void OnStatisticReceived(Fesl::TxnPacket *result, int);                    // 0x0047FA60
    void SendHardwareTelemetry();                                              // 0x0047FF00
    unsigned char LoadProfile(Gff4::BlockRef *root, ECBase::ECString *name,
                              unsigned char useDefault); // 0x00480440
    bool ForScript_UpdateOnlineStatistic(ECBase::ECString name, int type, int flags, float value,
                                         ECBase::ECString text); // 0x0047F5F0
    bool ForScript_GetOnlineStatistic(ECBase::ECString name,
                                      int flags); // 0x00480980
    unsigned char LoadProfileFile(ECFileAccess::FileAccess *file,
                                  const ECBase::ECString *path);                       // 0x00481030
    bool LoadProfile();                                                                // 0x00481D30
    void Shutdown();                                                                   // 0x00486350
    void QueueGameRecord(const char *sessionId, const char *gameId, const int &state); // 0x00486640
    void InitializeOfflineAchievements();                                              // 0x00486B80
    static void __cdecl OnGameRecordCallback(Fesl::TxnPacket *response,
                                             void *owner); // 0x00487730
    ECBase::ECString GetResultText(int key);               // 0x004877D0
    bool UnlockErfSource(ECResMan::ErfSource *erfSource);  // 0x00487840
    void UnlockPendingErfSources();                        // 0x004885D0
    void ProcessHttpResponses();                           // 0x00488CF0
    void OnOfferBanned(Offer *offer);                      // 0x00455850 (Stub::NoOp_4)
    void RefreshEntitlements();                            // 0x005BDCF0 (folded no-op)
    void Update();                                         // 0x004896D0
    void DefineSaveprofileAddinStructFields(Gff4::Template *builder, Gff4::RootedFile *file);       // 0x00487570
    void DefineSaveprofileAddinTokenStructFields(Gff4::Template *builder, Gff4::RootedFile *file);  // 0x004875F0
    void DefineSaveprofileOfferStructFields(Gff4::Template *builder, Gff4::RootedFile *file);       // 0x00487630
    int DefineSaveprofileProfileStructFields(Gff4::Template *builder, Gff4::RootedFile *file);      // 0x00487670
    void DefineSaveprofileAchievementStructFields(Gff4::Template *builder, Gff4::RootedFile *file); // 0x004876B0
    int DefineSaveprofileAddinStruct(Gff4::RootedFile *file);                                       // 0x00488F80
    int DefineSaveprofileAddinTokenStruct(Gff4::RootedFile *file);                                  // 0x00489020
    int DefineSaveprofileOfferStruct(Gff4::RootedFile *file);                                       // 0x004890C0
    int DefineSaveprofileAchievementStruct(Gff4::RootedFile *file);                                 // 0x00489160
    int DefineSaveprofileProfileStruct(Gff4::RootedFile *file);                                     // 0x00489AE0
    bool DefineProfileFields(Gff4::RootedFile *file);                                               // 0x00489E20
    bool LoadOrCreateProfile();                                                                     // 0x0048A030
    bool SelectProfileForAccount();                                                                 // 0x0048A770
    bool Initialize(const char *locale);                                                            // 0x0048AA40
    void Login();                                                                                   // 0x0048B940
    void Logout();                                                                                  // 0x0048BB70
    bool CreateAccount(ECBase::ECString a, ECBase::ECString b, int day, char month, int year, ECBase::ECString c,
                       ECBase::ECString d, bool flag1, bool flag2); // 0x0048BD00
    void LogoutByPlayer();                                          // 0x0048C590
    void CancelLogin();                                             // 0x0048C9B0
    bool OpenWebPage(ECBase::ECString url);                         // 0x004796B0
    ECBase::ECString GetSku();                                      // 0x004B1C80
    int QueueLockerUpload(LockerUploadRequest req);                 // 0x004E2AC0

    // Fields (all offsets proven by ctors/dtor/member_witness/subobject_witness)
    unsigned char subscribeToNewsletter; // +0x0060
    unsigned char addInChangesPending;   // +0x0061
    unsigned char isShutDown;            // +0x0062
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        loggedIn; // +0x0064
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        loggingIn; // +0x0074
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        connected; // +0x0084
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        canCreateAccount; // +0x0094
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        accountName; // +0x00A4
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        hasLoggedIn;                                             // +0x00CC
    unsigned char isConnected;                                   // +0x00DC
    unsigned char isLoggedIn;                                    // +0x00DD
    unsigned char storeAvailable;                                // +0x00DE
    unsigned char reservedFlagDF;                                // +0x00DF
    unsigned char achievementsEnabled;                           // +0x00E0
    unsigned char gameRecordsEnabled;                            // +0x00E1
    unsigned char telemetryEnabled;                              // +0x00E2
    unsigned char loginOnConnect;                                // +0x00E3
    unsigned char connectPending;                                // +0x00E4
    unsigned char createAccountOnConnect;                        // +0x00E5
    unsigned char accountCreationAvailable;                      // +0x00E6
    int connectAttempts;                                         // +0x00E8
    unsigned char serverClosed;                                  // +0x00EC
    unsigned char prcRebootFlag;                                 // +0x00ED
    Online::TextTable textTable;                                 // +0x00F0
    ECBase::ECDynArray<int> queuedSceneIds;                      // +0x011C
    ECBase::ECDynArray<int> vec12C;                              // +0x012C
    unsigned char awardsReceived;                                // +0x013C
    OnlineAchievementDefTable definitions;                       // +0x0140..+0x6B80
    ECBase::ECDynArray<int> unlockedAchievementQueue;            // +0x6B80
    unsigned char profileLoaded;                                 // +0x6B90
    ECBase::ECString strA;                                       // +0x6B94
    ECBase::ECString loginPassword;                              // +0x6BB0
    ECBase::ECString str6BCC;                                    // +0x6BCC
    ECBase::ECString loginToken;                                 // +0x6BE8
    ECBase::ECString accountName2;                               // +0x6C04
    ECBase::ECString str6C20;                                    // +0x6C20
    ECBase::ECString strB;                                       // +0x6C3C
    ECBase::ECString currentAccountName;                         // +0x6C58
    ECBase::ECString gameSku;                                    // +0x6C74
    ECBase::ECDynArray<ECResMan::ErfSource *> pendingErfSources; // +0x6C90
    FeslText gameRecordBuffer;                                   // +0x6CA0..+0x6CE0
    Fesl::TxnPacket *p6CE0;                                      // +0x6CE0
    Fesl::TxnPacket *p6CE4;                                      // +0x6CE4
    ECBase::ECDynArray<OnlineRec84> vec6CE8;                     // +0x6CE8
    ECBase::ECDynArray<Online::DatedRecord> vec6CF8;             // +0x6CF8
    unsigned char statsEnabled;                                  // +0x6D08
    Fesl::TxnPacket *statsPacket;                                // +0x6D0C
    Fesl::TxnPacket *p6D10;                                      // +0x6D10
    Fesl::TxnPacket *termsOfServicePacket;                       // +0x6D14
    LockerManager *lockerManager;                                // +0x6D18
    OfferManager *offerMgr;                                      // +0x6D1C
    ContentManager *contentManager;                              // +0x6D20
    PRCGUIShared *prcGuiShared;                                  // +0x6D24
    HttpManager *httpManager;                                    // +0x6D28
    DADM dadm;                                                   // +0x6D2C..+0x6EE8
    Fesl::SessionSettings *sessionSettings;                      // +0x6EE8
    unsigned char offlineAchievementsInitialized;                // +0x6EEC
    ECBase::ECDynArray<Achievement> achievementRecords;          // +0x6EF0
    ECBase::ECDynArray<Achievement *> achievementList;           // +0x6F00
    Gff4::RootedFile *profileFile;                               // +0x6F10
};

extern OnlineFeatures g_onlineFeatures; // 0x00C23998 (EclipseGame.cpp)
// The achievement array's out-of-range element is constructed by Achievement() (0x00474290, initializer 0x00ACE860),
// not decompiled yet: only the unit whose matched code calls that constructor instantiates the element.
#ifndef DAO_DEFINE_ACHIEVEMENT_DEFAULT
extern template OnlineFeatures::Achievement ECBase::ECDynArray<OnlineFeatures::Achievement>::s_default;
#endif
