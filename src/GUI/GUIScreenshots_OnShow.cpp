// The original translation unit of the object 0x00720790..0x00720820 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GUI/GUIScreenshots.h"
#include "ECFileAccess/Aliases.h"
#include "ECFileAccess/PNGFileAccess.h"
#include "SelectNoneAllScreenshotsMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "SmartData/TokenManager.h"
#include "Messages/MessageFactoryRegistry.h"
#include "DeleteScreenshotsMessage.h"
#include "UploadScreenshotsMessage.h"
#include "ECResMan/ResMan.h"
#include "LockerUploadRequest.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "CClientExoApp.h"
#include "GUI/DragonAgeGUISystem.h"
#include "PopupData.h"
#include "ECBase/ECList.h"
#include "ECFileAccess/DirectoryEntry.h"

Messages::ClassInfo GUI::GUIScreenshots::s_classInfo = {-1, 0};

__forceinline ECFileAccess::DirectoryEntry::DirectoryEntry() : lastWriteTime(0), fileSize(0), isDirectory(false)
{
}

typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                             SmartData::ObserverNotification>
    StrAttr;

typedef SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                             SmartData::ObserverNotification>
    BoolAttr;

template <class Elem, class List> __forceinline void PushToList(List &list, const Elem &value)
{
    ECBase::ECDynArray<Elem> *values = list.GetValueAddress();
    values->push_back(value);
}

template <>
inline __declspec(noinline) std::pair<std::list<ECFileAccess::DirectoryEntry>::iterator, bool>::pair()
    : first(), second()
{
}

template <>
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

template <>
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

namespace ECFileAccess
{
bool __cdecl FindFiles(const ECBase::ECString &path, const ECBase::ECString &pattern,
                       ECBase::ECList<DirectoryEntry> &files, bool sort);

}

extern const unsigned int DAT_00AF0444;

extern const unsigned int DAT_00AF0448;

extern const unsigned int DAT_00AF0458;

inline ECFileAccess::PNGFileAccess::~PNGFileAccess()
{
}

static __forceinline const ECBase::ECString &FindAlias(const ECBase::ECString &name)
{
    return ECFileAccess::Aliases::Get()->Find(name);
}

#ifdef DeleteFile
#undef DeleteFile
#endif

namespace ECFileAccess
{
bool __cdecl DeleteFile(const ECBase::ECString &path);

}

inline Messages::Private::MessageHandler::MessageHandler()
{
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIScreenshots, SelectNoneAllScreenshotsMessage,
                                                        &GUI::GUIScreenshots::HandleMessage>
    Handler;

template <> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIScreenshots::*Callback)(const ::SelectNoneAllScreenshotsMessage &message);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUIScreenshots::HandleMessage_SelectNoneAllScreenshotsMessage;
}

typedef ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                SmartData::ObserverNotification> >
    StringArray;

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIScreenshots, DeleteScreenshotsMessage,
                                                        &GUI::GUIScreenshots::HandleMessage>
    DeleteHandler;

template <> inline DeleteHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIScreenshots::*Callback)(const ::DeleteScreenshotsMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUIScreenshots::HandleMessage_DeleteScreenshotsMessage;
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIScreenshots, UploadScreenshotsMessage,
                                                        &GUI::GUIScreenshots::HandleMessage>
    UploadHandler;

template <> inline UploadHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIScreenshots::*Callback)(const ::UploadScreenshotsMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUIScreenshots::HandleMessage_UploadScreenshotsMessage;
}

typedef ECBase::ECDynArray<
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >
    BoolArray;

static __forceinline void AddScreenshotSource(const ECBase::ECString &name)
{
    ECResMan::Manager()->AddSource(&name, false, 0x186a5, 0, 0, 0, 0);
}

static __forceinline void ReleaseScreenshotSource(const ECBase::ECString &name)
{
    ECResMan::Manager()->ReleaseSource(name);
}

// FUNCTION: 0x00720790
void GUI::GUIScreenshots::OnShow()
{
    AddScreenshotSource(L"SCREENSHOTS:");
    RefreshData();
    GUIScene::OnShow();
}

#pragma warning(push)
#pragma warning(disable : 4716)
#pragma warning(pop)
