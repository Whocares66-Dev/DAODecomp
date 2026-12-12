// The original translation unit of the object 0x00729570..0x0072A2C0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "CClientExoApp.h"
#include "GUI/GUIStore.h"
#include "SmartData/TokenManager.h"
#include "CCParty.h"
#include "CloseStoreMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "SetBackpackSortMessage.h"
#include "SetItemListFilterMessage.h"
#include "Store.h"
#include "StoreChangedMessage.h"
#include "PartyBackpackChangedMessage.h"
#include "SmartData/IndexedPointerArrayTraits.h"

#undef GetObject // Keep the engine method name after windows.h.

Messages::ClassInfo PartyBackpackChangedMessage::s_classInfo = {-1, 0};

Messages::ClassInfo StoreChangedMessage::s_classInfo = {-1, 0};

// GOG .data/.bss owner of SetItemListFilterMessage & SetBackpackSortMessage globals
// (0x00C09D60/0x00C36780 and 0x00C09D68/0x00C36784 sit between StoreChangedMessage and CloseStoreMessage).
Messages::ClassInfo SetItemListFilterMessage::s_classInfo = {-1, 0};

Messages::ClassInfo SetBackpackSortMessage::s_classInfo = {-1, 0};

Messages::ClassInfo CloseStoreMessage::s_classInfo = {-1, 0};

Messages::ClassInfo GUI::GUIStore::s_classInfo = {-1, 0};

// FUNCTION: 0x00729030
Messages::ClassInfo *PartyBackpackChangedMessage::GetType() const
{
    return StaticClassInfo();
}

// FUNCTION: 0x00729060
Messages::Message *PartyBackpackChangedMessage::Clone()
{
    return new PartyBackpackChangedMessage(*this);
}

// FUNCTION: 0x007290D0
void PartyBackpackChangedMessage::InitType()
{
    StaticClassInfo();
}

// FUNCTION: 0x007290F0
ECBase::ECString *PartyBackpackChangedMessage::GetName()
{
    static ECBase::ECString s_name(L"PartyBackpackChangedMessage");
    return &s_name;
}

// FUNCTION: 0x00729160
Messages::ClassInfo *StoreChangedMessage::GetType() const
{
    return StaticClassInfo();
}

// FUNCTION: 0x00729190
Messages::Message *StoreChangedMessage::Clone()
{
    return new StoreChangedMessage(*this);
}

// FUNCTION: 0x00729200
void StoreChangedMessage::InitType()
{
    StaticClassInfo();
}

// FUNCTION: 0x00729220
ECBase::ECString *StoreChangedMessage::GetName()
{
    static ECBase::ECString s_name(L"StoreChangedMessage");
    return &s_name;
}

// FUNCTION: 0x00729290
Messages::ClassInfo *CloseStoreMessage::GetType() const
{
    return StaticClassInfo();
}

// FUNCTION: 0x007292C0
Messages::Message *CloseStoreMessage::Clone()
{
    return new CloseStoreMessage(*this);
}

// FUNCTION: 0x00729330
void CloseStoreMessage::InitType()
{
    StaticClassInfo();
}

// FUNCTION: 0x00729350
ECBase::ECString *CloseStoreMessage::GetName()
{
    static ECBase::ECString s_name(L"CloseStoreMessage");
    return &s_name;
}

// FUNCTION: 0x007293C0 SmartData::Attribute<FilteredGroupedItemView *,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x007293F0 SmartData::PointerArrayMemberIteratorImpl<FilteredGroupedItemView>::IsValid

// FUNCTION: 0x00729420 SmartData::PointerArrayMemberIteratorImpl<FilteredGroupedItemView>::GetValue

// FUNCTION: 0x00729440 SmartData::Attribute<FilteredGroupedItemView *,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x007294A0 SmartData::Attribute<FilteredGroupedItemView *,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::HasMember

// FUNCTION: 0x007294C0 SmartData::Attribute<FilteredGroupedItemView *,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberCount

// FUNCTION: 0x007294F0 SmartData::IndexedPointerMemberLookup<FilteredGroupedItemView *>::GetMemberName

static inline Backpack *GetBackpack(Inventory *inventory)
{
    return inventory->backpack.Get();
}

static inline Store *FindStore(const ECBase::ECString &name)
{
    SmartData::TokenManager *manager = SmartData::TokenManager::Get();
    return static_cast<Store *>(manager->GetObject(manager->tokens.GetMemberId(&name)));
}

static __forceinline void SendCloseStore(const ECBase::ECString &name)
{
    CloseStoreMessage message;
    SmartData::TokenManager *manager = SmartData::TokenManager::Get();
    Messages::Send(&message, manager->GetObject(manager->tokens.GetMemberId(&name)));
}

static inline const ECBase::ECString *NotifierPath(const ECBase::ECString &path)
{
    return &path;
}

// FUNCTION: 0x00729570
GUI::GUIStore::~GUIStore()
{
}

// FUNCTION: 0x00729620 [thunk]:GUI::GUIStore::`vector deleting destructor'
// FUNCTION: 0x00729630 [thunk]:GUI::GUIStore::`vector deleting destructor'
// FUNCTION: 0x00729640 [thunk]:GUI::GUIStore::`vector deleting destructor'

// FUNCTION: 0x00729650 GUI::GUIStore::GetClassInfo

// FUNCTION: 0x00729680 SmartData::Attribute<FilteredGroupedItemView *,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x007296B0
void GUI::GUIStore::OnShow()
{
    if (backpackView.Get() == 0)
    {
        FilteredGroupedItemView *view = new FilteredGroupedItemView(GetBackpack(g_clientExoApp->GetParty()->inventory));
        backpackView.Set(view);
        notif0.Refresh();
    }
    if (storeView.Get() == 0)
    {
        Store *store = FindStore(L"Store");
        if (store != 0)
        {
            storeView.Set(new FilteredGroupedItemView(store->inventory.Get()));
            notif1.Refresh();
        }
    }
    GUIScene::OnShow();
}

