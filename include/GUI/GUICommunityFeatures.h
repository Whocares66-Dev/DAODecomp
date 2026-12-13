#pragma once
#include "NoWinClassMacros.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/PointerMemberLookup.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "GUI/GUIScene.h"
#include "GUI/GUIScreenshotInfo.h"
#include "SmartData/SmartObject.h"
#include "OnlineFeatures.h"
#include "IGUISystem.h"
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
    enum
    {
        SceneId = 0x38
    };

    static GUICommunityFeatures *FromSystem(IGUISystem &gui)
    {
        return static_cast<GUICommunityFeatures *>(gui.Scene(SceneId));
    }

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
        SmartData::Attribute<int> id;                            // +0x58
        SmartData::Attribute<int> points;                        // +0x68
        SmartData::Attribute<ECBase::ECString> title;            // +0x78
        SmartData::Attribute<ECBase::ECString> description;      // +0xA0
        SmartData::Attribute<ECBase::ECString> requirements;     // +0xC8
        SmartData::Attribute<ECBase::ECString> howToUnlock;      // +0xF0
        SmartData::Attribute<ECBase::ECString> icon;             // +0x118
        SmartData::Attribute<ECBase::ECString> unlockedDate;     // +0x140
        SmartData::Attribute<bool> isUnlocked;                   // +0x168
        SmartData::Attribute<bool> isOnline;                     // +0x178
        SmartData::Attribute<bool> isNew;                        // +0x188
        SmartData::Attribute<bool> isSecret;                     // +0x198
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
        SmartData::Attribute<ECBase::ECString> sFilterName; // +0x58
        ShotFilter filter;                                  // +0x80
    };
    DAO_DECLARE_CLASS_INFO(GUIScene::StaticClassInfo())
    virtual Messages::ClassInfo *GetClassInfo();                    // override slot 0, 0x00624FA0
    virtual SmartData::SmartObject *Clone();                        // override slot 1, 0x006257A0
    virtual void RegisterClass();                                   // override slot 2, 0x00627D00
    virtual void RegisterMessageHandlers();                         // override slot 3, 0x00627C70
    virtual ~GUICommunityFeatures();                                // override slot 4, 0x00625810
    virtual void OnShow();                                          // override slot 5, 0x00625390
    virtual void Close();                                           // override slot 6, 0x00627370
    virtual void RefreshData();                                     // override slot 20 of the table at +28, 0x00625830
    void ApplyFilter(int filter);                                   // 0x00623880
    void ClearScreenshots();                                        // 0x006256E0
    GUICommunityFeatures(const GUICommunityFeatures &other);        // 0x00625100
    GUICommunityFeatures();                                         // 0x006273A0
    static bool __cdecl IsAchievementShot(GUIScreenshotInfo *info); // 0x00620980
    static bool __cdecl IsPlayerShot(GUIScreenshotInfo *info);      // 0x006209A0
    static bool __cdecl IsStoryShot(GUIScreenshotInfo *info);       // 0x006209B0
    void ReadPendingScreenshot();                                   // 0x00626D00
    void ReadScreenshotInfoAt(int index);                           // 0x006264D0
    void SaveChangedScreenshotInfo();                               // 0x00626850
    const wchar_t *ScreenshotFolderOf(int type);                    // 0x00620940
    void UpdateAchievementText();                                   // 0x006220A0
    int UploadCategoryOf(int type);                                 // 0x00620910

    SmartData::Attribute<ECBase::ECString> attr0c0;                                     // +0xC0
    SmartData::Attribute<GUIAchievementInfo *, SmartData::PointerMemberLookup> attr0e8; // +0xE8
    SmartData::Attribute<int> attr0f8;                                                  // +0xF8
    SmartData::Attribute<int> attr108;                                                  // +0x108
    SmartData::Attribute<int> attr118;                                                  // +0x118
    SmartData::Attribute<ECBase::ECDynArray<GUIScreenshotInfo *>, SmartData::IndexedPointerMemberLookup>
        attr128;                                                                                              // +0x128
    SmartData::Attribute<float> attr144;                                                                      // +0x144
    SmartData::Attribute<ECBase::ECDynArray<tagFilterData *>, SmartData::IndexedPointerMemberLookup> attr154; // +0x154
    int selectedFilterIndex;                                                                                  // +0x170
    int selectedScreenshotCount;                                                                              // +0x174
    ECBase::ECString pendingUploadFileName;                                                                   // +0x178
    SmartData::Attribute<ECBase::ECString> attr194;                                                           // +0x194
    ECBase::ECDynArray<int> achievementIds;                                                                   // +0x1BC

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
