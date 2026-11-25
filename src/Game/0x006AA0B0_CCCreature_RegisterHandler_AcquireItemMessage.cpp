#include "MessageRegistry.h"
#include "AcquireItemMessage.h"
#include "CCCreature.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

namespace Registration {
class CCCreature : public ::CCCreature {
public:
    static unsigned int* StaticClassInfo();
    bool HandleMessage_AcquireItemMessage(const AcquireItemMessage& message);
    void RegisterHandler_AcquireItemMessage();
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<
    CCCreature, AcquireItemMessage, &CCCreature::HandleMessage> AcquireItemMessageHandler;

template<> inline AcquireItemMessageHandler::MemberFunctionMessageHandler()
{
    typedef bool (Registration::CCCreature::*Callback)(const AcquireItemMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &Registration::CCCreature::HandleMessage_AcquireItemMessage;
}

// FUNCTION: 0x006AA0B0
void Registration::CCCreature::RegisterHandler_AcquireItemMessage()
{
    AcquireItemMessageHandler* h = (AcquireItemMessageHandler*)::operator new(0x10);
    if (h != 0) {
        new (h) AcquireItemMessageHandler();
    } else {
        h = 0;
    }
    if ((AcquireItemMessage::GetType::s_guard & 1) == 0) {
        AcquireItemMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        AcquireItemMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(StaticClassInfo(), (unsigned int*)&AcquireItemMessage::s_classInfo, (unsigned int)h);
}
