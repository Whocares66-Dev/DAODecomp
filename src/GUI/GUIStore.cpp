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

// Defined in src/Game/CCCreatureTextHelpers.cpp (folds with 0x006BFB00).
template <>
ECBase::ECString SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup>::GetText();

#undef GetObject // Keep the engine method name after windows.h.

Messages::ClassInfo PartyBackpackChangedMessage::s_classInfo = {-1, 0};
unsigned int PartyBackpackChangedMessage::GetType::s_guard;

Messages::ClassInfo StoreChangedMessage::s_classInfo = {-1, 0};
unsigned int StoreChangedMessage::GetType::s_guard;

// GOG .data/.bss owner of SetItemListFilterMessage & SetBackpackSortMessage globals
// (0x00C09D60/0x00C36780 and 0x00C09D68/0x00C36784 sit between StoreChangedMessage and CloseStoreMessage).
Messages::ClassInfo SetItemListFilterMessage::s_classInfo = {-1, 0};
unsigned int SetItemListFilterMessage::GetType::s_guard;

Messages::ClassInfo SetBackpackSortMessage::s_classInfo = {-1, 0};
unsigned int SetBackpackSortMessage::GetType::s_guard;

Messages::ClassInfo CloseStoreMessage::s_classInfo = {-1, 0};
unsigned int CloseStoreMessage::GetType::s_guard;

Messages::ClassInfo GUI::GUIStore::s_classInfo = {-1, 0};

inline Messages::Private::MessageHandler::MessageHandler()
{
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIStore, PartyBackpackChangedMessage,
                                                        &GUI::GUIStore::HandleMessage>
    PartyBackpackChangedMessageHandler;

template <> inline PartyBackpackChangedMessageHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUIStore::HandleMessage_PartyBackpackChangedMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIStore, StoreChangedMessage,
                                                        &GUI::GUIStore::HandleMessage>
    StoreChangedMessageHandler;

template <> inline StoreChangedMessageHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUIStore::HandleMessage_StoreChangedMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIStore, SetItemListFilterMessage,
                                                        &GUI::GUIStore::HandleMessage>
    SetItemListFilterMessageHandler;

template <> inline SetItemListFilterMessageHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUIStore::HandleMessage_SetItemListFilterMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIStore, SetBackpackSortMessage,
                                                        &GUI::GUIStore::HandleMessage>
    SetBackpackSortMessageHandler;

template <> inline SetBackpackSortMessageHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUIStore::HandleMessage_SetBackpackSortMessage);
}

template <> inline __declspec(noinline) FilteredGroupedItemView **GUI::GUIStore::ItemViewAttribute::GetValueAddress()
{
    return &value;
}

// FUNCTION: 0x00729030
void *PartyBackpackChangedMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        Messages::ClassInfoLink link(&s_classInfo, &Messages::Message::s_classInfo);
    }
    return &s_classInfo;
}

// FUNCTION: 0x00729060
void *PartyBackpackChangedMessage::Clone()
{
    return new PartyBackpackChangedMessage(*this);
}

// FUNCTION: 0x007290D0
void PartyBackpackChangedMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        Messages::ClassInfoLink link(&s_classInfo, &Messages::Message::s_classInfo);
    }
}

// FUNCTION: 0x007290F0
void *PartyBackpackChangedMessage::GetName()
{
    static ECBase::ECString s_name(L"PartyBackpackChangedMessage");
    return &s_name;
}

// FUNCTION: 0x00729160
void *StoreChangedMessage::GetType()
{
    if ((StoreChangedMessage::GetType::s_guard & 1) == 0)
    {
        StoreChangedMessage::GetType::s_guard = StoreChangedMessage::GetType::s_guard | 1;
        Messages::ClassInfoLink link(&s_classInfo, &Messages::Message::s_classInfo);
    }
    return &s_classInfo;
}

// FUNCTION: 0x00729190
void *StoreChangedMessage::Clone()
{
    return new StoreChangedMessage(*this);
}

// FUNCTION: 0x00729200
void StoreChangedMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        Messages::ClassInfoLink link(&s_classInfo, &Messages::Message::s_classInfo);
    }
}

// FUNCTION: 0x00729220
void *StoreChangedMessage::GetName()
{
    static ECBase::ECString s_name(L"StoreChangedMessage");
    return &s_name;
}

