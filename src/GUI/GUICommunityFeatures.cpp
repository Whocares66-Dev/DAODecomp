// The original translation unit of the object 0x00620900..0x00627D50 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "GUI/GUICommunityFeatures.h"
#include "GUI/GUIScreenshotInfo.h"
#include "GUI/DragonAgeGUISystem.h"
#include "GUI/DialogBoxClosedMessage.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "ECBase/ECListDirectoryEntry.h"
#include "ECFileAccess/Aliases.h"
#include "ECFileAccess/DirectoryEntry.h"
#include "ECFileAccess/ImageTextInfo.h"
#include "ECFileAccess/JPGFileAccess.h"
#include "SmartData/Attribute.h"
#include "SmartData/TokenManager.h"
#include "CClientExoApp.h"
#include "CClientOptions.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "LockerManager.h"
#include "LockerUploadRequest.h"
#include "LocString.h"
#include "PopupData.h"
#include "MessageRegistry.h"
#include "Messages/MessageFactoryRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "ClearAchievementStatusMessage.h"
#include "DeleteSelectedScreenshotsMessage.h"
#include "FilterScreenshotListMessage.h"
#include "GUICanDeleteSSMessage.h"
#include "LoadScreenshotInfoMessage.h"
#include "RetrieveAchievementInfoMessage.h"
#include "RetrieveAchievementListMessage.h"
#include "RetrieveScreenshotListMessage.h"
#include "ScreenshotInfoChangedMessage.h"
#include "SelectScreenshotMessage.h"
#include "UnselectAllScreenshotsMessage.h"
#include "UploadSelectedScreenshotsMessage.h"
#include <map>
#include <vector>
#include "ECBase/ECDynArrayOps.h"

Messages::ClassInfo GUI::GUICommunityFeatures::s_classInfo = {-1, 0};

#ifdef DeleteFile
#undef DeleteFile
#endif

extern "C" void _ReadBarrier();

extern "C" void _ReadWriteBarrier();

#pragma intrinsic(_ReadBarrier)
#pragma intrinsic(_ReadWriteBarrier)

extern const unsigned int DAT_00AF0448;

extern const unsigned int DAT_00AF0458;

namespace Messages
{
bool Send(void *message, void *receiver);

}

namespace ECFileAccess
{
bool DeleteFile(const ECBase::ECString &path);

}

// Folded constant-true filter predicate (Stub::ReturnTrue at 0x004137C0).
bool __cdecl IsAnyShot(GUI::GUIScreenshotInfo *)
{
    return true;
}

inline Messages::Private::MessageHandler::MessageHandler()
{
}

extern template class std::map<ECBase::ECString, ECBase::ECString>;

// Defined in src/Game/CCCreatureTextHelpers.cpp (folds with 0x006BFB00).
template <>
ECBase::ECString SmartData::Attribute<GUI::GUICommunityFeatures::GUIAchievementInfo *,
                                      SmartData::PointerMemberLookup>::GetText();

template <>
inline __declspec(noinline) ECBase::ECDynArray<GUI::GUIScreenshotInfo *> *SmartData::Attribute<
    ECBase::ECDynArray<GUI::GUIScreenshotInfo *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetValueAddress()
{
    return &this->value;
}

template <>
inline __declspec(noinline) ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *> *SmartData::Attribute<
    ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::GetValueAddress()
{
    return &this->value;
}

template <>
ECBase::ECDynArray<GUI::GUIScreenshotInfo *> *SmartData::Attribute<
    ECBase::ECDynArray<GUI::GUIScreenshotInfo *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetValueAddressForChange();

struct ShotArrayBounds
{
    GUI::GUIScreenshotInfo **first;
    GUI::GUIScreenshotInfo **last;
    __forceinline ShotArrayBounds(const ShotArrayBounds &other) : first(other.first)
    {
        if (first)
        {
            last = other.last;
        }
    }
};

static __forceinline unsigned int ShotArraySize(ECBase::ECDynArray<GUI::GUIScreenshotInfo *> *arr)
{
    ShotArrayBounds b = *reinterpret_cast<const ShotArrayBounds *>(&arr->RawFirstRef());
    return b.first ? static_cast<unsigned int>(b.last - b.first) : 0;
}

static __forceinline GUI::GUIScreenshotInfo *const &ShotArrayGet(ECBase::ECDynArray<GUI::GUIScreenshotInfo *> *arr,
                                                                 unsigned int i)
{
    if (i < ShotArraySize(arr))
    {
        GUI::GUIScreenshotInfo **begin = arr->RawFirst();
        _ReadBarrier();
        return begin[i];
    }
    return ECBase::ECDynArray<GUI::GUIScreenshotInfo *>::s_default;
}

// Word-aligned storage keeps VC8's original local frame layout while
// constructing and destroying a real ECBase::ECString through its public API.
class ScopedECString
{
    int storage[sizeof(ECBase::ECString) / sizeof(int)];
    ScopedECString(const ScopedECString &);
    ScopedECString &operator=(const ScopedECString &);

  public:
    __forceinline ScopedECString(const wchar_t *text)
    {
        ptr()->ECBase::ECString::ECString(text);
    }
    __forceinline ScopedECString(ECBase::ECString &source, unsigned int count)
    {
        reinterpret_cast<ECBase::ECString *>(storage)->ECBase::ECString::ECString(source.Left(count));
    }
    __forceinline ~ScopedECString()
    {
        ptr()->ECBase::ECString::~ECString();
    }
    __forceinline ECBase::ECString &get()
    {
        return *ptr();
    }
    __forceinline ECBase::ECString *ptr()
    {
        return reinterpret_cast<ECBase::ECString *>(storage);
    }
};

static __forceinline MessageRegistry *AsRegistry(GUI::GUICommunityFeatures *self)
{
    return reinterpret_cast<MessageRegistry *>(self);
}

static __forceinline const bool &AsBoolRef(const unsigned char &flag)
{
    return reinterpret_cast<const bool &>(flag);
}

static __forceinline void ShowUploadPopup(unsigned int id)
{
    PopupData popup;
    popup.first.SetStringId(id);
    *(unsigned char *)&popup.showInputBox = 0;
    popup.locs28[0].SetStringId(0x4f76b);
    popup.slots[0].Assign(L"GUI.DialogBoxClosed");
    GUI::DragonAgeGUISystem *sys = static_cast<GUI::DragonAgeGUISystem *>(g_clientExoApp->guiSystem);
    if (sys)
    {
        sys->ShowPopup(&popup);
    }
}

static __forceinline void AddFilterIfMissing(ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *> *filters,
                                             GUI::GUICommunityFeatures::tagFilterData *entry)
{
    if (filters->IndexOf(entry) == -1)
    {
        filters->push_back(entry);
    }
}

static __forceinline void SetStatusFromLoc(
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
        &attr,
    ECBase::ECString &value, const LocString &localized)
{
    attr.Set(value == *const_cast<LocString &>(localized).GetText());
}

static __forceinline void AssignLocalizedExif(std::map<ECBase::ECString, ECBase::ECString> &exif, LocString &loc,
                                              const ECBase::ECString &key)
{
    ECBase::ECString &dst = exif[key];
    dst = *loc.GetText();
}

static __forceinline bool EqualsLocalizedExif(std::map<ECBase::ECString, ECBase::ECString> &exif, LocString &loc,
                                              const ECBase::ECString &key)
{
    ECBase::ECString &cur = exif[key];
    return cur.operator==(*loc.GetText());
}

static __forceinline ECBase::ECString &ExifValue(std::map<ECBase::ECString, ECBase::ECString> &exif,
                                                 const ECBase::ECString &key)
{
    return exif[key];
}

namespace
{
__forceinline void InitEmpty(GUI::GUIScreenshotInfo *screenshot, const ECBase::ECString &filename,
                             const ECBase::ECString &title, const ECBase::ECString &description,
                             const ECBase::ECString &date, const ECBase::ECString &hero,
                             const ECBase::ECString &heroClassID, const ECBase::ECString &status,
                             const ECBase::ECString &type)
{
    screenshot->Init(&filename, &title, &description, &date, &hero, &heroClassID, &status, &type, false, false, true,
                     false);
}

} // namespace

class Archive
{
  public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9(void *p);
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13(void *p);
};

#include "Messages/DataStream.h"

Messages::ClassInfo RetrieveAchievementInfoMessage::s_classInfo = {-1, 0};

unsigned int RetrieveAchievementInfoMessage::GetType::s_guard;

Messages::ClassInfo ClearAchievementStatusMessage::s_classInfo = {-1, 0};

unsigned int ClearAchievementStatusMessage::GetType::s_guard;

Messages::ClassInfo RetrieveScreenshotListMessage::s_classInfo = {-1, 0};

unsigned int RetrieveScreenshotListMessage::GetType::s_guard;

Messages::ClassInfo SelectScreenshotMessage::s_classInfo = {-1, 0};

unsigned int SelectScreenshotMessage::GetType::s_guard;

Messages::ClassInfo UploadSelectedScreenshotsMessage::s_classInfo = {-1, 0};

unsigned int UploadSelectedScreenshotsMessage::GetType::s_guard;

Messages::ClassInfo DeleteSelectedScreenshotsMessage::s_classInfo = {-1, 0};

unsigned int DeleteSelectedScreenshotsMessage::GetType::s_guard;

Messages::ClassInfo UnselectAllScreenshotsMessage::s_classInfo = {-1, 0};

unsigned int UnselectAllScreenshotsMessage::GetType::s_guard;

Messages::ClassInfo ScreenshotInfoChangedMessage::s_classInfo = {-1, 0};

unsigned int ScreenshotInfoChangedMessage::GetType::s_guard;

Messages::ClassInfo GUICanDeleteSSMessage::s_classInfo = {-1, 0};

unsigned int GUICanDeleteSSMessage::GetType::s_guard;

Messages::ClassInfo FilterScreenshotListMessage::s_classInfo = {-1, 0};

unsigned int FilterScreenshotListMessage::GetType::s_guard;

Messages::ClassInfo LoadScreenshotInfoMessage::s_classInfo = {-1, 0};

unsigned int LoadScreenshotInfoMessage::GetType::s_guard;

// From
// src/GUI/0x00620900_GUI_GUICommunityFeatures_HandleMessage_RetrieveScreenshotListMessage.cpp
// FUNCTION: 0x00620900
bool GUI::GUICommunityFeatures::HandleMessage_RetrieveScreenshotListMessage(
    const ::RetrieveScreenshotListMessage &message)
{
    RefreshData();
    return true;
}

