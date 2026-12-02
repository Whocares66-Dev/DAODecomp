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

Messages::ClassInfo GUI::GUICommunityFeatures::s_classInfo = {-1, 0};

#ifdef DeleteFile
#undef DeleteFile
#endif

extern "C" void _ReadBarrier();
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadBarrier)
#pragma intrinsic(_ReadWriteBarrier)

extern int DAT_00adef14;
extern int DAT_00adfaf4;
extern int DAT_00adfb4c;
extern int DAT_00adfba0;
extern int DAT_00AF0448;
extern int DAT_00AF0458;

namespace Messages
{
bool Send(void *message, void *receiver);
}

namespace ECFileAccess
{
bool DeleteFile(const ECBase::ECString *path);
}

// Folded constant-true filter predicate (Stub::ReturnTrue at 0x004137C0).
bool __cdecl IsAnyShot(GUI::GUIScreenshotInfo *info);

inline Messages::Private::MessageHandler::MessageHandler()
{
}

extern template class std::map<ECBase::ECString, ECBase::ECString>;
template <> std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;
template <> __declspec(noinline) void std::vector<unsigned int>::_Tidy() throw();
template <> ECBase::ECDynArray<unsigned int>::ECDynArray(unsigned int count);
template <> ECBase::ECDynArray<unsigned int>::ECDynArray(const ECBase::ECDynArray<unsigned int> &other);

template <>
__declspec(noinline) ECBase::ECDynArray<GUI::GUIScreenshotInfo *> *SmartData::Attribute<
    ECBase::ECDynArray<GUI::GUIScreenshotInfo *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetValueAddress()
{
    return &this->value;
}

template <>
__declspec(noinline) ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *> *SmartData::Attribute<
    ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::GetValueAddress()
{
    return &this->value;
}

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
        reinterpret_cast<ECBase::ECString *>(storage)->ECBase::ECString::ECString(text);
    }
    __forceinline ScopedECString(ECBase::ECString &source, unsigned int count)
    {
        reinterpret_cast<ECBase::ECString *>(storage)->ECBase::ECString::ECString(source.Left(count));
    }
    __forceinline ~ScopedECString()
    {
        reinterpret_cast<ECBase::ECString *>(storage)->ECBase::ECString::~ECString();
    }
    __forceinline ECBase::ECString &get()
    {
        return *reinterpret_cast<ECBase::ECString *>(storage);
    }
    __forceinline ECBase::ECString *ptr()
    {
        return reinterpret_cast<ECBase::ECString *>(storage);
    }
};

static __forceinline void ShowUploadPopup(unsigned int id)
{
    PopupData popup;
    popup.first.SetStringId(id);
    *(unsigned char *)&popup.pad138 = 0;
    popup.locs28[0].SetStringId(0x4f76b);
    popup.slots[0].Assign(L"GUI.DialogBoxClosed");
    GUI::DragonAgeGUISystem *sys = reinterpret_cast<GUI::DragonAgeGUISystem *>(g_clientExoApp->guiSystem);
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
wchar_t *__stdcall GUI::GUICommunityFeatures::ScreenshotFolderOf(int type)
{
    switch (type)
    {
    case 0:
        return (wchar_t *)&DAT_00adfba0;
    case 1:
        return (wchar_t *)&DAT_00adfb4c;
    case 2:
        return (wchar_t *)&DAT_00adfaf4;
    default:
        return (wchar_t *)&DAT_00adef14;
    }
}

// From src/GUI/0x00620980_GUI_GUICommunityFeatures_IsAchievementShot.cpp
// FUNCTION: 0x00620980
bool __cdecl GUI::GUICommunityFeatures::IsAchievementShot(GUIScreenshotInfo *info)
{
    return info->unk1E8 == 1;
}

// From src/GUI/0x006209A0_GUI_GUICommunityFeatures_IsPlayerShot.cpp
// FUNCTION: 0x006209A0
bool __cdecl GUI::GUICommunityFeatures::IsPlayerShot(GUIScreenshotInfo *info)
{
    return info->unk1E8 == 0;
}

// From src/GUI/0x006209B0_GUI_GUICommunityFeatures_IsStoryShot.cpp
// FUNCTION: 0x006209B0
bool __cdecl GUI::GUICommunityFeatures::IsStoryShot(GUIScreenshotInfo *info)
{
    return info->unk1E8 == 2;
}

// From
// src/GUI/0x006221D0_GUI_GUICommunityFeatures_RegisterHandler_ClearAchievementStatusMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICommunityFeatures, ClearAchievementStatusMessage,
                                                        &GUI::GUICommunityFeatures::HandleMessage>
    Handler_0x006221D0;

template <> inline Handler_0x006221D0::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICommunityFeatures::*Callback)(const ::ClearAchievementStatusMessage &message);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUICommunityFeatures::HandleMessage_ClearAchievementStatusMessage;
}

