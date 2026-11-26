#include "GUI/GUIStore.h"
#include "PartyBackpackChangedMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
#include "GUI/GUIScene.h"
#include "SmartData/Attribute.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIStore, PartyBackpackChangedMessage,
    &GUI::GUIStore::HandleMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIStore::*Callback)(const ::PartyBackpackChangedMessage& message);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUIStore::HandleMessage_PartyBackpackChangedMessage;
}


// From src/GUI/0x00729B40_GUI_GUIStore_RegisterHandler_PartyBackpackChangedMessage.cpp
// FUNCTION: 0x00729B40
void GUI::GUIStore::RegisterHandler_PartyBackpackChangedMessage()
{
    Handler* h = new Handler;
    if ((PartyBackpackChangedMessage::GetType::s_guard & 1) == 0) {
        PartyBackpackChangedMessage::GetType::s_guard |= 1;
        PartyBackpackChangedMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&PartyBackpackChangedMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}

// From src/GUI/0x0072A040_GUI_GUIStore_RegisterMessageHandlers.cpp
// FUNCTION: 0x0072A040
void GUI::GUIStore::RegisterMessageHandlers()
{
    GUIStore* self = (GUIStore*)MessageRegistry::Get();
    self->RegisterHandler_PartyBackpackChangedMessage();
    self = (GUIStore*)MessageRegistry::Get();
    self->RegisterHandler_StoreChangedMessage();
    self = (GUIStore*)MessageRegistry::Get();
    self->RegisterHandler_SetItemListFilterMessage();
    self = (GUIStore*)MessageRegistry::Get();
    self->RegisterHandler_SetBackpackSortMessage();
}

// From src/GUI/0x0072A250_GUI_GUIStore_Clone.cpp
// FUNCTION: 0x0072A250
SmartData::SmartObject* GUI::GUIStore::Clone()
{
    return new GUIStore(*this);
}
