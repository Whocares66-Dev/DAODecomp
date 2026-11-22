// The registry header declares a legacy sender class named Messages.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "DetachRuneFromItemMessage.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

namespace Registration {
class CCItem : public ::CCItem {
public:
    bool HandleMessage_DetachRuneFromItemMessage(const DetachRuneFromItemMessage&);
    static unsigned int* StaticClassInfo();
    void RegisterHandler_DetachRuneFromItemMessage();
};
}

typedef Messages::Private::MemberFunctionMessageHandler<CCItem, DetachRuneFromItemMessage, &CCItem::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (Registration::CCItem::*Callback)(const DetachRuneFromItemMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &Registration::CCItem::HandleMessage_DetachRuneFromItemMessage;
}

// FUNCTION: 0x00759ED0
void Registration::CCItem::RegisterHandler_DetachRuneFromItemMessage()
{
    Handler* h = new Handler();
    if (!(DetachRuneFromItemMessage::GetType::s_guard & 1)) {
        DetachRuneFromItemMessage::GetType::s_guard |= 1;
        if (!(Messages::GameMessage::GetType::s_guard & 1)) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        DetachRuneFromItemMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry*>(this)->Register(StaticClassInfo(), reinterpret_cast<unsigned int*>(&DetachRuneFromItemMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}
