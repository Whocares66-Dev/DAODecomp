// The original translation unit of the object 0x00720790..0x007228A0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "GUI/GUIScreenshots.h"
#include "ECFileAccess/Aliases.h"
#include "ECResMan/ResMan.h"
#include "MessageRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "SmartData/TokenManager.h"
#include "Messages/MessageFactoryRegistry.h"
#include "DeleteScreenshotsMessage.h"
#include "UploadScreenshotsMessage.h"
#include "SelectNoneAllScreenshotsMessage.h"
#include "ECFileAccess/PNGFileAccess.h"
#include "LockerUploadRequest.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "CClientExoApp.h"
#include "GUI/DragonAgeGUISystem.h"
#include "PopupData.h"
#include "ECFileAccess/DirectoryEntry.h"

typedef SmartData::Attribute<ECBase::ECString> StrAttr;
typedef SmartData::Attribute<bool> BoolAttr;

template <class Elem>
static inline void PushToList(SmartData::Attribute<ECBase::ECDynArray<Elem>, SmartData::IndexedMemberLookup> &list,
                              const Elem &value)
{
    ECBase::ECDynArray<Elem> *values = list.GetValueAddress();
    values->push_back(value);
}

template __declspec(noinline) std::pair<std::list<ECFileAccess::DirectoryEntry>::iterator, bool>::pair();

#ifdef DeleteFile
#undef DeleteFile
#endif

namespace ECFileAccess
{
bool __cdecl FindFiles(const ECBase::ECString &path, const ECBase::ECString &pattern,
                       ECBase::ECList<DirectoryEntry> &files, bool sort);
bool __cdecl DeleteFile(const ECBase::ECString &path);
} // namespace ECFileAccess

extern const unsigned int DAT_00AF0444;
extern const unsigned int DAT_00AF0448;
extern const unsigned int DAT_00AF0458;

typedef ECBase::ECDynArray<StrAttr> StringArray;
typedef ECBase::ECDynArray<BoolAttr> BoolArray;

Messages::ClassInfo GUI::GUIScreenshots::s_classInfo = {-1, 0};

static inline void AddScreenshotSource(const ECBase::ECString &name)
{
    ECResMan::Manager()->AddSource(&name, false, 0x186a5, 0, 0, 0, 0);
}

Messages::ClassInfo DeleteScreenshotsMessage::s_classInfo = {-1, 0};

Messages::ClassInfo UploadScreenshotsMessage::s_classInfo = {-1, 0};

Messages::ClassInfo SelectNoneAllScreenshotsMessage::s_classInfo = {-1, 0};

// PNGFileAccess's inline destructor and its vftable's deleting destructor, first emitted by this unit.
// FUNCTION: 0x00720750 ECFileAccess::PNGFileAccess::~PNGFileAccess
// FUNCTION: 0x00720760 ECFileAccess::PNGFileAccess::`scalar deleting destructor'

// FUNCTION: 0x00720790
void GUI::GUIScreenshots::OnShow()
{
    AddScreenshotSource(L"SCREENSHOTS:");
    RefreshData();
    GUIScene::OnShow();
}

// FUNCTION: 0x00720820
Messages::Message *DeleteScreenshotsMessage::Create()
{
    return new DeleteScreenshotsMessage();
}

// FUNCTION: 0x00720880
Messages::Message *UploadScreenshotsMessage::Create()
{
    return new UploadScreenshotsMessage();
}

// FUNCTION: 0x007208E0
Messages::Message *SelectNoneAllScreenshotsMessage::Create()
{
    return new SelectNoneAllScreenshotsMessage();
}

// FUNCTION: 0x00720940
Messages::ClassInfo *DeleteScreenshotsMessage::GetType() const
{
    return StaticClassInfo();
}

// FUNCTION: 0x00720970
Messages::Message *DeleteScreenshotsMessage::Clone()
{
    return new DeleteScreenshotsMessage(*this);
}

