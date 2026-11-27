#include "GUI/GUIScene.h"
#include "GUI/GUIInventory.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "PartyBackpackChangedMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "GUI/ForceInventoryRefreshMessage.h"
#include "ECBase/ECString.h"
#include <vector>
#include <string>
#include <list>

inline Messages::Private::MessageHandler::MessageHandler() { }

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIInventory, PartyBackpackChangedMessage,
    &GUI::GUIInventory::HandleMessage>
    Handler;

template <> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIInventory::*Callback)(const GUI::ForceInventoryRefreshMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUIInventory::HandleMessage_ForceInventoryRefreshMessage;
}

// From src/GUI/0x00731DB0_GUI_GUIInventory_RegisterHandler_PartyBackpackChangedMessage.cpp
// FUNCTION: 0x00731DB0
void GUI::GUIInventory::RegisterHandler_PartyBackpackChangedMessage()
{
    Handler* h = new Handler;
    if ((PartyBackpackChangedMessage::GetType::s_guard & 1) == 0) {
        PartyBackpackChangedMessage::GetType::s_guard |= 1;
        PartyBackpackChangedMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry*>(this)->Register(reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&PartyBackpackChangedMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

// From src/GUI/0x00732030_GUI_GUIInventory_RegisterHandler_ForceInventoryRefreshMessage.cpp
// The template header lists receiver overloads without the scene layout.
#define GUIInventory GUIInventoryHandlerDeclarations
#undef GUIInventory

inline void* GUI::ForceInventoryRefreshMessage::GetType()
{
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard |= 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// FUNCTION: 0x00732030
void GUI::GUIInventory::RegisterHandler_ForceInventoryRefreshMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUIInventory, ForceInventoryRefreshMessage,
        &GUIInventory::HandleMessage_ForceInventoryRefreshMessage>
        Handler;
    typedef bool (GUIInventory::*HandlerFn)(const ForceInventoryRefreshMessage&);
    Handler* p = (Handler*)::operator new(0x10);
    Handler* h;
    if (p != 0) {
        HandlerFn fn = &GUIInventory::HandleMessage_ForceInventoryRefreshMessage;
        p->Handler::MemberFunctionMessageHandler();
        *reinterpret_cast<HandlerFn*>(&p->handlerFn) = fn;
        h = p;
    } else {
        h = 0;
    }
    ((ForceInventoryRefreshMessage*)0)->ForceInventoryRefreshMessage::GetType();
    MessageRegistry* reg = (MessageRegistry*)this;
    reg->Register((unsigned int*)GUIInventory::StaticClassInfo(),
        (unsigned int*)&ForceInventoryRefreshMessage::s_classInfo, (unsigned int)h);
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

// From src/GUI/0x00732970_GUI_GUIInventory_Clone.cpp
// FUNCTION: 0x00732970
SmartData::SmartObject* GUI::GUIInventory::Clone()
{
    return new GUIInventory(*this);
}