// From
// src/GUI/0x00622250_GUI_GUICommunityFeatures_RegisterHandler_RetrieveScreenshotListMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICommunityFeatures, RetrieveScreenshotListMessage,
                                                        &GUI::GUICommunityFeatures::HandleMessage>
    Handler_0x00622250;

template <> inline Handler_0x00622250::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICommunityFeatures::*Callback)(const ::RetrieveScreenshotListMessage &message);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUICommunityFeatures::HandleMessage_RetrieveScreenshotListMessage;
}

// From
// src/GUI/0x006222D0_GUI_GUICommunityFeatures_RegisterHandler_DeleteSelectedScreenshotsMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICommunityFeatures, DeleteSelectedScreenshotsMessage,
                                                        &GUI::GUICommunityFeatures::HandleMessage>
    Handler_0x006222D0;

template <> inline Handler_0x006222D0::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICommunityFeatures::*Callback)(const ::DeleteSelectedScreenshotsMessage &message);
    *reinterpret_cast<Callback *>(&handlerFn) =
        &GUI::GUICommunityFeatures::HandleMessage_DeleteSelectedScreenshotsMessage;
}

// From
// src/GUI/0x006239C0_GUI_GUICommunityFeatures_RegisterHandler_SelectScreenshotMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICommunityFeatures, SelectScreenshotMessage,
                                                        &GUI::GUICommunityFeatures::HandleMessage>
    Handler_0x006239C0;

template <> inline Handler_0x006239C0::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICommunityFeatures::*Callback)(const ::SelectScreenshotMessage &message);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUICommunityFeatures::HandleMessage_SelectScreenshotMessage;
}

// From
// src/GUI/0x00623A40_GUI_GUICommunityFeatures_RegisterHandler_UploadSelectedScreenshotsMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICommunityFeatures, UploadSelectedScreenshotsMessage,
                                                        &GUI::GUICommunityFeatures::HandleMessage>
    Handler_0x00623A40;

template <> inline Handler_0x00623A40::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICommunityFeatures::*Callback)(const ::UploadSelectedScreenshotsMessage &message);
    *reinterpret_cast<Callback *>(&handlerFn) =
        &GUI::GUICommunityFeatures::HandleMessage_UploadSelectedScreenshotsMessage;
}

// From
// src/GUI/0x00623AC0_GUI_GUICommunityFeatures_RegisterHandler_UnselectAllScreenshotsMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICommunityFeatures, UnselectAllScreenshotsMessage,
                                                        &GUI::GUICommunityFeatures::HandleMessage>
    Handler_0x00623AC0;

template <> inline Handler_0x00623AC0::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICommunityFeatures::*Callback)(const ::UnselectAllScreenshotsMessage &message);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUICommunityFeatures::HandleMessage_UnselectAllScreenshotsMessage;
}

// From
// src/GUI/0x00623B40_GUI_GUICommunityFeatures_RegisterHandler_GUICanDeleteSSMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICommunityFeatures, GUICanDeleteSSMessage,
                                                        &GUI::GUICommunityFeatures::HandleMessage>
    Handler_0x00623B40;

template <> inline Handler_0x00623B40::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICommunityFeatures::*Callback)(const ::GUICanDeleteSSMessage &message);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUICommunityFeatures::HandleMessage_GUICanDeleteSSMessage;
}