// FUNCTION: 0x007209E0
void DeleteScreenshotsMessage::InitType()
{
    StaticClassInfo();
}

// FUNCTION: 0x00720A00
ECBase::ECString *DeleteScreenshotsMessage::GetName()
{
    static ECBase::ECString s_name(L"DeleteScreenshotsMessage");
    return &s_name;
}

// FUNCTION: 0x00720A70
Messages::ClassInfo *UploadScreenshotsMessage::GetType() const
{
    return StaticClassInfo();
}

// FUNCTION: 0x00720AA0
Messages::Message *UploadScreenshotsMessage::Clone()
{
    return new UploadScreenshotsMessage(*this);
}

// FUNCTION: 0x00720B10
void UploadScreenshotsMessage::InitType()
{
    StaticClassInfo();
}

// FUNCTION: 0x00720B30
ECBase::ECString *UploadScreenshotsMessage::GetName()
{
    static ECBase::ECString s_name(L"UploadScreenshotsMessage");
    return &s_name;
}

// FUNCTION: 0x00720BA0
Messages::ClassInfo *SelectNoneAllScreenshotsMessage::GetType() const
{
    return StaticClassInfo();
}

// FUNCTION: 0x00720BD0
Messages::Message *SelectNoneAllScreenshotsMessage::Clone()
{
    return new SelectNoneAllScreenshotsMessage(*this);
}

// FUNCTION: 0x00720C40
void SelectNoneAllScreenshotsMessage::InitType()
{
    StaticClassInfo();
}

// FUNCTION: 0x00720C60
ECBase::ECString *SelectNoneAllScreenshotsMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectNoneAllScreenshotsMessage");
    return &s_name;
}

// FUNCTION: 0x00720CD0
void GUI::GUIScreenshots::SaveChangedDescriptions()
{
    ECBase::ECString basePath(FindAlias(L"SCREENSHOTS"));
    StringArray *fileList = screenshots.GetValueAddress();
    for (unsigned int i = 0; i < fileList->InlineSize(); ++i)
    {
        if ((*descriptionChanged.GetValueAddress())[i].Get() == true)
        {
            ECFileAccess::PNGFileAccess png(basePath + *(*fileList)[i].GetValueAddress(), DAT_00AF0448, DAT_00AF0458,
                                            2);
            if (png.handle != INVALID_HANDLE_VALUE && png.descriptionWritten == 1)
            {
                png.WriteTextChunk(L"Description", *(*descriptions.GetValueAddress())[i].GetValueAddress());
            }
        }
    }
}

// FUNCTION: 0x00720F50
bool GUI::GUIScreenshots::HandleMessage(const ::DeleteScreenshotsMessage &message)
{
    SaveChangedDescriptions();
    unsigned int i = 0;
    StringArray *files = screenshots.GetValueAddress();
    for (; i < files->InlineSize(); ++i)
    {
        BoolArray *flags = selected.GetValueAddress();
        if ((*flags)[i].Get() == 1)
        {
            ECBase::ECString path = ECFileAccess::Aliases::Get()->Find(L"SCREENSHOTS") + *(*files)[i].GetValueAddress();
            ECFileAccess::DeleteFile(path);
        }
    }
    RefreshData();
    return true;
}

