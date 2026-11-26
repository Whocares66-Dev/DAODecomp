#include "GUI/GUIStore.h"
#include "SetBackpackSortMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIStore, SetBackpackSortMessage,
    &GUI::GUIStore::HandleMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIStore::*Callback)(const ::SetBackpackSortMessage& message);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUIStore::HandleMessage_SetBackpackSortMessage;
}

// FUNCTION: 0x00729CC0
void GUI::GUIStore::RegisterHandler_SetBackpackSortMessage()
{
    Handler* h = new Handler;
    if ((SetBackpackSortMessage::GetType::s_guard & 1) == 0) {
        SetBackpackSortMessage::GetType::s_guard |= 1;
        SetBackpackSortMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&SetBackpackSortMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
