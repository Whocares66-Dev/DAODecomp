// The original translation unit of the object 0x00620900..0x006209D0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GUI/GUICommunityFeatures.h"
#include "GUI/GUIScreenshotInfo.h"
#include "GUI/DragonAgeGUISystem.h"
#include "GUI/DialogBoxClosedMessage.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "ECBase/ECList.h"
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
bool __cdecl IsAnyShot(GUI::GUIScreenshotInfo *);

inline Messages::Private::MessageHandler::MessageHandler()
{
}

extern template class std::map<ECBase::ECString, ECBase::ECString>;

template __declspec(noinline) std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;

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

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).
