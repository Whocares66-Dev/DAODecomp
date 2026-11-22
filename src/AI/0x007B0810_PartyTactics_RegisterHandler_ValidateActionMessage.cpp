// Candidate for 0x007B0810 PartyTactics::RegisterHandler_ValidateActionMessage.

#include "ValidateActionMessage.h"
// The registry header carries its own legacy vector and dispatch facade.
#define std RegistryContainers
#define Messages RegistryDispatch
#include "MessageRegistry.h"
#undef Messages
#undef std

// The observer header carries a separate two-word class-info declaration.
#define ClassInfo ObserverClassInfo
#include "Messages/MessageObserver.h"
#undef ClassInfo

namespace SmartData {
class SmartObject : public Messages::MessageObserver {};
}

// Add the registration members to the header's receiver overload declarations.
#define PartyTactics PartyTactics : public SmartData::SmartObject
#define HandleMessage(arg) HandleMessage(arg); \
    __if_exists(SmartObject) { __if_not_exists(StaticClassInfo) { \
        void RegisterHandler_ValidateActionMessage(); \
        bool HandleMessage_ValidateActionMessage(const ::ValidateActionMessage&); \
        static void* StaticClassInfo(); } }
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef HandleMessage
#undef PartyTactics

inline Messages::Private::MessageHandler::MessageHandler() {}

void* operator_new(unsigned int size);

typedef Messages::Private::MemberFunctionMessageHandler<
    PartyTactics, ValidateActionMessage,
    &PartyTactics::HandleMessage> ValidateActionHandler;

// FUNCTION: 0x007B0810
void PartyTactics::RegisterHandler_ValidateActionMessage()
{
    ValidateActionHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        h = (ValidateActionHandler*)mem;
        h->ValidateActionHandler::MemberFunctionMessageHandler();
        bool (PartyTactics::*callback)(const ValidateActionMessage&) = &PartyTactics::HandleMessage_ValidateActionMessage;
        memcpy(&h->handlerFn, &callback, sizeof(callback));
    } else {
        h = 0;
    }
    if ((ValidateActionMessage::GetType::s_guard & 1) == 0) {
        ValidateActionMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ValidateActionMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&ValidateActionMessage::s_classInfo, (unsigned int)h);
}
