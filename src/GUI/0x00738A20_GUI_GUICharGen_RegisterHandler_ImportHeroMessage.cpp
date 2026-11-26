#include "GUI/GUICharGen.h"
#include "ImportHeroMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, ImportHeroMessage,
    &GUI::GUICharGen::HandleMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICharGen::*Callback)(const ImportHeroMessage& msg);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUICharGen::HandleMessage_ImportHeroMessage;
}

// FUNCTION: 0x00738A20
void GUI::GUICharGen::RegisterHandler_ImportHeroMessage()
{
    Handler* h = new Handler;
    if ((ImportHeroMessage::GetType::s_guard & 1) == 0) {
        ImportHeroMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ImportHeroMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&ImportHeroMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