// From src/GUI/0x00620910_GUI_GUICommunityFeatures_UploadCategoryOf.cpp
// FUNCTION: 0x00620910
int GUI::GUICommunityFeatures::UploadCategoryOf(int type)
{
    if (type == 2)
    {
        return 5;
    }
    if (type == 1)
    {
        return 6;
    }
    return type == 0 ? 7 : 0;
}

// From src/GUI/0x00620940_GUI_GUICommunityFeatures_ScreenshotFolderOf.cpp
// FUNCTION: 0x00620940
wchar_t *GUI::GUICommunityFeatures::ScreenshotFolderOf(int type)
{
    switch (type)
    {
    case 0:
        return (wchar_t *)L"SCREENSHOTS_USER";
    case 1:
        return (wchar_t *)L"SCREENSHOTS_ACHIEVEMENT";
    case 2:
        return (wchar_t *)L"SCREENSHOTS_STORY";
    default:
        return (wchar_t *)L"";
    }
}

// From src/GUI/0x00620980_GUI_GUICommunityFeatures_IsAchievementShot.cpp
// FUNCTION: 0x00620980
bool __cdecl GUI::GUICommunityFeatures::IsAchievementShot(GUIScreenshotInfo *info)
{
    return info->category == 1;
}

// From src/GUI/0x006209A0_GUI_GUICommunityFeatures_IsPlayerShot.cpp
// FUNCTION: 0x006209A0
bool __cdecl GUI::GUICommunityFeatures::IsPlayerShot(GUIScreenshotInfo *info)
{
    return info->category == 0;
}

// From src/GUI/0x006209B0_GUI_GUICommunityFeatures_IsStoryShot.cpp
// FUNCTION: 0x006209B0
bool __cdecl GUI::GUICommunityFeatures::IsStoryShot(GUIScreenshotInfo *info)
{
    return info->category == 2;
}

// From src/Messaging/0x006209D0_RetrieveAchievementListMessage_Create.cpp
// FUNCTION: 0x006209D0
Messages::Message *RetrieveAchievementListMessage::Create()
{
    return new RetrieveAchievementListMessage();
}

// From src/Messaging/0x00620A30_RetrieveAchievementInfoMessage_Create.cpp
// FUNCTION: 0x00620A30
void *RetrieveAchievementInfoMessage::Create()
{
    return new RetrieveAchievementInfoMessage();
}

// From src/Messaging/0x00620AB0_ClearAchievementStatusMessage_Create.cpp
// FUNCTION: 0x00620AB0
void *ClearAchievementStatusMessage::Create()
{
    return new ClearAchievementStatusMessage();
}

// From src/Messaging/0x00620B30_RetrieveScreenshotListMessage_Create.cpp
// FUNCTION: 0x00620B30
void *RetrieveScreenshotListMessage::Create()
{
    return new RetrieveScreenshotListMessage();
}

// From src/Messaging/0x00620B90_SelectScreenshotMessage_Create.cpp
// FUNCTION: 0x00620B90
void *SelectScreenshotMessage::Create()
{
    return new SelectScreenshotMessage();
}

// From src/Messaging/0x00620C10_UploadSelectedScreenshotsMessage_Create.cpp
// FUNCTION: 0x00620C10
Messages::Message *UploadSelectedScreenshotsMessage::Create()
{
    return new UploadSelectedScreenshotsMessage();
}

// From src/Messaging/0x00620C70_DeleteSelectedScreenshotsMessage_Create.cpp
// FUNCTION: 0x00620C70
void *DeleteSelectedScreenshotsMessage::Create()
{
    return new DeleteSelectedScreenshotsMessage();
}

// From src/Messaging/0x00620CD0_UnselectAllScreenshotsMessage_Create.cpp
// FUNCTION: 0x00620CD0
Messages::Message *UnselectAllScreenshotsMessage::Create()
{
    return new UnselectAllScreenshotsMessage();
}

// From src/Messaging/0x00620D30_ScreenshotInfoChangedMessage_Create.cpp
// FUNCTION: 0x00620D30
void *ScreenshotInfoChangedMessage::Create()
{
    return new ScreenshotInfoChangedMessage();
}

// From src/Messaging/0x00620DB0_GUICanDeleteSSMessage_Create.cpp
// FUNCTION: 0x00620DB0
void *GUICanDeleteSSMessage::Create()
{
    return new GUICanDeleteSSMessage();
}

// From src/Messaging/0x00620E30_FilterScreenshotListMessage_Create.cpp
// FUNCTION: 0x00620E30
void *FilterScreenshotListMessage::Create()
{
    return new FilterScreenshotListMessage();
}

// From src/Messaging/0x00620EB0_LoadScreenshotInfoMessage_Create.cpp
// FUNCTION: 0x00620EB0
void *LoadScreenshotInfoMessage::Create()
{
    return new LoadScreenshotInfoMessage();
}

Messages::ClassInfo RetrieveAchievementListMessage::s_classInfo = {-1, 0};

unsigned int RetrieveAchievementListMessage::GetType::s_guard;

