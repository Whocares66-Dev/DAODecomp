#include "GUI/GUIScene.h"
#include "GUI/GUIInventory.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "PartyBackpackChangedMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIInventory, PartyBackpackChangedMessage,
    &GUI::GUIInventory::HandleMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIInventory::*Callback)(const GUI::ForceInventoryRefreshMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUIInventory::HandleMessage_ForceInventoryRefreshMessage;
}

// From src/GUI/0x00732970_GUI_GUIInventory_Clone.cpp
// FUNCTION: 0x00732970
SmartData::SmartObject* GUI::GUIInventory::Clone()
{
    return new GUIInventory(*this);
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
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&PartyBackpackChangedMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
