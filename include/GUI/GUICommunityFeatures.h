#pragma once
#include "NoWinClassMacros.h"
// GUI::GUICommunityFeatures. Drafted by tools/gen_headers.py from the matched
// files; offsets checked below.
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/PointerMemberLookup.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "GUI/GUIScene.h"
#include "GUI/GUIScreenshotInfo.h"
#include "SmartData/SmartObject.h"
#include <string>
#include <vector>
#include <stddef.h>
class GUICanDeleteSSMessage;
class GUIScreenshotSource;
#include "OnlineFeatures.h"
namespace Messages
{
class ClassInfo;
}
class ClearAchievementStatusMessage;
class DeleteSelectedScreenshotsMessage;
class FilterScreenshotListMessage;
class GUICanDeleteSSMessage;
class LoadScreenshotInfoMessage;
class RetrieveAchievementInfoMessage;
class RetrieveAchievementListMessage;
class RetrieveScreenshotListMessage;
class ScreenshotInfoChangedMessage;
class SelectScreenshotMessage;
class UnselectAllScreenshotsMessage;
class UploadSelectedScreenshotsMessage;

namespace GUI
{
class GUICommunityFeatures : public GUI::GUIScene
{
  public:
    // Screenshot filter predicate stored in tagFilterData (+0x80).
    typedef bool(__cdecl *ShotFilter)(GUIScreenshotInfo *);
    // One achievement row of the list (0x1A8 bytes; the exe allocates 0x1A8 at
    // 0x006247CC).
    class GUIAchievementInfo : public SmartData::SmartObject
    {
      public:
        GUIAchievementInfo();                                    // 0x00624140
        GUIAchievementInfo(OnlineFeatures::Achievement *record); // 0x00624510
        virtual ~GUIAchievementInfo();                           // override slot 4, 0x006244F0
        void Init(OnlineFeatures::Achievement *a);               // 0x00622A00
        SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                             SmartData::ObserverNotification>
            m58; // +0x58
        SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                             SmartData::ObserverNotification>
            m68; // +0x68
        SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                             SmartData::ObserverNotification>
            m78; // +0x78
        SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                             SmartData::ObserverNotification>
            mA0; // +0xA0
        SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                             SmartData::ObserverNotification>
            mC8; // +0xC8
        SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                             SmartData::ObserverNotification>
            mF0; // +0xF0
        SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                             SmartData::ObserverNotification>
            m118; // +0x118
        SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                             SmartData::ObserverNotification>
            m140; // +0x140
        SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                             SmartData::ObserverNotification>
            m168; // +0x168
        SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                             SmartData::ObserverNotification>
            m178; // +0x178
        SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                             SmartData::ObserverNotification>
            m188; // +0x188
        SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                             SmartData::ObserverNotification>
            m198; // +0x198
    };
    // Screenshot filter entry (0x84 bytes; the exe allocates 0x84 at 0x006253BF).
    class tagFilterData : public SmartData::SmartObject
    {
      public:
        tagFilterData(ECBase::ECString name, ShotFilter value); // 0x00623060
        // No user-declared destructor: the original's is implicit. Its body at
        // 0x006231C0 stores none of tagFilterData's vftables (vftable 0x00B04EA8,
        // _at_8 0x00B04E98, _at_1c 0x00B04E3C, _at_20 0x00B04E24; stored only by
        // the constructor 0x00623060), as only VC8's compiler-generated destructor
        // compiles; a user-declared one, even empty, re-stores all four. (implicit)
        // virtual ~tagFilterData();  // override slot 4, scalar deleting destructor
        // 0x00623220
        SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                             SmartData::ObserverNotification>
            sFilterName;   // +0x58
        ShotFilter filter; // +0x80
    };
    DAO_DECLARE_CLASS_INFO_MEMBER(static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)())
    virtual Messages::ClassInfo *GetClassInfo();             // override slot 0, 0x00624FA0
    virtual SmartData::SmartObject *Clone();                 // override slot 1, 0x006257A0
    virtual void RegisterClass();                            // override slot 2, 0x00627D00
    virtual void RegisterMessageHandlers();                  // override slot 3, 0x00627C70
    virtual ~GUICommunityFeatures();                         // override slot 4, 0x00625810
    virtual void OnShow();                                   // override slot 5, 0x00625390
    virtual void Close();                                    // override slot 6, 0x00627370
    virtual void RefreshData();                              // override slot 20 of the table at +28, 0x00625830
    void ApplyFilter(int filter);                            // 0x00623880
    void ClearScreenshots();                                 // 0x006256E0
    GUICommunityFeatures(const GUICommunityFeatures &other); // 0x00625100
    GUICommunityFeatures();                                  // 0x006273A0
    bool HandleMessage_ClearAchievementStatusMessage(const ::ClearAchievementStatusMessage &message); // 0x00622010
    bool HandleMessage_DeleteSelectedScreenshotsMessage(
        const ::DeleteSelectedScreenshotsMessage &message);                                             // 0x00621DA0
    bool HandleMessage_FilterScreenshotListMessage(const ::FilterScreenshotListMessage &message);       // 0x00624850
    bool HandleMessage_GUICanDeleteSSMessage(const ::GUICanDeleteSSMessage &message);                   // 0x00623780
    bool HandleMessage_LoadScreenshotInfoMessage(const ::LoadScreenshotInfoMessage &message);           // 0x006268B0
    bool HandleMessage_RetrieveAchievementInfoMessage(const ::RetrieveAchievementInfoMessage &message); // 0x006246F0
    bool HandleMessage_RetrieveAchievementListMessage(const ::RetrieveAchievementListMessage &message); // 0x00625270
    bool HandleMessage_RetrieveScreenshotListMessage(const ::RetrieveScreenshotListMessage &message);   // 0x00620900
    bool HandleMessage_ScreenshotInfoChangedMessage(const ::ScreenshotInfoChangedMessage &message);     // 0x00626890
    bool HandleMessage_SelectScreenshotMessage(const ::SelectScreenshotMessage &message);               // 0x00623240
    bool HandleMessage_UnselectAllScreenshotsMessage(const ::UnselectAllScreenshotsMessage &message);   // 0x00623310
    bool HandleMessage_UploadSelectedScreenshotsMessage(
        const ::UploadSelectedScreenshotsMessage &message);         // 0x006233B0
    static bool __cdecl IsAchievementShot(GUIScreenshotInfo *info); // 0x00620980
    static bool __cdecl IsPlayerShot(GUIScreenshotInfo *info);      // 0x006209A0
    static bool __cdecl IsStoryShot(GUIScreenshotInfo *info);       // 0x006209B0
    void ReadPendingScreenshot();                                   // 0x00626D00
    void ReadScreenshotInfoAt(int index);                           // 0x006264D0
    void RegisterHandler_ClearAchievementStatusMessage();           // 0x006221D0
    void RegisterHandler_DeleteSelectedScreenshotsMessage();        // 0x006222D0
    void RegisterHandler_FilterScreenshotListMessage();             // 0x006248F0
    void RegisterHandler_GUICanDeleteSSMessage();                   // 0x00623B40
    void RegisterHandler_LoadScreenshotInfoMessage();               // 0x006272F0
    void RegisterHandler_RetrieveAchievementInfoMessage();          // 0x00624870
    void RegisterHandler_RetrieveAchievementListMessage();          // 0x00625720
    void RegisterHandler_RetrieveScreenshotListMessage();           // 0x00622250
    void RegisterHandler_ScreenshotInfoChangedMessage();            // 0x00627270
    void RegisterHandler_SelectScreenshotMessage();                 // 0x006239C0
    void RegisterHandler_UnselectAllScreenshotsMessage();           // 0x00623AC0
    void RegisterHandler_UploadSelectedScreenshotsMessage();        // 0x00623A40
    void SaveChangedScreenshotInfo();                               // 0x00626850
    wchar_t *ScreenshotFolderOf(int type);                          // 0x00620940
    void UpdateAchievementText();                                   // 0x006220A0
    int UploadCategoryOf(int type);                                 // 0x00620910

    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        attr0c0; // +0xC0
    SmartData::Attribute<GUIAchievementInfo *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        attr0e8; // +0xE8
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        attr0f8; // +0xF8
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        attr108; // +0x108
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        attr118; // +0x118
    SmartData::Attribute<ECBase::ECDynArray<GUIScreenshotInfo *>, SmartData::IndexedPointerMemberLookup,
                         SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        attr128; // +0x128
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        attr144; // +0x144
    SmartData::Attribute<ECBase::ECDynArray<tagFilterData *>, SmartData::IndexedPointerMemberLookup,
                         SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        attr154;                            // +0x154
    int selectedFilterIndex;                // +0x170
    int selectedScreenshotCount;            // +0x174
    ECBase::ECString pendingUploadFileName; // +0x178
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        attr194;                                     // +0x194
    ECBase::ECDynArray<unsigned int> achievementIds; // +0x1BC

