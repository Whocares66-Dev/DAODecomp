#include "GUI/GUIInventory.h"
#include "ContainerChangedMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIInventory, ContainerChangedMessage,
    &GUI::GUIInventory::HandleMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIInventory::*Callback)(const ::ContainerChangedMessage& message);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUIInventory::HandleMessage_ContainerChangedMessage;
}

// FUNCTION: 0x00731EB0
void GUI::GUIInventory::RegisterHandler_ContainerChangedMessage()
{
    Handler* h = new Handler;
    if ((ContainerChangedMessage::GetType::s_guard & 1) == 0) {
        ContainerChangedMessage::GetType::s_guard |= 1;
        ContainerChangedMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&ContainerChangedMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
