#include <new>
#include <string.h>
#include "SavePresetMessage.h"

// The registry header also declares an unrelated global Messages facade.
#define Messages RegistryMessagesFacade
#include "MessageRegistry.h"
#undef Messages

// Supplement the receiver overload list with the registration members and the named handler entry point.
#define HandleMessage(arg) HandleMessage(arg); __if_exists(PartyTactics) { __if_not_exists(PartyTactics::StaticClassInfo) { static void* StaticClassInfo(); void RegisterHandler_SavePresetMessage(); bool HandleMessage_SavePresetMessage(const ::SavePresetMessage&); } }
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef HandleMessage

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<PartyTactics, SavePresetMessage, &PartyTactics::HandleMessage> Handler;

namespace Messages { namespace Private {
template<>
inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (PartyTactics::*Method)(const SavePresetMessage&);
    Method method = &PartyTactics::HandleMessage_SavePresetMessage;
    memcpy(&handlerFn, &method, sizeof(method));
}
} }

// FUNCTION: 0x007AE8D0
void PartyTactics::RegisterHandler_SavePresetMessage()
{
    Handler* h = new Handler();
    if ((SavePresetMessage::GetType::s_guard & 1) == 0) {
        SavePresetMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SavePresetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)PartyTactics::StaticClassInfo(), (unsigned int*)&SavePresetMessage::s_classInfo, (unsigned int)h);
}