// FUNCTION: 0x007210E0
bool GUI::GUIScreenshots::HandleMessage(const UploadScreenshotsMessage &m)
{
    SaveChangedDescriptions();
    LockerUploadRequest req;
    unsigned i = 0;
    StringArray *files = screenshots.GetValueAddress();
    for (; i < files->InlineSize(); ++i)
    {
        BoolArray *flags = selected.GetValueAddress();
        if ((*flags)[i].Get() == 1)
        {
            req.fileName = *(*files)[i].GetValueAddress();
            req.resourceType = 0xce9;
            req.category = 0;
            StringArray *texts = descriptions.GetValueAddress();
            req.description = *(*texts)[i].GetValueAddress();
            {
                ECBase::ECString name(L"SCREENSHOTS");
                req.directory = ECFileAccess::Aliases::Get()->Find(name);
            }
            if (EclipseGame::Get()->GetOnlineFeatures()->QueueLockerUpload(req) < 0)
            {
                PopupData popup;
                popup.first.SetStringId(0x5cf9d);
                popup.showInputBox = 0;
                popup.locs28[0].SetStringId(0x4f76b);
                popup.slots[0].Assign(L"GUIScreenshots.GUIDialogResult");
                GUI::DragonAgeGUISystem *gui = GUI::DragonAgeGUISystem::FromClient(*g_clientExoApp);
                if (gui)
                    gui->ShowPopup(&popup);
            }
        }
    }
    return true;
}

// FUNCTION: 0x007213B0
bool GUI::GUIScreenshots::HandleMessage(const SelectNoneAllScreenshotsMessage &m)
{
    unsigned i = 0;
    BoolArray *flags = selected.GetValueAddress();
    for (; i < flags->InlineSize(); ++i)
        (*selected.GetValueAddressForChange())[i].Set(selectAllNext);
    selected.NotifyObservers();
    selectAllNext = (selectAllNext == 0);
    return true;
}

// FUNCTION: 0x00721460 MessageRegistry::RegisterHandler<GUI::GUIScreenshots,SelectNoneAllScreenshotsMessage,{GUI::GUIScreenshots::HandleMessage,0}>

// FUNCTION: 0x007214E0 MessageRegistry::RegisterHandler<GUI::GUIScreenshots,DeleteScreenshotsMessage,{GUI::GUIScreenshots::HandleMessage,0}>

// FUNCTION: 0x00721560 MessageRegistry::RegisterHandler<GUI::GUIScreenshots,UploadScreenshotsMessage,{GUI::GUIScreenshots::HandleMessage,0}>

// FUNCTION: 0x007215E0
void GUI::GUIScreenshots::RegisterMessageHandlers()
{
    MessageRegistry::Get()
        ->RegisterHandler<GUI::GUIScreenshots, SelectNoneAllScreenshotsMessage, &GUI::GUIScreenshots::HandleMessage>();
    MessageRegistry::Get()
        ->RegisterHandler<GUI::GUIScreenshots, DeleteScreenshotsMessage, &GUI::GUIScreenshots::HandleMessage>();
    MessageRegistry::Get()
        ->RegisterHandler<GUI::GUIScreenshots, UploadScreenshotsMessage, &GUI::GUIScreenshots::HandleMessage>();
}

// FUNCTION: 0x00721610
GUI::GUIScreenshots::~GUIScreenshots()
{
}

// FUNCTION: 0x007216D0 [thunk]:GUI::GUIScreenshots::`vector deleting destructor'

// FUNCTION: 0x007216E0 [thunk]:GUI::GUIScreenshots::`vector deleting destructor'

// FUNCTION: 0x007216F0 [thunk]:GUI::GUIScreenshots::`vector deleting destructor'

// FUNCTION: 0x00721700
inline Messages::ClassInfo *GUI::GUIScreenshots::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x00721730
inline void GUI::GUIScreenshots::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (GUIScene::StaticClassInfo()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
        }
        GUIScreenshots::RegisterMessageHandlers();
    }
}

// FUNCTION: 0x00721810 GUI::GUIScreenshots::`scalar deleting destructor'

// FUNCTION: 0x007218C0 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>
// FUNCTION: 0x00721940 ECBase::ECDynArray<SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >::Clear

// FUNCTION: 0x00721A20
GUI::GUIScreenshots::GUIScreenshots(const GUIScreenshots &other)
    : GUIScene(other), screenshots(other.screenshots), descriptions(other.descriptions), selected(other.selected),
      online(other.online), descriptionChanged(other.descriptionChanged)
{
    selectAllNext = other.selectAllNext;
}

