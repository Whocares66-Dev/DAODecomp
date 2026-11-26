#include "GUI/GUICharGenBase.h"
#include "AutoLevelUpMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGenBase, AutoLevelUpMessage,
    &GUI::GUICharGenBase::HandleMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICharGenBase::*Callback)(const ::AutoLevelUpMessage& message);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUICharGenBase::HandleMessage_AutoLevelUpMessage;
}

// FUNCTION: 0x007FD250
void GUI::GUICharGenBase::RegisterHandler_AutoLevelUpMessage()
{
    Handler* h = new Handler;
    if ((AutoLevelUpMessage::GetType::s_guard & 1) == 0) {
        AutoLevelUpMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        AutoLevelUpMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&AutoLevelUpMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