// From
// src/GUI/0x00624870_GUI_GUICommunityFeatures_RegisterHandler_RetrieveAchievementInfoMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICommunityFeatures, RetrieveAchievementInfoMessage,
                                                        &GUI::GUICommunityFeatures::HandleMessage>
    Handler_0x00624870;

template <> inline Handler_0x00624870::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICommunityFeatures::*Callback)(const ::RetrieveAchievementInfoMessage &message);
    *reinterpret_cast<Callback *>(&handlerFn) =
        &GUI::GUICommunityFeatures::HandleMessage_RetrieveAchievementInfoMessage;
}

// From
// src/GUI/0x006248F0_GUI_GUICommunityFeatures_RegisterHandler_FilterScreenshotListMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICommunityFeatures, FilterScreenshotListMessage,
                                                        &GUI::GUICommunityFeatures::HandleMessage>
    Handler_0x006248F0;

template <> inline Handler_0x006248F0::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICommunityFeatures::*Callback)(const ::FilterScreenshotListMessage &message);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUICommunityFeatures::HandleMessage_FilterScreenshotListMessage;
}

// From
// src/GUI/0x00625720_GUI_GUICommunityFeatures_RegisterHandler_RetrieveAchievementListMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICommunityFeatures, RetrieveAchievementListMessage,
                                                        &GUI::GUICommunityFeatures::HandleMessage>
    Handler_0x00625720;

template <> inline Handler_0x00625720::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICommunityFeatures::*Callback)(const ::RetrieveAchievementListMessage &message);
    *reinterpret_cast<Callback *>(&handlerFn) =
        &GUI::GUICommunityFeatures::HandleMessage_RetrieveAchievementListMessage;
}

extern CClientOptions *g_ClientOptions;

namespace ECFileAccess
{
bool __cdecl FindFiles(const ECBase::ECString &path, const ECBase::ECString &pattern,
                       ECBase::ECList<DirectoryEntry> &files, bool sort);
}

template <> ECBase::ECList<ECFileAccess::DirectoryEntry>::ECList();
template <> ECBase::ECList<ECFileAccess::DirectoryEntry>::~ECList();
template <> std::list<ECFileAccess::DirectoryEntry>::size_type std::list<ECFileAccess::DirectoryEntry>::size() const;

template <>
inline __declspec(noinline) std::pair<std::list<ECFileAccess::DirectoryEntry>::iterator, bool>::pair()
    : first(), second()
{
}

template <>
inline __declspec(noinline) ECFileAccess::DirectoryEntry *ECBase::ECList<ECFileAccess::DirectoryEntry>::front(
    Cursor *cursor)
{
    cursor->first = begin();
    cursor->second = (cursor->first != end());
    return cursor->second ? &*cursor->first : &unkC;
}

template <>
inline __declspec(noinline) ECFileAccess::DirectoryEntry *ECBase::ECList<ECFileAccess::DirectoryEntry>::GetNext(
    Cursor *cursor)
{
    if (cursor->second)
    {
        ++cursor->first;
        cursor->second = (cursor->first != end());
    }
    return cursor->second ? &*cursor->first : &unkC;
}

// From
// src/GUI/0x00627270_GUI_GUICommunityFeatures_RegisterHandler_ScreenshotInfoChangedMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICommunityFeatures, ScreenshotInfoChangedMessage,
                                                        &GUI::GUICommunityFeatures::HandleMessage>
    Handler_0x00627270;

template <> inline Handler_0x00627270::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICommunityFeatures::*Callback)(const ::ScreenshotInfoChangedMessage &message);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUICommunityFeatures::HandleMessage_ScreenshotInfoChangedMessage;
}

// From
// src/GUI/0x006272F0_GUI_GUICommunityFeatures_RegisterHandler_LoadScreenshotInfoMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICommunityFeatures, LoadScreenshotInfoMessage,
                                                        &GUI::GUICommunityFeatures::HandleMessage>
    Handler_0x006272F0;

template <> inline Handler_0x006272F0::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICommunityFeatures::*Callback)(const ::LoadScreenshotInfoMessage &message);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUICommunityFeatures::HandleMessage_LoadScreenshotInfoMessage;
}

// From src/GUI/0x00627D00_GUI_GUICommunityFeatures_RegisterClass.cpp
#pragma warning(disable : 4716)
