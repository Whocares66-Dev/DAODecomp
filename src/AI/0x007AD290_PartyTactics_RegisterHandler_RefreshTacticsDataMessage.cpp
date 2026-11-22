#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "RefreshTacticsDataMessage.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

namespace Messages {
class ExtraBase {
public:
    virtual void Extra();
};
class ExtraBase2 {
public:
    int pad;
};
}
namespace SmartData {
class SmartObject : public Messages::ExtraBase, public Messages::ExtraBase2 {};
}

// Registration belongs to the SmartObject portion of the receiver.
class PartyTacticsRegistration : public SmartData::SmartObject {
public:
    void RegisterHandler_RefreshTacticsDataMessage();
};

typedef Messages::Private::MemberFunctionMessageHandler<PartyTactics,
    RefreshTacticsDataMessage, &PartyTactics::HandleMessage> RefreshTacticsHandler;

// Address aliases retain the executable's message-specific overload name and
// static class-info entry point, which the receiver-only header does not expose.
extern bool FUN_007AD170(const RefreshTacticsDataMessage&);
extern unsigned int* FUN_007AC3E0();

// The receiver uses the two-word VC8 member pointer representation.
inline Messages::Private::MessageHandler::MessageHandler() {}

template<> inline RefreshTacticsHandler::MemberFunctionMessageHandler()
{
    typedef bool (PartyTactics::*ReceiverMethod)(const RefreshTacticsDataMessage&);
    union {
        ReceiverMethod method;
        struct { bool (*function)(const RefreshTacticsDataMessage&); int adjustment; } words;
    } pointer;
    pointer.words.function = &FUN_007AD170;
    pointer.words.adjustment = 0;
    *reinterpret_cast<ReceiverMethod*>(&handlerFn) = pointer.method;
}

// FUNCTION: 0x007AD290
void PartyTacticsRegistration::RegisterHandler_RefreshTacticsDataMessage()
{
    RefreshTacticsHandler* h = new RefreshTacticsHandler();
    if ((RefreshTacticsDataMessage::GetType::s_guard & 1) == 0) {
        RefreshTacticsDataMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        RefreshTacticsDataMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(FUN_007AC3E0(),
        (unsigned int*)&RefreshTacticsDataMessage::s_classInfo, (unsigned int)h);
}