// FUNCTION: 0x00729820
void GUI::GUIStore::Close()
{
    GUIScene::Close();
    SendCloseStore(L"Store");
    ClearTokenObject(L"Store");

    notif0.StopObservingAll();
    delete backpackView.Get();
    backpackView.Set(0);

    notif1.StopObservingAll();
    delete storeView.Get();
    storeView.Set(0);
}

// FUNCTION: 0x00729980
bool GUI::GUIStore::HandleMessage(const ::PartyBackpackChangedMessage &)
{
    if (backpackView.Get() != 0)
    {
        (*backpackView.GetValueAddress())->Refresh(0);
        backpackView.NotifyObservers();
    }
    return true;
}

// FUNCTION: 0x007299C0
bool GUI::GUIStore::HandleMessage(const ::StoreChangedMessage &)
{
    if (storeView.Get() != 0)
    {
        (*storeView.GetValueAddress())->Refresh(0);
        storeView.NotifyObservers();
    }
    return true;
}

// FUNCTION: 0x00729A00
bool GUI::GUIStore::HandleMessage(const ::SetItemListFilterMessage &message)
{
    if (backpackView.Get() != 0)
    {
        (*backpackView.GetValueAddress())->SetFilterByKey(message.filterKey);
        backpackView.NotifyObservers();
    }
    if (storeView.Get() != 0)
    {
        (*storeView.GetValueAddress())->SetFilterByKey(message.filterKey);
        storeView.NotifyObservers();
    }
    return true;
}

// FUNCTION: 0x00729A70
bool GUI::GUIStore::HandleMessage(const ::SetBackpackSortMessage &message)
{
    if (backpackView.Get() != 0)
    {
        CCParty *party = g_clientExoApp->GetParty();
        if (party != 0)
        {
            party->SetBackpackSort(message.sortMode);
            (*backpackView.GetValueAddress())->Refresh(0);
            backpackView.NotifyObservers();
        }
    }
    return true;
}

// FUNCTION: 0x00729AC0 SmartData::Attribute<FilteredGroupedItemView *,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::FindMember

// FUNCTION: 0x00729AF0 SmartData::Attribute<FilteredGroupedItemView *,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x00729B10 SmartData::Attribute<FilteredGroupedItemView *,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x00729B40 MessageRegistry::RegisterHandler<GUI::GUIStore,PartyBackpackChangedMessage,{GUI::GUIStore::HandleMessage,0}>

// FUNCTION: 0x00729BC0 MessageRegistry::RegisterHandler<GUI::GUIStore,StoreChangedMessage,{GUI::GUIStore::HandleMessage,0}>

// FUNCTION: 0x00729C40 MessageRegistry::RegisterHandler<GUI::GUIStore,SetItemListFilterMessage,{GUI::GUIStore::HandleMessage,0}>

// FUNCTION: 0x00729CC0 MessageRegistry::RegisterHandler<GUI::GUIStore,SetBackpackSortMessage,{GUI::GUIStore::HandleMessage,0}>

// FUNCTION: 0x00729D40 GUI::GUIStore::`scalar deleting destructor'

// FUNCTION: 0x00729D60
GUI::GUIStore::GUIStore()
    : GUIScene(L"Store", L"Store", 3, 10, 0), backpackView(0), storeView(0),
      notif0(NotifierPath(L"Party.Backpack"), new PartyBackpackChangedMessage, this),
      notif1(NotifierPath(L"Store.Inventory"), new StoreChangedMessage, this)
{
    SmartData::TokenManager::Get()->RegisterToken(L"GUIStore", this);
    AddNamedMember(L"PartyBackpackView", &backpackView);
    AddNamedMember(L"StoreView", &storeView);
}

// FUNCTION: 0x0072A040
void GUI::GUIStore::RegisterMessageHandlers()
{
    MessageRegistry::Get()
        ->RegisterHandler<GUI::GUIStore, PartyBackpackChangedMessage, &GUI::GUIStore::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<GUI::GUIStore, StoreChangedMessage, &GUI::GUIStore::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<GUI::GUIStore, SetItemListFilterMessage, &GUI::GUIStore::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<GUI::GUIStore, SetBackpackSortMessage, &GUI::GUIStore::HandleMessage>();
}

// FUNCTION: 0x0072A070
void GUI::GUIStore::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (GUIScene::StaticClassInfo()->id == -1)
            SmartData::SmartObject::RegisterClass();
        GUIStore::RegisterMessageHandlers();
    }
}

// FUNCTION: 0x0072A0C0
SmartData::TokenStringObserver::TokenStringObserver(const TokenStringObserver &other)
    : Messages::Observer(other), text(other.text)
{
    resolved = other.resolved;
    dirty = other.dirty;
    singlePath = other.singlePath;
    finalAttribute = other.finalAttribute;
    reserved38 = other.reserved38;
    delay = other.delay;
    elapsed = other.elapsed;
}

// FUNCTION: 0x0072A160
GUI::GUIStore::GUIStore(const GUIStore &other)
    : GUIScene(other), backpackView(other.backpackView), storeView(other.storeView), notif0(other.notif0),
      notif1(other.notif1)
{
}

// FUNCTION: 0x0072A250
SmartData::SmartObject *GUI::GUIStore::Clone()
{
    return new GUIStore(*this);
}

// FUNCTION: 0x00AD77D0 `PartyBackpackChangedMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD77E0 `StoreChangedMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD77F0 `CloseStoreMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
