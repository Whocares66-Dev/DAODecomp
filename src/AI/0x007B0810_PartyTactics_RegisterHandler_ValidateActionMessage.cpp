#include "PartyTactics.h"
#include "ValidateActionMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<PartyTactics, ValidateActionMessage,
    &PartyTactics::HandleMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (PartyTactics::*Callback)(void* message);
    *reinterpret_cast<Callback*>(&handlerFn) = &PartyTactics::HandleMessage_ValidateActionMessage;
}

// FUNCTION: 0x007B0810
void PartyTactics::RegisterHandler_ValidateActionMessage()
{
    Handler* h = new Handler;
    if ((ValidateActionMessage::GetType::s_guard & 1) == 0) {
        ValidateActionMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ValidateActionMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(StaticClassInfo()),
        reinterpret_cast<unsigned int*>(&ValidateActionMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
