#include "PartyTactics.h"
#include "SavePresetMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<PartyTactics, SavePresetMessage,
    &PartyTactics::HandleMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (PartyTactics::*Callback)(void* message);
    *reinterpret_cast<Callback*>(&handlerFn) = &PartyTactics::HandleMessage_SavePresetMessage;
}

// FUNCTION: 0x007AE8D0
void PartyTactics::RegisterHandler_SavePresetMessage()
{
    Handler* h = new Handler;
    if ((SavePresetMessage::GetType::s_guard & 1) == 0) {
        SavePresetMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SavePresetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(StaticClassInfo()),
        reinterpret_cast<unsigned int*>(&SavePresetMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
