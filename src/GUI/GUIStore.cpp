// The original translation unit of the object 0x007293C0..0x0072A2C0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GUI/DragonAgeGUISystem.h"
#include "CClientExoApp.h"
#include "ECBase/ECString.h" // verified class header (tools/adopt.py)
#include "PopupData.h"
#include "Graphics/IRenderableNode.h"
#include "CCArea.h"
#include "Messages/MessageFactoryRegistry.h"
#include "Stub.h"

// From src/GUI/0x005108E0_GUI_InstallScaleformAllocators.cpp
// Candidate for 0x005108E0 GUI::InstallScaleformAllocators. Check: python
// tools/daocheck.py <this file>

namespace GMemory
{
void __stdcall SetAllocator(void *allocator);

void __stdcall SetDebugAllocator(void *allocator);

void __stdcall SetSystemAllocator(void *allocator);

} // namespace GMemory

namespace GUI
{
extern int g_scaleformAllocator;

extern int g_scaleformDebugAllocator;

class PrintToConsoleMessage;

class PrintToLogMessage;

class PrintToLogWindowMessage;

class RunConsoleCommandMessage;

class RunClientScriptMessage;

class RunScriptMessage;

class SetCursorMessage;

} // namespace GUI

template <> void MessageFactoryRegistry::RegisterText<GUI::PrintToConsoleMessage>(const ECBase::ECString &name);

template <> void MessageFactoryRegistry::RegisterText<GUI::PrintToLogMessage>(const ECBase::ECString &name);

template <> void MessageFactoryRegistry::RegisterText<GUI::PrintToLogWindowMessage>(const ECBase::ECString &name);

template <> void MessageFactoryRegistry::RegisterText<GUI::RunConsoleCommandMessage>(const ECBase::ECString &name);

template <> void MessageFactoryRegistry::RegisterText<GUI::RunClientScriptMessage>(const ECBase::ECString &name);

template <> void MessageFactoryRegistry::RegisterText<GUI::RunScriptMessage>(const ECBase::ECString &name);

template <> void MessageFactoryRegistry::RegisterText<GUI::SetCursorMessage>(const ECBase::ECString &name);

// From src/GUI/0x007294F0_GUI_IntToStaticString.cpp
// FUNCTION: 0x007294F0
namespace GUI
{
void *__stdcall IntToStaticString(int unused, int value)
{
    static ECBase::ECString s_buffer;
    ((ECBase::ECString *)&s_buffer)->IntToWide(value);
    return &s_buffer;
}
} // namespace GUI

#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "VfxManager.h"
#include "CCVisualEffect.h"
#include "CCCreature.h"
#include "CAppearance.h"
#include "CRules.h"

extern CRules *g_rules;

namespace GUI
{
void CopyEquipmentToPaperCreature(GraphicsStructures::Object *, GraphicsStructures::Object *, CCCreature *);

}

static __forceinline GraphicsStructures::Object *GetEffectObject(CCVisualEffect *effect)
{
    return static_cast<GraphicsStructures::Object *>(
        static_cast<Graphics::IBaseObject *>(effect->CCObject::GetCurrentModel()));
}

template <> void std::vector<CCVisualEffect *>::resize(unsigned int);

#include "GUI/GUIStore.h"
#include "SmartData/TokenManager.h"
#include "Backpack.h"
#include "CCParty.h"
#include "CloseStoreMessage.h"
#include "FilteredGroupedItemView.h"
#include "Inventory.h"
#include "ItemRepository.h"
#include "MessageRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "PartyBackpackChangedMessage.h"
#include "SetBackpackSortMessage.h"
#include "SetItemListFilterMessage.h"
#include "Store.h"
#include "StoreChangedMessage.h"
#undef GetObject // Keep the engine method name after windows.h.

Messages::ClassInfo GUI::GUIStore::s_classInfo = {-1, 0};

inline Messages::Private::MessageHandler::MessageHandler()
{
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIStore, PartyBackpackChangedMessage,
                                                        &GUI::GUIStore::HandleMessage>
    PartyBackpackChangedMessageHandler;

template <> inline PartyBackpackChangedMessageHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIStore::*Callback)(const ::PartyBackpackChangedMessage &message);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUIStore::HandleMessage_PartyBackpackChangedMessage;
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIStore, StoreChangedMessage,
                                                        &GUI::GUIStore::HandleMessage>
    StoreChangedMessageHandler;

