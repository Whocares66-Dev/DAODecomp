#include "GUI/GUIStore.h"
#include "StoreChangedMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIStore, StoreChangedMessage,
    &GUI::GUIStore::HandleMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIStore::*Callback)(const ::StoreChangedMessage& message);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUIStore::HandleMessage_StoreChangedMessage;
}

// FUNCTION: 0x00729BC0
void GUI::GUIStore::RegisterHandler_StoreChangedMessage()
{
    Handler* h = new Handler;
    if ((StoreChangedMessage::GetType::s_guard & 1) == 0) {
        StoreChangedMessage::GetType::s_guard |= 1;
        StoreChangedMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&StoreChangedMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