// FUNCTION: 0x00721B10
void GUI::GUIScreenshots::ClearLists()
{
    screenshots.GetValueAddress()->Clear(false);
    screenshots.NotifyObservers();
    online.GetValueAddress()->Clear(false);
    online.NotifyObservers();
    selected.GetValueAddress()->Clear(false);
    selected.NotifyObservers();
    descriptions.GetValueAddress()->Clear(false);
    descriptions.NotifyObservers();
    descriptionChanged.GetValueAddress()->Clear(false);
    descriptionChanged.NotifyObservers();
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
    ECBase::ECList<ECFileAccess::DirectoryEntry> files;
    ECFileAccess::FindFiles(ECFileAccess::Aliases::Get()->Find(L"SCREENSHOTS"), L"*.png", files, true);
    ECBase::ECString dir = ECFileAccess::Aliases::Get()->Find(L"SCREENSHOTS");

    ECBase::ECList<ECFileAccess::DirectoryEntry>::Cursor it;
    files.GetFirst(&it);
    while (it.second)
    {
        {
            ECFileAccess::DirectoryEntry entry(it.second ? *it.first : files.defaultValue);
            ECFileAccess::PNGFileAccess png(dir + entry.name, DAT_00AF0444, DAT_00AF0458, 2);
            if (png.handle != INVALID_HANDLE_VALUE && png.descriptionWritten == 1)
            {
                ECBase::ECString desc;
                png.ReadTextChunk(L"Description", &desc);

                PushToList<StrAttr>(screenshots, entry.name);
                screenshots.NotifyObservers();

                PushToList<BoolAttr>(online, false);
                online.NotifyObservers();

                PushToList<BoolAttr>(selected, false);
                selected.NotifyObservers();

                PushToList<StrAttr>(descriptions, desc);
                descriptions.NotifyObservers();

                PushToList<BoolAttr>(descriptionChanged, false);
                descriptionChanged.NotifyObservers();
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
    ReleaseSourceByName(L"SCREENSHOTS:");
}

// FUNCTION: 0x00722180 MessageFactoryRegistry::RegisterText<DeleteScreenshotsMessage>
// FUNCTION: 0x00722240 MessageFactoryRegistry::RegisterText<UploadScreenshotsMessage>
// FUNCTION: 0x00722300 MessageFactoryRegistry::RegisterText<SelectNoneAllScreenshotsMessage>
// FUNCTION: 0x007223C0
GUI::GUIScreenshots::GUIScreenshots()
    : GUIScene(L"GUIScreenshots", L"GUIScreenshots", 5, 0, 0x22), screenshots(StringArray(0)),
      descriptions(StringArray(0)), selected(BoolArray(0)), online(BoolArray(0)), descriptionChanged(BoolArray(0))
{
    SmartData::TokenManager::Get()->RegisterToken(L"GUIScreenshots", this);
    AddNamedMember(L"Screenshots", &screenshots);
    AddNamedMember(L"Selected", &selected);
    AddNamedMember(L"Descriptions", &descriptions);
    AddNamedMember(L"Online", &online);
    AddNamedMember(L"DescriptionChanged", &descriptionChanged);
    MessageFactoryRegistry::Get()->RegisterText<DeleteScreenshotsMessage>(L"DeleteScreenshotsMessage");
    MessageFactoryRegistry::Get()->RegisterText<UploadScreenshotsMessage>(L"UploadScreenshotsMessage");
    MessageFactoryRegistry::Get()->RegisterText<SelectNoneAllScreenshotsMessage>(L"SelectNoneAllScreenshotsMessage");
    selectAllNext = true;
}

// FUNCTION: 0x00AD76D0 `DeleteScreenshotsMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD76E0 `UploadScreenshotsMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD76F0 `SelectNoneAllScreenshotsMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
