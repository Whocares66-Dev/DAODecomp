// The original translation unit of the object 0x00720CD0..0x007228A0 (tools/tu_map.py), functions in exe order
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

__forceinline ECFileAccess::DirectoryEntry::DirectoryEntry() : unk20(0), unk28(0), unk2C(false)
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

template __declspec(noinline) void std::vector<BoolAttr>::push_back(const BoolAttr &);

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
        return &unkC;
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
    return &unkC;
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

// FUNCTION: 0x00720CD0
void GUI::GUIScreenshots::SaveChangedDescriptions()
{
    ECBase::ECString basePath(FindAlias(L"SCREENSHOTS"));
    typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                 SmartData::ObserverNotification>
        StringAttr;
    ECBase::ECDynArray<StringAttr> *fileList = listA.GetValueAddress();
    for (unsigned int i = 0; i < fileList->InlineSize(); ++i)
    {
        if (listE.GetValueAddress()->operator[](i).Get() == true)
        {
            ECFileAccess::PNGFileAccess png(&(basePath + *(*fileList)[i].GetValueAddress()),
                                            reinterpret_cast<void *>(DAT_00AF0448),
                                            reinterpret_cast<void *>(DAT_00AF0458), reinterpret_cast<void *>(2));
            if (png.handle != reinterpret_cast<void *>(-1) && png.descriptionWritten == 1)
            {
                png.WriteTextChunk(L"Description", *(*listB.GetValueAddress())[i].GetValueAddress());
            }
        }
    }
}

// FUNCTION: 0x00720F50
bool GUI::GUIScreenshots::HandleMessage_DeleteScreenshotsMessage(const ::DeleteScreenshotsMessage &message)
{
    SaveChangedDescriptions();
    typedef ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                                                    SmartData::InternalStorage, SmartData::ObserverNotification> >
        StrAttrArray;
    typedef ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                    SmartData::ObserverNotification> >
        BoolAttrArray;

    unsigned int i = 0;
    StrAttrArray *files = listA.GetValueAddress();
    for (; i < files->InlineSize(); ++i)
    {
        BoolAttrArray *selected = listC.GetValueAddress();
        if ((*selected)[i].Get() == 1)
        {
            ECBase::ECString path =
                ECFileAccess::Aliases::Get()->Find(static_cast<const ECBase::ECString &>(L"SCREENSHOTS")) +
                *(*files)[i].GetValueAddress();
            ECFileAccess::DeleteFile(path);
        }
    }
    RefreshData();
    return true;
}

// FUNCTION: 0x007210E0
bool GUI::GUIScreenshots::HandleMessage_UploadScreenshotsMessage(const UploadScreenshotsMessage &m)
{
    SaveChangedDescriptions();
    LockerUploadRequest req;
    unsigned i = 0;
    StringArray *a = listA.GetValueAddress();
    for (; i < a->InlineSize(); ++i)
    {
        BoolArray *f = listC.GetValueAddress();
        if ((*f)[i].Get() == 1)
        {
            req.fileName = *(*a)[i].GetValueAddress();
            req.resourceType = 0xce9;
            req.category = 0;
            StringArray *b = listB.GetValueAddress();
            req.description = *(*b)[i].GetValueAddress();
            {
                ECBase::ECString name(L"SCREENSHOTS");
                req.directory = ECFileAccess::Aliases::Get()->Find(name);
            }
            if (EclipseGame::Get()->GetOnlineFeatures()->QueueLockerUpload(req) < 0)
            {
                PopupData popup;
                popup.first.SetStringId(0x5cf9d);
                *(unsigned char *)&popup.pad138 = 0;
                popup.locs28[0].SetStringId(0x4f76b);
                popup.slots[0].Assign(L"GUIScreenshots.GUIDialogResult");
                GUI::DragonAgeGUISystem *gs = static_cast<GUI::DragonAgeGUISystem *>(g_clientExoApp->guiSystem);
                if (gs)
                    gs->ShowPopup(&popup);
            }
        }
    }
    return true;
}

// FUNCTION: 0x007213B0
bool GUI::GUIScreenshots::HandleMessage_SelectNoneAllScreenshotsMessage(const SelectNoneAllScreenshotsMessage &m)
{
    unsigned i = 0;
    BoolArray *a = listC.GetValueAddress();
    for (; i < a->InlineSize(); ++i)
        (*listC.GetValueAddress())[i].Set(flag14C);
    listC.NotifyObservers();
    flag14C = (flag14C == 0);
    return true;
}

