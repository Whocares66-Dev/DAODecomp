#include "GUI/GUIInventory.h"
#include "GUI/GUIScene.h"
#include "GUI/GUIPaperdoll.h"
#include "GUI/ForceInventoryRefreshMessage.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "SmartData/TokenManager.h"
#include "ECBase/ECString.h"
#include "PartyBackpackChangedMessage.h"
#include "PartyPlotItemsChangedMessage.h"
#include "ContainerChangedMessage.h"
#include "SelectedGUICharacterChangedMessage.h"
#include "SetItemListFilterMessage.h"
#include "ClearNewlyAcquiredFlagMessage.h"
#include "SetBackpackSortMessage.h"
#include "MessageRegistry.h"
#include "Messages/MessageFactoryRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIInventory, PartyBackpackChangedMessage,
    &GUI::GUIInventory::HandleMessage>
    PartyBackpackChangedHandler;
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIInventory, PartyPlotItemsChangedMessage,
    &GUI::GUIInventory::HandleMessage>
    PartyPlotItemsChangedHandler;
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIInventory, ContainerChangedMessage,
    &GUI::GUIInventory::HandleMessage>
    ContainerChangedHandler;
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIInventory, SelectedGUICharacterChangedMessage,
    &GUI::GUIInventory::HandleMessage>
    SelectedGUICharacterChangedHandler;
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIInventory, SetItemListFilterMessage,
    &GUI::GUIInventory::HandleMessage>
    SetItemListFilterHandler;
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIInventory, GUI::ForceInventoryRefreshMessage,
    &GUI::GUIInventory::HandleMessage>
    ForceInventoryRefreshHandler;
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIInventory, ClearNewlyAcquiredFlagMessage,
    &GUI::GUIInventory::HandleMessage>
    ClearNewlyAcquiredFlagHandler;
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIInventory, SetBackpackSortMessage,
    &GUI::GUIInventory::HandleMessage>
    SetBackpackSortHandler;

// The backpack handler calls the forced-refresh body: both refresh the backpack view (one function in the exe).
template <> inline PartyBackpackChangedHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIInventory::*Callback)(const GUI::ForceInventoryRefreshMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUIInventory::HandleMessage_ForceInventoryRefreshMessage;
}
template <> inline PartyPlotItemsChangedHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIInventory::*Callback)(const PartyPlotItemsChangedMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUIInventory::HandleMessage_PartyPlotItemsChangedMessage;
}
template <> inline ContainerChangedHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIInventory::*Callback)(const ContainerChangedMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUIInventory::HandleMessage_ContainerChangedMessage;
}
template <> inline SelectedGUICharacterChangedHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIInventory::*Callback)(const SelectedGUICharacterChangedMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUIInventory::HandleMessage_SelectedGUICharacterChangedMessage;
}
template <> inline SetItemListFilterHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIInventory::*Callback)(const SetItemListFilterMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUIInventory::HandleMessage_SetItemListFilterMessage;
}
template <> inline ForceInventoryRefreshHandler::MemberFunctionMessageHandler() {}
template <> inline ClearNewlyAcquiredFlagHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIInventory::*Callback)(const ClearNewlyAcquiredFlagMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUIInventory::HandleMessage_ClearNewlyAcquiredFlagMessage;
}
template <> inline SetBackpackSortHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIInventory::*Callback)(const SetBackpackSortMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUIInventory::HandleMessage_SetBackpackSortMessage;
}

