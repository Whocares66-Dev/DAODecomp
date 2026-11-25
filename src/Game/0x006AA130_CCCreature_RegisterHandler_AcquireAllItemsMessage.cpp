#include "MessageRegistry.h"
#include "AcquireAllItemsMessage.h"
#include "CCCreature.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

namespace Registration {
class CCCreature : public ::CCCreature {
public:
    static unsigned int* StaticClassInfo();
    bool HandleMessage_AcquireAllItemsMessage(const AcquireAllItemsMessage& message);
    void RegisterHandler_AcquireAllItemsMessage();
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<
    CCCreature, AcquireAllItemsMessage, &CCCreature::HandleMessage> AcquireAllItemsMessageHandler;

template<> inline AcquireAllItemsMessageHandler::MemberFunctionMessageHandler()
{
    typedef bool (Registration::CCCreature::*Callback)(const AcquireAllItemsMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &Registration::CCCreature::HandleMessage_AcquireAllItemsMessage;
}

// FUNCTION: 0x006AA130
void Registration::CCCreature::RegisterHandler_AcquireAllItemsMessage()
{
    AcquireAllItemsMessageHandler* h = (AcquireAllItemsMessageHandler*)::operator new(0x10);
    if (h != 0) {
        new (h) AcquireAllItemsMessageHandler();
    } else {
        h = 0;
    }
    if ((AcquireAllItemsMessage::GetType::s_guard & 1) == 0) {
        AcquireAllItemsMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        AcquireAllItemsMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(StaticClassInfo(), (unsigned int*)&AcquireAllItemsMessage::s_classInfo, (unsigned int)h);
}