    // Overloads the handler templates are named by
    // (Messages/Private/MemberFunctionMessageHandler.h); the registrations in the
    // sources use the library-named HandleMessage_<Message> members.
  public:
    bool HandleMessage(const ::ClearAchievementStatusMessage &message);
    bool HandleMessage(const ::DeleteSelectedScreenshotsMessage &message);
    bool HandleMessage(const ::FilterScreenshotListMessage &message);
    bool HandleMessage(const ::GUICanDeleteSSMessage &message);
    bool HandleMessage(const ::LoadScreenshotInfoMessage &message);
    bool HandleMessage(const ::RetrieveAchievementInfoMessage &message);
    bool HandleMessage(const ::RetrieveAchievementListMessage &message);
    bool HandleMessage(const ::RetrieveScreenshotListMessage &message);
    bool HandleMessage(const ::ScreenshotInfoChangedMessage &message);
    bool HandleMessage(const ::SelectScreenshotMessage &message);
    bool HandleMessage(const ::UnselectAllScreenshotsMessage &message);
    bool HandleMessage(const ::UploadSelectedScreenshotsMessage &message);
};
} // namespace GUI
typedef char GUI__GUICommunityFeatures_off_attr0c0[offsetof(GUI::GUICommunityFeatures, attr0c0) == 0xC0 ? 1 : -1];
typedef char GUI__GUICommunityFeatures_off_attr0e8[offsetof(GUI::GUICommunityFeatures, attr0e8) == 0xE8 ? 1 : -1];
typedef char GUI__GUICommunityFeatures_off_attr0f8[offsetof(GUI::GUICommunityFeatures, attr0f8) == 0xF8 ? 1 : -1];
typedef char GUI__GUICommunityFeatures_off_attr108[offsetof(GUI::GUICommunityFeatures, attr108) == 0x108 ? 1 : -1];
typedef char GUI__GUICommunityFeatures_off_attr118[offsetof(GUI::GUICommunityFeatures, attr118) == 0x118 ? 1 : -1];
typedef char GUI__GUICommunityFeatures_off_attr128[offsetof(GUI::GUICommunityFeatures, attr128) == 0x128 ? 1 : -1];
typedef char GUI__GUICommunityFeatures_off_attr144[offsetof(GUI::GUICommunityFeatures, attr144) == 0x144 ? 1 : -1];
typedef char GUI__GUICommunityFeatures_off_attr154[offsetof(GUI::GUICommunityFeatures, attr154) == 0x154 ? 1 : -1];
typedef char GUI__GUICommunityFeatures_off_selectedFilterIndex
    [offsetof(GUI::GUICommunityFeatures, selectedFilterIndex) == 0x170 ? 1 : -1];