template <> inline StoreChangedMessageHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIStore::*Callback)(const ::StoreChangedMessage &message);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUIStore::HandleMessage_StoreChangedMessage;
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIStore, SetItemListFilterMessage,
                                                        &GUI::GUIStore::HandleMessage>
    SetItemListFilterMessageHandler;

template <> inline SetItemListFilterMessageHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIStore::*Callback)(const ::SetItemListFilterMessage &message);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUIStore::HandleMessage_SetItemListFilterMessage;
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIStore, SetBackpackSortMessage,
                                                        &GUI::GUIStore::HandleMessage>
    SetBackpackSortMessageHandler;

template <> inline SetBackpackSortMessageHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIStore::*Callback)(const ::SetBackpackSortMessage &message);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUIStore::HandleMessage_SetBackpackSortMessage;
}

template <> inline __declspec(noinline) FilteredGroupedItemView **GUI::GUIStore::ItemViewAttribute::GetValueAddress()
{
    return &value;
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

// FUNCTION: 0x00729650
Messages::ClassInfo *GUI::GUIStore::GetClassInfo()
{
    return StaticClassInfo();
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
        (*backpackView.GetValueAddress())->SetFilterByKey(message.unk4);
        backpackView.NotifyObservers();
    }
    if (storeView.Get() != 0)
    {
        (*storeView.GetValueAddress())->SetFilterByKey(message.unk4);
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
            party->SetBackpackSort(message.unk4);
            (*backpackView.GetValueAddress())->Refresh(0);
            backpackView.NotifyObservers();
        }
    }
    return true;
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
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(&s_classInfo),
        reinterpret_cast<unsigned int *>(&PartyBackpackChangedMessage::s_classInfo),
        reinterpret_cast<unsigned int>(handler));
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
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(&s_classInfo),
        reinterpret_cast<unsigned int *>(&StoreChangedMessage::s_classInfo), reinterpret_cast<unsigned int>(handler));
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
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(&s_classInfo),
        reinterpret_cast<unsigned int *>(&SetItemListFilterMessage::s_classInfo),
        reinterpret_cast<unsigned int>(handler));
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
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(&s_classInfo),
        reinterpret_cast<unsigned int *>(&SetBackpackSortMessage::s_classInfo),
        reinterpret_cast<unsigned int>(handler));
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

// The inherited return type is int. The registration path ends in
// RegisterMessageHandlers.
#pragma warning(push)
#pragma warning(disable : 4715 4716)

// FUNCTION: 0x0072A070
int GUI::GUIStore::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
            SmartData::SmartObject::RegisterClass();
        GUIStore::RegisterMessageHandlers();
    }
}

#include "SmartData/TokenStringObserver.h"
#include "Messages/Observer.h"
#include "SmartData/NullAttribute.h"
#include "SmartData/TokenStringReplacer.h"
#include "ECBase/ECDynArray.h"

extern unsigned char DAT_00bf9b51;

template <> void std::vector<void *>::push_back(void *const &);

// Removing a pointer element does not throw. VC8 keeps only the base's unwind
// state in the destructor.
template <> void __declspec(nothrow) ECBase::ECDynArray<void *>::RemoveValue(void *const &);

typedef std::vector<SmartData::IAttribute *> AttributePointers;

template <> AttributePointers::vector(unsigned);

template <> void AttributePointers::_Tidy() throw();

typedef std::vector<SmartData::TokenPath> TokenPaths;

template <> TokenPaths::vector(unsigned);

template <> TokenPaths::~vector();

template <> ECBase::ECDynArray<SmartData::TokenPath>::ECDynArray(unsigned int);

template <> ECBase::ECDynArray<SmartData::TokenPath>::~ECDynArray();

static __forceinline void **GetObserverSlot(std::vector<void *> &observers, unsigned index)
{
    if (index < observers.size())
    {
        return &observers[index];
    }
    return 0;
}

// FUNCTION: 0x0072A0C0
SmartData::TokenStringObserver::TokenStringObserver(const TokenStringObserver &other)
    : Messages::Observer(other), text(other.text)
{
    resolved = other.resolved;
    dirty = other.dirty;
    singlePath = other.singlePath;
    finalAttribute = other.finalAttribute;
    unk38 = other.unk38;
    delay = other.delay;
    elapsed = other.elapsed;
}

#pragma warning(pop)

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