// FUNCTION: 0x00729290
void *CloseStoreMessage::GetType()
{
    if ((CloseStoreMessage::GetType::s_guard & 1) == 0)
    {
        CloseStoreMessage::GetType::s_guard = CloseStoreMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// FUNCTION: 0x007292C0
void *CloseStoreMessage::Clone()
{
    return new CloseStoreMessage(*this);
}

// FUNCTION: 0x00729330
void CloseStoreMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// FUNCTION: 0x00729350
void *CloseStoreMessage::GetName()
{
    static ECBase::ECString s_name(L"CloseStoreMessage");
    return &s_name;
}

// FUNCTION: 0x007293C0
template <>
inline __declspec(noinline) SmartData::Attribute<
    FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(FilteredGroupedItemView *const &value) throw()
    : InternalStorage<FilteredGroupedItemView *>(value)
{
}

// FUNCTION: 0x007293F0
template <> bool SmartData::PointerArrayMemberIteratorImpl<FilteredGroupedItemView>::IsValid()
{
    return index >= 0 && index < view->GetEntryCount();
}

// FUNCTION: 0x00729420
template <> void *SmartData::PointerArrayMemberIteratorImpl<FilteredGroupedItemView>::GetValue()
{
    return view->GetEntry(index);
}

// FUNCTION: 0x00729440
template <>
inline __declspec(noinline) SmartData::Attribute<FilteredGroupedItemView *,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x007294A0
template <>
inline __declspec(noinline) bool SmartData::Attribute<
    FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup>::HasMember(unsigned int key)
{
    FilteredGroupedItemView *view = Get();
    const int found = view != 0 ? static_cast<int>(key < static_cast<unsigned int>(view->GetEntryCount())) : 0;
    bool result;
    memcpy(&result, &found, sizeof(result));
    return result;
}

// FUNCTION: 0x007294C0
template <>
inline __declspec(noinline) int SmartData::Attribute<FilteredGroupedItemView *,
                                                     SmartData::IndexedPointerMemberLookup>::GetMemberCount()
{
    if (value != 0)
    {
        return value->GetEntryCount();
    }
    return 0;
}

// FUNCTION: 0x007294F0
template <>
void *SmartData::IndexedPointerMemberLookup<FilteredGroupedItemView *>::GetMemberName(FilteredGroupedItemView *,
                                                                                      unsigned int index)
{
    static ECBase::ECString s_buffer;
    s_buffer.IntToWide(index);
    return &s_buffer;
}

static __forceinline Backpack *GetBackpack(Inventory *inventory)
{
    return inventory->backpack.Get();
}

static __forceinline Store *FindStore(const ECBase::ECString &name)
{
    SmartData::TokenManager *manager = SmartData::TokenManager::Get();
    return static_cast<Store *>(manager->GetObject(manager->tokens.GetMemberId((void *)&name)));
}

static __forceinline void SendCloseStore(const ECBase::ECString &name)
{
    CloseStoreMessage message;
    SmartData::TokenManager *manager = SmartData::TokenManager::Get();
    Messages::Send(&message, manager->GetObject(manager->tokens.GetMemberId((void *)&name)));
}

static __forceinline void ClearStoreToken(const ECBase::ECString &name)
{
    SmartData::TokenManager *manager = SmartData::TokenManager::Get();
    manager->ClearObject(manager->tokens.GetMemberId((void *)&name));
}

static __forceinline void *NotifierPath(const ECBase::ECString &path)
{
    return const_cast<ECBase::ECString *>(&path);
}

// FUNCTION: 0x00729570
GUI::GUIStore::~GUIStore()
{
}

// FUNCTION: 0x00729650 GUI::GUIStore::GetClassInfo

// FUNCTION: 0x00729680
template <>
inline __declspec(noinline) SmartData::Attribute<
    FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other) throw()
    : InternalStorage<FilteredGroupedItemView *>(other.value)
{
}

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
    ClearStoreToken(L"Store");

    notif0.StopObservingAll();
    delete backpackView.Get();
    backpackView.Set(0);

    notif1.StopObservingAll();
    delete storeView.Get();
    storeView.Set(0);
}

// FUNCTION: 0x00729980
bool GUI::GUIStore::HandleMessage_PartyBackpackChangedMessage(const ::PartyBackpackChangedMessage &)
{
    if (backpackView.Get() != 0)
    {
        (*backpackView.GetValueAddress())->Refresh(0);
        backpackView.NotifyObservers();
    }
    return true;
}

// FUNCTION: 0x007299C0
bool GUI::GUIStore::HandleMessage_StoreChangedMessage(const ::StoreChangedMessage &)
{
    if (storeView.Get() != 0)
    {
        (*storeView.GetValueAddress())->Refresh(0);
        storeView.NotifyObservers();
    }
    return true;
}