typedef char GUI__GUICommunityFeatures_off_selectedScreenshotCount
    [offsetof(GUI::GUICommunityFeatures, selectedScreenshotCount) == 0x174 ? 1 : -1];
typedef char GUI__GUICommunityFeatures_off_pendingUploadFileName
    [offsetof(GUI::GUICommunityFeatures, pendingUploadFileName) == 0x178 ? 1 : -1];
typedef char GUI__GUICommunityFeatures_off_attr194[offsetof(GUI::GUICommunityFeatures, attr194) == 0x194 ? 1 : -1];
typedef char
    GUI__GUICommunityFeatures_off_achievementIds[offsetof(GUI::GUICommunityFeatures, achievementIds) == 0x1BC ? 1 : -1];
typedef char GUICommunityFeatures_size_check[sizeof(GUI::GUICommunityFeatures) == 0x1CC ? 1 : -1];
typedef char GUI__GUICommunityFeatures_GUIAchievementInfo_size
    [sizeof(GUI::GUICommunityFeatures::GUIAchievementInfo) == 0x1A8 ? 1 : -1];
typedef char
    GUI__GUICommunityFeatures_tagFilterData_size[sizeof(GUI::GUICommunityFeatures::tagFilterData) == 0x84 ? 1 : -1];
typedef char GUI__GUICommunityFeatures_GUIAchievementInfo_off_m168
    [offsetof(GUI::GUICommunityFeatures::GUIAchievementInfo, m168) == 0x168 ? 1 : -1];
typedef char GUI__GUICommunityFeatures_tagFilterData_off_filter
    [offsetof(GUI::GUICommunityFeatures::tagFilterData, filter) == 0x80 ? 1 : -1];
