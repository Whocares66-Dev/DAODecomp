#include "MessageRegistry.h"
#include "DropItemMessage.h"
#include "CCCreature.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

namespace Registration {
class CCCreature : public ::CCCreature {
public:
    static unsigned int* StaticClassInfo();
    bool HandleMessage_DropItemMessage(const DropItemMessage& message);
    void RegisterHandler_DropItemMessage();
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<
    CCCreature, DropItemMessage, &CCCreature::HandleMessage> DropItemMessageHandler;

template<> inline DropItemMessageHandler::MemberFunctionMessageHandler()
{
    typedef bool (Registration::CCCreature::*Callback)(const DropItemMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &Registration::CCCreature::HandleMessage_DropItemMessage;
}

// FUNCTION: 0x006AA1B0
void Registration::CCCreature::RegisterHandler_DropItemMessage()
{
    DropItemMessageHandler* h = (DropItemMessageHandler*)::operator new(0x10);
    if (h != 0) {
        new (h) DropItemMessageHandler();
    } else {
        h = 0;
    }
    if ((DropItemMessage::GetType::s_guard & 1) == 0) {
        DropItemMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        DropItemMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(StaticClassInfo(), (unsigned int*)&DropItemMessage::s_classInfo, (unsigned int)h);
}