// FUNCTION: 0x00729A00
bool GUI::GUIStore::HandleMessage_SetItemListFilterMessage(const ::SetItemListFilterMessage &message)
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
bool GUI::GUIStore::HandleMessage_SetBackpackSortMessage(const ::SetBackpackSortMessage &message)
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

// FUNCTION: 0x00729AC0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup>::FindMember(unsigned int key)
{
    FilteredGroupedItemView *view = *GetValueAddress();
    if (view != 0)
    {
        if (key < (unsigned int)view->GetEntryCount())
        {
            return view->GetEntry(key);
        }
    }
    return &SmartData::g_nullAttribute;
}

// FUNCTION: 0x00729AF0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int id)
{
    return SmartData::IndexedPointerMemberLookup<FilteredGroupedItemView *>::GetMemberName(Get(), id);
}

// FUNCTION: 0x00729B10
template <>
inline __declspec(noinline) void *SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup,
                                                       SmartData::InternalStorage,
                                                       SmartData::ObserverNotification>::CreateMemberIterator()
{
    FilteredGroupedItemView *v = value;
    if (v != 0)
    {
        void *p = ::operator new(12);
        if (p != 0)
        {
            SmartData::PointerArrayMemberIteratorImpl<FilteredGroupedItemView> *iterator =
                (SmartData::PointerArrayMemberIteratorImpl<FilteredGroupedItemView> *)p;
            iterator->view = v;
            new (p) SmartData::PointerArrayMemberIteratorImpl<FilteredGroupedItemView>;
            iterator->index = 0;
            return iterator;
        }
    }
    return 0;
}

// FUNCTION: 0x00729B40
void GUI::GUIStore::RegisterHandler_PartyBackpackChangedMessage()
{
    PartyBackpackChangedMessageHandler *handler = new PartyBackpackChangedMessageHandler;
    if ((PartyBackpackChangedMessage::GetType::s_guard & 1) == 0)
    {
        PartyBackpackChangedMessage::GetType::s_guard |= 1;
        PartyBackpackChangedMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(&s_classInfo, &PartyBackpackChangedMessage::s_classInfo,
                                                        handler);
}

// FUNCTION: 0x00729BC0
void GUI::GUIStore::RegisterHandler_StoreChangedMessage()
{
    StoreChangedMessageHandler *handler = new StoreChangedMessageHandler;
    if ((StoreChangedMessage::GetType::s_guard & 1) == 0)
    {
        StoreChangedMessage::GetType::s_guard |= 1;
        StoreChangedMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(&s_classInfo, &StoreChangedMessage::s_classInfo, handler);
}

// FUNCTION: 0x00729C40
void GUI::GUIStore::RegisterHandler_SetItemListFilterMessage()
{
    SetItemListFilterMessageHandler *handler = new SetItemListFilterMessageHandler;
    if ((SetItemListFilterMessage::GetType::s_guard & 1) == 0)
    {
        SetItemListFilterMessage::GetType::s_guard |= 1;
        SetItemListFilterMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(&s_classInfo, &SetItemListFilterMessage::s_classInfo, handler);
}

// FUNCTION: 0x00729CC0
void GUI::GUIStore::RegisterHandler_SetBackpackSortMessage()
{
    SetBackpackSortMessageHandler *handler = new SetBackpackSortMessageHandler;
    if ((SetBackpackSortMessage::GetType::s_guard & 1) == 0)
    {
        SetBackpackSortMessage::GetType::s_guard |= 1;
        SetBackpackSortMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(&s_classInfo, &SetBackpackSortMessage::s_classInfo, handler);
}

template <>
__declspec(noalias) SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup>::Attribute(
    FilteredGroupedItemView *const &value) throw();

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
    GUIStore *self = (GUIStore *)MessageRegistry::Get();
    self->RegisterHandler_PartyBackpackChangedMessage();
    self = (GUIStore *)MessageRegistry::Get();
    self->RegisterHandler_StoreChangedMessage();
    self = (GUIStore *)MessageRegistry::Get();
    self->RegisterHandler_SetItemListFilterMessage();
    self = (GUIStore *)MessageRegistry::Get();
    self->RegisterHandler_SetBackpackSortMessage();
}

// FUNCTION: 0x0072A070
void GUI::GUIStore::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
            SmartData::SmartObject::RegisterClass();
        GUIStore::RegisterMessageHandlers();
    }
}

extern unsigned char g_tokenStringObserverFlag;

typedef std::vector<SmartData::IAttribute *> AttributePointers;

typedef std::vector<SmartData::TokenPath> TokenPaths;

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

template <>
ECBase::ECString SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup>::GetText()
{
    ECBase::ECString result;
    ECBase::ECString::AssignInt(reinterpret_cast<int>(Get()), &result);
    return result;
}