// FUNCTION: 0x00721460
void GUI::GUIScreenshots::RegisterHandler_SelectNoneAllScreenshotsMessage()
{
    Handler *h = new Handler;
    if ((SelectNoneAllScreenshotsMessage::GetType::s_guard & 1) == 0)
    {
        SelectNoneAllScreenshotsMessage::GetType::s_guard |= 1;
        SelectNoneAllScreenshotsMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(&s_classInfo),
        reinterpret_cast<unsigned int *>(&SelectNoneAllScreenshotsMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}

// FUNCTION: 0x007214E0
void GUI::GUIScreenshots::RegisterHandler_DeleteScreenshotsMessage()
{
    DeleteHandler *h = new DeleteHandler;
    if ((DeleteScreenshotsMessage::GetType::s_guard & 1) == 0)
    {
        DeleteScreenshotsMessage::GetType::s_guard |= 1;
        DeleteScreenshotsMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(&s_classInfo),
        reinterpret_cast<unsigned int *>(&DeleteScreenshotsMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

// FUNCTION: 0x00721560
void GUI::GUIScreenshots::RegisterHandler_UploadScreenshotsMessage()
{
    UploadHandler *h = new UploadHandler;
    if ((UploadScreenshotsMessage::GetType::s_guard & 1) == 0)
    {
        UploadScreenshotsMessage::GetType::s_guard |= 1;
        UploadScreenshotsMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(&s_classInfo),
        reinterpret_cast<unsigned int *>(&UploadScreenshotsMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

// FUNCTION: 0x007215E0
void GUI::GUIScreenshots::RegisterMessageHandlers()
{
    GUIScreenshots *self = (GUIScreenshots *)MessageRegistry::Get();
    self->RegisterHandler_SelectNoneAllScreenshotsMessage();
    self = (GUIScreenshots *)MessageRegistry::Get();
    self->RegisterHandler_DeleteScreenshotsMessage();
    self = (GUIScreenshots *)MessageRegistry::Get();
    self->RegisterHandler_UploadScreenshotsMessage();
}

// FUNCTION: 0x00721610
GUI::GUIScreenshots::~GUIScreenshots()
{
}

// FUNCTION: 0x00721700
Messages::ClassInfo *GUI::GUIScreenshots::GetClassInfo()
{
    return StaticClassInfo();
}

#pragma warning(push)
#pragma warning(disable : 4716)

// FUNCTION: 0x00721730
int GUI::GUIScreenshots::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
        }
        GUIScreenshots::RegisterMessageHandlers();
    }
} // HACK(0x00721730): no return (C4716/C4715 off), the result is what EAX holds, as in the exe

#pragma warning(pop)

// FUNCTION: 0x00721A20
GUI::GUIScreenshots::GUIScreenshots(const GUIScreenshots &other)
    : GUIScene(other), listA(other.listA), listB(other.listB), listC(other.listC), listD(other.listD),
      listE(other.listE)
{
    flag14C = other.flag14C;
}

// FUNCTION: 0x00721B10
void GUI::GUIScreenshots::ClearLists()
{
    listA.GetValueAddress()->Clear(false);
    listA.NotifyObservers();
    listD.GetValueAddress()->Clear(false);
    listD.NotifyObservers();
    listC.GetValueAddress()->Clear(false);
    listC.NotifyObservers();
    listB.GetValueAddress()->Clear(false);
    listB.NotifyObservers();
    listE.GetValueAddress()->Clear(false);
    listE.NotifyObservers();
}

// FUNCTION: 0x00721BC0
SmartData::SmartObject *GUI::GUIScreenshots::Clone()
{
    return new GUIScreenshots(*this);
}

// FUNCTION: 0x00721C30
void GUI::GUIScreenshots::RefreshData()
{
    ClearLists();
    ECBase::ECList<ECFileAccess::DirectoryEntry> files((ECFileAccess::DirectoryEntry()));
    ECFileAccess::FindFiles(ECFileAccess::Aliases::Get()->Find(static_cast<const ECBase::ECString &>(L"SCREENSHOTS")),
                            L"*.png", files, true);
    ECBase::ECString dir = ECFileAccess::Aliases::Get()->Find(static_cast<const ECBase::ECString &>(L"SCREENSHOTS"));

    ECBase::ECList<ECFileAccess::DirectoryEntry>::Cursor it;
    files.front(&it);
    while (it.second)
    {
        {
            ECFileAccess::DirectoryEntry entry(it.second ? *it.first : files.unkC);
            ECFileAccess::PNGFileAccess png(dir + entry.name, DAT_00AF0444, DAT_00AF0458, 2);
            if (png.handle != INVALID_HANDLE_VALUE && png.descriptionWritten == 1)
            {
                ECBase::ECString desc;
                png.ReadTextChunk(static_cast<const ECBase::ECString &>(L"Description"), &desc);

                PushToList<StrAttr>(listA, entry.name);
                listA.NotifyObservers();

                PushToList<BoolAttr>(listD, false);
                listD.NotifyObservers();

                PushToList<BoolAttr>(listC, false);
                listC.NotifyObservers();

                PushToList<StrAttr>(listB, desc);
                listB.NotifyObservers();

                PushToList<BoolAttr>(listE, false);
                listE.NotifyObservers();
            }
        }
        files.GetNext(&it);
    }
}

// FUNCTION: 0x007220F0
void GUI::GUIScreenshots::Close()
{
    SaveChangedDescriptions();
    ClearLists();
    GUIScene::Close();
    ReleaseScreenshotSource(L"SCREENSHOTS:");
}

// FUNCTION: 0x007223C0
GUI::GUIScreenshots::GUIScreenshots()
    : GUIScene(L"GUIScreenshots", L"GUIScreenshots", 5, 0, 0x22), listA(StringArray(0)), listB(StringArray(0)),
      listC(BoolArray(0)), listD(BoolArray(0)), listE(BoolArray(0))
{
    SmartData::TokenManager::Get()->RegisterToken(L"GUIScreenshots", this);
    AddNamedMember(L"Screenshots", &listA);
    AddNamedMember(L"Selected", &listC);
    AddNamedMember(L"Descriptions", &listB);
    AddNamedMember(L"Online", &listD);
    AddNamedMember(L"DescriptionChanged", &listE);
    MessageFactoryRegistry::Get()->RegisterText<DeleteScreenshotsMessage>(L"DeleteScreenshotsMessage");
    MessageFactoryRegistry::Get()->RegisterText<UploadScreenshotsMessage>(L"UploadScreenshotsMessage");
    MessageFactoryRegistry::Get()->RegisterText<SelectNoneAllScreenshotsMessage>(L"SelectNoneAllScreenshotsMessage");
    flag14C = true;
}