// From src/Messaging/0x00620F30_RetrieveAchievementListMessage_GetType.cpp
// FUNCTION: 0x00620F30
void *RetrieveAchievementListMessage::GetType()
{
    if ((RetrieveAchievementListMessage::GetType::s_guard & 1) == 0)
    {
        RetrieveAchievementListMessage::GetType::s_guard = RetrieveAchievementListMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00620F60_RetrieveAchievementListMessage_Clone.cpp
// FUNCTION: 0x00620F60
void *RetrieveAchievementListMessage::Clone()
{
    return new RetrieveAchievementListMessage(*this);
}

// From src/Messaging/0x00620FD0_RetrieveAchievementListMessage_InitType.cpp
// FUNCTION: 0x00620FD0
void RetrieveAchievementListMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00620FF0_RetrieveAchievementListMessage_GetName.cpp
// FUNCTION: 0x00620FF0
void *RetrieveAchievementListMessage::GetName()
{
    static unsigned int s_guard;
    static ECBase::ECString s_name(L"RetrieveAchievementListMessage");
    return &s_name;
}

// From src/Messaging/0x00621060_RetrieveAchievementInfoMessage_GetType.cpp
// FUNCTION: 0x00621060
void *RetrieveAchievementInfoMessage::GetType()
{
    if ((RetrieveAchievementInfoMessage::GetType::s_guard & 1) == 0)
    {
        RetrieveAchievementInfoMessage::GetType::s_guard = RetrieveAchievementInfoMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00621090_RetrieveAchievementInfoMessage_Clone.cpp
// FUNCTION: 0x00621090
void *RetrieveAchievementInfoMessage::Clone()
{
    return new RetrieveAchievementInfoMessage(*this);
}

// From src/Messaging/0x00621100_RetrieveAchievementInfoMessage_InitType.cpp
// FUNCTION: 0x00621100
void RetrieveAchievementInfoMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00621120_RetrieveAchievementInfoMessage_GetName.cpp
// FUNCTION: 0x00621120
void *RetrieveAchievementInfoMessage::GetName()
{
    static ECBase::ECString s_name(L"RetrieveAchievementInfoMessage");
    return &s_name;
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void RetrieveAchievementInfoMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadInt32(&achievementIndex);
}

// From src/Messaging/0x00621190_ClearAchievementStatusMessage_GetType.cpp
// FUNCTION: 0x00621190
void *ClearAchievementStatusMessage::GetType()
{
    if ((ClearAchievementStatusMessage::GetType::s_guard & 1) == 0)
    {
        ClearAchievementStatusMessage::GetType::s_guard = ClearAchievementStatusMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x006211C0_ClearAchievementStatusMessage_Clone.cpp
// FUNCTION: 0x006211C0
void *ClearAchievementStatusMessage::Clone()
{
    return new ClearAchievementStatusMessage(*this);
}

// From src/Messaging/0x00621230_ClearAchievementStatusMessage_InitType.cpp
// FUNCTION: 0x00621230
void ClearAchievementStatusMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00621250_ClearAchievementStatusMessage_GetName.cpp
// FUNCTION: 0x00621250
void *ClearAchievementStatusMessage::GetName()
{
    static ECBase::ECString s_name(L"ClearAchievementStatusMessage");
    return &s_name;
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void ClearAchievementStatusMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadInt32(&achievementIndex);
}

// From src/Messaging/0x006212C0_RetrieveScreenshotListMessage_GetType.cpp
// FUNCTION: 0x006212C0
void *RetrieveScreenshotListMessage::GetType()
{
    if ((RetrieveScreenshotListMessage::GetType::s_guard & 1) == 0)
    {
        RetrieveScreenshotListMessage::GetType::s_guard = RetrieveScreenshotListMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x006212F0_RetrieveScreenshotListMessage_Clone.cpp
// FUNCTION: 0x006212F0
void *RetrieveScreenshotListMessage::Clone()
{
    return new RetrieveScreenshotListMessage(*this);
}

// From src/Messaging/0x00621360_RetrieveScreenshotListMessage_InitType.cpp
// FUNCTION: 0x00621360
void RetrieveScreenshotListMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00621380_RetrieveScreenshotListMessage_GetName.cpp
// FUNCTION: 0x00621380
void *RetrieveScreenshotListMessage::GetName()
{
    static ECBase::ECString s_name(L"RetrieveScreenshotListMessage");
    return &s_name;
}

// From src/Messaging/0x006213F0_SelectScreenshotMessage_GetType.cpp
// FUNCTION: 0x006213F0
void *SelectScreenshotMessage::GetType()
{
    if ((SelectScreenshotMessage::GetType::s_guard & 1) == 0)
    {
        SelectScreenshotMessage::GetType::s_guard = SelectScreenshotMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00621420_SelectScreenshotMessage_Clone.cpp
// FUNCTION: 0x00621420
void *SelectScreenshotMessage::Clone()
{
    return new SelectScreenshotMessage(*this);
}

// From src/Messaging/0x00621490_SelectScreenshotMessage_InitType.cpp
// FUNCTION: 0x00621490
void SelectScreenshotMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x006214B0_SelectScreenshotMessage_Read.cpp
// FUNCTION: 0x006214B0
void SelectScreenshotMessage::Read(void *stream)
{
    Messages::DataStream *s = (Messages::DataStream *)stream;
    s->ReadInt32(&this->screenshotIndex);
    s->ReadBool(&this->isSelected);
}

// From src/Messaging/0x006214E0_SelectScreenshotMessage_GetName.cpp
// FUNCTION: 0x006214E0
void *SelectScreenshotMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectScreenshotMessage");
    return &s_name;
}

// From src/Messaging/0x00621550_UploadSelectedScreenshotsMessage_GetType.cpp
// FUNCTION: 0x00621550
void *UploadSelectedScreenshotsMessage::GetType()
{
    if ((UploadSelectedScreenshotsMessage::GetType::s_guard & 1) == 0)
    {
        UploadSelectedScreenshotsMessage::GetType::s_guard = UploadSelectedScreenshotsMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00621580_UploadSelectedScreenshotsMessage_Clone.cpp
// FUNCTION: 0x00621580
void *UploadSelectedScreenshotsMessage::Clone()
{
    return new UploadSelectedScreenshotsMessage(*this);
}

// From src/Messaging/0x006215F0_UploadSelectedScreenshotsMessage_InitType.cpp
// FUNCTION: 0x006215F0
void UploadSelectedScreenshotsMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00621610_UploadSelectedScreenshotsMessage_GetName.cpp
// FUNCTION: 0x00621610
void *UploadSelectedScreenshotsMessage::GetName()
{
    static ECBase::ECString s_name(L"UploadSelectedScreenshotsMessage");
    return &s_name;
}

// From src/Messaging/0x00621680_DeleteSelectedScreenshotsMessage_GetType.cpp
// FUNCTION: 0x00621680
void *DeleteSelectedScreenshotsMessage::GetType()
{
    if ((DeleteSelectedScreenshotsMessage::GetType::s_guard & 1) == 0)
    {
        DeleteSelectedScreenshotsMessage::GetType::s_guard = DeleteSelectedScreenshotsMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x006216B0_DeleteSelectedScreenshotsMessage_Clone.cpp
// FUNCTION: 0x006216B0
void *DeleteSelectedScreenshotsMessage::Clone()
{
    return new DeleteSelectedScreenshotsMessage(*this);
}

// From src/Messaging/0x00621720_DeleteSelectedScreenshotsMessage_InitType.cpp
// FUNCTION: 0x00621720
void DeleteSelectedScreenshotsMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00621740_DeleteSelectedScreenshotsMessage_GetName.cpp
// FUNCTION: 0x00621740
void *DeleteSelectedScreenshotsMessage::GetName()
{
    static ECBase::ECString s_name(L"DeleteSelectedScreenshotsMessage");
    return &s_name;
}

// From src/Messaging/0x006217B0_UnselectAllScreenshotsMessage_GetType.cpp
// FUNCTION: 0x006217B0
void *UnselectAllScreenshotsMessage::GetType()
{
    if ((UnselectAllScreenshotsMessage::GetType::s_guard & 1) == 0)
    {
        UnselectAllScreenshotsMessage::GetType::s_guard = UnselectAllScreenshotsMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x006217E0_UnselectAllScreenshotsMessage_Clone.cpp
// FUNCTION: 0x006217E0
void *UnselectAllScreenshotsMessage::Clone()
{
    return new UnselectAllScreenshotsMessage(*this);
}

// From src/Messaging/0x00621850_UnselectAllScreenshotsMessage_InitType.cpp
// FUNCTION: 0x00621850
void UnselectAllScreenshotsMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00621870_UnselectAllScreenshotsMessage_GetName.cpp
// FUNCTION: 0x00621870
void *UnselectAllScreenshotsMessage::GetName()
{
    static ECBase::ECString s_name(L"UnselectAllScreenshotsMessage");
    return &s_name;
}

// From src/Messaging/0x006218E0_ScreenshotInfoChangedMessage_GetType.cpp
// FUNCTION: 0x006218E0
void *ScreenshotInfoChangedMessage::GetType()
{
    if ((ScreenshotInfoChangedMessage::GetType::s_guard & 1) == 0)
    {
        ScreenshotInfoChangedMessage::GetType::s_guard = ScreenshotInfoChangedMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00621910_ScreenshotInfoChangedMessage_Clone.cpp
// FUNCTION: 0x00621910
void *ScreenshotInfoChangedMessage::Clone()
{
    return new ScreenshotInfoChangedMessage(*this);
}

// From src/Messaging/0x00621980_ScreenshotInfoChangedMessage_InitType.cpp
// FUNCTION: 0x00621980
void ScreenshotInfoChangedMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x006219A0_ScreenshotInfoChangedMessage_GetName.cpp
// FUNCTION: 0x006219A0
void *ScreenshotInfoChangedMessage::GetName()
{
    static ECBase::ECString s_name(L"ScreenshotInfoChangedMessage");
    return &s_name;
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void ScreenshotInfoChangedMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadInt32(&screenshotIndex);
}

// From src/Messaging/0x00621A10_GUICanDeleteSSMessage_GetType.cpp
// FUNCTION: 0x00621A10
void *GUICanDeleteSSMessage::GetType()
{
    if ((GUICanDeleteSSMessage::GetType::s_guard & 1) == 0)
    {
        GUICanDeleteSSMessage::GetType::s_guard = GUICanDeleteSSMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00621A40_GUICanDeleteSSMessage_Clone.cpp
// FUNCTION: 0x00621A40
void *GUICanDeleteSSMessage::Clone()
{
    Messages::Message *result = 0;
    result = new GUICanDeleteSSMessage(*this);
    return result;
}

// From src/Messaging/0x00621AB0_GUICanDeleteSSMessage_InitType.cpp
// FUNCTION: 0x00621AB0
void GUICanDeleteSSMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00621AD0_GUICanDeleteSSMessage_GetName.cpp
// FUNCTION: 0x00621AD0
void *GUICanDeleteSSMessage::GetName()
{
    static ECBase::ECString s_name(L"GUICanDeleteSSMessage");
    return &s_name;
}

// the exe folds this body with 0x00774030
void GUICanDeleteSSMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadBool(&flag4);
}

// From src/Messaging/0x00621B40_FilterScreenshotListMessage_GetType.cpp
// FUNCTION: 0x00621B40
void *FilterScreenshotListMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00621B70_FilterScreenshotListMessage_Clone.cpp
// FUNCTION: 0x00621B70
void *FilterScreenshotListMessage::Clone()
{
    return new FilterScreenshotListMessage(*this);
}

// From src/Messaging/0x00621BE0_FilterScreenshotListMessage_InitType.cpp
// FUNCTION: 0x00621BE0
void FilterScreenshotListMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00621C00_FilterScreenshotListMessage_GetName.cpp
// FUNCTION: 0x00621C00
void *FilterScreenshotListMessage::GetName()
{
    static ECBase::ECString s_name(L"FilterScreenshotListMessage");
    return &s_name;
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void FilterScreenshotListMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadInt32(&filterType);
}

// From src/Messaging/0x00621C70_LoadScreenshotInfoMessage_GetType.cpp
// FUNCTION: 0x00621C70
void *LoadScreenshotInfoMessage::GetType()
{
    if ((LoadScreenshotInfoMessage::GetType::s_guard & 1) == 0)
    {
        LoadScreenshotInfoMessage::GetType::s_guard = LoadScreenshotInfoMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00621CA0_LoadScreenshotInfoMessage_Clone.cpp
// FUNCTION: 0x00621CA0
void *LoadScreenshotInfoMessage::Clone()
{
    return new LoadScreenshotInfoMessage(*this);
}

// From src/Messaging/0x00621D10_LoadScreenshotInfoMessage_InitType.cpp
// FUNCTION: 0x00621D10
void LoadScreenshotInfoMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00621D30_LoadScreenshotInfoMessage_GetName.cpp
// FUNCTION: 0x00621D30
void *LoadScreenshotInfoMessage::GetName()
{
    static ECBase::ECString s_name(L"LoadScreenshotInfoMessage");
    return &s_name;
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void LoadScreenshotInfoMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadInt32(&screenshotIndex);
}

// From
// src/GUI/0x00621DA0_GUI_GUICommunityFeatures_HandleMessage_DeleteSelectedScreenshotsMessage.cpp
// FUNCTION: 0x00621DA0
bool GUI::GUICommunityFeatures::HandleMessage_DeleteSelectedScreenshotsMessage(
    const ::DeleteSelectedScreenshotsMessage &message)
{
    PopupData popup;

    if (selectedScreenshotCount == 0)
    {
        popup.first.SetStringId(0x5cf9e);
        *(unsigned char *)&popup.showInputBox = 0;
        popup.locs28[0].SetStringId(0x4f76b);
        popup.slots[0].Assign(L"GUI.DialogBoxClosed");
    }
    else
    {
        popup.first.SetStringId(0x5cf9f);
        *(unsigned char *)&popup.showInputBox = 0;
        popup.locs28[0].SetStringId(0x4f770);
        popup.slots[0].Assign(L"GUICommunityFeatures.GUICanDeleteSS 1");
        popup.locs28[1].SetStringId(0x4f771);
        popup.slots[1].Assign(L"GUICommunityFeatures.GUICanDeleteSS 0");
    }
    GUI::DragonAgeGUISystem *sys = static_cast<GUI::DragonAgeGUISystem *>(g_clientExoApp->guiSystem);
    if (sys != 0)
    {
        sys->ShowPopup(&popup);
    }
    return true;
}

// The achievement list's out-of-line At (its default element 0x00C34068 is the one this file's achievement
// lists use).
// FUNCTION: 0x00621EF0 ECBase::ECDynArray<OnlineFeatures::Achievement*>::At
template void *ECBase::ECDynArray<OnlineFeatures::Achievement *>::At(unsigned int);

// From
// src/GUI/0x00622010_GUI_GUICommunityFeatures_HandleMessage_ClearAchievementStatusMessage.cpp
// FUNCTION: 0x00622010
bool GUI::GUICommunityFeatures::HandleMessage_ClearAchievementStatusMessage(
    const ::ClearAchievementStatusMessage &message)
{
    int index;
    if (EclipseGame::Get() != 0)
    {
        index = message.achievementIndex;
        if (index >= 0)
        {
            ECBase::ECDynArray<int> *arr = &achievementIds;
            if (index < static_cast<int>(arr->InlineSize()))
            {
                EclipseGame::Get()->GetOnlineFeatures()->ClearAchievementStatus(
                    static_cast<unsigned int>(*static_cast<int *>(arr->At(index))));
                GUIAchievementInfo *obj = *attr0e8.GetValueAddress();
                obj->m188.Set(false);
                return true;
            }
        }
    }
    return false;
}

// From src/GUI/0x006220A0_GUI_GUICommunityFeatures_UpdateAchievementText.cpp
// FUNCTION: 0x006220A0
void GUI::GUICommunityFeatures::UpdateAchievementText()
{
    OnlineFeatures *online = EclipseGame::Get()->GetOnlineFeatures();
    LockerManager *ach = online->lockerManager;
    if (ach != 0)
    {
        if (EclipseGame::Get()->GetOnlineFeatures()->isLoggedIn == 1)
        {
            ECBase::ECString::Format(attr0c0.GetValueAddress(), LocString(0x610aa).GetText()->c_str(),
                                     ach->lockerFileCount, ach->maxLockerFiles);
            attr0c0.NotifyObservers();
            return;
        }
    }
    attr0c0.Set(*LocString(0x610a9).GetText());
}

// From
// src/GUI/0x006221D0_GUI_GUICommunityFeatures_RegisterHandler_ClearAchievementStatusMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICommunityFeatures, ClearAchievementStatusMessage,
                                                        &GUI::GUICommunityFeatures::HandleMessage>
    Handler_0x006221D0;

template <> inline Handler_0x006221D0::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUICommunityFeatures::HandleMessage_ClearAchievementStatusMessage);
}

// FUNCTION: 0x006221D0
void GUI::GUICommunityFeatures::RegisterHandler_ClearAchievementStatusMessage()
{
    Handler_0x006221D0 *h = new Handler_0x006221D0;
    if ((ClearAchievementStatusMessage::GetType::s_guard & 1) == 0)
    {
        ClearAchievementStatusMessage::GetType::s_guard |= 1;
        ClearAchievementStatusMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    AsRegistry(this)->Register(&s_classInfo, &ClearAchievementStatusMessage::s_classInfo, h);
}

// From
// src/GUI/0x00622250_GUI_GUICommunityFeatures_RegisterHandler_RetrieveScreenshotListMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICommunityFeatures, RetrieveScreenshotListMessage,
                                                        &GUI::GUICommunityFeatures::HandleMessage>
    Handler_0x00622250;

template <> inline Handler_0x00622250::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUICommunityFeatures::HandleMessage_RetrieveScreenshotListMessage);
}

// FUNCTION: 0x00622250
void GUI::GUICommunityFeatures::RegisterHandler_RetrieveScreenshotListMessage()
{
    Handler_0x00622250 *h = new Handler_0x00622250;
    if ((RetrieveScreenshotListMessage::GetType::s_guard & 1) == 0)
    {
        RetrieveScreenshotListMessage::GetType::s_guard |= 1;
        RetrieveScreenshotListMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    AsRegistry(this)->Register(&s_classInfo, &RetrieveScreenshotListMessage::s_classInfo, h);
}

// From
// src/GUI/0x006222D0_GUI_GUICommunityFeatures_RegisterHandler_DeleteSelectedScreenshotsMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICommunityFeatures, DeleteSelectedScreenshotsMessage,
                                                        &GUI::GUICommunityFeatures::HandleMessage>
    Handler_0x006222D0;

template <> inline Handler_0x006222D0::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUICommunityFeatures::HandleMessage_DeleteSelectedScreenshotsMessage);
}

// FUNCTION: 0x006222D0
void GUI::GUICommunityFeatures::RegisterHandler_DeleteSelectedScreenshotsMessage()
{
    Handler_0x006222D0 *h = new Handler_0x006222D0;
    if ((DeleteSelectedScreenshotsMessage::GetType::s_guard & 1) == 0)
    {
        DeleteSelectedScreenshotsMessage::GetType::s_guard |= 1;
        DeleteSelectedScreenshotsMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    AsRegistry(this)->Register(&s_classInfo, &DeleteSelectedScreenshotsMessage::s_classInfo, h);
}

// FUNCTION: 0x00622350
void GUI::GUIScreenshotInfo::Init(const ECBase::ECString *a, const ECBase::ECString *b, const ECBase::ECString *c,
                                  const ECBase::ECString *d, const ECBase::ECString *e, const ECBase::ECString *f,
                                  const ECBase::ECString *g, const ECBase::ECString *h, bool i, bool j, bool k, bool l)
{
    AddNamedMember(L"Filename", &a58);
    AddNamedMember(L"Title", &a80);
    AddNamedMember(L"Description", &aa8);
    AddNamedMember(L"Date", &ad0);
    AddNamedMember(L"Hero", &af8);
    AddNamedMember(L"HeroClassID", &a120);
    AddNamedMember(L"Status", &a148);
    AddNamedMember(L"Type", &a170);
    AddNamedMember(L"Online", &a1a8);
    AddNamedMember(L"Selected", &attr1b8);
    AddNamedMember(L"Display", &a1c8);
    AddNamedMember(L"InfoChanged", &a1d8);
    AddNamedMember(L"Aspect", &a198);
    a58.Set(*a);
    a80.Set(*b);
    aa8.Set(*c);
    ad0.Set(*d);
    af8.Set(*e);
    a120.Set(*f);
    a148.Set(*g);
    a170.Set(*h);
    a1a8.Set(i);
    attr1b8.Set(j);
    a1c8.Set(k);
    a1d8.Set(l);
    a198.Set(0.0f);
    loaded = false;
    category = 0;
}

// From src/GUI/0x00622A00_GUI_GUICommunityFeatures_GUIAchievementInfo_Init.cpp
// FUNCTION: 0x00622A00
void GUI::GUICommunityFeatures::GUIAchievementInfo::Init(OnlineFeatures::Achievement *a)
{
    AddNamedMember(L"ID", &m58);
    AddNamedMember(L"Points", &m68);
    AddNamedMember(L"Title", &m78);
    AddNamedMember(L"Description", &mA0);
    AddNamedMember(L"Requires", &mC8);
    AddNamedMember(L"HowToUnlock", &mF0);
    AddNamedMember(L"Icon", &m118);
    AddNamedMember(L"UnlockedDate", &m140);
    AddNamedMember(L"Unlocked", &m168);
    AddNamedMember(L"Online", &m178);
    AddNamedMember(L"New", &m188);
    AddNamedMember(L"Secret", &m198);
    m58.Set(a->id);
    m68.Set(static_cast<int>(a->points));
    m78.Set(a->str48);
    mA0.Set(a->str64);
    mC8.Set(a->str80);
    mF0.Set(a->str9C);
    m118.Set(a->strF0);
    m140.Set(a->strD4);
    m168.Set(AsBoolRef(a->isUnlocked));
    m178.Set(AsBoolRef(a->isOnline));
    m188.Set(AsBoolRef(a->isNew));
    m198.Set(AsBoolRef(a->isSecret));
}

// From
// src/GUI/0x00623060_GUI_GUICommunityFeatures_tagFilterData_tagFilterData.cpp
// FUNCTION: 0x00623060
GUI::GUICommunityFeatures::tagFilterData::tagFilterData(ECBase::ECString name, ShotFilter value)
    : sFilterName(ECBase::ECString())
{
    AddNamedMember(L"sFilterName", &sFilterName);
    *sFilterName.GetValueAddress() = name;
    filter = value;
}

// From
// src/GUI/0x006231C0_GUI_GUICommunityFeatures_tagFilterData_tagFilterData.cpp
// tagFilterData declares no destructor: the compiler-generated one (no vftable
// stores, as in the exe) is emitted here.
// FUNCTION: 0x006231C0 GUI::GUICommunityFeatures::tagFilterData::~tagFilterData
void EmitGUICommunityFeaturestagFilterDataDestructor(GUI::GUICommunityFeatures::tagFilterData *object)
{
    object->GUI::GUICommunityFeatures::tagFilterData::~tagFilterData();
}

// From
// src/GUI/0x00623240_GUI_GUICommunityFeatures_HandleMessage_SelectScreenshotMessage.cpp
// FUNCTION: 0x00623240
bool GUI::GUICommunityFeatures::HandleMessage_SelectScreenshotMessage(const ::SelectScreenshotMessage &message)
{
    if (message.screenshotIndex >= 0 &&
        message.screenshotIndex < static_cast<int>(attr128.GetValueAddress()->InlineSize()) &&
        (*attr128.GetValueAddress())[message.screenshotIndex] != 0 &&
        (*static_cast<GUIScreenshotInfo **>(attr128.GetValueAddress()->At(message.screenshotIndex)))->attr1b8.Get() !=
            message.isSelected)
    {
        (*static_cast<GUIScreenshotInfo **>(attr128.GetValueAddressForChange()->At(message.screenshotIndex)))
            ->attr1b8.Set(message.isSelected);
        selectedScreenshotCount += (message.isSelected == 1) ? 1 : -1;
        return true;
    }
    return false;
}

// From
// src/GUI/0x00623310_GUI_GUICommunityFeatures_HandleMessage_UnselectAllScreenshotsMessage.cpp
// FUNCTION: 0x00623310
bool GUI::GUICommunityFeatures::HandleMessage_UnselectAllScreenshotsMessage(
    const ::UnselectAllScreenshotsMessage &message)
{
    GUICommunityFeatures *volatile self = this;
    unsigned int i = 0;
    ECBase::ECDynArray<GUIScreenshotInfo *> *a = attr128.GetValueAddressForChange();
    for (; i < a->InlineSize(); ++i)
    {
        GUIScreenshotInfo *info = (*attr128.GetValueAddressForChange())[i];
        info->attr1b8.Set(false);
    }
    attr128.NotifyObservers();
    self->selectedScreenshotCount = 0;
    return true;
}

// From
// src/GUI/0x006233B0_GUI_GUICommunityFeatures_HandleMessage_UploadSelectedScreenshotsMessage.cpp
// FUNCTION: 0x006233B0
bool GUI::GUICommunityFeatures::HandleMessage_UploadSelectedScreenshotsMessage(
    const ::UploadSelectedScreenshotsMessage &message)
{
    unsigned char allowed = EclipseGame::Get()->GetOnlineFeatures()->isLoggedIn;
    _ReadWriteBarrier();
    if (!allowed)
    {
        ShowUploadPopup(0x5cf9d);
        return false;
    }
    else
    {
        LockerUploadRequest req;
        ECBase::ECDynArray<GUIScreenshotInfo *> *v = attr128.GetValueAddress();
        if (EclipseGame::Get())
        {
            LockerManager *lm = EclipseGame::Get()->GetOnlineFeatures()->lockerManager;
            if (lm)
            {
                if (EclipseGame::Get()->GetOnlineFeatures()->storeAvailable == 1)
                {
                    int count = 0;
                    for (unsigned int i = 0; i < v->size(); ++i)
                    {
                        GUIScreenshotInfo *info = (*v)[i];
                        if (info && info->attr1b8.Get() == true)
                        {
                            count = count + 1;
                        }
                    }
                    if (lm->lockerFileCount + count > lm->maxLockerFiles)
                    {
                        ShowUploadPopup(0x5b69e);
                        return false;
                    }
                }
            }
        }
        for (unsigned int j = 0; j < v->size(); ++j)
        {
            GUIScreenshotInfo *info = (*v)[j];
            if (info && info->attr1b8.Get() == true)
            {
                req.fileName = *info->a58.GetValueAddress();
                req.category = UploadCategoryOf(info->category);
                req.description = *info->aa8.GetValueAddress();
                req.overwrite = true;
                if (EclipseGame::Get())
                {
                    ScopedECString tag(req.fileName, 15);
                    EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x50534352, tag.ptr(), 0);
                    EclipseGame::Get()->GetOnlineFeatures()->QueueLockerUpload(req);
                }
            }
        }
        return true;
    }
}

// From
// src/GUI/0x00623780_GUI_GUICommunityFeatures_HandleMessage_GUICanDeleteSSMessage.cpp
// FUNCTION: 0x00623780
bool GUI::GUICommunityFeatures::HandleMessage_GUICanDeleteSSMessage(const ::GUICanDeleteSSMessage &message)
{
    IGUISystem *system = g_clientExoApp->guiSystem;
    if (system)
    {
        GUI::DialogBoxClosedMessage closed;
        Messages::Send(&closed, system);
    }
    if (message.flag4 == 1)
    {
        for (unsigned int i = 0; i < attr128.GetValueAddress()->InlineSize(); ++i)
        {
            GUIScreenshotInfo *info = (*attr128.GetValueAddress())[i];
            if (info && info->attr1b8.Get() == true)
            {
                ECFileAccess::DeleteFile(*info->a58.GetValueAddress());
            }
        }
        RefreshData();
    }
    return true;
}

// From src/GUI/0x00623880_GUI_GUICommunityFeatures_ApplyFilter.cpp
// FUNCTION: 0x00623880
void GUI::GUICommunityFeatures::ApplyFilter(int filter)
{
    if (filter < 0)
        return;
    ECBase::ECDynArray<tagFilterData *> *filters = attr154.GetValueAddress();
    if (filter >= (int)filters->InlineSize())
        return;
    ShotFilter predicate = (*filters)[filter]->filter;
    ShotFilter volatile savedPredicate = predicate;
    if (!predicate)
        return;
    unsigned int i = 0;
    ECBase::ECDynArray<GUIScreenshotInfo *> *screenshots = attr128.GetValueAddressForChange();
    ECBase::ECDynArray<GUIScreenshotInfo *> *volatile savedScreenshots = screenshots;
    for (; i < screenshots->InlineSize(); ++i)
    {
        GUIScreenshotInfo *shot = (*attr128.GetValueAddressForChange())[i];
        if (shot)
        {
            ShotFilter fn = predicate;
            shot->a1c8.Set(fn(shot));
            shot->attr1b8.Set(false);
            screenshots = savedScreenshots;
            predicate = savedPredicate;
        }
    }
    selectedScreenshotCount = 0;
}

// From
// src/GUI/0x006239C0_GUI_GUICommunityFeatures_RegisterHandler_SelectScreenshotMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICommunityFeatures, SelectScreenshotMessage,
                                                        &GUI::GUICommunityFeatures::HandleMessage>
    Handler_0x006239C0;

template <> inline Handler_0x006239C0::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUICommunityFeatures::HandleMessage_SelectScreenshotMessage);
}

// FUNCTION: 0x006239C0
void GUI::GUICommunityFeatures::RegisterHandler_SelectScreenshotMessage()
{
    Handler_0x006239C0 *h = new Handler_0x006239C0;
    if ((SelectScreenshotMessage::GetType::s_guard & 1) == 0)
    {
        SelectScreenshotMessage::GetType::s_guard |= 1;
        SelectScreenshotMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    AsRegistry(this)->Register(&s_classInfo, &SelectScreenshotMessage::s_classInfo, h);
}

// From
// src/GUI/0x00623A40_GUI_GUICommunityFeatures_RegisterHandler_UploadSelectedScreenshotsMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICommunityFeatures, UploadSelectedScreenshotsMessage,
                                                        &GUI::GUICommunityFeatures::HandleMessage>
    Handler_0x00623A40;

template <> inline Handler_0x00623A40::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUICommunityFeatures::HandleMessage_UploadSelectedScreenshotsMessage);
}

// FUNCTION: 0x00623A40
void GUI::GUICommunityFeatures::RegisterHandler_UploadSelectedScreenshotsMessage()
{
    Handler_0x00623A40 *h = new Handler_0x00623A40;
    if ((UploadSelectedScreenshotsMessage::GetType::s_guard & 1) == 0)
    {
        UploadSelectedScreenshotsMessage::GetType::s_guard |= 1;
        UploadSelectedScreenshotsMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    AsRegistry(this)->Register(&s_classInfo, &UploadSelectedScreenshotsMessage::s_classInfo, h);
}

// From
// src/GUI/0x00623AC0_GUI_GUICommunityFeatures_RegisterHandler_UnselectAllScreenshotsMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICommunityFeatures, UnselectAllScreenshotsMessage,
                                                        &GUI::GUICommunityFeatures::HandleMessage>
    Handler_0x00623AC0;

template <> inline Handler_0x00623AC0::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUICommunityFeatures::HandleMessage_UnselectAllScreenshotsMessage);
}

// FUNCTION: 0x00623AC0
void GUI::GUICommunityFeatures::RegisterHandler_UnselectAllScreenshotsMessage()
{
    Handler_0x00623AC0 *h = new Handler_0x00623AC0;
    if ((UnselectAllScreenshotsMessage::GetType::s_guard & 1) == 0)
    {
        UnselectAllScreenshotsMessage::GetType::s_guard |= 1;
        UnselectAllScreenshotsMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    AsRegistry(this)->Register(&s_classInfo, &UnselectAllScreenshotsMessage::s_classInfo, h);
}

// From
// src/GUI/0x00623B40_GUI_GUICommunityFeatures_RegisterHandler_GUICanDeleteSSMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICommunityFeatures, GUICanDeleteSSMessage,
                                                        &GUI::GUICommunityFeatures::HandleMessage>
    Handler_0x00623B40;

template <> inline Handler_0x00623B40::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUICommunityFeatures::HandleMessage_GUICanDeleteSSMessage);
}

// FUNCTION: 0x00623B40
void GUI::GUICommunityFeatures::RegisterHandler_GUICanDeleteSSMessage()
{
    Handler_0x00623B40 *h = new Handler_0x00623B40;
    if ((GUICanDeleteSSMessage::GetType::s_guard & 1) == 0)
    {
        GUICanDeleteSSMessage::GetType::s_guard |= 1;
        GUICanDeleteSSMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    AsRegistry(this)->Register(&s_classInfo, &GUICanDeleteSSMessage::s_classInfo, h);
}

// FUNCTION: 0x00623BC0
GUI::GUIScreenshotInfo::GUIScreenshotInfo()
    : a58(ECBase::ECString()), a80(ECBase::ECString()), aa8(ECBase::ECString()), ad0(ECBase::ECString()),
      af8(ECBase::ECString()), a120(ECBase::ECString()), a148(ECBase::ECString()), a170(ECBase::ECString()), a198(0.0f),
      a1a8(false), attr1b8(false), a1c8(false), a1d8(false)
{
    InitEmpty(this, L"", L"", L"", L"", L"", L"", L"", L"");
}

// FUNCTION: 0x00623FE0
GUI::GUIScreenshotInfo::~GUIScreenshotInfo()
{
}

// From
// src/GUI/0x00624140_GUI_GUICommunityFeatures_GUIAchievementInfo_GUIAchievementInfo.cpp
// FUNCTION: 0x00624140
GUI::GUICommunityFeatures::GUIAchievementInfo::GUIAchievementInfo()
    : m58(0), m68(0), m78(ECBase::ECString()), mA0(ECBase::ECString()), mC8(ECBase::ECString()),
      mF0(ECBase::ECString()), m118(ECBase::ECString()), m140(ECBase::ECString()), m168(false), m178(false),
      m188(false), m198(false)
{
    OnlineFeatures::Achievement a;
    Init(&a);
}

// From
// src/GUI/0x006243D0_GUI_GUICommunityFeatures_GUIAchievementInfo_GUIAchievementInfo.cpp
// FUNCTION: 0x006243D0
GUI::GUICommunityFeatures::GUIAchievementInfo::~GUIAchievementInfo()
{
}

// From
// src/GUI/0x00624510_GUI_GUICommunityFeatures_GUIAchievementInfo_GUIAchievementInfo.cpp
// FUNCTION: 0x00624510
GUI::GUICommunityFeatures::GUIAchievementInfo::GUIAchievementInfo(OnlineFeatures::Achievement *record)
    : m58(0), m68(0), m78(ECBase::ECString()), mA0(ECBase::ECString()), mC8(ECBase::ECString()),
      mF0(ECBase::ECString()), m118(ECBase::ECString()), m140(ECBase::ECString()), m168(false), m178(false),
      m188(false), m198(false)
{
    Init(record);
}

// From
// src/GUI/0x006246F0_GUI_GUICommunityFeatures_HandleMessage_RetrieveAchievementInfoMessage.cpp
// FUNCTION: 0x006246F0
bool GUI::GUICommunityFeatures::HandleMessage_RetrieveAchievementInfoMessage(
    const ::RetrieveAchievementInfoMessage &message)
{
    GUICommunityFeatures *self = this;
    if (EclipseGame::Get() != 0)
    {
        register int index = message.achievementIndex;
        if (index >= 0)
        {
            ECBase::ECDynArray<int> *arr = &achievementIds;
            int count = static_cast<int>(arr->InlineSize());
            if (index < count)
            {
                OnlineFeatures::Achievement ach = EclipseGame::Get()->GetOnlineFeatures()->GetAchievement(
                    static_cast<unsigned int>(*static_cast<int *>(arr->At(index))));
                if (self->attr0e8.Get() != 0)
                {
                    delete self->attr0e8.Get();
                    self->attr0e8.Set(0);
                }
                self->attr0e8.Set(new GUIAchievementInfo(&ach));
                return true;
            }
        }
    }
    return false;
}

// From
// src/GUI/0x00624850_GUI_GUICommunityFeatures_HandleMessage_FilterScreenshotListMessage.cpp
// FUNCTION: 0x00624850
bool GUI::GUICommunityFeatures::HandleMessage_FilterScreenshotListMessage(const ::FilterScreenshotListMessage &message)
{
    ApplyFilter(message.filterType);
    return true;
}

// From
// src/GUI/0x00624870_GUI_GUICommunityFeatures_RegisterHandler_RetrieveAchievementInfoMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICommunityFeatures, RetrieveAchievementInfoMessage,
                                                        &GUI::GUICommunityFeatures::HandleMessage>
    Handler_0x00624870;

template <> inline Handler_0x00624870::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUICommunityFeatures::HandleMessage_RetrieveAchievementInfoMessage);
}

// FUNCTION: 0x00624870
void GUI::GUICommunityFeatures::RegisterHandler_RetrieveAchievementInfoMessage()
{
    Handler_0x00624870 *h = new Handler_0x00624870;
    if ((RetrieveAchievementInfoMessage::GetType::s_guard & 1) == 0)
    {
        RetrieveAchievementInfoMessage::GetType::s_guard |= 1;
        RetrieveAchievementInfoMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    AsRegistry(this)->Register(&s_classInfo, &RetrieveAchievementInfoMessage::s_classInfo, h);
}

// From
// src/GUI/0x006248F0_GUI_GUICommunityFeatures_RegisterHandler_FilterScreenshotListMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICommunityFeatures, FilterScreenshotListMessage,
                                                        &GUI::GUICommunityFeatures::HandleMessage>
    Handler_0x006248F0;

template <> inline Handler_0x006248F0::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUICommunityFeatures::HandleMessage_FilterScreenshotListMessage);
}

// FUNCTION: 0x006248F0
void GUI::GUICommunityFeatures::RegisterHandler_FilterScreenshotListMessage()
{
    Handler_0x006248F0 *h = new Handler_0x006248F0;
    if ((FilterScreenshotListMessage::GetType::s_guard & 1) == 0)
    {
        FilterScreenshotListMessage::GetType::s_guard |= 1;
        FilterScreenshotListMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    AsRegistry(this)->Register(&s_classInfo, &FilterScreenshotListMessage::s_classInfo, h);
}

// FUNCTION: 0x00624CD0 ECBase::ECList<ECFileAccess::DirectoryEntry>::`default constructor closure'

// From src/GUI/0x00624E00_GUI_GUICommunityFeatures_GUICommunityFeatures.cpp
// FUNCTION: 0x00624E00
GUI::GUICommunityFeatures::~GUICommunityFeatures()
{
    if (attr0e8.Get())
    {
        GUIAchievementInfo *p = attr0e8.Get();
        if (p)
        {
            delete p;
        }
        attr0e8.Set(0);
    }
    attr128.GetValueAddress()->DestroyAll(false);
    attr154.GetValueAddress()->DestroyAll(false);
}

// From src/GUI/0x00624FA0_GUI_GUICommunityFeatures_GetClassInfo.cpp
// FUNCTION: 0x00624FA0
Messages::ClassInfo *GUI::GUICommunityFeatures::GetClassInfo()
{
    return StaticClassInfo();
}

// From
// src/GUI/0x00625100_GUI_GUICommunityFeatures_GUICommunityFeatures_constGUICommunityFeatures.cpp
// FUNCTION: 0x00625100
GUI::GUICommunityFeatures::GUICommunityFeatures(const GUICommunityFeatures &other)
    : GUI::GUIScene(other), attr0c0(other.attr0c0), attr0e8(other.attr0e8), attr0f8(other.attr0f8),
      attr108(other.attr108), attr118(other.attr118), attr128(other.attr128), attr144(other.attr144),
      attr154(other.attr154), selectedFilterIndex(other.selectedFilterIndex),
      selectedScreenshotCount(other.selectedScreenshotCount), pendingUploadFileName(other.pendingUploadFileName),
      attr194(other.attr194), achievementIds(other.achievementIds)
{
}

// From
// src/GUI/0x00625270_GUI_GUICommunityFeatures_HandleMessage_RetrieveAchievementListMessage.cpp
// FUNCTION: 0x00625270
bool GUI::GUICommunityFeatures::HandleMessage_RetrieveAchievementListMessage(
    const ::RetrieveAchievementListMessage &message)
{
    if (EclipseGame::Get() != 0)
    {
        EclipseGame *game = EclipseGame::Get();
        OnlineFeatures *online = game->GetOnlineFeatures();
        ECBase::ECDynArray<unsigned int> *rawList = online->GetAchievementList();
        ECBase::ECDynArray<OnlineFeatures::Achievement *> *list =
            reinterpret_cast<ECBase::ECDynArray<OnlineFeatures::Achievement *> *>(rawList);
        if (list != 0)
        {
            attr0f8.Set(0);
            achievementIds.Clear(false);
            for (unsigned int index = 0; index < list->size(); ++index)
            {
                OnlineFeatures::Achievement *s = (*list)[index];
                if (s != 0)
                {
                    s = (*list)[index];
                    if (s->isDefaultGroup == 1)
                    {
                        s = (*list)[index];
                        if (s->requiredCount != -1)
                        {
                            attr0f8 += 1;
                            OnlineFeatures::Achievement *r =
                                *static_cast<OnlineFeatures::Achievement **>(list->At(index));
                            achievementIds.push_back(r->id);
                        }
                    }
                }
            }
            return true;
        }
        return true;
    }
    return true;
}

// From src/GUI/0x00625390_GUI_GUICommunityFeatures_OnShow.cpp
// FUNCTION: 0x00625390
void GUI::GUICommunityFeatures::OnShow()
{
    AddFilterIfMissing(attr154.GetValueAddress(), new tagFilterData(LocString(0x61399).GetText()->c_str(), IsAnyShot));
    AddFilterIfMissing(attr154.GetValueAddress(),
                       new tagFilterData(LocString(0x6139a).GetText()->c_str(), IsAchievementShot));
    AddFilterIfMissing(attr154.GetValueAddress(),
                       new tagFilterData(LocString(0x6139b).GetText()->c_str(), IsPlayerShot));
    AddFilterIfMissing(attr154.GetValueAddress(),
                       new tagFilterData(LocString(0x6139c).GetText()->c_str(), IsStoryShot));
    RefreshData();
    UpdateAchievementText();
    GUIScene::OnShow();
}

// From src/GUI/0x006256E0_GUI_GUICommunityFeatures_ClearScreenshots.cpp
// FUNCTION: 0x006256E0
void GUI::GUICommunityFeatures::ClearScreenshots()
{
    attr128.GetValueAddress()->DestroyAll(0);
    selectedScreenshotCount = 0;
    attr118.Set(0);
}

// From
// src/GUI/0x00625720_GUI_GUICommunityFeatures_RegisterHandler_RetrieveAchievementListMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICommunityFeatures, RetrieveAchievementListMessage,
                                                        &GUI::GUICommunityFeatures::HandleMessage>
    Handler_0x00625720;

template <> inline Handler_0x00625720::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUICommunityFeatures::HandleMessage_RetrieveAchievementListMessage);
}

// FUNCTION: 0x00625720
void GUI::GUICommunityFeatures::RegisterHandler_RetrieveAchievementListMessage()
{
    Handler_0x00625720 *h = new Handler_0x00625720;
    if ((RetrieveAchievementListMessage::GetType::s_guard & 1) == 0)
    {
        RetrieveAchievementListMessage::GetType::s_guard |= 1;
        RetrieveAchievementListMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    AsRegistry(this)->Register(&s_classInfo, &RetrieveAchievementListMessage::s_classInfo, h);
}

// From src/GUI/0x006257A0_GUI_GUICommunityFeatures_Clone.cpp
// FUNCTION: 0x006257A0
SmartData::SmartObject *GUI::GUICommunityFeatures::Clone()
{
    return new GUICommunityFeatures(*this);
}

extern CClientOptions *g_ClientOptions;

namespace ECFileAccess
{
bool __cdecl FindFiles(const ECBase::ECString &path, const ECBase::ECString &pattern,
                       ECBase::ECList<DirectoryEntry> &files, bool sort);

}

template __declspec(noinline) std::list<ECFileAccess::DirectoryEntry>::size_type std::list<
    ECFileAccess::DirectoryEntry>::size() const;

template <>
inline __declspec(noinline) std::pair<std::list<ECFileAccess::DirectoryEntry>::iterator, bool>::pair()
    : first(), second()
{
}

inline __declspec(noinline) ECFileAccess::DirectoryEntry *ECBase::ECList<ECFileAccess::DirectoryEntry>::front(
    Cursor *cursor)
{
    if (empty())
    {
        cursor->second = false;
        return &defaultValue;
    }
    cursor->first = begin();
    cursor->second = true;
    return &*cursor->first;
}

inline __declspec(noinline) ECFileAccess::DirectoryEntry *ECBase::ECList<ECFileAccess::DirectoryEntry>::GetNext(
    Cursor *cursor)
{
    if (cursor->second)
    {
        ++cursor->first;
        if (cursor->first == end())
        {
            cursor->second = false;
        }
        else
        {
            return &*cursor->first;
        }
    }
    return &defaultValue;
}

__forceinline ECFileAccess::DirectoryEntry::DirectoryEntry() : lastWriteTime(0), fileSize(0), isDirectory(false)
{
}

// FUNCTION: 0x00625830
void GUI::GUICommunityFeatures::RefreshData()
{
    ClearScreenshots();
    ECBase::ECList<ECFileAccess::DirectoryEntry> lists[3];
    for (unsigned int i = 0; i < 3; ++i)
    {
        const wchar_t *folder = ScreenshotFolderOf(i);
        ECFileAccess::FindFiles(ECFileAccess::Aliases::Get()->Find(static_cast<const ECBase::ECString &>(folder)),
                                L"*.jpg", lists[i], true);
        attr118 += (int)lists[i].size();
    }
    ECBase::ECDynArray<GUIScreenshotInfo *> *screenshots = attr128.GetValueAddress();
    screenshots->ReserveIfAboveSize(attr118.Get());
    ECBase::ECList<ECFileAccess::DirectoryEntry>::Cursor cursor;
    for (unsigned int i = 0; i < 3; ++i)
    {
        ECBase::ECString folder =
            ECFileAccess::Aliases::Get()->Find(static_cast<const ECBase::ECString &>(ScreenshotFolderOf(i)));
        lists[i].front(&cursor);
        while (cursor.second)
        {
            ECFileAccess::DirectoryEntry &entry = cursor.second ? *cursor.first : lists[i].defaultValue;
            GUIScreenshotInfo *info = new GUIScreenshotInfo();
            if (info != 0)
            {
                info->a58.Set(folder + entry.name);
                info->attr1b8.Set(false);
                info->a1d8.Set(false);
                info->a1c8.Set(true);
                info->category = (int)i;
                screenshots->push_back(info);
            }
            lists[i].GetNext(&cursor);
        }
    }
    ApplyFilter(g_ClientOptions->screenshotFilterOption.Get());
}

// From src/GUI/0x006264D0_GUI_GUICommunityFeatures_ReadScreenshotInfoAt.cpp
// FUNCTION: 0x006264D0
void GUI::GUICommunityFeatures::ReadScreenshotInfoAt(int index)
{
    if (index < 0)
    {
        return;
    }
    ECBase::ECDynArray<GUIScreenshotInfo *> *arr = attr128.GetValueAddress();
    if (index >= static_cast<int>(arr->InlineSize()))
    {
        return;
    }
    GUIScreenshotInfo *info = (*arr)[index];
    if (info == 0)
    {
        return;
    }
    if (info->a1d8.Get() != true)
    {
        return;
    }
    ECFileAccess::JPGFileAccess jpg(info->a58.GetValueAddress(), (void *)DAT_00AF0448, (void *)DAT_00AF0458, (void *)2);
    if (jpg.handle != (HANDLE)-1 && jpg.isDragonAgeImage == 1)
    {
        ECFileAccess::ImageTextInfo imageText((ECBase::ECString()));
        {
            ScopedECString key(L"Hero");
            ECBase::ECString &v = imageText.map[key.get()];
            v = *info->af8.GetValueAddress();
        }
        {
            ScopedECString key(L"HeroClassID");
            ECBase::ECString &v = imageText.map[key.get()];
            v = *info->a120.GetValueAddress();
        }
        {
            ScopedECString key(L"Date");
            ECBase::ECString &v = imageText.map[key.get()];
            v = *info->ad0.GetValueAddress();
        }
        {
            ScopedECString key(L"Description");
            ECBase::ECString &v = imageText.map[key.get()];
            v = *info->aa8.GetValueAddress();
        }
        {
            ScopedECString key(L"Title");
            ECBase::ECString &v = imageText.map[key.get()];
            v = *info->a80.GetValueAddress();
        }
        {
            ScopedECString key(L"Type");
            ECBase::ECString &v = imageText.map[key.get()];
            v = *info->a170.GetValueAddress();
        }
        {
            ScopedECString key(L"Status");
            ECBase::ECString &v = imageText.map[key.get()];
            v = *info->a148.GetValueAddress();
        }
        jpg.WriteExifIfAny(&imageText);
        info->a1d8.Set(false);
    }
}

// From
// src/GUI/0x00626850_GUI_GUICommunityFeatures_SaveChangedScreenshotInfo.cpp
// FUNCTION: 0x00626850
void GUI::GUICommunityFeatures::SaveChangedScreenshotInfo()
{
    unsigned int index = 0;
    ECBase::ECDynArray<GUIScreenshotInfo *> *list = attr128.GetValueAddressForChange();
    while (index < list->InlineSize())
    {
        ReadScreenshotInfoAt(index);
        ++index;
    }
}

// From
// src/GUI/0x00626890_GUI_GUICommunityFeatures_HandleMessage_ScreenshotInfoChangedMessage.cpp
// FUNCTION: 0x00626890
bool GUI::GUICommunityFeatures::HandleMessage_ScreenshotInfoChangedMessage(
    const ::ScreenshotInfoChangedMessage &message)
{
    ReadScreenshotInfoAt(message.screenshotIndex);
    return true;
}

// From
// src/GUI/0x006268B0_GUI_GUICommunityFeatures_HandleMessage_LoadScreenshotInfoMessage.cpp
// FUNCTION: 0x006268B0
bool GUI::GUICommunityFeatures::HandleMessage_LoadScreenshotInfoMessage(const ::LoadScreenshotInfoMessage &message)
{
    int idx = message.screenshotIndex;
    ECBase::ECDynArray<GUIScreenshotInfo *> *arr = attr128.GetValueAddress();
    if (idx >= 0)
    {
        if (idx < static_cast<int>(arr->InlineSize()))
        {
            GUIScreenshotInfo *info = (*arr)[idx];
            if (info != 0 && !info->loaded)
            {
                ECFileAccess::JPGFileAccess f(info->a58.GetValueAddress(), (void *)DAT_00AF0448, (void *)DAT_00AF0458,
                                              (void *)2);
                if (f.handle != (void *)-1 && f.isDragonAgeImage)
                {
                    {
                        ScopedECString key(L"Hero");
                        ECBase::ECString &v = f.imageText.map[key.get()];
                        info->af8.Set(v);
                    }
                    {
                        ScopedECString key(L"HeroClassID");
                        ECBase::ECString &v = f.imageText.map[key.get()];
                        info->a120.Set(v);
                    }
                    {
                        ScopedECString key(L"Date");
                        ECBase::ECString &v = f.imageText.map[key.get()];
                        info->ad0.Set(v);
                    }
                    {
                        ScopedECString key(L"Status");
                        SetStatusFromLoc(info->a1a8, f.imageText.map[key.get()], LocString(0x5c000));
                    }
                    {
                        ScopedECString key(L"Title");
                        ECBase::ECString &v = f.imageText.map[key.get()];
                        info->a80.Set(v);
                    }
                    {
                        ScopedECString key(L"Description");
                        ECBase::ECString &v = f.imageText.map[key.get()];
                        info->aa8.Set(v);
                    }
                    {
                        ScopedECString key(L"Type");
                        ECBase::ECString &v = f.imageText.map[key.get()];
                        info->a170.Set(v);
                    }
                    {
                        ScopedECString key(L"Status");
                        ECBase::ECString &v = f.imageText.map[key.get()];
                        info->a148.Set(v);
                    }
                    {
                        ScopedECString key(L"Aspect");
                        ECBase::ECString &v = f.imageText.map[key.get()];
                        info->a198.Set(v.WideToFloat());
                    }
                    info->loaded = true;
                }
                else
                {
                    ScopedECString empty(L"");
                    info->a58.Set(empty.get());
                }
            }
        }
    }
    return true;
}

// From src/GUI/0x00626D00_GUI_GUICommunityFeatures_ReadPendingScreenshot.cpp
// FUNCTION: 0x00626D00
void GUI::GUICommunityFeatures::ReadPendingScreenshot()
{
    GUIScreenshotInfo *element;
    GUIScreenshotInfo *found = 0;
    unsigned int i = 0;
    ECBase::ECDynArray<GUIScreenshotInfo *> *list = attr128.GetValueAddressForChange();
    for (; i < ShotArraySize(list); ++i)
    {
        element = ShotArrayGet(list, i);
        if (element != 0)
        {
            if (element->a58.GetValueAddress()->EqualsNoCase(pendingUploadFileName))
            {
                found = element;
                break;
            }
        }
    }
    ECFileAccess::JPGFileAccess file(&pendingUploadFileName, (void *)DAT_00AF0448, (void *)DAT_00AF0458, (void *)2);
    if (file.handle != (void *)-1 && file.isDragonAgeImage)
    {
        AssignLocalizedExif(file.imageText.map, LocString(0x5c000), L"Status");
        bool isType;
        isType = EqualsLocalizedExif(file.imageText.map, LocString(0x61bbc), "Type");
        if (isType)
        {
            AssignLocalizedExif(file.imageText.map, LocString(0x615f3), "Type");
        }
        if (found != 0)
        {
            found->af8.Set(ExifValue(file.imageText.map, L"Hero"));
            found->a120.Set(ExifValue(file.imageText.map, L"HeroClassID"));
            found->ad0.Set(ExifValue(file.imageText.map, L"Date"));
            found->a80.Set(ExifValue(file.imageText.map, L"Title"));
            found->aa8.Set(ExifValue(file.imageText.map, L"Description"));
            found->a170.Set(ExifValue(file.imageText.map, L"Type"));
            found->a148.Set(*LocString(0x5c000).GetText());
            found->a198.Set(ExifValue(file.imageText.map, L"Aspect").WideToFloat());
            found->a1a8.Set(true);
            found->loaded = true;
            found->a1d8.Set(true);
            attr128.NotifyObservers();
        }
        else
        {
            file.WriteExifIfAny(&file.imageText);
        }
    }
    attr144.Set(0.0f);
    pendingUploadFileName.Assign(L"");
}

// From
// src/GUI/0x00627270_GUI_GUICommunityFeatures_RegisterHandler_ScreenshotInfoChangedMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICommunityFeatures, ScreenshotInfoChangedMessage,
                                                        &GUI::GUICommunityFeatures::HandleMessage>
    Handler_0x00627270;

template <> inline Handler_0x00627270::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUICommunityFeatures::HandleMessage_ScreenshotInfoChangedMessage);
}

// FUNCTION: 0x00627270
void GUI::GUICommunityFeatures::RegisterHandler_ScreenshotInfoChangedMessage()
{
    Handler_0x00627270 *h = new Handler_0x00627270;
    if ((ScreenshotInfoChangedMessage::GetType::s_guard & 1) == 0)
    {
        ScreenshotInfoChangedMessage::GetType::s_guard |= 1;
        ScreenshotInfoChangedMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    AsRegistry(this)->Register(&s_classInfo, &ScreenshotInfoChangedMessage::s_classInfo, h);
}

// From
// src/GUI/0x006272F0_GUI_GUICommunityFeatures_RegisterHandler_LoadScreenshotInfoMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICommunityFeatures, LoadScreenshotInfoMessage,
                                                        &GUI::GUICommunityFeatures::HandleMessage>
    Handler_0x006272F0;

template <> inline Handler_0x006272F0::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUICommunityFeatures::HandleMessage_LoadScreenshotInfoMessage);
}

// FUNCTION: 0x006272F0
void GUI::GUICommunityFeatures::RegisterHandler_LoadScreenshotInfoMessage()
{
    Handler_0x006272F0 *h = new Handler_0x006272F0;
    if ((LoadScreenshotInfoMessage::GetType::s_guard & 1) == 0)
    {
        LoadScreenshotInfoMessage::GetType::s_guard |= 1;
        LoadScreenshotInfoMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    AsRegistry(this)->Register(&s_classInfo, &LoadScreenshotInfoMessage::s_classInfo, h);
}

// From src/GUI/0x00627370_GUI_GUICommunityFeatures_Close.cpp
// FUNCTION: 0x00627370
void GUI::GUICommunityFeatures::Close()
{
    SaveChangedScreenshotInfo();
    ClearScreenshots();
    GUIScene::Close();
    attr154.GetValueAddress()->DestroyAll(0);
}

// From src/GUI/0x006273A0_GUI_GUICommunityFeatures_GUICommunityFeatures.cpp
// FUNCTION: 0x006273A0
GUI::GUICommunityFeatures::GUICommunityFeatures()
    : GUIScene(L"GUICommunityFeatures", L"GUICommunityFeatures", 6, 0, 0x22), attr0c0(L""), attr0e8(0), attr0f8(0),
      attr108(0), attr118(0), attr128(ECBase::ECDynArray<GUIScreenshotInfo *>(0)), attr144(0.0f),
      attr154(ECBase::ECDynArray<tagFilterData *>(0)), selectedFilterIndex(-1), selectedScreenshotCount(0),
      pendingUploadFileName(L""), attr194(ECBase::ECString()), achievementIds(0)
{
    SmartData::TokenManager::Get()->RegisterToken(L"GUICommunityFeatures", this);
    AddNamedMember(L"AchievementCount", &attr0f8);
    AddNamedMember(L"AchievementInfo", &attr0e8);
    AddNamedMember(L"AchievementRefresh", &attr108);
    AddNamedMember(L"ScreenshotCount", &attr118);
    AddNamedMember(L"ScreenshotInfo", &attr128);
    AddNamedMember(L"UploadProgressPercentage", &attr144);
    AddNamedMember(L"OnlineDetails", &attr0c0);
    AddNamedMember(L"ScreenshotFilters", &attr154);
    AddNamedMember(L"SecretIcon", &attr194);
    MessageFactoryRegistry::Get()->RegisterText<RetrieveAchievementListMessage>(L"RetrieveAchievementListMessage");
    MessageFactoryRegistry::Get()->RegisterText<RetrieveAchievementInfoMessage>(L"RetrieveAchievementInfoMessage");
    MessageFactoryRegistry::Get()->RegisterText<ClearAchievementStatusMessage>(L"ClearAchievementStatusMessage");
    MessageFactoryRegistry::Get()->RegisterText<RetrieveScreenshotListMessage>(L"RetrieveScreenshotListMessage");
    MessageFactoryRegistry::Get()->RegisterText<SelectScreenshotMessage>(L"SelectScreenshotMessage");
    MessageFactoryRegistry::Get()->RegisterText<UploadSelectedScreenshotsMessage>(L"UploadSelectedScreenshotsMessage");
    MessageFactoryRegistry::Get()->RegisterText<DeleteSelectedScreenshotsMessage>(L"DeleteSelectedScreenshotsMessage");
    MessageFactoryRegistry::Get()->RegisterText<UnselectAllScreenshotsMessage>(L"UnselectAllScreenshotsMessage");
    MessageFactoryRegistry::Get()->RegisterText<ScreenshotInfoChangedMessage>(L"ScreenshotInfoChangedMessage");
    MessageFactoryRegistry::Get()->RegisterText<GUICanDeleteSSMessage>(L"GUICanDeleteSSMessage");
    MessageFactoryRegistry::Get()->RegisterText<FilterScreenshotListMessage>(L"FilterScreenshotListMessage");
    MessageFactoryRegistry::Get()->RegisterText<LoadScreenshotInfoMessage>(L"LoadScreenshotInfoMessage");
    attr0e8.Set(new GUIAchievementInfo());
    attr194.GetValueAddress()->Assign(L"SECRET");
}

// From src/GUI/0x00627C70_GUI_GUICommunityFeatures_RegisterMessageHandlers.cpp
// FUNCTION: 0x00627C70
void GUI::GUICommunityFeatures::RegisterMessageHandlers()
{
    GUICommunityFeatures *self = (GUICommunityFeatures *)MessageRegistry::Get();
    self->RegisterHandler_RetrieveAchievementListMessage();
    self = (GUICommunityFeatures *)MessageRegistry::Get();
    self->RegisterHandler_RetrieveAchievementInfoMessage();
    self = (GUICommunityFeatures *)MessageRegistry::Get();
    self->RegisterHandler_ClearAchievementStatusMessage();
    self = (GUICommunityFeatures *)MessageRegistry::Get();
    self->RegisterHandler_RetrieveScreenshotListMessage();
    self = (GUICommunityFeatures *)MessageRegistry::Get();
    self->RegisterHandler_SelectScreenshotMessage();
    self = (GUICommunityFeatures *)MessageRegistry::Get();
    self->RegisterHandler_UploadSelectedScreenshotsMessage();
    self = (GUICommunityFeatures *)MessageRegistry::Get();
    self->RegisterHandler_DeleteSelectedScreenshotsMessage();
    self = (GUICommunityFeatures *)MessageRegistry::Get();
    self->RegisterHandler_UnselectAllScreenshotsMessage();
    self = (GUICommunityFeatures *)MessageRegistry::Get();
    self->RegisterHandler_ScreenshotInfoChangedMessage();
    self = (GUICommunityFeatures *)MessageRegistry::Get();
    self->RegisterHandler_GUICanDeleteSSMessage();
    self = (GUICommunityFeatures *)MessageRegistry::Get();
    self->RegisterHandler_FilterScreenshotListMessage();
    self = (GUICommunityFeatures *)MessageRegistry::Get();
    self->RegisterHandler_LoadScreenshotInfoMessage();
}

// From src/GUI/0x00627D00_GUI_GUICommunityFeatures_RegisterClass.cpp
// FUNCTION: 0x00627D00
void GUI::GUICommunityFeatures::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
        }
        GUICommunityFeatures::RegisterMessageHandlers();
    }
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).

// FUNCTION: 0x00621FC0 ECBase::ECDynArray<GUI::GUIScreenshotInfo *>::At

// FUNCTION: 0x00621ED0 SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::operator+=

// FUNCTION: 0x00621F20 SmartData::Attribute<GUI::GUICommunityFeatures::GUIAchievementInfo *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute<GUI::GUICommunityFeatures::GUIAchievementInfo *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>

// FUNCTION: 0x00621F60 SmartData::Attribute<GUI::GUICommunityFeatures::GUIAchievementInfo *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute<GUI::GUICommunityFeatures::GUIAchievementInfo *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>

// FUNCTION: 0x00625BD0 MessageFactoryRegistry::RegisterText<RetrieveAchievementListMessage>

// FUNCTION: 0x00625C90 MessageFactoryRegistry::RegisterText<RetrieveAchievementInfoMessage>

// FUNCTION: 0x00625D50 MessageFactoryRegistry::RegisterText<ClearAchievementStatusMessage>

// FUNCTION: 0x00625E10 MessageFactoryRegistry::RegisterText<RetrieveScreenshotListMessage>

// FUNCTION: 0x00625ED0 MessageFactoryRegistry::RegisterText<SelectScreenshotMessage>

// FUNCTION: 0x00625F90 MessageFactoryRegistry::RegisterText<UploadSelectedScreenshotsMessage>

// FUNCTION: 0x00626050 MessageFactoryRegistry::RegisterText<DeleteSelectedScreenshotsMessage>

// FUNCTION: 0x00626110 MessageFactoryRegistry::RegisterText<UnselectAllScreenshotsMessage>

// FUNCTION: 0x006261D0 MessageFactoryRegistry::RegisterText<ScreenshotInfoChangedMessage>

// FUNCTION: 0x00626290 MessageFactoryRegistry::RegisterText<GUICanDeleteSSMessage>

// FUNCTION: 0x00626350 MessageFactoryRegistry::RegisterText<FilterScreenshotListMessage>

// FUNCTION: 0x00626410 MessageFactoryRegistry::RegisterText<LoadScreenshotInfoMessage>

// FUNCTION: 0x0068F840 ECBase::ECDynArray<GUI::GUIScreenshotInfo *>::DestroyAll

// FUNCTION: 0x00624970 SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x006249F0
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::GUIScreenshotInfo *> >::GetMemberName(
    ECBase::ECDynArray<GUI::GUIScreenshotInfo *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x00624A70 SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x00624A90 SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x00624AC0
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::GUIScreenshotInfo *> >::GetValue()
{
    unsigned int i = (unsigned int)index;
    ECBase::ECDynArray<GUI::GUIScreenshotInfo *> *a = view;
    GUI::GUIScreenshotInfo **p;
    p = a->GetOrDefault(i);
    GUI::GUIScreenshotInfo *v = *p;
    if (v != 0)
        return (char *)v + 0x1c;
    return 0;
}

// FUNCTION: 0x00624B20 SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x00624BA0
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *> >::
    GetMemberName(ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x00624C20 SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x00624C40 SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x00624C70
template <>
void *SmartData::PointerArrayMemberIteratorImpl<
    ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *> >::GetValue()
{
    GUI::GUICommunityFeatures::tagFilterData **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// FUNCTION: 0x00624D00 SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x00624D80 SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x00624FD0 SmartData::Attribute<GUI::GUICommunityFeatures::GUIAchievementInfo *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x00625000 SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x00625080 SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

template <>
bool SmartData::PointerArrayMemberIteratorImpl<
    ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *> >::IsValid()
{
    return index >= 0 && index < (int)view->size();
}

template <> bool SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::GUIScreenshotInfo *> >::IsValid()
{
    return index >= 0 && index < (int)view->size();
}

template <>
ECBase::ECString SmartData::Attribute<GUI::GUICommunityFeatures::GUIAchievementInfo *,
                                      SmartData::PointerMemberLookup>::GetText()
{
    ECBase::ECString result;
    ECBase::ECString::AssignInt(reinterpret_cast<int>(Get()), &result);
    return result;
}