inline void* GUI::ForceInventoryRefreshMessage::GetType()
{
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard |= 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// FUNCTION: 0x007310F0
GUI::GUIInventory::~GUIInventory()
{
    if (paperdoll != 0) {
        paperdoll->UnregisterToken();
        delete paperdoll;
    }
}

// FUNCTION: 0x00731DB0
void GUI::GUIInventory::RegisterHandler_PartyBackpackChangedMessage()
{
    PartyBackpackChangedHandler* h = new PartyBackpackChangedHandler;
    if ((PartyBackpackChangedMessage::GetType::s_guard & 1) == 0) {
        PartyBackpackChangedMessage::GetType::s_guard |= 1;
        PartyBackpackChangedMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry*>(this)->Register(reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&PartyBackpackChangedMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

// FUNCTION: 0x00731E30
void GUI::GUIInventory::RegisterHandler_PartyPlotItemsChangedMessage()
{
    PartyPlotItemsChangedHandler* h = new PartyPlotItemsChangedHandler;
    if ((PartyPlotItemsChangedMessage::GetType::s_guard & 1) == 0) {
        PartyPlotItemsChangedMessage::GetType::s_guard |= 1;
        PartyPlotItemsChangedMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry*>(this)->Register(reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&PartyPlotItemsChangedMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

// FUNCTION: 0x00731EB0
void GUI::GUIInventory::RegisterHandler_ContainerChangedMessage()
{
    ContainerChangedHandler* h = new ContainerChangedHandler;
    if ((ContainerChangedMessage::GetType::s_guard & 1) == 0) {
        ContainerChangedMessage::GetType::s_guard |= 1;
        ContainerChangedMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry*>(this)->Register(reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&ContainerChangedMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

// FUNCTION: 0x00731F30
void GUI::GUIInventory::RegisterHandler_SelectedGUICharacterChangedMessage()
{
    SelectedGUICharacterChangedHandler* h = new SelectedGUICharacterChangedHandler;
    if ((SelectedGUICharacterChangedMessage::GetType::s_guard & 1) == 0) {
        SelectedGUICharacterChangedMessage::GetType::s_guard |= 1;
        SelectedGUICharacterChangedMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry*>(this)->Register(reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&SelectedGUICharacterChangedMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}

// FUNCTION: 0x00731FB0
void GUI::GUIInventory::RegisterHandler_SetItemListFilterMessage()
{
    SetItemListFilterHandler* h = new SetItemListFilterHandler;
    if ((SetItemListFilterMessage::GetType::s_guard & 1) == 0) {
        SetItemListFilterMessage::GetType::s_guard |= 1;
        SetItemListFilterMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry*>(this)->Register(reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&SetItemListFilterMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

// FUNCTION: 0x00732030
void GUI::GUIInventory::RegisterHandler_ForceInventoryRefreshMessage()
{
    typedef bool (GUIInventory::*HandlerFn)(const ForceInventoryRefreshMessage&);
    ForceInventoryRefreshHandler* p = (ForceInventoryRefreshHandler*)::operator new(0x10);
    ForceInventoryRefreshHandler* h;
    if (p != 0) {
        HandlerFn fn = &GUIInventory::HandleMessage_ForceInventoryRefreshMessage;
        p->ForceInventoryRefreshHandler::MemberFunctionMessageHandler();
        *reinterpret_cast<HandlerFn*>(&p->handlerFn) = fn;
        h = p;
    } else {
        h = 0;
    }
    ((ForceInventoryRefreshMessage*)0)->ForceInventoryRefreshMessage::GetType();
    MessageRegistry* reg = (MessageRegistry*)this;
    reg->Register((unsigned int*)GUIInventory::StaticClassInfo(), (unsigned int*)&ForceInventoryRefreshMessage::s_classInfo,
        (unsigned int)h);
}

// FUNCTION: 0x007320B0
void GUI::GUIInventory::RegisterHandler_ClearNewlyAcquiredFlagMessage()
{
    ClearNewlyAcquiredFlagHandler* h = new ClearNewlyAcquiredFlagHandler;
    if ((ClearNewlyAcquiredFlagMessage::GetType::s_guard & 1) == 0) {
        ClearNewlyAcquiredFlagMessage::GetType::s_guard |= 1;
        ClearNewlyAcquiredFlagMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry*>(this)->Register(reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&ClearNewlyAcquiredFlagMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}

// FUNCTION: 0x00732130
void GUI::GUIInventory::RegisterHandler_SetBackpackSortMessage()
{
    SetBackpackSortHandler* h = new SetBackpackSortHandler;
    if ((SetBackpackSortMessage::GetType::s_guard & 1) == 0) {
        SetBackpackSortMessage::GetType::s_guard |= 1;
        SetBackpackSortMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry*>(this)->Register(reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&SetBackpackSortMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

// FUNCTION: 0x007321D0
void GUI::GUIInventory::RegisterMessageHandlers()
{
    GUIInventory* self = (GUIInventory*)MessageRegistry::Get();
    self->RegisterHandler_PartyBackpackChangedMessage();
    self = (GUIInventory*)MessageRegistry::Get();
    self->RegisterHandler_PartyPlotItemsChangedMessage();
    self = (GUIInventory*)MessageRegistry::Get();
    self->RegisterHandler_ContainerChangedMessage();
    self = (GUIInventory*)MessageRegistry::Get();
    self->RegisterHandler_SelectedGUICharacterChangedMessage();
    self = (GUIInventory*)MessageRegistry::Get();
    self->RegisterHandler_SetItemListFilterMessage();
    self = (GUIInventory*)MessageRegistry::Get();
    self->RegisterHandler_ForceInventoryRefreshMessage();
    self = (GUIInventory*)MessageRegistry::Get();
    self->RegisterHandler_ClearNewlyAcquiredFlagMessage();
    self = (GUIInventory*)MessageRegistry::Get();
    self->RegisterHandler_SetBackpackSortMessage();
}

// FUNCTION: 0x007327C0
GUI::GUIInventory::GUIInventory(const GUIInventory& other)
    : GUIScene(other), paperdoll(other.paperdoll), n0C4(other.n0C4), n110(other.n110), n15C(other.n15C),
      n1A8(other.n1A8), field1F4(other.field1F4), unk1F8(other.unk1F8), attr1FC(other.attr1FC),
      attr20C(other.attr20C), attr21C(other.attr21C), attr22C(other.attr22C), attr23C(other.attr23C),
      attr24C(other.attr24C)
{
}

// FUNCTION: 0x00732970
SmartData::SmartObject* GUI::GUIInventory::Clone()
{
    return new GUIInventory(*this);
}

// The notifiers' token path: the caller's temporary string, passed by address.
static __forceinline void* TokenPathArg(const ECBase::ECString& path)
{
    return (void*)&path;
}

// FUNCTION: 0x007329E0
GUI::GUIInventory::GUIInventory()
    : GUIScene(L"Inventory", L"inventory", 3, 8, 0), paperdoll(0),
      n0C4(TokenPathArg(L"Party.Backpack"), new PartyBackpackChangedMessage, this),
      n110(TokenPathArg(L"Party.PlotItems"), new PartyPlotItemsChangedMessage, this),
      n15C(TokenPathArg(L"Container.Inventory"), new ContainerChangedMessage, this),
      n1A8(TokenPathArg(L"GUI.SelectedChar"), new SelectedGUICharacterChangedMessage, this), field1F4(0),
      attr1FC(0), attr20C(0), attr21C(0), attr22C(false), attr23C(false), attr24C(false)
{
    SmartData::TokenManager::Get()->RegisterToken(L"GUIInventory", this);
    AddNamedMember(L"PartyBackpackView", &attr1FC);
    AddNamedMember(L"PartyPlotItemsView", &attr20C);
    AddNamedMember(L"ContainerView", &attr21C);
    AddNamedMember(L"ShowContainer", &attr22C);
    AddNamedMember(L"ContainerHasPlotItems", &attr23C);
    AddNamedMember(L"CanAddItemsToContainer", &attr24C);
    MessageFactoryRegistry::Get()->RegisterText<PartyBackpackChangedMessage>(L"PartyBackpackChangedMessage");
    MessageFactoryRegistry::Get()->RegisterText<PartyPlotItemsChangedMessage>(L"PartyPlotItemsChangedMessage");
    MessageFactoryRegistry::Get()->RegisterText<ContainerChangedMessage>(L"ContainerChangedMessage");
    MessageFactoryRegistry::Get()->RegisterText<SelectedGUICharacterChangedMessage>(
        L"SelectedGUICharacterChangedMessage");
    MessageFactoryRegistry::Get()->RegisterText<SetItemListFilterMessage>(L"SetItemListFilterMessage");
    MessageFactoryRegistry::Get()->RegisterText<ClearNewlyAcquiredFlagMessage>(L"ClearNewlyAcquiredFlagMessage");
    MessageFactoryRegistry::Get()->RegisterText<SetBackpackSortMessage>(L"SetBackpackSortMessage");
    unk1F8 = 0;
}
